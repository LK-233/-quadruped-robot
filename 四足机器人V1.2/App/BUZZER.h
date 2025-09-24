#ifndef __BUZZER_H__
#define __BUZZER_H__

#include "GPIO.h"

void BUZZER_Init();
void BUZZER_Start(u16 hz);
void BUZZER_Play_Music();
void BUZZER_Stop();

#endif