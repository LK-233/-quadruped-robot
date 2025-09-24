#ifndef __ACTION_H__
#define __ACTION_H__

#include "RTX51TNY.h"
#include "steering.h"
//初始化形态
//四脚斜//站立，趴下初始化
void Action_Mode_Static_Init();

//前脚向前，后脚斜//打招呼模式初始化
void Action_Mode_SayHi_Init();

//四脚垂直//行走模式初始化
void Action_Mode_Move_Init();


//前进
void Action_Advance();
//后退
void Action_Retreat();
//向左
void Action_Left();
//向右
void Action_Right();
//起立
void Action_Up();
//趴下
void Action_Down();
//扭一扭
void Action_Twist();
//打招呼
void Action_SayHi();
//向右旋转
void Action_Spin_Right();


#endif