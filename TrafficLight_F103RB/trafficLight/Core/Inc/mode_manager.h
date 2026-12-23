/*
 * mode_manager.h
 *
 * Top-level mode coordinator matching docs/diagrams/fsm_mode.drawio.
 * Manages safe transitions among MODE_AUTOMATIC, MODE_MANUAL, and MODE_TUNING.
 * Pure logic layer: no HAL_* calls.
 */

#ifndef INC_MODE_MANAGER_H_
#define INC_MODE_MANAGER_H_

void mode_manager_init(void);
void mode_manager_run(void);

#endif /* INC_MODE_MANAGER_H_ */
