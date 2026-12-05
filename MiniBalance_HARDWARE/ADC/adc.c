#include "adc.h"
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/
/**************************************************************************
函数功能：ACD初始化电池电压检测
入口参数：无
返回  值：无
作    者：平衡小车之家
**************************************************************************/
u16 yaogan_offset[16];
#define   PER      16        //外设数量
#define   NUM      10        //采集次数
int zz0[16];       //上一次接收的数据
int tz[16];        //通道转换
double lq=0.6;     //滤波系数
int WN=8;         //稳定系数


void  Adc_Init(void)
{    
  GPIO_InitTypeDef  GPIO_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	ADC_InitTypeDef       ADC_InitStructure;
	
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);//使能GPIOA时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);//使能GPIOB时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);//使能GPIOC时钟
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE); //使能ADC1时钟



  //先初始化ADC1通道0-7 IO口
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0| GPIO_Pin_1| GPIO_Pin_2| GPIO_Pin_3| GPIO_Pin_4| GPIO_Pin_5| GPIO_Pin_6| GPIO_Pin_7;//PA0-7 通道0-7
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化  
	//先初始化ADC1通道8-9 IO口
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;//PB1-2 通道8-9
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
  GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化  
	//先初始化ADC1通道10-15 IO口
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;//PC0-5 通道10-15
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;//不带上下拉
  GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化  
 
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,ENABLE);	  //ADC1复位
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,DISABLE);	//复位结束	 
 
  ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;//独立模式
  ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;//两个采样阶段之间的延迟5个时钟
  ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_1; //DMA使能
  ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;//预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz 
  ADC_CommonInit(&ADC_CommonInitStructure);//初始化
	
  ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;//12位模式
  ADC_InitStructure.ADC_ScanConvMode = ENABLE;//扫描模式	
  ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;//连续转换
  ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;//禁止触发检测，使用软件触发
  ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;//右对齐	
  ADC_InitStructure.ADC_NbrOfConversion = 16;//1个转换在规则序列中 也就是只转换规则序列1 
  ADC_Init(ADC1, &ADC_InitStructure);//ADC初始化
	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1,  ADC_SampleTime_15Cycles);   //res[0]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2,  ADC_SampleTime_15Cycles);   //res[1]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3,  ADC_SampleTime_15Cycles);   //res[2]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4,  ADC_SampleTime_15Cycles);   //res[3]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 5,  ADC_SampleTime_15Cycles);   //res[4]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 6,  ADC_SampleTime_15Cycles);   //res[5]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_6, 7,  ADC_SampleTime_15Cycles);   //res[6]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 8,  ADC_SampleTime_15Cycles);   //res[7]
	ADC_RegularChannelConfig(ADC1, ADC_Channel_8, 9,  ADC_SampleTime_15Cycles);   //res[8]-PC0
	ADC_RegularChannelConfig(ADC1, ADC_Channel_9, 10, ADC_SampleTime_15Cycles);   //res[9]-PC1
	ADC_RegularChannelConfig(ADC1, ADC_Channel_10, 11, ADC_SampleTime_15Cycles);  //res[10]-PC2
	ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 12, ADC_SampleTime_15Cycles);  //res[11]-PC3
	ADC_RegularChannelConfig(ADC1, ADC_Channel_12, 13, ADC_SampleTime_15Cycles); //res[12]-PC0
	ADC_RegularChannelConfig(ADC1, ADC_Channel_13, 14, ADC_SampleTime_15Cycles);  //res[13]-PC1
	ADC_RegularChannelConfig(ADC1, ADC_Channel_14, 15, ADC_SampleTime_15Cycles);  //res[14]-PC2
	ADC_RegularChannelConfig(ADC1, ADC_Channel_15, 16, ADC_SampleTime_15Cycles);  //res[15]-PC3
	
	
	
	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);
	ADC_DMACmd(ADC1, ENABLE);
	ADC_Cmd(ADC1, ENABLE);                 //开启ADC转换
  ADC_SoftwareStartConv(ADC1);  //开始ADC转换
	
	yaogan_offset[0]=2103;
	yaogan_offset[1]=2148;
	yaogan_offset[2]=1930;
	yaogan_offset[3]=2025;
	yaogan_offset[4]=1986;
	yaogan_offset[5]=2110;
	yaogan_offset[6]=1991;
	yaogan_offset[7]=2086;
	yaogan_offset[8]=2040;
	yaogan_offset[9]=2040;
	yaogan_offset[10]=2040;
	yaogan_offset[11]=2040;
	yaogan_offset[12]=2040;
	yaogan_offset[13]=2040;
	yaogan_offset[14]=2040;
	yaogan_offset[15]=2040;
}






