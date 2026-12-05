# 架构分析：踝关节机器人控制固件

> 配套文档：[README.md](../README.md)。本文回答"代码是怎么组织的、为什么现在只能跑一半、哪里会出错、要怎么改"。

**分析对象**：Keil 工程 `USER/Minibalance.uvprojx`，目标 `MinibalanceF4`
**分析依据**：源码、工程文件、构建日志（`OBJ/Minibalance.build_log.htm`）、链接输入（`.lnp`）、符号表（`.map`）、旧构建依赖（`control.d`）
**分析日期**：2026-12-03

> 文中出现的 `OBJ/` 路径为本地构建产物，默认不随仓库发布（见 `.gitignore`）；需要复现时按 README 重新构建即可。

---

## 0. 摘要

| 结论 | 说明 |
| --- | --- |
| 代码是**四代工程叠加**的产物（由残留代码推断） | 平衡车模板 → 三轴滑台/升降机构（`taskcreat.c`）→ 踝关节平台（`control.c`）→ CAN 一体化电机 + RS485 扭矩（当前） |
| 真正参与构建的只有 **22 个应用层翻译单元** | USER 2 + SYSTEM 4 + HARDWARE 16；其中 3 个是空文件，其余 30+ 个要么被组级排除，要么没进工程 |
| 当前固件等价于 **bring-up 程序** | 5 ms 轮询扭矩 + 角度比例环 + CAN 速度指令；无运动学、无安全逻辑 |
| 完整控制器是**死代码** | 缺 20+ 全局符号、2 个函数、6 个引脚宏，勾选后无法编译 |
| 实时性尚有余量但设计粗糙 | 5 ms 周期里约 20% 被 ISR 阻塞占用；双发送者、无超时、无看门狗 |
| RAM 有 60% 被浪费 | FreeRTOS 从未启动，却静态占用 76.8 KB 堆 |

---

## 1. 分析方法与证据

判断"哪些代码在跑"，只看源码会误判。本文用四条独立证据交叉验证：

| 证据 | 文件 | 观察 |
| --- | --- | --- |
| 工程分组开关 | `USER/Minibalance.uvprojx:705-713` | `MINIBALANCE` 组 `<IncludeInBuild>0</IncludeInBuild>`，组内 6 个 `.c` 全部跳过 |
| 编译器实际处理列表 | `OBJ/Minibalance.build_log.htm` | `compiling ...` 中没有 `control.c`/`filter.c`/`show.c`/`mpu6050.c`/`inv_mpu*.c` |
| 链接器输入 | `OBJ/Minibalance.lnp`、`USER/Minibalance.map` | 无 `control.o` 等目标；`EXTI15_10_IRQHandler` 解析到启动文件的 0 字节弱符号 |
| 旧构建残留 | `OBJ/control.d`、`OBJ/control.o` | 2020-03-09 曾成功编译，依赖 16 个项目头文件 |

第 4 条证据尤其关键：它说明**不是这些文件从来不能用，而是后来被停用了**。`control.h` 现在只剩 `#include "sys.h"`，而 2020 年的依赖清单里赫然有 `key.h`、`show.h`、`encoder.h`、`exti.h`、`ioi2c.h`、`mpu6050.h`、`usartx.h`、`motor.h`。头文件被裁剪，源文件没跟着改，于是现在成了"编译不过的死代码"。

---

## 2. 分层与依赖

### 2.1 逻辑分层

| 层 | 模块 | 构建 |
| --- | --- | --- |
| **应用层** | `control.c` 逆运动学 / 位置环 / 按键 / 气动 | ❌ |
| | `show.c` OLED 界面 | ❌ |
| | `filter.c` 卡尔曼 / 互补滤波 | ❌ |
| | `main.c` 初始化 + 10 ms 轮询 | ✅ |
| **设备层** | `motor.c` TIM3 节拍 / TIM5 捕获 / CAN 电机指令封装 | ✅ |
| | `usart.c` 5 路串口 + Modbus 解析 + `senddt()` | ✅ |
| | `can.c` CAN1 收发 | ✅ |
| | `encoder.c` / `key.c` / `adc.c` / `dma.c` / `exti.c` | ✅ |
| | `MPU6050.c` / DMP / `IOI2C` | ❌ |
| **板级/系统层** | `delay.c`（SysTick）、`sys.c`（位带/GPIO/WFI）、`stm32f4xx_it.c` | ✅ |
| | FreeRTOS（已编译，未启动）`heap_4` / `port(CM4F)` | ✅ |
| **芯片层** | ST 标准外设库 V1.4.0 · CMSIS · `startup_stm32f40_41xxx.s` | ✅ |

### 2.2 头文件依赖：一个刻意的环

`SYSTEM/sys/sys.h` 是全局聚合头，它 include 了 `delay.h`、`usart.h`、`can.h`、`motor.h`、DMP 五个头；而 `usart.h`、`can.h`、`motor.h` 又都 `#include "sys.h"`。这构成一个**双向环**：

