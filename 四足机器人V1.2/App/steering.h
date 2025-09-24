#ifndef	__STEERING_H
#define	__STEERING_H

#include "GPIO.h"
#include "Switch.h"
#include "I2C.h"

#define DEVICE_ADDRESS  0x00


void Steering_Init();

void Set_X_PWM(u8 num,u8 dat);

void PWM_Data_Init();

#endif