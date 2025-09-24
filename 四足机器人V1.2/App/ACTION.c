#include "ACTION.h"
//初始化形态
//四脚斜//站立，趴下初始化
void Action_Mode_Static_Init()
{
	Set_X_PWM(1, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(3, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(5, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(7, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(0, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(2, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(4, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(6, 135);
	os_wait2(K_TMO, 1);
}
//前脚向前，后脚斜//打招呼模式初始化
void Action_Mode_SayHi_Init() 
{
    Set_X_PWM(1, 180);
	os_wait2(K_TMO, 1);
    Set_X_PWM(3, 0);
	os_wait2(K_TMO, 1);
    Set_X_PWM(5, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(7, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(0, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(2, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(4, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(6, 135);
    os_wait2(K_TMO, 1);
}
//四脚垂直//行走模式初始化
void Action_Mode_Move_Init()
{
	Set_X_PWM(1, 180);
	os_wait2(K_TMO, 1);
    Set_X_PWM(3, 0);
	os_wait2(K_TMO, 1);
    Set_X_PWM(5, 180);
	os_wait2(K_TMO, 1);
    Set_X_PWM(7, 0);
	os_wait2(K_TMO, 1);
    Set_X_PWM(0, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(2, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(4, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(6, 135);
    os_wait2(K_TMO, 1);
}





//前进
void Action_Advance()
{
	u8 i,j;
	Action_Mode_Move_Init();
	 for(j=0; j<3; j++) 
	{
		//右脚先行
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(0, 45+i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(4, 45-i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(2, 135+i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(6, 135-i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(0, 90-i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(4, 0+i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(2, 180-i);
			Set_X_PWM(6, 90+i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 20);

		//交替到左脚先行
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(2, 135-i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(6, 135+i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(0, 45-i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(4, 45+i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(2, 90+i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(6, 180-i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 1);
		for(i=1; i<=35; i++) 
		{
			Set_X_PWM(0, 0+i);
			os_wait2(K_TMO, 1);
			Set_X_PWM(4, 90-i);
			os_wait2(K_TMO, 1);
		}
		os_wait2(K_TMO, 20);
	}
}


//后退
void Action_Retreat()
{
	u8 i,j;
    Action_Mode_Move_Init();
    for(j=0; j<3; j++) 
	{
        //向后 右脚先行
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(4, 45+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(0, 45-i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(6, 135+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(2, 135-i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(4, 90-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(0, 0+i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(6, 180-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(2, 90+i);
            os_wait2(K_TMO, 1);
        }
        //左脚先行
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(6, 135-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(2, 135+i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(4, 45-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(0, 45+i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(6, 90+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(2, 180-i);
            os_wait2(K_TMO, 1);
        }
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(4, 0+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(0, 90-i);
            os_wait2(K_TMO, 1);
        }
        os_wait2(K_TMO, 20);
    }
	
}

//向左
void Action_Left()
{
	u8 i;
    Action_Mode_Move_Init();
    //向左
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(2, 135+i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 135+i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(0, 45-i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 45-i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(2, 180-i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 180-i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(0, 0+i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 0+i);
        os_wait2(K_TMO, 1);
    }
	
}
//向右
void Action_Right()
{
	u8 i;
    Action_Mode_Move_Init();
	//向右
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(0, 45-i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 45-i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(2, 135+i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 135+i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(0, 0+i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 0+i);
        os_wait2(K_TMO, 1);
    }
    for(i=1; i<=45; i++) 
	{
        Set_X_PWM(2, 180-i);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 180-i);
        os_wait2(K_TMO, 1);
    }
}
//起立
void Action_Up()
{
	Action_Mode_Static_Init();
}


//趴下
void Action_Down()
{
    Set_X_PWM(0, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(2, 45);
	os_wait2(K_TMO, 1);
    Set_X_PWM(4, 135);
	os_wait2(K_TMO, 1);
    Set_X_PWM(6, 45);
	os_wait2(K_TMO, 1);
}



//扭一扭1
void Action_Twist()
{
	u8 c=0,d=0,e=0;
    Action_Mode_SayHi_Init();
    //上方脚
    while(c<2) 
	{
        Set_X_PWM(1, 180);
		os_wait2(K_TMO, 1);
        Set_X_PWM(3, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(5, 180);
		os_wait2(K_TMO, 1);
        Set_X_PWM(7, 90);

        os_wait2(K_TMO, 150);

        Set_X_PWM(1, 135);
		os_wait2(K_TMO, 1);
        Set_X_PWM(3, 45);
		os_wait2(K_TMO, 1);
        Set_X_PWM(5, 135);
		os_wait2(K_TMO, 1);
        Set_X_PWM(7, 45);
        os_wait2(K_TMO, 150);
        c=c+1;
    }
    while(d<2) 
	{
        Set_X_PWM(1, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(3, 0);
		os_wait2(K_TMO, 1);
        Set_X_PWM(5, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(7, 0);
        os_wait2(K_TMO, 50);

        Set_X_PWM(1, 135);
		os_wait2(K_TMO, 1);
        Set_X_PWM(3, 45);
		os_wait2(K_TMO, 1);
        Set_X_PWM(5, 135);
		os_wait2(K_TMO, 1);
        Set_X_PWM(7, 45);
        os_wait2(K_TMO, 50);
        d=d+1;
    }
    //下方脚
    while(e<2) 
	{
        Set_X_PWM(0, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(2, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 90);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 90);

        os_wait2(K_TMO, 50);

        Set_X_PWM(0, 45);
		os_wait2(K_TMO, 1);
        Set_X_PWM(2, 135);
		os_wait2(K_TMO, 1);
        Set_X_PWM(4, 45);
		os_wait2(K_TMO, 1);
        Set_X_PWM(6, 135);
        os_wait2(K_TMO, 50);
        e=e+1;
    }
	
}
//打招呼
void Action_SayHi()
{
	Action_Mode_SayHi_Init();
    Set_X_PWM(1, 180);
	os_wait2(K_TMO, 1);
    Set_X_PWM(0, 180);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 135);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 180);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 135);
    os_wait2(K_TMO, 100);
    Set_X_PWM(1, 135);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 180);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 135);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 180);
    os_wait2(K_TMO, 50);
    Set_X_PWM(0, 135);
    os_wait2(K_TMO, 50);
}

//向右旋转
void Action_Spin_Right()
{
   u8 i,j;
    Action_Mode_Move_Init();
    for(j=0; j<5; j++) 
	{
        //左前脚先行  2 左前 6右后
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(2, 135+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(6, 135+i);
            os_wait2(K_TMO, 1);
        }
        os_wait2(K_TMO, 1);
        //右脚  0右前 4 左后
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(0, 45-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(4, 45-i);
            os_wait2(K_TMO, 1);
        }
        os_wait2(K_TMO, 1);

        //左脚  2 左前 6右后
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(2, 180-i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(6, 180-i);
            os_wait2(K_TMO, 1);
        }
        os_wait2(K_TMO, 1);

        //右脚  0右前 4 左后
        for(i=1; i<=45; i++) 
		{
            Set_X_PWM(0, 0+i);
			os_wait2(K_TMO, 1);
            Set_X_PWM(4, 0+i);
            os_wait2(K_TMO, 1);
        }
        os_wait2(K_TMO, 20);
    }

}










