#ifndef __KEY_H__
#define __KEY_H__

#include "GPIO.h"

#define KEY P05

void KEY_Init();

void KEY_Scan(void (*down)(),void (*up)());


#endif