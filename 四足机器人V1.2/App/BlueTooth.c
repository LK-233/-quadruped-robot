#include "BlueTooth.h"

void BlueTooth_UART_Config()
{
	COMx_InitDefine init;
	
	init.UART_Mode = UART_8bit_BRTx;			//模式,         UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
	init.UART_BRT_Use = BRT_Timer1;		//使用波特率,   BRT_Timer1,BRT_Timer2,BRT_Timer3,BRT_Timer4
	init.UART_BaudRate = 115200;		//波特率, 	   一般 110 ~ 115200
	init.Morecommunicate = DISABLE;	//多机通讯允许, ENABLE,DISABLE
	init.UART_RxEnable = ENABLE;		//允许接收,   ENABLE,DISABLE
	init.BaudRateDouble = DISABLE;		//波特率加倍, ENABLE,DISABLE
	
	UART_Configuration(UART1,&init);
	
	UART1_SW(UART1_SW_P30_P31);
	
	NVIC_UART1_Init(ENABLE, Priority_1);
	
	init.UART_Mode = UART_8bit_BRTx;			//模式,         UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
	init.UART_BRT_Use = BRT_Timer2;		//使用波特率,   BRT_Timer1,BRT_Timer2,BRT_Timer3,BRT_Timer4
	init.UART_BaudRate = 115200;		//波特率, 	   一般 110 ~ 115200
	init.Morecommunicate = DISABLE;	//多机通讯允许, ENABLE,DISABLE
	init.UART_RxEnable = ENABLE;		//允许接收,   ENABLE,DISABLE
	init.BaudRateDouble = DISABLE;		//波特率加倍, ENABLE,DISABLE
	
	UART_Configuration(UART2,&init);
	
	UART2_SW(UART2_SW_P10_P11);
	
	NVIC_UART2_Init(ENABLE, Priority_1);
}

void BlueTooth_GPIO_Config()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_0 | GPIO_Pin_1 ;		//要设置的端口	
	GPIO_Inilize(GPIO_P1,&init);
}

void BlueTooth_Init()
{
	BlueTooth_GPIO_Config();
	BlueTooth_UART_Config();
}


