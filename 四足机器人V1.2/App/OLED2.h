#ifndef __OLED2_H
#define __OLED2_H

#include "RTX51TNY.h"
#include "config.h"		  	 
#include "I2C.h"
#include "Switch.h"
#include "GPIO.h"
#include "NVIC.h"

//#define  OLED_SCL  P25 //SCL
//#define  OLED_SDA  P24 //SDA



#define OLED_CMD  0	//Ð´ÃüÁî
#define OLED_DATA 1	//Ð´Êý¾Ý

#define OLED_SCL_Clr() P25=0
#define OLED_SCL_Set() P25=1

#define OLED_SDA_Clr() P24=0
#define OLED_SDA_Set() P24=1

//#define OLED_RES_Clr() OLED_RES=0
//#define OLED_RES_Set() OLED_RES=1




void OLED_Init(void);

void OLED_ColorTurn(u8 i);

void OLED_WR_Byte(u8 dat,u8 mode);

void OLED_DrawBMP(u8 x,u8 y,u8 sizex, u8 sizey,u8 BMP[]);


#endif







