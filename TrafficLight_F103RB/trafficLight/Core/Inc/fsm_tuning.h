/*
 * fsm_tuning.h
 *
 *  FSM for tuning traffic light durations (RED, GREEN, AMBER).
 *  Hardware-independent: uses only button.h APIs, no HAL_* calls.
 */

#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

#define TUNING_MIN_SEC      1U
#define TUNING_MAX_SEC      99U

typedef enum {
    TUNING_RED = 0,
    TUNING_GREEN = 1,
    TUNING_AMBER = 2
} TuningTarget_t;

typedef enum {
    TUNING_STATUS_IDLE = 0,
    TUNING_STATUS_SAVED,
    TUNING_STATUS_INVALID
} TuningStatus_t;

typedef struct {
    uint8_t red_sec;
    uint8_t green_sec;
    uint8_t amber_sec;
} TrafficTiming_t;

void fsm_tuning_init(uint8_t red_sec, uint8_t green_sec, uint8_t amber_sec);
void fsm_tuning_enter(void);
void fsm_tuning_run(void);

TuningTarget_t fsm_tuning_get_target(void);
TuningStatus_t fsm_tuning_get_status(void);
TrafficTiming_t fsm_tuning_get_draft(void);
TrafficTiming_t fsm_tuning_get_committed(void);
uint8_t fsm_tuning_is_valid(uint8_t red_sec, uint8_t green_sec, uint8_t amber_sec);

#endif /* INC_FSM_TUNING_H_ */
