#include "steering.h"

void Steering_I2C_Config()
{
	I2C_InitTypeDef init;
	init.I2C_Speed = 13;				//总线速度=Fosc/2/(Speed*2+4),      0~63
	init.I2C_Enable = ENABLE;				//I2C功能使能,   ENABLE, DISABLE
	init.I2C_Mode = I2C_Mode_Master;					//主从模式选择,  I2C_Mode_Master,I2C_Mode_Slave
	init.I2C_MS_WDTA = DISABLE;				//主机使能自动发送,  ENABLE, DISABLE
	I2C_Init(&init);
	I2C_SW(I2C_P33_P32);
}

void Steering_GPIO_Config()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_OUT_OD;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_2 | GPIO_Pin_3;		//要设置的端口	
	GPIO_Inilize(GPIO_P3,&init);
}

void Steering_Init()
{
	EAXSFR();
	Steering_I2C_Config();
	Steering_GPIO_Config();
}


void Set_X_PWM(u8 num,u8 dat)
{

	if(num>16)
		num=16;

	if(dat>180)
		dat=180;
	I2C_WriteNbyte(DEVICE_ADDRESS,num,&dat,1);
}

void PWM_Data_Init()
{
	u8 i=0;
	for(i=0;i<8;i++)
	{
		Set_X_PWM(i,0);
	}
	
}


