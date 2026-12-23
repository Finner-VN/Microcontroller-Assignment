/*
 * mode_manager.c
 *
 * Top-level dispatcher coordinating MODE_AUTOMATIC, MODE_MANUAL, and MODE_TUNING
 * with a single outermost switch-case matching LAB_3 FSM style.
 * Hardware-independent: no HAL_* calls.
 */

#include "global.h"
#include "mode_manager.h"

void mode_manager_init(void)
{
	software_timer_reset(SOFT_TIMER_BLINK);
	software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
	system_mode = MODE_AUTOMATIC;
	fsm_automatic_init();
}

void mode_manager_run(void)
{
	uint8_t btn1 = isButtonPressed(BUTTON_1);

	switch (system_mode) {
	case MODE_AUTOMATIC:
		if (btn1 != 0U) {
			AutoState_t prev_auto = fsm_automatic_get_state();
			software_timer_reset(SOFT_TIMER_AUTO_PHASE);
			software_timer_reset(SOFT_TIMER_AUTO_1S);
			software_timer_reset(SOFT_TIMER_BLINK);
			system_mode = MODE_MANUAL;
			fsm_manual_enter(prev_auto);
			break;
		}
		fsm_automatic_run();
		break;

	case MODE_MANUAL:
		if (btn1 != 0U) {
			fsm_manual_exit();
			system_mode = MODE_TUNING;
			fsm_tuning_enter();
			break;
		}
		if (isButtonPressed(BUTTON_USER) != 0U) {
			fsm_manual_exit();
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
#if (MANUAL_IDLE_TIMEOUT_MS > 0U)
		if (software_timer_is_expired(SOFT_TIMER_MODE_TIMEOUT) != 0U) {
			fsm_manual_exit();
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
#endif
		fsm_manual_run();
		break;

	case MODE_TUNING:
		if (btn1 != 0U) {
			fsm_tuning_exit(0U);
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
		if (isButtonPressed(BUTTON_USER) != 0U) {
			fsm_tuning_exit(1U);
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
		fsm_tuning_run();
		break;

	default:
		software_timer_reset(SOFT_TIMER_BLINK);
		software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
		system_mode = MODE_AUTOMATIC;
		fsm_automatic_init();
		break;
	}
}
