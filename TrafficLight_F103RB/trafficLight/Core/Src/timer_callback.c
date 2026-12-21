#include "global.h"

/*
 * TIM2 generates a 10 ms time base interrupt.
 * Keep this callback short: advance only the O(1) scheduler tick.
 * Do not run FSM code, I2C calls, or HAL_Delay() here.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) {
        SCH_Update();
    }
}
