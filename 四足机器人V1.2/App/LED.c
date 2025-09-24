#include "LED.h"

#define LED_SW    P45
#define led_Q  P35
#define led1  P27
#define led2  P26
#define led3  P15
#define led4  P14
#define led5  P23
#define led6  P22
#define led7  P21
#define led8  P20

void LED_Init()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_OUT_PP;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_4 | GPIO_Pin_5;		//要设置的端口	
	GPIO_Inilize(GPIO_P1,&init);
	
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin =  GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_6 | GPIO_Pin_7;		//要设置的端口	
	GPIO_Inilize(GPIO_P2,&init);
	
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin =  GPIO_Pin_5;		//要设置的端口	
	GPIO_Inilize(GPIO_P3,&init);
	
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin =  GPIO_Pin_5;		//要设置的端口	
	GPIO_Inilize(GPIO_P4,&init);
	LED_SW=0;
	
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
}


u8 i=0;
//初始化状态，流水灯
void LED_Waterfall()
{
	if (i==9)
		i=0;
	led_Q= 	i==0 ? 0:1;
	led1= 	i==1 ? 0:1;
	led2= 	i==2 ? 0:1;
	led4= 	i==3 ? 0:1;
	led3= 	i==4 ? 0:1;
	led5= 	i==5 ? 0:1;
	led6= 	i==6 ? 0:1;
	led8= 	i==7 ? 0:1;
	led7= 	i==8 ? 0:1;
	i++;
	os_wait2(K_TMO,20);
}
//前面两个LED亮
void LED_Q()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	led_Q=0;
	
}
//后面两个LED亮
void LED_H()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	led3=led5=0;
	
}
	
//左边一个LED亮
void LED_L()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	led1=0;
	
}

//右边一个LED亮
void LED_R()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	led7=0;
	
}



//前面两个LED闪烁
void LED_Q_Flicker()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	led_Q=0;
	os_wait2(K_TMO,20);
	led_Q=1;
	os_wait2(K_TMO,20);
}



//LED灯闪烁
void LED_Flicker()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	os_wait2(K_TMO,20);
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=0;
	os_wait2(K_TMO,20);
	
}

//关灯
void LED_OFF()
{
	led_Q=led1=led2=led3=led4=led5=led6=led7=led8=1;
	
	
}







