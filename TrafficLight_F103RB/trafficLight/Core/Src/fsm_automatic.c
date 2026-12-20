/*
 * fsm_automatic.c
 *
 * Implements the 4-phase automatic cycle (RED1_GREEN2 -> RED1_AMBER2 ->
 * GREEN1_RED2 -> AMBER1_RED2) with countdown updates for LCD display.
 * Hardware-independent: uses only traffic_light, software_timer, and button APIs.
 */

#include "global.h"
#include "fsm_automatic.h"

static AutoState_t auto_state = AUTO_INIT;

static uint16_t ms_to_ceil_seconds(uint32_t ms)
{
	uint32_t seconds = ms / 1000U;

	if ((ms % 1000U) != 0U) {
		seconds++;
	}
	return (uint16_t)seconds;
}

static void auto_enter_phase(AutoState_t next_state)
{
	switch (next_state) {
	case AUTO_RED1_GREEN2:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_green * 1000U);
		counter_lane1 = (uint16_t)(time_green + time_amber);
		counter_lane2 = time_green;
		break;

	case AUTO_RED1_AMBER2:
		traffic_set_both(LIGHT_RED, LIGHT_AMBER);
		software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_amber * 1000U);
		counter_lane1 = time_amber;
		counter_lane2 = time_amber;
		break;

	case AUTO_GREEN1_RED2:
		traffic_set_both(LIGHT_GREEN, LIGHT_RED);
		software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_green * 1000U);
		counter_lane1 = time_green;
		counter_lane2 = (uint16_t)(time_green + time_amber);
		break;

	case AUTO_AMBER1_RED2:
		traffic_set_both(LIGHT_AMBER, LIGHT_RED);
		software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_amber * 1000U);
		counter_lane1 = time_amber;
		counter_lane2 = time_amber;
		break;

	case AUTO_INIT:
	default:
		next_state = AUTO_INIT;
		break;
	}

	software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
	auto_state = next_state;
}

static void auto_update_countdown(void)
{
	uint16_t rem_s = ms_to_ceil_seconds(
		software_timer_get_remaining_ms(SOFT_TIMER_AUTO_PHASE));

	switch (auto_state) {
	case AUTO_RED1_GREEN2:
		counter_lane1 = (uint16_t)(rem_s + time_amber);
		counter_lane2 = rem_s;
		break;

	case AUTO_RED1_AMBER2:
	case AUTO_AMBER1_RED2:
		counter_lane1 = rem_s;
		counter_lane2 = rem_s;
		break;

	case AUTO_GREEN1_RED2:
		counter_lane1 = rem_s;
		counter_lane2 = (uint16_t)(rem_s + time_amber);
		break;

	case AUTO_INIT:
	default:
		counter_lane1 = 0U;
		counter_lane2 = 0U;
		break;
	}
}

void fsm_automatic_init(void)
{
	software_timer_reset(SOFT_TIMER_AUTO_PHASE);
	software_timer_reset(SOFT_TIMER_AUTO_1S);
	auto_state = AUTO_INIT;
	counter_lane1 = 0U;
	counter_lane2 = 0U;
}

void fsm_automatic_run(void)
{
	/* Drain unused button flags so stale clicks never leak into MANUAL/TUNING. */
	(void)isButtonPressed(BUTTON_2);
	(void)isButtonPressed(BUTTON_3);
	(void)isButtonPressed(BUTTON_4);

	if (isButtonPressed(BUTTON_USER) != 0U) {
		fsm_automatic_init();
	}

	switch (auto_state) {
	case AUTO_INIT:
		auto_enter_phase(AUTO_RED1_GREEN2);
		break;

	case AUTO_RED1_GREEN2:
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			auto_enter_phase(AUTO_RED1_AMBER2);
		} else {
			auto_update_countdown();
		}
		break;

	case AUTO_RED1_AMBER2:
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			auto_enter_phase(AUTO_GREEN1_RED2);
		} else {
			auto_update_countdown();
		}
		break;

	case AUTO_GREEN1_RED2:
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			auto_enter_phase(AUTO_AMBER1_RED2);
		} else {
			auto_update_countdown();
		}
		break;

	case AUTO_AMBER1_RED2:
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			auto_enter_phase(AUTO_RED1_GREEN2);
		} else {
			auto_update_countdown();
		}
		break;

	default:
		fsm_automatic_init();
		break;
	}
}

AutoState_t fsm_automatic_get_state(void)
{
	return auto_state;
}
