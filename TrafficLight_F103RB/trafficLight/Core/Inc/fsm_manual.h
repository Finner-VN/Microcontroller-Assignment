/*
 * fsm_manual.h
 *
 * Manual control state machine matching docs/diagrams/fsm_manual.drawio:
 *   - Safe 4-phase cycle (MAN_CYCLE) with mandatory amber clearance buffer.
 *   - MAN_ALL_RED (BUTTON_4) and MAN_BLINK_AMBER 2 Hz (BUTTON_3).
 * Pure logic layer: no HAL_* calls.
 */

#ifndef INC_FSM_MANUAL_H_
#define INC_FSM_MANUAL_H_

#include "fsm_automatic.h"

/* Set > 0 (e.g. 10000U) to enable automatic return from MANUAL to AUTOMATIC. */
#define MANUAL_IDLE_TIMEOUT_MS 0U

typedef enum {
	MAN_INIT = 0,
	MAN_RED1_GREEN2,
	MAN_RED1_AMBER2,
	MAN_GREEN1_RED2,
	MAN_AMBER1_RED2,
	MAN_BLINK_AMBER,
	MAN_ALL_RED
} ManualState_t;

void fsm_manual_enter(AutoState_t from_auto_state);
void fsm_manual_exit(void);
void fsm_manual_run(void);
ManualState_t fsm_manual_get_state(void);

#endif /* INC_FSM_MANUAL_H_ */
