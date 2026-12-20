/*
 * traffic_light.c
 *
 * 2-lane GPIO driver with state caching (adapted from LAB_3 led_display.c),
 * dual-green safety guard, and non-blocking blink helpers using software_timer.
 */

#include "traffic_light.h"
#include "main.h"

/* Sentinel-initialized cache to avoid redundant GPIO writes. */
static TrafficState_t prev_lane_state[2] = {
	(TrafficState_t)0xFFU,
	(TrafficState_t)0xFFU
};

static uint8_t blink_is_on = 1U;

static TrafficState_t traffic_encode_state(TrafficState_t state,
                                           GPIO_PinState *pin_a,
                                           GPIO_PinState *pin_b)
{
	switch (state) {
	case LIGHT_RED:
		*pin_a = TRAFFIC_CODE_RED_A;
		*pin_b = TRAFFIC_CODE_RED_B;
		return LIGHT_RED;

	case LIGHT_GREEN:
		*pin_a = TRAFFIC_CODE_GREEN_A;
		*pin_b = TRAFFIC_CODE_GREEN_B;
		return LIGHT_GREEN;

	case LIGHT_AMBER:
		*pin_a = TRAFFIC_CODE_AMBER_A;
		*pin_b = TRAFFIC_CODE_AMBER_B;
		return LIGHT_AMBER;

	case LIGHT_OFF:
	default:
		*pin_a = TRAFFIC_CODE_OFF_A;
		*pin_b = TRAFFIC_CODE_OFF_B;
		return LIGHT_OFF;
	}
}

static void traffic_write_pins(TrafficLane_t lane, TrafficState_t state)
{
	GPIO_PinState pin_a = TRAFFIC_CODE_OFF_A;
	GPIO_PinState pin_b = TRAFFIC_CODE_OFF_B;
	TrafficState_t normalized = traffic_encode_state(state, &pin_a, &pin_b);

	if (lane == TRAFFIC_LANE_1) {
		if (prev_lane_state[0] == normalized) {
			return;
		}
		HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, pin_a);
		HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, pin_b);
		prev_lane_state[0] = normalized;
		lane1_state = normalized;
	} else if (lane == TRAFFIC_LANE_2) {
		if (prev_lane_state[1] == normalized) {
			return;
		}
		HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, pin_a);
		HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, pin_b);
		prev_lane_state[1] = normalized;
		lane2_state = normalized;
	}
}

void traffic_init(void)
{
	/* Force physical output update even if cached state happens to match. */
	prev_lane_state[0] = (TrafficState_t)0xFFU;
	prev_lane_state[1] = (TrafficState_t)0xFFU;
	blink_is_on = 1U;

	traffic_write_pins(TRAFFIC_LANE_1, LIGHT_OFF);
	traffic_write_pins(TRAFFIC_LANE_2, LIGHT_OFF);
}

void traffic_set(TrafficLane_t lane, TrafficState_t state)
{
	TrafficLane_t other_lane;

	if (lane == TRAFFIC_LANE_1) {
		other_lane = TRAFFIC_LANE_2;
	} else if (lane == TRAFFIC_LANE_2) {
		other_lane = TRAFFIC_LANE_1;
	} else {
		return;
	}

	/* Safety invariant: never leave both lanes GREEN simultaneously. */
	if (state == LIGHT_GREEN && traffic_get(other_lane) == LIGHT_GREEN) {
		traffic_write_pins(other_lane, LIGHT_RED);
	}

	traffic_write_pins(lane, state);
}

void traffic_set_both(TrafficState_t lane1, TrafficState_t lane2)
{
	/* Safety invariant: reject dual-GREEN by falling back to all-RED. */
	if (lane1 == LIGHT_GREEN && lane2 == LIGHT_GREEN) {
		lane1 = LIGHT_RED;
		lane2 = LIGHT_RED;
	}

	/* Transition the exiting GREEN lane first to avoid transient dual-GREEN. */
	if (lane1 == LIGHT_GREEN && lane2_state == LIGHT_GREEN) {
		traffic_write_pins(TRAFFIC_LANE_2, lane2);
		traffic_write_pins(TRAFFIC_LANE_1, lane1);
	} else if (lane2 == LIGHT_GREEN && lane1_state == LIGHT_GREEN) {
		traffic_write_pins(TRAFFIC_LANE_1, lane1);
		traffic_write_pins(TRAFFIC_LANE_2, lane2);
	} else {
		traffic_write_pins(TRAFFIC_LANE_1, lane1);
		traffic_write_pins(TRAFFIC_LANE_2, lane2);
	}
}

TrafficState_t traffic_get(TrafficLane_t lane)
{
	if (lane == TRAFFIC_LANE_1) {
		return lane1_state;
	}
	if (lane == TRAFFIC_LANE_2) {
		return lane2_state;
	}
	return LIGHT_OFF;
}

void traffic_all_off(void)
{
	traffic_set_both(LIGHT_OFF, LIGHT_OFF);
}

void traffic_all_red(void)
{
	traffic_set_both(LIGHT_RED, LIGHT_RED);
}

void traffic_blink_both(TrafficState_t state, uint8_t turn_on)
{
	if (turn_on != 0U) {
		/* traffic_set_both() enforces the dual-GREEN safety guard. */
		traffic_set_both(state, state);
	} else {
		traffic_all_off();
	}
}

void traffic_blink_start(TrafficState_t state)
{
	blink_is_on = 1U;
	traffic_blink_both(state, blink_is_on);
	software_timer_set(SOFT_TIMER_BLINK, TRAFFIC_BLINK_PERIOD_MS);
}

void traffic_blink_run(TrafficState_t state)
{
	if (software_timer_is_expired(SOFT_TIMER_BLINK) != 0U) {
		software_timer_set(SOFT_TIMER_BLINK, TRAFFIC_BLINK_PERIOD_MS);
		blink_is_on = (uint8_t)!blink_is_on;
		traffic_blink_both(state, blink_is_on);
	}
}