```mermaid
graph LR
    SYS[sys.h] --> D[delay.h]
    SYS --> U[usart.h]
    SYS --> C[can.h]
    SYS --> M[motor.h]
    SYS --> DMP[inv_mpu / dmpKey / dmpmap]
    U -.-> SYS
    C -.-> SYS
    M -.-> SYS
    D -.-> SYS
    U --> CONF[stm32f4xx_conf.h]
```

靠 include guard 能编过，代价是**任何模块只要包含 `sys.h` 就会获得全部外设 API**，模块边界形同虚设；同时 `control.h` 只包含 `sys.h` 就想拿到 `Key()`、`OLED_*`、`Read_Encoder()` 的声明——这正是休眠层编译失败的根因之一。

> 附带影响：`sys.h` 里还定义了业务常数（`REDUCTION`、`TARGET_A/B/C`）和位带宏，导致"系统头"同时承担了芯片抽象、板级定义和业务参数三种职责。

### 2.3 编译单元矩阵

| 分组 | 文件 | 构建 | 注释 |
| --- | --- | --- | --- |
| USER | `main.c`、`stm32f4xx_it.c`、`system_stm32f4xx.c` | ✅ | `main.c` 只有 1.8 KB，是精简后的调试入口 |
| CORE | `startup_stm32f40_41xxx.s` | ✅ | 栈 1 KB / 堆 512 B |
| FWLIB | 36 个 `stm32f4xx_*.c` | ✅ | **全部**参与编译，含根本用不到的 CRYP/HASH/RNG/SAI/LTDC；未用的函数会被链接器裁掉，不占 ROM，但全量编译时间被拉长 |
| SYSTEM | `delay.c`、`sys.c`、`usart.c` | ✅ | `delay.c` 里同时有 FreeRTOS 分支和裸机分支 |
| SYSTEM | `taskcreat.c` | ✅（空） | 全文 `//` 注释 |
| HARDWARE | `adc.c`、`encoder.c`、`exti.c`、`key.c`、`LED.C`、`motor.c`、`oled.c`、`IOI2C.c`、`can.c`、`usartx.c`、`dma.c`、`lcd.c`、`FONT.c`、`Text.c`、`pid.c`、`sw.c` | ✅ | 其中 `usartx.c`、`sw.c` 为空；`lcd.c`/`FONT.c`/`Text.c` 无调用者 |
| MINIBALANCE | `control.c`、`filter.c`、`show.c`、`MPU6050.c`、`inv_mpu.c`、`inv_mpu_dmp_motion_driver.c` | ❌ | 组级排除 |
| 未入工程 | `TIMER/timer.c`、`PS2/pstwo.c`、`STMFLASH/stmflash.c`、`DataScope_DP/*` | ❌ | 模板遗留 |

**结论**：36 个库文件 + 16 个板级文件里，真正被 `main.c` 调用的只有 4 个（`usart`、`can`、`motor`、`delay`）。其余全部靠"链接器裁剪 + 中断向量引用"被动进入镜像（例如 `encoder.o` 只是因为 `TIM4_IRQHandler` 填了向量表才被链接）。

---

## 3. 时钟与定时资源

### 3.1 时钟树

| 节点 | 频率 | 依据 |
| --- | --- | --- |
| HSE | 8 MHz | `PLL_M = 8`，晶振按 8 MHz 设计 |
| SYSCLK | 168 MHz | `8/8 × 336/2`，`delay_init(168)` 印证 |
| AHB | 168 MHz | 默认 `/1` |
| APB1 | 42 MHz | 默认 `/4` |
| APB1 定时器时钟 | **84 MHz** | APB1 分频 ≠ 1 时定时器时钟 ×2 |
| APB2 | 84 MHz | 默认 `/2` |
| SysTick | 168 MHz（HCLK） | `SysTick_CLKSource_HCLK` |

### 3.2 定时器分配（全部 14 个）

| 定时器 | 当前角色 | 休眠层角色 | 冲突 |
| --- | --- | --- | --- |
| TIM2 | **未初始化** | 3 路 PWM（CH1-3 = PA0/1/2） | 与 TIM5 捕获同脚 |
| TIM3 | **5 ms 控制节拍** | 编码器 A（`Read_Encoder(3)`） | **三重角色冲突**：节拍 / 编码器 / 超声波捕获（`timer.c`） |
| TIM4 | 编码器 B（`Encoder_Init_TIM4`） | 同 | 无 |
| TIM5 | **3 路 PWM 输入捕获**（CH1-3 = PA0/1/2） | 编码器 A（`Encoder_Init_TIM5`） | 与 TIM2 PWM、TIM5 编码器互斥 |
| TIM8 | 未使用 | 超声波（`timer.c`，未入工程） | — |
| TIM1/6/7/9-14 | 未使用 | — | — |

> **TIM3 是整份代码最拥挤的资源**。`motor.c` 把它当 5 ms 时基；`control.c` 把 `TIM3->CNT` 当编码器 A；`timer.c`（未编译）里还有一个 `TIM3_IRQHandler` 做超声波捕获。三者只能活一个，而代码里三份实现同时存在——这是"多代工程叠加"最直接的物证。

