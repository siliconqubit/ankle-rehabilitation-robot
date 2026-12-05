# 踝关节康复机器人 · 下位机固件

**STM32F405RG · Keil MDK / ARMCC 5 · CAN 关节电机 + RS485 力矩 + PWM 角度**

面向踝关节康复训练的三自由度平台控制固件。上位机负责轨迹规划与模式决策，本固件运行在 STM32F405 上，负责传感器采集、关节指令下发与安全联锁。

<sub>Firmware for a 3-DOF ankle rehabilitation platform: sensor acquisition, joint command dispatch and safety interlocks on STM32F405. Trajectory generation runs on a host PC.</sub>

![MCU](https://img.shields.io/badge/MCU-STM32F405RG-blue)
![Toolchain](https://img.shields.io/badge/Toolchain-ARMCC%205-orange)
![Bus](https://img.shields.io/badge/Bus-CAN%20%7C%20RS485-informational)
![Status](https://img.shields.io/badge/Status-WIP-yellow)

---

## 系统组成

```mermaid
flowchart LR
    H["上位机<br/>轨迹规划 · 模式决策"] -.->|规划中| M
    M["STM32F405<br/>本固件"] -->|"CAN 500 kbit/s"| D["3× 一体化关节电机"]
    T["3× 力矩传感器"] -->|"RS485 · Modbus RTU"| M
    A["3× 角度传感器"] -->|"PWM 输入捕获"| M
```

## 工作模式

| 模式 | 交互方式 | 控制目标 |
| --- | --- | --- |
| 被动 | 人带动电机 | 零阻抗随动，尽量不阻碍患者 |
| 主动 | 电机带动人 | 按上位机轨迹做位置跟踪 |
| 康复 | 电机按人的运动施加阻力 | 阻尼/弹性阻抗，阻力大小可调 |

三种模式都以「关节角度 + 交互力矩」为输入。设计中把力矩环放在驱动器内部，MCU 负责外层导纳、模式仲裁与安全限幅。

## 本仓库当前版本

| 功能 | 状态 |
| --- | --- |
| 3 路 PWM 角度采集（TIM5，2 MHz 时基） | ✅ 已实现 |
| 3 路 RS485 力矩采集（Modbus RTU，单轴 66.7 Hz） | ✅ 已实现 |
| CAN 速度指令 + 关节角度比例环（5 ms） | ✅ 已实现 |
| 驱动器位置 / 力矩指令封装 | 🟡 部分（仅 2 号电机有位置帧，力矩帧未接入） |
| 上位机轨迹接口 | 🚧 规划中 |
| 三种工作模式状态机 | 🚧 规划中 |
| 逆运动学 / MPU6050 / OLED 界面 | ⚪ 早期实现，当前未参与编译 |

> 仓库中的 `MiniBalance/CONTROL` 等目录是上一代方案（PWM 直驱 + 编码器 + IMU）的完整闭环实现，在工程里通过组级开关关闭，保留作为算法参考。当前构建实际包含的是传感器采集与关节指令链路。

## 硬件

| 项 | 说明 |
| --- | --- |
| 主控 | STM32F405RGT6，168 MHz，1 MB Flash，128 KB SRAM + 64 KB CCM |
| 关节电机 | 3 × 一体化关节电机，CAN1，500 kbit/s |
| 力矩反馈 | 3 通道变送板，RS485 Modbus RTU，115200 8N1（从机 0x01） |
| 角度反馈 | 3 × PWM 输出角度传感器，TIM5 CH1/2/3（PA0/PA1/PA2） |
| 调试 | SWD（ST-Link） |

## 通信协议

**CAN1（500 kbit/s，标准帧）**

| ID | 方向 | 载荷 | 含义 |
| --- | --- | --- | --- |
| `0x001` | → 2 号电机 | 8 B：命令字 + float + 参数 | 使能 / 速度 / 位置 / 力矩 |
| `0x531` `0x532` | → 1、3 号电机 | 2 B int16 小端 | 力矩给定 |
| `0x541` `0x542` | → 1、3 号电机 | 2 B int16 小端 | 速度给定 |

**RS485（115200 8N1，Modbus RTU）**

```text
请求： 01 03 RR RR 00 02 CRCL CRCH      // 读 2 个保持寄存器
响应： 01 03 04 d0 d1 d2 d3 CRCL CRCH   // 32 位力矩原始值
```

| 通道 | 寄存器 |
| --- | --- |
| 1 | `0x0050` |
| 2 | `0x0244` |
| 3 | `0x0438` |

三通道共用从机地址 0x01，由 5 ms 节拍轮转，单轴刷新率 66.7 Hz。

## 目录结构

```text
USER/                 工程入口 main.c 与 Keil 工程
SYSTEM/               系统层：delay / sys / usart（串口与 Modbus 解析）
MiniBalance_HARDWARE/ 板级驱动：CAN / MOTOR / ENCODER / ADC / OLED / KEY / IIC
MiniBalance/          早期应用层（逆运动学、PID、姿态、界面），未参与编译
FWLIB/ CORE/          ST 标准外设库 V1.4.0、CMSIS 与启动文件
FreeRTOS/             内核源码（当前未启动）
OBJ/                  构建产物
docs/ARCHITECTURE.md  架构分析与缺陷清单
```

## 编译与下载

```text
1. Keil MDK 5.37 + ARM Compiler 5（AC6 不兼容）
2. 安装 Keil.STM32F4xx_DFP 2.9.0
3. 打开 USER/Minibalance.uvprojx，目标 MinibalanceF4
4. Rebuild → 产物 OBJ/Minibalance.hex
5. ST-Link 下载
```

几点注意：

- 源文件为 **GBK** 编码，VS Code 请设 `"files.encoding": "gbk"`。
- 不要提交 `OBJ/`、`*.uvguix.*`、`*.bak`，`keilkilll.bat` 可清理中间文件。
- 上电前机构需停在固定零位（X=3150、Y=600、Z=975 counts），三路角度传感器必须正常。

## 已知限制

- 上位机轨迹接口尚未实现，当前按固定零位做角度比例保持。
- 力矩数据已采集，但未参与控制。
- 1/3 号电机无位置指令帧，位置控制仅 2 号电机可用。
- 无看门狗、无通信超时、无急停输入。
- FreeRTOS 已编译但未启动，静态占用 76.8 KB RAM。

## Roadmap

- [ ] 上位机轨迹接口（UART5 / CAN 自定义 ID）
- [ ] 三种模式状态机与切换安全联锁
- [ ] 力矩闭环与导纳控制
- [ ] 安全层：看门狗、通信超时、位置/力矩限幅
- [ ] 代码结构重整（引脚表、命令帧、模块边界）

## 文档

深度分析见 **[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)**：构建状态取证、时钟树、中断时序预算、逆运动学推导、引脚冲突矩阵、缺陷登记表与重构方案。

## 致谢

| 来源 | 用途 |
| --- | --- |
| 平衡小车之家 MiniBalance | 工程骨架与控制/显示模块原型 |
| InvenSense eMPL | MPU6050 DMP 驱动 |
| 正点原子 ALIENTEK | 串口与延时框架 |
| DevEBox | SPI LCD 驱动 |
| STMicroelectronics | 标准外设库、CMSIS、启动文件 |
| FreeRTOS | 内核源码 |

## 许可

本仓库混合了多份来源不同的代码，各文件保留原始版权声明，**尚未附加统一的开源许可证**。

其中 MiniBalance 相关文件注明"仅供学习使用，未经作者许可不得用于其它用途"，`FWLIB` 遵循 ST 的 MCD-ST Liberty SW License。若要正式开源或商用，建议先完成第三方代码清理与授权确认，再为本项目自有代码补充 LICENSE。
