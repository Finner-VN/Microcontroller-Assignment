/*
 * mode_manager.h
 *
 * Top-level mode coordinator matching docs/diagrams/fsm_mode.drawio.
 * Manages safe transitions among MODE_AUTOMATIC, MODE_MANUAL, and MODE_TUNING.
 * Pure logic layer: no HAL_* calls.
 */

#ifndef INC_MODE_MANAGER_H_
#define INC_MODE_MANAGER_H_

#include <stdint.h>

void mode_manager_init(void);
void mode_manager_run(void);

/*
 * Tuning FSM hooks (default weak stubs live in mode_manager.c).
 * Implementing these in fsm_tuning.c automatically overrides the stubs.
 */
void fsm_tuning_enter(void);
void fsm_tuning_run(void);
void fsm_tuning_exit(uint8_t confirm);

#endif /* INC_MODE_MANAGER_H_ */
