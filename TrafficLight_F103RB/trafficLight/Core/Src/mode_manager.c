/*
 * mode_manager.c
 *
 * Top-level dispatcher coordinating MODE_AUTOMATIC, MODE_MANUAL, and MODE_TUNING
 * with explicit switch-case transitions matching LAB_3 style.
 * Hardware-independent: no HAL_* calls.
 */

#include "global.h"
#include "mode_manager.h"

/*
 * Weak default stubs for fsm_tuning so the project builds cleanly before
 * fsm_tuning.c is merged. Define strong versions in fsm_tuning.c to override.
 */
__attribute__((weak)) void fsm_tuning_enter(void)
{
	traffic_all_red();
	tuning_target = LIGHT_RED;
	tuning_value = time_red;
}

__attribute__((weak)) void fsm_tuning_run(void)
{
	(void)isButtonPressed(BUTTON_2);
	(void)isButtonPressed(BUTTON_3);
	(void)isButtonPressed(BUTTON_4);
}

__attribute__((weak)) void fsm_tuning_exit(uint8_t confirm)
{
	(void)confirm;
	software_timer_reset(SOFT_TIMER_BLINK);
}

void mode_manager_init(void)
{
	software_timer_reset(SOFT_TIMER_BLINK);
	software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
	system_mode = MODE_AUTOMATIC;
	fsm_automatic_init();
}

void mode_manager_run(void)
{
	/* Cyclic mode switching on BUTTON_1: AUTO -> MANUAL -> TUNING -> AUTO. */
	if (isButtonPressed(BUTTON_1) != 0U) {
		switch (system_mode) {
		case MODE_AUTOMATIC: {
			AutoState_t prev_auto = fsm_automatic_get_state();
			software_timer_reset(SOFT_TIMER_AUTO_PHASE);
			software_timer_reset(SOFT_TIMER_AUTO_1S);
			software_timer_reset(SOFT_TIMER_BLINK);
			system_mode = MODE_MANUAL;
			fsm_manual_enter(prev_auto);
			return;
		}

		case MODE_MANUAL:
			fsm_manual_exit();
			traffic_all_red();
			system_mode = MODE_TUNING;
			fsm_tuning_enter();
			return;

		case MODE_TUNING:
			fsm_tuning_exit(0U);
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			return;

		default:
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			return;
		}
	}

	switch (system_mode) {
	case MODE_AUTOMATIC:
		fsm_automatic_run();
		break;

	case MODE_MANUAL:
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
