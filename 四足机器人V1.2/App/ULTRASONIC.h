#ifndef __ULTRASONIC_H__
#define __ULTRASONIC_H__

#include "GPIO.h"

#define ECHO P33
#define TRIG P47

void Ultrasonic_Init();

float Ultrasonic_Get();


#endif