### 3.3 关键定时参数

| 用途 | 计算 | 结果 |
| --- | --- | --- |
| 控制节拍 | 84 MHz / 8400 / 50 | 200 Hz，5 ms |
| 角度捕获时基 | 84 MHz / 42 | 2 MHz，1 count = 0.5 µs |
| 捕获溢出 | 2³² / 2 MHz | 2147 s（实际不会溢出） |
| CAN 位时间 | 42 MHz，tq = 6/42 MHz，1 + 7 + 6 = 14 tq | 2 µs/bit → **500 kbit/s** |
| USART3 单字节 | 10 bit / 115200 | 86.8 µs |
| 8 字节请求 | 8 × 86.8 µs | 694 µs |
| 9 字节响应 | 9 × 86.8 µs | 781 µs |
| 单槽总线占用 | (694 + 781) / 5000 µs | ≈ 29.5% |

---

## 4. 中断与实时性

### 4.1 NVIC 优先级

`NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2)`：2 位抢占（0-3）+ 2 位子优先级（0-3）。**数值越小优先级越高。**

| 中断 | 抢占 | 子 | 使能位置 | 处理内容 |
| --- | --- | --- | --- | --- |
| `CAN1_RX0_IRQn` | 1 | 0 | `can.c` | 拷贝 8 字节 + 记录 StdId（数据无人使用） |
| `TIM3_IRQn` | 1 | 1 | `motor.c` | **5 ms 主节拍**：轮询扭矩 + 发 CAN 速度 |
| `EXTI15_10_IRQn` | 1 | 1 | `exti.c`（处理函数在 `control.c`，未链接） | 休眠层的 5 ms 控制中断 |
| `USART3_IRQn` | 1 | 2 | `usart.c` | 扭矩响应帧解析（9 字节） |
| `TIM5_IRQn` | 3 | 3 | `motor.c` | 3 通道捕获 |
| `USART1/2/6_IRQn`、`UART4_IRQn` | 3 | 3 | `usart.c` | 只读 DR，丢弃 |

**设计缺陷**：`TIM3`（1,1）与 `EXTI15_10`（1,1）同抢占级——如果休眠层恢复，控制中断与 5 ms 节拍中断**互不抢占**，谁先到谁先跑，抖动不确定。正确做法是让控制中断独占最高抢占级（0）。

### 4.2 5 ms 周期的时序预算

168 MHz 下 5 ms = **840 000 周期**。

| 阶段 | 估算 | 占比 |
| --- | --- | --- |
| ISR 入口 + 关 TIM5 中断（3 次 `TIM_ITConfig`） | ~50 周期 | — |
| `senddt()` 8 字节阻塞发送 | 694 µs ≈ 116 000 周期 | 13.8% |
| `CAN_Transmit` + `CAN_TransmitStatus` 轮询 | 8 字节帧 111-135 bit @2 µs/bit ≈ 220-270 µs | ≈ 5% |
| `Speed_Control2` 的 float 拆包 + 组帧 | ~100 周期 | — |
| 浮点比例运算 | ~20 周期 | — |
| **合计** | **≈ 0.95 ms** | **≈ 19%** |

再加上 `USART3` 每 5 ms 约 9 次字节中断（每次 ~5 µs）与 `TIM5` 的边沿中断（PWM 频率未知，若 1 kHz × 3 通道 × 2 边沿 = 6 k IRQ/s，约 1-3% CPU），整体中断负载在 **20%-25%**。若总线异常导致 CAN 发送重试，`CAN_TransmitStatus` 的 4095 次空转会进一步挤压主循环。

### 4.3 阻塞点清单

| 位置 | 阻塞行为 | 风险 |
| --- | --- | --- |
| `TIM3_IRQHandler` → `senddt()` | `usart3_send()` 轮询 TC 标志，8 字节全程忙等 | ISR 被拉长到 0.7 ms，期间低优先级中断全部延迟 |
| `CAN1_Send_Msg()` | `while (CAN_TransmitStatus(...) == Failed && i++ < 0xFFF)` | 总线异常时最长空转 4095 次 |
| `delay_ms()` in `main` | 调度器未启动，退化为 `delay_us` 忙等 | 主循环 10 ms 抖动 |
| `delay_init()` 里的 SysTick 中断 | 调度器未启动时 ISR 只做一次状态判断 | 每次 tick 都进中断，纯开销 |

### 4.4 缺失的实时性保障

- **无看门狗**：IWDG/WWDG 都在库里，却从未初始化。
- **无超时**：`USART3` 收到 `0x01` 后如果丢字节，`u3ct` 永远停在 1，**直到下一次出现 `0x01` 才恢复**；若传感器彻底掉线，解析器静默死锁。
- **无心跳**：主循环没有喂狗、没有通信超时降级、没有 CAN 总线错误计数（`CAN_ESR` 未读）。

---

## 5. 数据流

### 5.1 当前固件（实际运行）

