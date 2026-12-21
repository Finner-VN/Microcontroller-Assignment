/*
 * global.h
 *
 * Shared system state and configuration contract across modules
 * (FSMs, Traffic Light, LCD, DHT20, Mode Manager).
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum {
	MODE_AUTOMATIC = 0,
	MODE_MANUAL,
	MODE_TUNING
} SystemMode_t;

typedef enum {
	LIGHT_OFF = 0,
	LIGHT_RED,
	LIGHT_GREEN,
	LIGHT_AMBER
} TrafficState_t;

typedef struct {
	float temperature;
	float humidity;
	bool valid;
} DHT20_Data_t;

/* Current operating mode */
extern SystemMode_t system_mode;

/* Current light state and countdown (seconds) for each lane */
extern TrafficState_t lane1_state;
extern TrafficState_t lane2_state;
extern uint16_t counter_lane1;
extern uint16_t counter_lane2;

/* Traffic light durations (seconds); invariant: time_red == time_green + time_amber */
extern uint16_t time_red;
extern uint16_t time_green;
extern uint16_t time_amber;

/* Tuning state shared with LCD */
extern TrafficState_t tuning_target;
extern uint16_t tuning_value;

/* Latest sensor reading from DHT20 */
extern DHT20_Data_t dht20_data;

/* Module headers (included after shared types and extern declarations) */
#include "button.h"
#include "sch_port.h"
#include "scheduler.h"
#include "software_timer.h"
#include "timer_callback.h"
#include "traffic_light.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "mode_manager.h"
#include "dht20.h"
#include "lcd.h"
#include "fsm_tuning.h"

#endif /* INC_GLOBAL_H_ */