void MYDMA_Config(DMA_Stream_TypeDef *DMA_Streamx, u32 chx, u32 par, u32 mar, u16 ndtr)    //DMA_ADC初始化程序
{ 
	
	DMA_config(DMA_Streamx, chx, par, mar, ndtr);
	Adc_Init();
}



void adc_filter(u16 zhip[16],u16 adzhi[16])   //zhip是目标值yaogan，adzhi是ADC读取值
{
	int i;
	u16 zz[16];
	u16 pzhi2=0;
//	u16 czhi=0;
	
	for (i=0;i<16;i++)
	{	
		pzhi2 = 1400*3.2+yaogan_offset[i]-adzhi[i];  //稳定滤波
		pzhi2 = pzhi2/3.2;
		zz[i] = pzhi2;

		if (pzhi2<WN+zz0[i] && pzhi2>zz0[i]-WN)
		{	zz[i]=zz0[i]; }
		else
		{ zz[i] = pzhi2; }
		zz0[i]=lq*zz0[i]+(1-lq)*zz[i];
		
		if(zz[i]>2000)      //限幅判断，数据范围800-2000
		{zz[i]=2000;}
		if(zz[i]<800)
		{zz[i]=800;}
		

	}
	
	zhip[0] = zz[1];
	zhip[1] = zz[3];
	zhip[2] = zz[0];
	zhip[3] = zz[2];
	zhip[4] = zz[5];
	zhip[5] = zz[7];
	zhip[6] = zz[4];
	zhip[7] = zz[6];
	zhip[8] = zz[10];
	zhip[9] = zz[9];
	zhip[10] = zz[11];
	zhip[11] = zz[12];
	zhip[12] = zz[8];
	zhip[13] = zz[13];
	zhip[14] = zz[14];
	zhip[15] = zz[15];
	
}




























/**************************************************************************
函数功能：AD采样
入口参数：ADC1 的通道
返回  值：AD转换结果
**************************************************************************/
u16 Get_Adc(u8 ch)
{
	  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles );	//ADC1,ADC通道,480个周期,提高采样时间可以提高精确度			    
  
	ADC_SoftwareStartConv(ADC1);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}


/**************************************************************************
函数功能：读取摇杆电压 
入口参数：无
返回  值：电池电压 单位MV
**************************************************************************/



void Get_yaogan_volt(int zhi[16])   
{  
  int i;
	int zz[16];
	int pzhi=0;
	int pzhi2=0;

/*********************误差漂移测量******************************
		for (i=0;i<16;i++)
	{	
		pzhi2 = Get_Adc(i)-yaogan_offset[i];		
		zz[i]=lq*zz0[i]+(1-lq)*pzhi2;
		zz0[i]=zz[i];		
	}
********************************************************/
	
	for (i=0;i<16;i++)
	{	
		pzhi2 = yaogan_offset[i]-Get_Adc(i);  //稳定滤波
		pzhi2 = pzhi2/3.2+1400;
		pzhi = pzhi2 - zz0[i];
		if (pzhi<WN && pzhi>-WN)
		{	zz[i]=zz0[i]; }
		else
		{ zz[i] = pzhi2; }
		zz0[i]=lq*zz0[i]+(1-lq)*zz[i];
		
		if(zz[i]>2000)      //限幅判断，数据范围800-2000
		{zz[i]=2000;}
		if(zz[i]<800)
		{zz[i]=800;}
		
	}
	
	zhi[0] = zz[0];
	zhi[1] = zz[1];
	zhi[2] = zz[2];
	zhi[3] = zz[3];
	zhi[4] = zz[4];
	zhi[5] = zz[5];
	zhi[6] = zz[6];
	zhi[7] = zz[7];
	zhi[8] = zz[10];
	zhi[9] = zz[9];
	zhi[10] = zz[11];
	zhi[11] = zz[12];
	zhi[12] = zz[8];
	zhi[13] = zz[13];
	zhi[14] = zz[14];
	zhi[15] = zz[15];

}



