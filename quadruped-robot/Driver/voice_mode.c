#include "voice_mode.h"

void Voice_GPIO_Config() {

    GPIO_InitTypeDef init;
    //UART1 P30,P31配置
    init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    init.Pin = GPIO_Pin_0 | GPIO_Pin_1;		//要设置的端口

    GPIO_Inilize(GPIO_P3,  &init);

    //UART3 P50,P51配置
    init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    init.Pin = GPIO_Pin_0 | GPIO_Pin_1;		//要设置的端口

    GPIO_Inilize(GPIO_P5,  &init);

}


void Voice_UART_Config() {
    COMx_InitDefine init;
    //=================UART1  = P30 & P31============================
    init.UART_Mode = UART_8bit_BRTx;			//模式,         UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
    init.UART_BRT_Use = BRT_Timer1;		//使用波特率,   BRT_Timer1,BRT_Timer2,BRT_Timer3,BRT_Timer4
    init.UART_BaudRate = 115200;		//波特率, 	   一般 110 ~ 115200
    init.UART_RxEnable = ENABLE;		//允许接收,   ENABLE,DISABLE
    init.BaudRateDouble = DISABLE;		//波特率加倍, ENABLE,DISABLE

    UART_Configuration(UART1, &init);
    //配置中断
    NVIC_UART1_Init(ENABLE, Priority_0);
    //切换引脚
    UART1_SW(UART1_SW_P30_P31);

    //=================UART3  = P50 & P51============================

    init.UART_Mode = UART_8bit_BRTx;			//模式,         UART_ShiftRight,UART_8bit_BRTx,UART_9bit,UART_9bit_BRTx
    init.UART_BRT_Use = BRT_Timer3;		//使用波特率,   BRT_Timer1,BRT_Timer2,BRT_Timer3,BRT_Timer4
    init.UART_BaudRate = 115200;		//波特率, 	   一般 110 ~ 115200
    init.UART_RxEnable = ENABLE;		//允许接收,   ENABLE,DISABLE
    init.BaudRateDouble = DISABLE;		//波特率加倍, ENABLE,DISABLE

    UART_Configuration(UART3, &init);

    //配置中断
    NVIC_UART3_Init(ENABLE, Priority_1);
    //切换引脚
    UART3_SW(UART3_SW_P50_P51);
}

void Voice_Connect_Init() {
    Voice_GPIO_Config();
    Voice_UART_Config();

    //中断总开关
    EA = 1;
}

void Voice_Receive() {
    u8 i;
    u8 dat;
    //先处理串口1收到的数据
    if(COM1.RX_Cnt > 0 &&  --COM1.RX_TimeOut == 0) {
        for(i = 0; i < COM1.RX_Cnt; i++ ) {
            dat = RX1_Buffer[i];
            //写回给自己电脑发送的数据
            TX1_write2buff(dat);

            //然后写给串口3，发送给另一块板子
            TX3_write2buff(dat);
        }

        COM1.RX_Cnt = 0;
    }

    //然后处理串口3接收到的数据
    if(COM3.RX_Cnt > 0 && --COM3.RX_TimeOut ==0) {
        for(i = 0; i < COM3.RX_Cnt; i++ ) {
            dat = RX3_Buffer[i];
            //写回给电脑接收到的数据
            TX1_write2buff(dat);

        }
        COM3.RX_Cnt = 0;

    }


}
