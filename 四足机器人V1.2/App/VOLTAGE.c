#include "VOLTAGE.h"

void Voltage_GPIO_Init()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_HighZ;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_3;		//要设置的端口	
	GPIO_Inilize(GPIO_P1,&init);
}

void Voltage_ADC_Init()
{
	ADC_InitTypeDef init;
	init.ADC_SMPduty = 31;		//ADC 模拟信号采样时间控制, 0~31（注意： SMPDUTY 一定不能设置小于 10）
	init.ADC_Speed = ADC_SPEED_2X1T;			//设置 ADC 工作时钟频率	ADC_SPEED_2X1T~ADC_SPEED_2X16T
	init.ADC_AdjResult = ADC_RIGHT_JUSTIFIED;	//ADC结果调整,	ADC_LEFT_JUSTIFIED,ADC_RIGHT_JUSTIFIED
	init.ADC_CsSetup = 0;		//ADC 通道选择时间控制 0(默认),1
	init.ADC_CsHold = 1;			//ADC 通道选择保持时间控制 0,1(默认),2,3

	ADC_Inilize(&init);
	ADC_PowerControl(ENABLE);
}

void Voltage_Init()
{
	Voltage_GPIO_Init();
	Voltage_ADC_Init();
}

float Voltage_Get()
{
	return (((Get_ADCResult(ADC_CH3))*2.5/4096)*6);
}


	