/*
 * fsm_automatic.c
 *
 * Implements the 4-phase automatic cycle (RED1_GREEN2 -> RED1_AMBER2 ->
 * GREEN1_RED2 -> AMBER1_RED2) driven by a single 1-second software timer
 * (SOFT_TIMER_AUTO_1S) so lamp changes and countdown counters stay strictly
 * synchronized. Explicit switch-case style matching LAB_3; no HAL_* calls.
 */

#include "global.h"
#include "fsm_automatic.h"

static AutoState_t auto_state = AUTO_INIT;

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
		software_timer_reset(SOFT_TIMER_AUTO_PHASE);
		software_timer_reset(SOFT_TIMER_AUTO_1S);
		auto_state = AUTO_INIT;
		counter_lane1 = 0U;
		counter_lane2 = 0U;
	}

	switch (auto_state) {
	case AUTO_INIT:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		counter_lane1 = time_red;
		counter_lane2 = time_green;
		software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
		auto_state = AUTO_RED1_GREEN2;
		break;

	case AUTO_RED1_GREEN2:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		if (software_timer_is_expired(SOFT_TIMER_AUTO_1S) != 0U) {
			software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
			if (counter_lane1 > 0U) {
				counter_lane1--;
			}
			if (counter_lane2 > 0U) {
				counter_lane2--;
			}
			if (counter_lane2 == 0U) {
				traffic_set_both(LIGHT_RED, LIGHT_AMBER);
				counter_lane1 = time_amber;
				counter_lane2 = time_amber;
				auto_state = AUTO_RED1_AMBER2;
			}
		}
		break;

	case AUTO_RED1_AMBER2:
		traffic_set_both(LIGHT_RED, LIGHT_AMBER);
		if (software_timer_is_expired(SOFT_TIMER_AUTO_1S) != 0U) {
			software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
			if (counter_lane1 > 0U) {
				counter_lane1--;
			}
			if (counter_lane2 > 0U) {
				counter_lane2--;
			}
			if (counter_lane2 == 0U) {
				traffic_set_both(LIGHT_GREEN, LIGHT_RED);
				counter_lane1 = time_green;
				counter_lane2 = time_red;
				auto_state = AUTO_GREEN1_RED2;
			}
		}
		break;

	case AUTO_GREEN1_RED2:
		traffic_set_both(LIGHT_GREEN, LIGHT_RED);
		if (software_timer_is_expired(SOFT_TIMER_AUTO_1S) != 0U) {
			software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
			if (counter_lane1 > 0U) {
				counter_lane1--;
			}
			if (counter_lane2 > 0U) {
				counter_lane2--;
			}
			if (counter_lane1 == 0U) {
				traffic_set_both(LIGHT_AMBER, LIGHT_RED);
				counter_lane1 = time_amber;
				counter_lane2 = time_amber;
				auto_state = AUTO_AMBER1_RED2;
			}
		}
		break;

	case AUTO_AMBER1_RED2:
		traffic_set_both(LIGHT_AMBER, LIGHT_RED);
		if (software_timer_is_expired(SOFT_TIMER_AUTO_1S) != 0U) {
			software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
			if (counter_lane1 > 0U) {
				counter_lane1--;
			}
			if (counter_lane2 > 0U) {
				counter_lane2--;
			}
			if (counter_lane1 == 0U) {
				traffic_set_both(LIGHT_RED, LIGHT_GREEN);
				counter_lane1 = time_red;
				counter_lane2 = time_green;
				auto_state = AUTO_RED1_GREEN2;
			}
		}
		break;

	default:
		software_timer_reset(SOFT_TIMER_AUTO_PHASE);
		software_timer_reset(SOFT_TIMER_AUTO_1S);
		auto_state = AUTO_INIT;
		counter_lane1 = 0U;
		counter_lane2 = 0U;
		break;
	}
}

AutoState_t fsm_automatic_get_state(void)
{
	return auto_state;
}
