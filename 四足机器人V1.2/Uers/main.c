#include "RTX51TNY.h"
#include "Delay.h"
#include "UART.h"
#include "NVIC.h"
#include "Switch.h"


#include "LED.h"
#include "BUZZER.h"
#include "ACTION.h"
#include "BlueTooth.h"
#include "Voice.h"
#include "OLED2.h"
#include "BMP.h"


#define TASK_MAIN 		0
#define TASK_LED 		1
#define TASK_BUZZER		2
#define TASK_ACTION		3
#define TASK_BT			4
#define TASK_STOP		5
#define TASK_OLED		6

//蓝牙和语音接受的数据——全局变量
//执行单次任务结束时将数据赋值“-1”！！！！！
int BT_Dat=0;
int last_BT_Dat=0;
u8 BT_Or_Voice_Dat_First=1;
int Rouse_Voice=0;

void UART_Data_Handle()
{
	if(COM1.RX_Cnt>0 && --COM1.RX_TimeOut==0)
	{
		TX1_write2buff(RX1_Buffer[0]);
		BT_Dat= RX1_Buffer[0];
		if(BT_Or_Voice_Dat_First)
		{
			last_BT_Dat=BT_Dat;
			BT_Or_Voice_Dat_First=0;
		}
		COM1.RX_Cnt=0;
	}
}


void BT_Data_Handle()
{
	if(COM2.RX_Cnt>0 && --COM2.RX_TimeOut==0)
	{
		TX1_write2buff(RX2_Buffer[0]);
		BT_Dat= RX2_Buffer[0];
		if(BT_Or_Voice_Dat_First)
		{
			last_BT_Dat=BT_Dat;
			BT_Or_Voice_Dat_First=0;
		}
		COM2.RX_Cnt=0;
	}
}

void Voice_Data_Handle()
{
	if(COM3.RX_Cnt>0 && --COM3.RX_TimeOut==0)
	{
		TX1_write2buff(RX3_Buffer[0]);
		BT_Dat= RX3_Buffer[0];
		if(RX3_Buffer[0]==0x0d)
		{
			Rouse_Voice=0x0d;
			BT_Dat=last_BT_Dat;
		}
		if(BT_Or_Voice_Dat_First)
		{
			last_BT_Dat=BT_Dat;
			BT_Or_Voice_Dat_First=0;
		}
		COM3.RX_Cnt=0;
	}
}

//LED
void task_led () _task_ TASK_LED
{
	while(1)
	{
		if(BT_Dat>0 || Rouse_Voice>0)
		{
			//蓝牙或语音发送数据0x01：前进 && 前面两个LED亮
			if(BT_Dat==0x01)
			{
				LED_Q();
			}
			//蓝牙或语音发送数据0x02：后退 && 后面两个LED亮	
			else if(BT_Dat==0x02)
			{
				LED_H();
			}
			//蓝牙或语音发送数据0x03：左转&&左边一个LED亮
			else if(BT_Dat==0x03)
			{
				LED_L();
			}
			//蓝牙或语音发送数据0x04：右转&&右边一个LED亮
			else if(BT_Dat==0x04)
			{
				LED_R();
			}
			//蓝牙或语音发送数据0x07：扭一扭&&LED灯闪烁
			else if(BT_Dat==0x07)
			{
				LED_Flicker();
			}
			//蓝牙或语音发送数据0x08：打招呼&&前面两个LED持续闪烁
			else if(BT_Dat==0x08)
			{
				LED_Q_Flicker();
			}
			//蓝牙或语音发送数据0x0b：开灯
			else if(BT_Dat==0x0b)
			{
				LED_Q();
			}
			//蓝牙或语音发送数据0x0c：关灯
			else if(BT_Dat==0x0c)
			{
				LED_OFF();
			}
			//蓝牙或语音发送数据0x0d：唤醒语音&&前面两个LED闪烁
			else if(Rouse_Voice==0x0d)
			{
				LED_Q_Flicker();
				Rouse_Voice=-1;
			}
			else 
			{
				LED_OFF();
			}
		}
	os_wait2(K_TMO,10);
	}
}
//蜂鸣器
void task_buzzer () _task_ TASK_BUZZER
{
	while(1)
	{
		if(BT_Dat==0x07)
		{
			BUZZER_Play_Music();
		}
		else 
			BUZZER_Stop();
		os_wait2(K_TMO,4);
	}
}


