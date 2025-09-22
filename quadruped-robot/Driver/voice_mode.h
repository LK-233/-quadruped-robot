#ifndef		__VOICE_MODE_H
#define		__VOICE_MODE_H

#include "GPIO.h"
#include "UART.h"
#include "NVIC.h"
#include "Delay.h"
#include "Switch.h"

//语音模块接收初始化(串口1和串口3)
void Voice_Connect_Init();

//语音接收模块数据处理
void Voice_Receive();

#endif