```mermaid
flowchart LR
    subgraph SRC["传感器"]
        PWM["3× 角度 PWM<br/>PA0/1/2"]
        RS["扭矩变送板<br/>RS485"]
    end
    subgraph MCU["STM32F405"]
        CAP["TIM5 捕获<br/>2 MHz 计数"]
        U3["USART3 ISR<br/>帧同步 + CRC16"]
        T3["TIM3 ISR<br/>5 ms 状态机"]
        SM["比例环<br/>2·Δ / 0.01·Δ"]
        CAN["CAN1 发送<br/>0x541/0x542/0x001"]
    end
    PWM --> CAP --> T3
    RS --> U3 --> T3
    T3 --> SM --> CAN
    CAN --> M["3× 关节电机"]
    T3 -.轮询请求.-> RS
```

**时序耦合**：`TIM3 ISR` 既是传感器读取的"消费者"，又是总线请求的"生产者"，还是控制输出的"执行者"。三段逻辑挤在同一个 ISR 里，任何一个环节阻塞都会同时影响采样、通信和控制。

### 5.2 休眠层（设计意图）

```mermaid
flowchart TB
    INT["MPU6050 INT<br/>PB15 下降沿"] --> ISR["EXTI15_10 ISR<br/>5 ms"]
    ISR --> ENC["Read_Encoder 3/2/4"]
    ISR --> DMP["Read_DMP → Pitch/Roll/gyro"]
    ISR --> KEY["Key() 按键 + 姿态手势"]
    ISR --> REMOTE["CAN/串口遥控<br/>CAN_N_Usart_Control"]
    ENC --> POS["Position_A/B/C"]
    REMOTE --> TGT["Target_X/Y/Z"]
    KEY --> TGT
    TGT --> WS{"Xianfu_XYZ<br/>工作空间?"}
    WS -->|在域内| IK["Kinematic_Analysis<br/>逆运动学"]
    WS -->|越界| HOLD["沿用上次关节目标"]
    IK --> PID["Position_PID A/B/C"]
    POS --> PID
    PID --> SYNC["Count_Velocity + 限幅"]
    SYNC --> OUT["Set_Pwm → TIM2 CCR + 方向脚"]
    HOLD --> PID
```

两条流的关键差别：当前固件用**驱动器内部的速度环**做内环，休眠层用**电机本体的 PWM 直驱**。二者对硬件的要求完全不同（前者不需要 TIM2、不需要 `Set_PWM_End`，后者需要），这正是迁移中断裂的地方。

---

## 6. 控制算法分析

### 6.1 逆运动学

```c
c = x - L;  d = y - h;
e = √(d² + c²);
θ_A = atan(d / c) + acos((a² + e² - b²) / (2ae));
θ_B = θ_A - π + acos((a² + b² - e²) / (2ab));
θ_C = -z;
```

这是典型的两连杆（曲柄 `a` + 连杆 `b`）解析逆解，配合余弦定理求关节角，再乘以 `RATIO` 转成编码器计数。数学层面有三处隐患：

| 隐患 | 触发条件 | 后果 |
| --- | --- | --- |
| `atan(d/c)` 除以零 | `c = 0`（目标落在 L 的正上方/正下方） | float 下得到 ±inf，`atan` 返回 ±π/2，**恰好正确**；但若编译器开了 trap，直接异常 |
| `acos(·)` 定义域越界 | 舍入误差使参数超出 [-1, 1]，或 `e` 超出 [abs(a-b), a+b] | 返回 **NaN**，NaN 会污染整条 PID 链 |
| 奇异位形 | 机构完全伸直/折叠 | 关节角速度需求趋于无穷，PID 输出饱和并撞限位 |

**改进**：`acos` 前 clamp 到 [-1, 1]；`e` 做上下限检查；用 `atan2f(d, c)` 替代 `atanf(d/c)`；`pow(d,2)` 改成 `d*d`。

### 6.2 工作空间约束

`Xianfu_XYZ()` 用两个分支判断目标是否可达：

```text
y < -0.11952:  S1 = Tx² + (Ty+0.16)²     S2 = Ty² + (-Tx-0.14)²
               要求 S1 > 0.0196 (=0.14²) 且 S2 < 0.0256 (=0.16²)

否则:          B1 = Tx² + (Ty-0.14)²     B2 = Tx² + Ty²        B3 = Tx² + (Ty+0.16)²
               要求 B1 ≥ 0.0256, B2 ≥ 0.00391876, B3 ≥ 0.0196, B2 ≤ 0.07498287
```

用半径平方表达"到某个铰点的距离必须落在 [r_min, r_max]"——本质是**两组圆环的交集**，对应两连杆可达域。问题在于：

1. 阈值是**硬编码魔数**（`0.00391876`），既无注释也无推导，修改机构尺寸后极易漏改；
2. 越界时**只跳过逆解**，关节目标冻结、PID 继续出力，没有报警、没有减速；
3. 条件里的 `0.11952` 与几何常数 `h=0.097`、`a=0.14`、`b=0.16` 对不上，属于经验标定值，无法从代码反推物理含义。