//动作执行
void task_action () _task_ TASK_ACTION
{
	u8 First_Down_Init =1;
	while(1)
	{
		if(BT_Dat>0)	
		{
			//蓝牙或语音发送数据0x01：前进
			if(BT_Dat==0x01)
			{
				Action_Advance();
			}
			//蓝牙或语音发送数据0x02：后退	
			else if(BT_Dat==0x02)
			{
				Action_Retreat();
			}
			//蓝牙或语音发送数据0x03：左转
			else if(BT_Dat==0x03)
			{
				Action_Left();
			}
			//蓝牙或语音发送数据0x04：右转
			else if(BT_Dat==0x04)
			{
				Action_Right();
			}
			//蓝牙或语音发送数据0x05：起立
			else if(BT_Dat==0x05)
			{
				Action_Up();
				First_Down_Init=1;
			}
			//蓝牙或语音发送数据0x06：趴下
			else if(BT_Dat==0x06)
			{
				if(First_Down_Init)
				{
					Action_Mode_Static_Init();
					First_Down_Init=0;
				}
				Action_Down();
			}
			//蓝牙或语音发送数据0x07：扭一扭
			else if(BT_Dat==0x07)
			{
				Action_Twist();
			}
			//蓝牙或语音发送数据0x08：打招呼
			else if(BT_Dat==0x08)
			{
				Action_SayHi();
			}
			//蓝牙或语音发送数据0x09：向右旋转
			else if(BT_Dat==0x09)
			{
				Action_Spin_Right();
			}
			//蓝牙或语音发送数据0x0a：停止
			else if(BT_Dat==0x0a)
			{
				Action_Mode_Static_Init();
			}
		}
		os_wait2(K_TMO,4);	
	}
}

//动作执行中断任务
void task_stop () _task_ TASK_STOP
{ 
	while(1)
	{
		if(BT_Dat>0 && last_BT_Dat!=BT_Dat)
		{
			last_BT_Dat=BT_Dat;
			os_delete_task(TASK_ACTION);
			os_delete_task(TASK_BUZZER);
			os_wait2(K_TMO,2);
			os_create_task(TASK_ACTION);
			os_create_task(TASK_BUZZER);
			os_create_task(TASK_OLED);
			os_create_task(TASK_OLED);
		}				 
		os_wait2(K_TMO,4);
	}
}

//蓝牙
void task_BT () _task_ TASK_BT
{
	while(1)
	{
		BT_Data_Handle();
		Voice_Data_Handle();
		UART_Data_Handle();
		os_wait2(K_TMO,4);
	}	
}
//OLED
void task_OLED () _task_ TASK_OLED
{
	while(1)
	{
		if(BT_Dat>0)	
		{
			//蓝牙或语音发送数据0x01：前进
			if(BT_Dat==0x01)
			{
				OLED_DrawBMP(0,0,128,64,BMP16);
				os_wait2(K_TMO,150);
				OLED_DrawBMP(0,0,128,64,BMP12);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x02：后退	
			else if(BT_Dat==0x02)
			{
				OLED_DrawBMP(0,0,128,64,BMP16);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP13);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x03：左转
			else if(BT_Dat==0x03)
			{
				OLED_DrawBMP(0,0,128,64,BMP16);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP4);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x04：右转
			else if(BT_Dat==0x04)
			{
				OLED_DrawBMP(0,0,128,64,BMP16);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP2);
				os_wait2(K_TMO,100);
				
			}
			//蓝牙或语音发送数据0x05：起立
			else if(BT_Dat==0x05)
			{
				OLED_DrawBMP(0,0,128,64,BMP9);
				os_wait2(K_TMO,150);
				OLED_DrawBMP(0,0,128,64,BMP10);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x06：趴下
			else if(BT_Dat==0x06)
			{
				OLED_DrawBMP(0,0,128,64,BMP6);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP11);
				os_wait2(K_TMO,100);	
				
			}
			//蓝牙或语音发送数据0x07：扭一扭
			else if(BT_Dat==0x07)
			{
				OLED_DrawBMP(0,0,128,64,BMP7);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP8);
				os_wait2(K_TMO,100);
				
			}
			//蓝牙或语音发送数据0x08：打招呼
			else if(BT_Dat==0x08)
			{
				OLED_DrawBMP(0,0,128,64,BMP14);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP15);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x09：向右旋转
			else if(BT_Dat==0x09)
			{
				OLED_DrawBMP(0,0,128,64,BMP2);
				os_wait2(K_TMO,100);
				OLED_DrawBMP(0,0,128,64,BMP4);
				os_wait2(K_TMO,100);
			}
			//蓝牙或语音发送数据0x0a：停止
			else if(BT_Dat==0x0a)
			{
				OLED_DrawBMP(0,0,128,64,BMP9);
				os_wait2(K_TMO,150);
				OLED_DrawBMP(0,0,128,64,BMP10);
				os_wait2(K_TMO,100);
			}
		}
		else 
		{
			OLED_DrawBMP(0,0,128,64,BMP9);
			os_wait2(K_TMO,150);
			OLED_DrawBMP(0,0,128,64,BMP10);
			os_wait2(K_TMO,100);
			
		}
		os_wait2(K_TMO,2);	
	}	
}




//主函数
void task_main () _task_ TASK_MAIN
{
	//舵机初始化
	Steering_Init();
	//蜂鸣器初始化
	BUZZER_Init();
	//LED初始化
	LED_Init();
	//蓝牙初始化
	BlueTooth_Init();
	//语音初始化
	Voice_Init();
	//OLED初始化
	OLED_Init();
	OLED_ColorTurn(1);
	
	EA=1;
	os_create_task(TASK_MAIN);
	os_create_task(TASK_LED);
	os_create_task(TASK_ACTION);
	os_create_task(TASK_BT);
	os_create_task(TASK_BUZZER);
	os_create_task(TASK_STOP);
	os_create_task(TASK_OLED);
	os_delete_task(TASK_MAIN);

}
