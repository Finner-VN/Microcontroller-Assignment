/*
 * global.c
 *
 * Definitions and default initial values for shared system state.
 */

#include "global.h"

SystemMode_t system_mode = MODE_AUTOMATIC;

TrafficState_t lane1_state = LIGHT_OFF;
TrafficState_t lane2_state = LIGHT_OFF;
uint16_t counter_lane1 = 0;
uint16_t counter_lane2 = 0;

uint16_t time_red = 5;
uint16_t time_green = 3;
uint16_t time_amber = 2;

TrafficState_t tuning_target = LIGHT_RED;
uint16_t tuning_value = 5;

DHT20_Data_t dht20_data = {
	.temperature = 0.0f,
	.humidity = 0.0f,
	.valid = false
};
