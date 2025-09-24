#ifndef __LED_H__
#define __LED_H__

#include "GPIO.h"
#include "RTX51TNY.h"

void LED_Init();

//初始化状态，流水灯
void LED_Waterfall();
//前面两个LED亮
void LED_Q();
//后面两个LED亮
void LED_H();
//左边一个LED亮
void LED_L();
//右边一个LED亮
void LED_R();
//前面两个LED闪烁
void LED_Q_Flicker();

//LED灯闪烁
void LED_Flicker();
//关灯
void LED_OFF();



#endif