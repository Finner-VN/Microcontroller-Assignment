/*
 * fsm_tuning.c
 *
 * Implements traffic light duration tuning (RED, GREEN, AMBER) using
 * explicit outermost switch-case transitions matching LAB_3 style.
 * Overrides the weak stubs in mode_manager.c.
 * Button mapping:
 *   - BUTTON_2: cycle target (TUNE_RED -> TUNE_GREEN -> TUNE_AMBER -> TUNE_RED)
 *   - BUTTON_3: increment duration (short or long press)
 *   - BUTTON_4: decrement duration (short or long press)
 *   - BUTTON_USER: handled by mode_manager.c -> calls fsm_tuning_exit(1)
 * Hardware-independent: no HAL_* calls.
 */

#include "global.h"
#include "fsm_tuning.h"

static TuningState_t tuning_state = TUNE_RED;
static TuningStatus_t tuning_status = TUNING_STATUS_IDLE;
static uint16_t draft_red = 5U;
static uint16_t draft_green = 3U;
static uint16_t draft_amber = 2U;

uint8_t fsm_tuning_is_valid(uint16_t red_sec, uint16_t green_sec, uint16_t amber_sec)
{
	if (red_sec < TUNING_MIN_SEC || red_sec > TUNING_MAX_SEC ||
		green_sec < TUNING_MIN_SEC || green_sec > TUNING_MAX_SEC ||
		amber_sec < TUNING_MIN_SEC || amber_sec > TUNING_MAX_SEC) {
		return 0U;
	}
	return ((uint32_t)red_sec == (uint32_t)green_sec + (uint32_t)amber_sec) ? 1U : 0U;
}

void fsm_tuning_enter(void)
{
	/* Clear stale button events before handling tuning inputs. */
	(void)isButtonPressed(BUTTON_2);
	(void)isButtonPressed(BUTTON_3);
	(void)isButtonLongPressed(BUTTON_3);
	(void)isButtonPressed(BUTTON_4);
	(void)isButtonLongPressed(BUTTON_4);
	(void)isButtonPressed(BUTTON_USER);

	traffic_all_red();
	draft_red = time_red;
	draft_green = time_green;
	draft_amber = time_amber;

	tuning_state = TUNE_RED;
	tuning_target = LIGHT_RED;
	tuning_value = draft_red;
	tuning_status = TUNING_STATUS_IDLE;
}

void fsm_tuning_run(void)
{
	uint8_t btn2 = isButtonPressed(BUTTON_2);
	uint8_t btn_inc = (isButtonPressed(BUTTON_3) != 0U || isButtonLongPressed(BUTTON_3) != 0U) ? 1U : 0U;
	uint8_t btn_dec = (isButtonPressed(BUTTON_4) != 0U || isButtonLongPressed(BUTTON_4) != 0U) ? 1U : 0U;

	switch (tuning_state) {
	case TUNE_RED:
		if (btn_inc != 0U) {
			draft_red = (draft_red < TUNING_MAX_SEC) ? (draft_red + 1U) : TUNING_MIN_SEC;
			tuning_value = draft_red;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn_dec != 0U) {
			draft_red = (draft_red > TUNING_MIN_SEC) ? (draft_red - 1U) : TUNING_MAX_SEC;
			tuning_value = draft_red;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn2 != 0U) {
			tuning_state = TUNE_GREEN;
			tuning_target = LIGHT_GREEN;
			tuning_value = draft_green;
			tuning_status = TUNING_STATUS_IDLE;
		}
		break;

	case TUNE_GREEN:
		if (btn_inc != 0U) {
			draft_green = (draft_green < TUNING_MAX_SEC) ? (draft_green + 1U) : TUNING_MIN_SEC;
			tuning_value = draft_green;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn_dec != 0U) {
			draft_green = (draft_green > TUNING_MIN_SEC) ? (draft_green - 1U) : TUNING_MAX_SEC;
			tuning_value = draft_green;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn2 != 0U) {
			tuning_state = TUNE_AMBER;
			tuning_target = LIGHT_AMBER;
			tuning_value = draft_amber;
			tuning_status = TUNING_STATUS_IDLE;
		}
		break;

	case TUNE_AMBER:
		if (btn_inc != 0U) {
			draft_amber = (draft_amber < TUNING_MAX_SEC) ? (draft_amber + 1U) : TUNING_MIN_SEC;
			tuning_value = draft_amber;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn_dec != 0U) {
			draft_amber = (draft_amber > TUNING_MIN_SEC) ? (draft_amber - 1U) : TUNING_MAX_SEC;
			tuning_value = draft_amber;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn2 != 0U) {
			tuning_state = TUNE_RED;
			tuning_target = LIGHT_RED;
			tuning_value = draft_red;
			tuning_status = TUNING_STATUS_IDLE;
		}
		break;

	default:
		tuning_state = TUNE_RED;
		tuning_target = LIGHT_RED;
		tuning_value = draft_red;
		tuning_status = TUNING_STATUS_IDLE;
		break;
	}
}

void fsm_tuning_exit(uint8_t confirm)
{
	software_timer_reset(SOFT_TIMER_BLINK);
	if (confirm != 0U) {
		if (fsm_tuning_is_valid(draft_red, draft_green, draft_amber) != 0U) {
			time_red = draft_red;
			time_green = draft_green;
			time_amber = draft_amber;
			tuning_status = TUNING_STATUS_SAVED;
		} else {
			/* Reject invalid draft; preserve previous valid timings. */
			tuning_status = TUNING_STATUS_INVALID;
		}
	} else {
		tuning_status = TUNING_STATUS_IDLE;
	}
}

TuningState_t fsm_tuning_get_state(void)
{
	return tuning_state;
}

TuningStatus_t fsm_tuning_get_status(void)
{
	return tuning_status;
}

void fsm_tuning_clear_status(void)
{
	tuning_status = TUNING_STATUS_IDLE;
}
