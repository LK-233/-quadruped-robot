#include "voice_mode.h"
#include "BUZZER.h"
#include "RTX51TNY.h"

#define TASK_MAIN  0
#define TASK_BUZZER  1
#define TASK_VOICE  2


void main_task() _task_ TASK_MAIN {

   BUZZER_Init();
	 Voice_Connect_Init();
	
	 os_create_task(TASK_BUZZER);
	 os_create_task(TASK_VOICE);

   os_delete_task(0);
}

void buzzer_task() _task_ TASK_BUZZER{
	
    while(1) {
			
        BUZZER_Play_Music();
				break;

    }
}

void voice_task() _task_ TASK_VOICE{
	
    while(1) {
			
        Voice_Receive();
				os_wait2(K_TMO,4);
    }
}