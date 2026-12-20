#ifndef INC_SCH_PORT_H_
#define INC_SCH_PORT_H_

#include "main.h" /* CMSIS intrinsics: __get_PRIMASK, __disable_irq, __set_PRIMASK */

static inline uint32_t SCH_Lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static inline void SCH_Unlock(uint32_t primask)
{
    __set_PRIMASK(primask); /* Restore previous state; safe for nested calls */
}

#endif /* INC_SCH_PORT_H_ */
