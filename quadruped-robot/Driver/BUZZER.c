#include "BUZZER.h"
#include "STC8H_PWM.h"
#include "Switch.h"
#include "RTX51TNY.h"

//			   C	 D    E 	F	 G	 A	  B	   C`
u16 hz[] = {523, 587, 659, 698, 784, 880, 988, 1047};


//粉刷匠音符数组
u8 code notes[] = {
    5,3		,5,3			,5,3		,1			,2,4		,3,2			,5,
    5,3		,5,3			,5,3		,1			,2,4		,3,2			,1,
    2,2		,4,4			,3,1		,5			,2,4		,3,2			,5,
    5,3		,5,3			,5,3		,1			,2,4		,3,2			,1,
};

//粉刷匠音符长度数组
u8 code durations[] = {
    2,2		,2,2		,2,2			,4			,2,2		,2,2			,8,
    2,2		,2,2		,2,2			,4			,2,2		,2,2			,8,
    2,2		,2,2		,2,2			,4			,2,2		,2,2			,8,
    2,2		,2,2		,2,2			,4			,2,2		,2,2			,8,
};
/*
						 C`	   D`     E`   F`	  G`	A`	  B`    C``
u16 hz[] = {1047, 1175, 1319, 1397, 1568, 1760, 1976, 2093};

//小跳蛙音符数组
u8 code notes[] = {
		5,5,5  ,5,3  ,2,2,  3   	 ,6,6,1  ,2,1  	,2,5    ,3,
		5,5,5  ,5,3  ,2,2,  3   	 ,6,6,1  ,2,1  	,2,5    ,1,
		5 		 ,5,3	 ,5		 ,5,3		 ,8,8		 ,8,7	 	,6,2		,2,3,
		4 		 ,4,2	 ,4		 ,0,2		 ,6,6		 ,6,5,3	,3,3		,3,4,
		5			 ,5,3	 ,5		 ,0,3			,3,3	 ,3,2,1	,1			,1,7,
		6			 ,6,5	 ,4,4	 ,3,2,1	 ,1
};

//小跳蛙音符长度数组
u8 code durations[] = {
    2,1,1 	,2,2   ,2,2  ,4				,2,1,1	,2,2		,2,2		,4,
		2,1,1 	,2,2   ,2,2  ,4				,2,1,1	,2,2		,2,2		,4,
		4				,2,2	 ,4		 ,2,2			,2,2		,2,2		,3,1		,2,2,
		4				,2,2	 ,4		 ,2,2			,2,2		,2,1,1	,3,1		,2,2,
		4				,2,2	 ,4		 ,2,2			,2,2		,2,1,1	,4			,2,2,
		4				,2,2	 ,3,1  ,2,1,1		,8
};
*/

void BUZZER_Init() {
    GPIO_InitTypeDef	GPIO_InitStructure;		//结构定义
    GPIO_InitStructure.Pin  = GPIO_Pin_0;		//指定要初始化的IO,
    GPIO_InitStructure.Mode = GPIO_PullUp;	//指定IO的输入或输出方式,GPIO_PullUp,GPIO_HighZ,GPIO_OUT_OD,GPIO_OUT_PP
    GPIO_Inilize(GPIO_P0, &GPIO_InitStructure);//初始化

    EAXSFR();
}
void BUZZER_Start(u16 hz) {
    u16 Period = MAIN_Fosc / hz;

    PWMx_InitDefine init;

    init.PWM_Mode = CCMRn_PWM_MODE1;			//模式,   CCMRn_FREEZE,CCMRn_MATCH_VALID,CCMRn_MATCH_INVALID,CCMRn_ROLLOVER,CCMRn_FORCE_INVALID,CCMRn_FORCE_VALID,CCMRn_PWM_MODE1,CCMRn_PWM_MODE2
    //周期时间即1s执行多少次，即频率
    init.PWM_Period = Period;		//周期时间,   0~65535
    //占空比时间即高电平时间，占空比=高电平时间/周期时间
    init.PWM_Duty = Period / 2;			//占空比时间, 0~Period
    init.PWM_DeadTime = 0;	//死区发生器设置, 0~255
    init.PWM_EnoSelect = ENO5P;		//输出通道选择,	ENO1P,ENO1N,ENO2P,ENO2N,ENO3P,ENO3N,ENO4P,ENO4N / ENO5P,ENO6P,ENO7P,ENO8P
    init.PWM_CEN_Enable = ENABLE;		//使能计数器, ENABLE,DISABLE
    init.PWM_MainOutEnable = ENABLE;	//主输出使能,  ENABLE,DISABLE

    PWM_Configuration(PWM5,  &init);
    PWM_Configuration(PWMB,  &init);

    PWM5_SW(PWM5_SW_P00);
}

void BUZZER_Play_Music() {
		u8 i;
    //遍历音符数组
    for(i = 0; i < sizeof(notes)/sizeof(u8); i++) {

        if(notes[i] == 0) { //休止符跳过
            BUZZER_Stop();
        } else {
            //开始播放
            BUZZER_Start(hz[notes[i] - 1]);
        }
        //延时音符长度
        
				os_wait2(K_TMO,durations[i] * 20);
    }

}

void BUZZER_Stop() {
    PWM_Configuration(PWMB,  NULL);
}