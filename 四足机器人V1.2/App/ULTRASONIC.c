#include "ULTRASONIC.h"

void Delay10us(void)	//@24.000MHz
{
	unsigned char data i;
	i = 78;
	while (--i);
}
void Delay50us(void)	//@24.000MHz
{
	unsigned char data i, j;

	_nop_();
	i = 2;
	j = 140;
	do
	{
		while (--j);
	} while (--i);
}

void Ultrasonic_Init()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_3;		//要设置的端口	
	GPIO_Inilize(GPIO_P3,&init);
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_7;		//要设置的端口	
	GPIO_Inilize(GPIO_P4,&init);
	ECHO = TRIG = 0;
}
u16 Ultrasonic_count=0;
float Ultrasonic_Get()
{
	Ultrasonic_count=0;
	TRIG = 1;
	Delay10us();
	TRIG = 0;
	
	do
	{
		Ultrasonic_count++;
		Delay10us();
	}
	while(ECHO==0 && Ultrasonic_count<=500);
	if(Ultrasonic_count>=500) return -1;
	Ultrasonic_count=0;
	
	do
	{
		Ultrasonic_count++;
		Delay50us();
	}
	while(ECHO==1 && Ultrasonic_count<=600);	
	if(Ultrasonic_count>=600) return -1;
		

	return (Ultrasonic_count+Ultrasonic_count*0.01)*50/1000*17;
	
	
	
	
}