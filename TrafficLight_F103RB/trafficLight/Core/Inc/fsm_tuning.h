/*
 * fsm_tuning.h
 *
 *  FSM for tuning traffic light durations (RED, GREEN, AMBER).
 *  Integrates with global.h and mode_manager.c hooks.
 *  Hardware-independent: no HAL_* calls.
 */

#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include "global.h"
#include <stdint.h>

#define TUNING_MIN_SEC      1U
#define TUNING_MAX_SEC      99U

typedef enum {
    TUNING_STATUS_IDLE = 0,
    TUNING_STATUS_SAVED,
    TUNING_STATUS_INVALID
} TuningStatus_t;

void fsm_tuning_enter(void);
void fsm_tuning_run(void);
void fsm_tuning_exit(uint8_t confirm);

TuningStatus_t fsm_tuning_get_status(void);
uint8_t fsm_tuning_is_valid(uint16_t red_sec, uint16_t green_sec, uint16_t amber_sec);

#endif /* INC_FSM_TUNING_H_ */
