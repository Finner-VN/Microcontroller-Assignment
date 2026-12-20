/*
 * fsm_manual.c
 *
 * Implements manual traffic light control with mandatory amber clearance,
 * emergency all-red stop (BUTTON_4), and 2 Hz amber warning blink (BUTTON_3).
 * Hardware-independent: uses only traffic_light, software_timer, and button APIs.
 */

#include "global.h"
#include "fsm_manual.h"

static ManualState_t manual_state = MAN_INIT;

static void manual_restart_idle_timer(void)
{
#if (MANUAL_IDLE_TIMEOUT_MS > 0U)
	software_timer_set(SOFT_TIMER_MODE_TIMEOUT, MANUAL_IDLE_TIMEOUT_MS);
#endif
}

static void manual_enter_all_red(void)
{
	software_timer_reset(SOFT_TIMER_AUTO_PHASE);
	software_timer_reset(SOFT_TIMER_BLINK);
	traffic_all_red();
	manual_state = MAN_ALL_RED;
}

static void manual_enter_blink_amber(void)
{
	software_timer_reset(SOFT_TIMER_AUTO_PHASE);
	traffic_blink_start(LIGHT_AMBER);
	manual_state = MAN_BLINK_AMBER;
}

void fsm_manual_enter(AutoState_t from_auto_state)
{
	/* Stop any timers belonging to the previous mode. */
	software_timer_reset(SOFT_TIMER_AUTO_PHASE);
	software_timer_reset(SOFT_TIMER_AUTO_1S);
	software_timer_reset(SOFT_TIMER_BLINK);

	/* Clear stale button events before handling manual inputs. */
	(void)isButtonPressed(BUTTON_2);
	(void)isButtonPressed(BUTTON_3);
	(void)isButtonPressed(BUTTON_4);
	(void)isButtonPressed(BUTTON_USER);

	counter_lane1 = 0U;
	counter_lane2 = 0U;

	/* Preserve safe GREEN phases; route AMBER/unknown phases to MAN_ALL_RED. */
	switch (from_auto_state) {
	case AUTO_RED1_GREEN2:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		manual_state = MAN_RED1_GREEN2;
		break;

	case AUTO_GREEN1_RED2:
		traffic_set_both(LIGHT_GREEN, LIGHT_RED);
		manual_state = MAN_GREEN1_RED2;
		break;

	case AUTO_RED1_AMBER2:
	case AUTO_AMBER1_RED2:
	case AUTO_INIT:
	default:
		traffic_all_red();
		manual_state = MAN_ALL_RED;
		break;
	}

	manual_restart_idle_timer();
}

void fsm_manual_exit(void)
{
	software_timer_reset(SOFT_TIMER_AUTO_PHASE);
	software_timer_reset(SOFT_TIMER_BLINK);
	software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
}

void fsm_manual_run(void)
{
	uint8_t btn2 = isButtonPressed(BUTTON_2);
	uint8_t btn3 = isButtonPressed(BUTTON_3);
	uint8_t btn4 = isButtonPressed(BUTTON_4);
	uint8_t activity = 0U;

	/* Priority 1: Emergency all-red stop (BUTTON_4) from any manual state. */
	if (btn4 != 0U) {
		manual_enter_all_red();
		manual_restart_idle_timer();
		return;
	}

	/* Priority 2: Toggle 2 Hz amber warning blink (BUTTON_3). */
	if (btn3 != 0U) {
		if (manual_state == MAN_BLINK_AMBER) {
			manual_enter_all_red();
		} else {
			manual_enter_blink_amber();
		}
		manual_restart_idle_timer();
		return;
	}

	switch (manual_state) {
	case MAN_RED1_GREEN2:
		if (btn2 != 0U) {
			traffic_set_both(LIGHT_RED, LIGHT_AMBER);
			software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_amber * 1000U);
			manual_state = MAN_RED1_AMBER2;
			activity = 1U;
		}
		break;

	case MAN_RED1_AMBER2:
		/* Ignore BUTTON_2 during amber clearance buffer for safety. */
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			traffic_set_both(LIGHT_GREEN, LIGHT_RED);
			manual_state = MAN_GREEN1_RED2;
		}
		break;

	case MAN_GREEN1_RED2:
		if (btn2 != 0U) {
			traffic_set_both(LIGHT_AMBER, LIGHT_RED);
			software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_amber * 1000U);
			manual_state = MAN_AMBER1_RED2;
			activity = 1U;
		}
		break;

	case MAN_AMBER1_RED2:
		/* Ignore BUTTON_2 during amber clearance buffer for safety. */
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			traffic_set_both(LIGHT_RED, LIGHT_GREEN);
			manual_state = MAN_RED1_GREEN2;
		}
		break;

	case MAN_BLINK_AMBER:
		if (btn2 != 0U) {
			software_timer_reset(SOFT_TIMER_BLINK);
			traffic_set_both(LIGHT_RED, LIGHT_GREEN);
			manual_state = MAN_RED1_GREEN2;
			activity = 1U;
		} else {
			traffic_blink_run(LIGHT_AMBER);
		}
		break;

	case MAN_ALL_RED:
		if (btn2 != 0U) {
			traffic_set_both(LIGHT_RED, LIGHT_GREEN);
			manual_state = MAN_RED1_GREEN2;
			activity = 1U;
		}
		break;

	case MAN_INIT:
	default:
		manual_enter_all_red();
		break;
	}

	if (activity != 0U) {
		manual_restart_idle_timer();
	}
}

ManualState_t fsm_manual_get_state(void)
{
	return manual_state;
}
