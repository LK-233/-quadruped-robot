#include "KEY.h"

void KEY_Init()
{
	GPIO_InitTypeDef init;
	init.Mode = GPIO_PullUp;		//IO模式,  		GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
	init.Pin = GPIO_Pin_5;		//要设置的端口	
	GPIO_Inilize(GPIO_P0,&init);
}

u8 last_state=1;
void KEY_Scan(void (*down)(),void (*up)())
{
	if(KEY==0 && last_state==1)
	{
		if(down != NULL) down();
		last_state=0;
		
	}
	else if(KEY==1 && last_state==0)
	{
		if(up != NULL) up();
		last_state=1;
	}
}