### 6.3 位置 PID

```c
Bias          = Encoder - Target;
Integral_bias += Bias;                                          // 无积分限幅
Pwm = KP*Bias + KI*Integral_bias + KD*(Bias - Last_Bias);
Last_Bias     = Bias;
return Pwm;                                                     // 返回 float→int 隐式截断
```

| 问题 | 说明 |
| --- | --- |
| 无积分抗饱和 | `Integral_bias` 单调累积，撞限位后恢复极慢 |
| 无微分滤波 | `KD*(e-e_last)` 直接放大编码器量化噪声 |
| 三份复制 | A/B/C 三份代码 100% 相同，仅函数名不同 |
| 返回类型 | 函数声明 `int`，实际返回 `float`——隐式截断，丢失精度 |
| 输出缩放 | 调用处 `>>5`（÷32），与 `RATIO` 的量纲耦合，改减速比就要改移位 |

注意 `pid.c` 里其实有一套**参数化更好的 PID**（含 `IntegralLimit`、`DeadBand`、`MaxOutput`、`Max_Err`、`f_cal_pid` 函数指针），但它属于滑台/底盘那一代代码，`motor_pid[4]` 在休眠层之外，从未被接线。

### 6.4 速度分配

```c
Divider = √(ΔA² + ΔB²);
Rate_A  = |ΔA|;  Rate_B = |ΔB|;
Xianfu_Velocity(Rate_A*RC/Divider, Rate_B*RC/Divider, RC);
```

在"目标增量方向"上分配速度上限，使合成速度不超过 `RC_Velocity`——一个简化的笛卡尔速度前馈。缺陷：`Divider` 只在 `Bias_A/B` 非零时更新，一旦两个增量同时为 0，除数保持上一次值；若从未非零，`Divider` 初值为 1，逻辑仍成立，但语义脆弱。

### 6.5 安全逻辑

`Turn_Off()` 是**唯一**的停机路径，判据只有 `Flag_Stop`（按键置位）：

```c
if (Flag_Stop) { Motor_A = Motor_B = Motor_C = 0; ST = 0; }   // 软件停
```

它**不检查**：传感器有效性、通信超时、电压过低、位置超限、驱动器报错、急停按钮。对于一台直接驱动人体踝关节的设备，这是最需要优先补齐的部分。

---

## 7. 通信协议状态机

### 7.1 Modbus RTU 接收状态机

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Collect: 收到 0x01
    Collect --> Collect: 收字节 count++
    Collect --> Check: count == 8（共 9 字节）
    Check --> Idle: CRC 失败
    Check --> Idle: CRC 通过 → 按 torqf 写 torqN
    Collect --> Collect: 丢字节（无超时，永久停留）
