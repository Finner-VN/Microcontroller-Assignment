#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS 40U
#define NO_TASK_ID    0U
#define SCH_TICK_MS   10U

void     SCH_Init(void);
void     SCH_Update(void);          /* Call from TIM2 ISR every SCH_TICK_MS */
void     SCH_Dispatch_Tasks(void);  /* Call in while(1) */
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID); /* 1 = deleted, 0 = not found */

#endif /* INC_SCHEDULER_H_ */
