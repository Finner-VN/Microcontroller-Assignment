#include "global.h"
#include <string.h>

typedef struct {
    void     (*pTask)(void);
    uint32_t Delay;   /* Relative delay from the preceding task (in ticks) */
    uint32_t Period;  /* 0 = one-shot task */
    uint8_t  RunMe;   /* Meaningful only for the head task */
    uint32_t TaskID;
} sTask;

static sTask    SCH_tasks_G[SCH_MAX_TASKS]; /* Always sorted by due time */
static uint8_t  SCH_count = 0U;
static uint32_t SCH_next_id = 1U;

static uint32_t Get_New_Task_ID(void)
{
    uint32_t id = SCH_next_id++;
    if (SCH_next_id == NO_TASK_ID) {
        SCH_next_id = 1U; /* Avoid ID = 0 on wrap-around */
    }
    return id;
}

void SCH_Init(void)
{
    uint32_t m = SCH_Lock();
    memset(SCH_tasks_G, 0, sizeof(SCH_tasks_G));
    SCH_count = 0U;
    SCH_next_id = 1U;
    SCH_Unlock(m);
}

/* ISR: inspects only the head element -> O(1) */
void SCH_Update(void)
{
    if (SCH_count == 0U) {
        return;
    }
    if (SCH_tasks_G[0].Delay > 0U) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0U) {
        SCH_tasks_G[0].RunMe = 1U;
    }
}

/* Sorted insertion preserving relative delays */
static uint32_t Insert(void (*pF)(void), uint32_t delay,
                       uint32_t period, uint32_t id)
{
    uint32_t m = SCH_Lock();

    if (SCH_count >= SCH_MAX_TASKS) { /* Table full */
        SCH_Unlock(m);
        return NO_TASK_ID;
    }

    uint8_t  idx = 0U;
    uint32_t sum = 0U;
    while (idx < SCH_count && sum + SCH_tasks_G[idx].Delay <= delay) {
        sum += SCH_tasks_G[idx++].Delay; /* '<=' keeps FIFO order on ties */
    }

    for (uint8_t i = SCH_count; i > idx; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1U];
    }

    sTask *t = &SCH_tasks_G[idx];
    t->pTask  = pF;
    t->Delay  = delay - sum;
    t->Period = period;
    t->TaskID = id;
    t->RunMe  = (uint8_t)(idx == 0U && t->Delay == 0U);

    if (idx < SCH_count) { /* Subtract inserted delay from the following task */
        SCH_tasks_G[idx + 1U].Delay -= t->Delay;
    }

    SCH_count++;
    SCH_Unlock(m);
    return id;
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD)
{
    if (pFunction == 0) {
        return NO_TASK_ID;
    }
    uint32_t m = SCH_Lock();
    uint32_t id = Get_New_Task_ID();
    SCH_Unlock(m);
    return Insert(pFunction, DELAY, PERIOD, id);
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    if (taskID == NO_TASK_ID) {
        return 0U;
    }

    uint32_t m = SCH_Lock();

    uint8_t i = 0U;
    while (i < SCH_count && SCH_tasks_G[i].TaskID != taskID) {
        i++;
    }
    if (i == SCH_count) { /* Not found (already completed or deleted) */
        SCH_Unlock(m);
        return 0U;
    }

    if (i + 1U < SCH_count) { /* Pass remaining delay to the next task */
        SCH_tasks_G[i + 1U].Delay += SCH_tasks_G[i].Delay;
        SCH_tasks_G[i + 1U].RunMe  = (uint8_t)(i == 0U && SCH_tasks_G[i + 1U].Delay == 0U);
    }
    for (uint8_t j = i; j + 1U < SCH_count; j++) {
        SCH_tasks_G[j] = SCH_tasks_G[j + 1U];
    }

    SCH_count--;
    memset(&SCH_tasks_G[SCH_count], 0, sizeof(sTask));

    SCH_Unlock(m);
    return 1U;
}

void SCH_Dispatch_Tasks(void)
{
    for (;;) {
        uint32_t m = SCH_Lock();
        if (SCH_count == 0U || SCH_tasks_G[0].RunMe == 0U) {
            SCH_Unlock(m);
            break;
        }
        sTask t = SCH_tasks_G[0]; /* Copy under lock */
        SCH_Unlock(m);

        if (t.pTask != 0) {
            t.pTask(); /* Execute outside critical section */
        }

        /* Delete; re-insert only if periodic and not already self-deleted */
        if (SCH_Delete_Task(t.TaskID) && t.Period > 0U) {
            Insert(t.pTask, t.Period, t.Period, t.TaskID);
        }
    }
}
