/*
 * fsm_tuning.h
 *
 * FSM for tuning traffic light durations (RED, GREEN, AMBER).
 * Pure logic layer: no HAL_* calls.
 */

#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

#define TUNING_MIN_SEC		1U
#define TUNING_MAX_SEC		99U

typedef enum {
	TUNE_RED = 0,
	TUNE_GREEN,
	TUNE_AMBER
} TuningState_t;

typedef enum {
	TUNING_STATUS_IDLE = 0,
	TUNING_STATUS_SAVED,
	TUNING_STATUS_INVALID
} TuningStatus_t;

void fsm_tuning_enter(void);
void fsm_tuning_run(void);
void fsm_tuning_exit(uint8_t confirm);

TuningState_t fsm_tuning_get_state(void);
TuningStatus_t fsm_tuning_get_status(void);
void fsm_tuning_clear_status(void);
uint8_t fsm_tuning_is_valid(uint16_t red_sec, uint16_t green_sec, uint16_t amber_sec);

#endif /* INC_FSM_TUNING_H_ */
