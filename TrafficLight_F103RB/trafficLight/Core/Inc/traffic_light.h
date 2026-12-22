/*
 * traffic_light.h
 *
 * Driver for 2-lane traffic light modules encoded with 2 GPIO pins per lane:
 *   Lane 1: TL1_A (D3 / PB3), TL1_B (D4 / PB5)
 *   Lane 2: TL2_A (D5 / PB4), TL2_B (D6 / PB10)
 *
 * Reuses TrafficState_t from global.h and provides non-blocking blink helpers
 * backed by software_timer (SOFT_TIMER_BLINK).
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "global.h"
#include <stdint.h>

/*
 * Default 2-pin truth table for each traffic light module.
 * Update these macros after verifying (0,0), (0,1), (1,0), (1,1)
 * on the physical XNUCLEO-F103RB traffic-light modules.
 */
#define TRAFFIC_CODE_OFF_A    GPIO_PIN_RESET
#define TRAFFIC_CODE_OFF_B    GPIO_PIN_RESET

#define TRAFFIC_CODE_RED_A    GPIO_PIN_SET
#define TRAFFIC_CODE_RED_B    GPIO_PIN_SET

#define TRAFFIC_CODE_GREEN_A  GPIO_PIN_SET
#define TRAFFIC_CODE_GREEN_B  GPIO_PIN_RESET

#define TRAFFIC_CODE_AMBER_A  GPIO_PIN_RESET
#define TRAFFIC_CODE_AMBER_B  GPIO_PIN_SET

/* Blink toggle period: 250 ms ON + 250 ms OFF = 2 Hz (matches LAB_3). */
#define TRAFFIC_BLINK_PERIOD_MS 250U

typedef enum {
	TRAFFIC_LANE_1 = 1,
	TRAFFIC_LANE_2 = 2
} TrafficLane_t;

void traffic_init(void);
void traffic_set(TrafficLane_t lane, TrafficState_t state);
void traffic_set_both(TrafficState_t lane1, TrafficState_t lane2);
TrafficState_t traffic_get(TrafficLane_t lane);
void traffic_all_off(void);
void traffic_all_red(void);
void traffic_blink_both(TrafficState_t state, uint8_t turn_on);
void traffic_blink_start(TrafficState_t state);
void traffic_blink_run(TrafficState_t state);

#endif /* INC_TRAFFIC_LIGHT_H_ */