```

缺陷：

1. **无超时退出**——半帧会一直等到下一个 `0x01`；
2. **无通道回传**——响应帧里没有"这是第几通道"的信息，靠全局 `torqf` 猜；
3. **无请求/响应配对**——`senddt()` 有两个调用者（主循环 + ISR），可能出现两个请求在途，响应被记到错误通道；
4. **CRC 覆盖范围正确**（前 7 字节），这一点是对的。

### 7.2 CAN 发送路径

```text
Speed_Control(v, 1/3)      → int16 小端 → ID 0x541 / 0x542
Speed_Control2(float v)    → IEEE-754 拆 4 字节 → ID 0x001 命令字 0x94
Torq_Control(v, 1/3)       → int16 小端 → ID 0x531 / 0x532     [无调用者]
Angle_Control(v, 2)        → float + mode 0x04 → ID 0x001       [无调用者]
```

`CAN1_Send_Msg()` 是**同步阻塞**发送：`CAN_Transmit` 拿邮箱号后立刻轮询 `CAN_TransmitStatus` 直到成功或超时 4095 次。没有发送队列、没有重发策略、没有总线关闭（Bus-Off）恢复。`CAN1_Mode_Init` 里 `CAN_ABOM=DISABLE`（不自动离线恢复），一旦 Bus-Off 只能复位。

---

## 8. 引脚分配与冲突矩阵

### 8.1 当前有效引脚（仅参与构建的代码）

| 引脚 | 功能 | 外设 |
| --- | --- | --- |
| PA0 / PA1 / PA2 | 角度传感器 1/2/3 | TIM5_CH1/2/3 输入捕获 |
| PA9 / PA10 | 调试串口 | USART1_TX/RX |
| PA11 / PA12 | 关节电机总线 | CAN1_RX/TX |
| PB10 / PB11 | 扭矩变送板 | USART3_TX/RX（RS485） |
| PA13 / PA14 | SWD | 调试 |
| PH0 / PH1 | 晶振 | 8 MHz HSE |

### 8.2 完整冲突矩阵

同一个引脚被多处代码抢占的情况（仅列 ≥2 个占用者的）：

| 引脚 | 占用者 1 | 占用者 2 | 占用者 3 | 后果 |
| --- | --- | --- | --- | --- |
| **PA0** | TIM5 捕获 CH1 | TIM2 PWM CH1（电机 A） | TIM5 编码器 A | 三者互斥 |
| **PA1** | TIM5 捕获 CH2 | TIM2 PWM CH2（电机 B） | TIM5 编码器 A | 三者互斥 |
| **PA2** | TIM5 捕获 CH3 | TIM2 PWM CH3（电机 C） | USART2_TX | 三者互斥 |
| **PA10** | USART1_RX | UART4（错误 AF 配置） | — | UART4 抢占调试串口 |
| **PA11** | CAN1_RX | 按键 `KEY_J` | UART4_RX | 按键按下会干扰 CAN 接收 |
| **PA12** | CAN1_TX | 按键 `KEY_X` | — | 按键按下会干扰 CAN 发送 |
| **PB10** | USART3_TX（RS485） | MPU6050 I²C SCL | — | **IMU 与扭矩总线不能共存** |
| **PB11** | USART3_RX（RS485） | MPU6050 I²C SDA | — | 同上 |
| **PB12** | LCD_CS | 按键 `KEY_C` | — | — |
| **PB13** | LED | LCD_SCL | — | — |
| **PB14** | 按键 `KEY`（启停） | LCD_RST | — | — |
| **PB15** | MPU6050 INT | LCD_SDA | — | — |
| **PC0** | OLED DC | 锁电机 `LMC1` | — | — |
| **PC12** | 按键 `KEY_P` | UART5_TX（仅注释） | — | — |
| **PC13** | OLED SCL | 锁电机 `LMA1` | — | PC13-15 是低驱动能力脚 |
| **PC14** | OLED SDA | 锁电机 `LMA2` | OSC32_IN | 若焊 32.768 kHz 晶振则冲突 |
| **PC15** | OLED RST | 锁电机 `LMC2` | OSC32_OUT | 同上 |
| **PC6 / PC7** | LCD_RS / LCD_BLK | USART6_TX / RX | — | — |

此外 `Adc_Init()` 会把 **PA0-PA7 全部设为模拟输入**（16 通道扫描 + DMA2 Stream4），一旦调用就会废掉角度捕获与 USART2——这也是 ADC 功能被留在休眠层之外的原因。

**判读**：这块板子至少经历过三代硬件——

1. **平衡车/滑台代**：TIM2 PWM 直驱 + 编码器 + 锁电机 + LCD + 超声波；
2. **踝关节代**：MPU6050 软件 I²C + OLED + 5 键 + 编码器 + PWM；
3. **当前代**：CAN 一体化电机 + RS485 扭矩 + PWM 角度，**放弃了 TIM2 直驱和 IMU**。

代码把三代引脚定义全部保留，谁也没删。**任何恢复旧功能的尝试，第一步都应该是重新画一张引脚表，而不是打开开关。**

---

## 9. 内存与构建产物

### 9.1 尺寸

| 项 | 值 | 占比 |
| --- | --- | --- |
| Code | 30 092 B | — |
| RO Data | 424 B | — |
| RW Data | 304 B | — |
| **ROM 合计** | **30 556 B（29.84 KB）** | 1 MB 的 3% |
| ZI Data | 78 760 B | — |
| **RAM 合计** | **79 064 B（77.21 KB）** | 128 KB 的 60% |

### 9.2 RAM 去向

| 段 | 大小 | 说明 |
| --- | --- | --- |
| `heap_4.o(.bss)` `ucHeap` | **76 800 B** | FreeRTOS 堆，`vTaskStartScheduler()` 从未调用，**纯浪费** |
| 主栈 `Stack_Mem` | 1 024 B | 中断嵌套 + 浮点现场，偏紧 |
| 库堆 `Heap_Mem` | 512 B | `malloc` 基本不用 |
| 其余 `.bss/.data` | ≈ 400 B | 全局变量、捕获缓存 |

去掉 FreeRTOS 堆后 RAM 可降到 **≈ 2.2 KB**，为轨迹缓冲、滤波器、通信队列腾出 70 KB 以上。

### 9.3 构建信息

| 项 | 值 |
| --- | --- |
| IDE / 编译器 | MDK 5.37 / ARMCC 5.06 update 1（ARM Compiler 5） |
| 优化 / 语言 | 工程默认；**未开启 C99**（`uC99=0`），`for (int i…)` 属编译器扩展 |
| 器件包 | `Keil.STM32F4xx_DFP 2.9.0`，`ARM.CMSIS 5.9.0` |
| 最后构建 | 2023-08-17，`0 Error / 15 Warning` |
| 警告内容 | 未使用变量（`canbuf`、`qidong`、`res`、`jytest` 等） |

> 15 条警告全部是"声明未使用"，没有类型/截断类警告——因为真正的隐患（`acos` 越界、`Linear_Conversion(0)` 除零、未初始化 CAN 载荷）编译器不会报。

---

## 10. 缺陷登记表

分级：**P0** 功能错误或安全隐患；**P1** 可维护性/精度；**P2** 代码卫生。

| ID | 级别 | 缺陷 | 位置 | 影响 | 建议修复 |
| --- | --- | --- | --- | --- | --- |
| D01 | P0 | 无传感器失效保护 | `TIM3_IRQHandler`、`control.c` | 传感器断线后继续按旧值出力 | 增加有效性标志 + 超时计数 + 失能电机 |
| D02 | P0 | 工作空间越界只冻结目标 | `control.c` `Xianfu_XYZ` | 越界时仍按旧目标施力 | 越界即减速停机并报警 |
| D03 | P0 | 双发送者共用 RS485 | `main.c:65` + `TIM3_IRQHandler` | 请求重复、响应错位 | 统一由 ISR 调度，删除主循环发送 |
| D04 | P0 | `Uart4Init` 引脚 AF 错误 | `usart.c:314` | PA11 被重配为 AF8，威胁 CAN_RX | 删除该函数；UART4 用 PC10/PC11 |
| D05 | P0 | 引脚复用冲突（IMU vs RS485 等） | 见 §8 | 模块无法共存 | 重新分配引脚并建 `board_pins.h` |
| D06 | P1 | 休眠层无法编译 | `MiniBalance/CONTROL/*` | 控制逻辑不可用 | 补全局变量头 `app_config.h` |
| D07 | P1 | `Set_PWM_End` 未定义 | `control.c:104` | PWM 直驱路径断裂 | 补实现或改走 CAN |
| D08 | P1 | `Get_battery_volt` 未定义 | `control.c:78` | 低压保护缺失 | 用 `adc.c` 的 DMA 采样实现 |
| D09 | P1 | `Linear_Conversion(0)` 整数除零 | `control.c:115` | 输出为 0 时除零（ARMCC 返回 0） | 显式判零 |
| D10 | P1 | `acos` 参数可能越界 | `control.c:36-37` | NaN 污染 PID | clamp 到 [-1,1] |
| D11 | P1 | 无积分限幅 | `Position_PID_*` | 积分饱和 | 累加上限 |
| D12 | P1 | `Read_Encoder(2)` 恒 0 | `encoder.c:154` | B 轴无位置反馈 | 支持 TIM2 或改调用 TIM4 |
| D13 | P1 | 注释与实现不符（9 处） | 见 §3.3、§11 | 误导调试 | 逐一更正 |
| D14 | P1 | Y 轴增益差 200 倍 | `motor.c:401` | 三轴响应不一致 | 实测标定 |
| D15 | P1 | 扭矩数据无人使用 | `usart.c:239` | 传感器好坏不可知 | 增加量程/断线判据 |
| D16 | P1 | ISR 内阻塞发送 | `senddt()` | 中断延迟 0.7 ms | DMA + 环形缓冲 |
| D17 | P1 | 无看门狗 | 全局 | 死锁无法恢复 | 启动 IWDG，主循环喂狗 |
| D18 | P1 | FreeRTOS 堆浪费 76.8 KB | `heap_4.c` | 可用 RAM 只剩 40% | 删掉 RTOS 或真正启用 |
| D19 | P2 | 三份重复 PID | `control.c` | 维护成本 | 数组 + 结构体 |
| D20 | P2 | double 数学函数 | `Kinematic_Analysis` | 多花 10-30 µs | `acosf/atanf/sqrtf`，`pow`→乘法 |
| D21 | P2 | `for (int i...)` 依赖扩展 | `usart.c:308` | 换编译器即报错 | 提到函数首部 |
| D22 | P2 | 未初始化 CAN 载荷 | `main.c:31` | 发送随机字节 | 清零或用常量数组 |
| D23 | P2 | 空壳模块参与编译 | `taskcreat.c`、`sw.c`、`usartx.c` | 干扰阅读 | 移出工程 |
| D24 | P2 | 无 `.git`/无统一编码 | 全局 | 无法追溯 | 建仓库 + `.gitattributes` |

---

## 11. 注释与实现不一致清单

这类问题在交接时最耗时间，单独列出：

| 位置 | 注释 | 实际 |
| --- | --- | --- |
| `main.c:31` | "CAN初始化**环回模式**，波特率 1000Kbps" | `CAN_Mode_Normal`，**500 kbit/s** |
| `main.c:34` | "计数 5000 次为 **500 ms**" | 50 次 → **5 ms** |
| `main.c:35` | "以 **1 MHz** 的频率计数（84-1）" | 预分频 42-1 → **2 MHz** |
| `main.c:8` | "上位机通讯：**UART5**（PC12/PD2）" | 未实现（`usartx.c` 中整段注释） |
| `control.c:3` | 文件头保留"平衡小车之家"淘宝链接 | 与踝关节业务无关 |
| `encoder.h:8` | "不可大于 65535 因为 **F103** 是 16 位" | 本工程是 **F4**，TIM2/5 为 32 位 |
| `pid.c:9` | "应该是用二阶差分(d)云台会更加稳定" | 未实现 |
| `usart.c:213` | "串口2中断服务程序" | 实为 USART3 |
| `usart.c:314` | `Uart4Init` 注释"GPIO复用为USART" | AF8 对 PA10/PA11 无效 |

---

## 12. 重构方案

### 12.1 目标架构

```text
app/
├── app_config.h        # 机构常数、限位、PID 参数、模式枚举（唯一真源）
├── board_pins.h        # 所有引脚宏，一引脚一行，注明用途与备选
├── bsp/                # 板级：can_bus / rs485 / pwm_capture / oled / keys
├── driver/             # 器件：joint_motor(3) / torque_sensor / angle_sensor / imu
├── control/            # control_loop.c 状态机、kinematics.c、pid.c
└── safety/             # 有效性检查、看门狗、急停、限位
```

### 12.2 分阶段

| 阶段 | 内容 | 验收 |
| --- | --- | --- |
| P0 冻结 | `git init`，打 tag，`.gitignore` 排除 `OBJ/`、`*.uvguix.*`、`*.bak` | 可回滚 |
| P1 引脚收敛 | 建 `board_pins.h`，逐条核对原理图；删除冲突宏 | 编译期无重复定义 |
| P2 驱动归一 | CAN/RS485 改为非阻塞 + 超时；捕获加有效性标志 | 拔线可检测 |
| P3 控制核心 | 单一 5 ms 节拍（TIM3），`EXTI` 只做时间戳；并入 `control.c` 的逆解与 PID | 上位机给定阶跃可跟随 |
| P4 安全闭环 | IWDG、越界降速、通信超时、电压保护 | 故障注入测试通过 |
| P5 力矩环 | 接入 `torq1/2/3`，实现导纳/阻抗控制 | 被动柔顺可测 |

### 12.3 具体改法（最小可用版本）

1. **恢复编译**：新建 `app_config.h` 定义所有缺失全局量；`control.h` 补 `#include "encoder.h"` 等。
2. **统一执行器**：若沿用 CAN 电机，把 `Set_Pwm()` 内部改为调用 `Speed_Control()`，删掉 `TIM2`/方向脚依赖；`Set_PWM_End()` 干脆不要。
3. **修状态机**：`senddt()` 改为由请求发起者记录 `pending_channel`，响应回来先比对通道号再写入。
4. **补超时**：`USART3_IRQHandler` 增加 `last_rx_tick`，`TIM3` 里判断 20 ms 无响应即置故障位。
5. **省 RAM**：`configTOTAL_HEAP_SIZE` 改为 0 或直接移除 FreeRTOS 组，RAM 立省 75 KB。
6. **改浮点**：`sqrt(pow(d,2)+pow(c,2))` → `sqrtf(d*d + c*c)`，`acos/atan` → `acosf/atanf`。

---

## 13. 上电验证清单

给接手的同学一份可执行的检查表（按当前代码，接入真实硬件时逐条打勾）：

| # | 检查 | 期望 | 方法 |
| --- | --- | --- | --- |
| 1 | 时钟 | 168 MHz | 翻转一个空 GPIO，示波器测 1 ms 方波 |
| 2 | 5 ms 节拍 | 200 Hz | 在 `TIM3_IRQHandler` 里翻转 LED/GPIO |
| 3 | CAN 波特率 | 500 kbit/s | CAN 分析仪抓 0x541 帧，示波器测位宽 2 µs |
| 4 | RS485 请求 | 三条帧轮转 | 逻辑分析仪抓 PB10，比对 CRC |
| 5 | 扭矩回包 | 9 字节，CRC 通过 | 在 `torq1` 赋值处设断点 |
| 6 | 角度捕获 | 2 MHz 时基 | 手动改变传感器角度，看 `angx/y/z` 变化 |
| 7 | 角度软限位 | 超出范围时值不更新 | 遮挡传感器，观察是否冻结 |
| 8 | 电机响应 | 角度偏差 → 速度指令 | CAN 分析仪看 0x541 数值随角度变化 |
| 9 | 方向极性 | 偏差正 → 电机使角度减小 | 手动偏转后松手，观察是否回中 |
| 10 | 急停 | 断电/断 CAN | 拔掉 CAN 线，电机应由驱动器自身保护停机 |

> 第 10 条目前**只能依赖驱动器自身的保护**——本固件没有任何故障检测能力。

---

## 14. 术语表

| 术语 | 含义 |
| --- | --- |
| 逆运动学 IK | 由末端位姿反解各关节角；本工程由 `Kinematic_Analysis()` 实现 |
| RATIO | 弧度 → 编码器计数的换算系数，`REDUCTION × 1000 / π ≈ 4380` |
| DMP | MPU6050 内置的运动处理单元，可直接输出四元数 |
| 五杆机构 | 两个曲柄 + 一根连杆组成的二自由度平面机构，`Target_A/B` 即两曲柄角 |
| Modbus RTU | 主从式串行协议，本例为功能码 0x03（读保持寄存器） |
| Bring-up | 硬件点亮/联调阶段的最小可用固件 |
| ZI Data | Zero-Init，启动时清零的 `.bss` 段 |
| eMPL | InvenSense 的 Motion Processing Library，即 `inv_mpu*.c` |
