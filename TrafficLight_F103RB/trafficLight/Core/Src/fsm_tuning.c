/*
 * fsm_tuning.c
 *
 *  FSM for tuning traffic light durations.
 *  Button mapping (adjustable to match team's final button spec):
 *    - BUTTON_2: cycle target (RED -> GREEN -> AMBER)
 *    - BUTTON_3: increment duration (short or long press)
 *    - BUTTON_4: decrement duration (short or long press)
 *    - BUTTON_USER: confirm & validate (RED == GREEN + AMBER)
 */

#include "fsm_tuning.h"
#include "button.h"

static TuningTarget_t current_target = TUNING_RED;
static TuningStatus_t current_status = TUNING_STATUS_IDLE;
static TrafficTiming_t committed_timing = {5U, 3U, 2U};
static TrafficTiming_t draft_timing = {5U, 3U, 2U};

static uint8_t *get_target_ptr(TuningTarget_t target)
{
    switch (target) {
        case TUNING_RED:
            return &draft_timing.red_sec;
        case TUNING_GREEN:
            return &draft_timing.green_sec;
        case TUNING_AMBER:
        default:
            return &draft_timing.amber_sec;
    }
}

void fsm_tuning_init(uint8_t red_sec, uint8_t green_sec, uint8_t amber_sec)
{
    if (fsm_tuning_is_valid(red_sec, green_sec, amber_sec)) {
        committed_timing.red_sec = red_sec;
        committed_timing.green_sec = green_sec;
        committed_timing.amber_sec = amber_sec;
    }
    draft_timing = committed_timing;
    current_target = TUNING_RED;
    current_status = TUNING_STATUS_IDLE;
}

void fsm_tuning_enter(void)
{
    draft_timing = committed_timing;
    current_target = TUNING_RED;
    current_status = TUNING_STATUS_IDLE;
}

uint8_t fsm_tuning_is_valid(uint8_t red_sec, uint8_t green_sec, uint8_t amber_sec)
{
    if (red_sec < TUNING_MIN_SEC || red_sec > TUNING_MAX_SEC ||
        green_sec < TUNING_MIN_SEC || green_sec > TUNING_MAX_SEC ||
        amber_sec < TUNING_MIN_SEC || amber_sec > TUNING_MAX_SEC) {
        return 0U;
    }
    return ((uint16_t)red_sec == (uint16_t)green_sec + (uint16_t)amber_sec) ? 1U : 0U;
}

void fsm_tuning_run(void)
{
    uint8_t *val = get_target_ptr(current_target);

    if (isButtonPressed(BUTTON_2)) {
        current_target = (TuningTarget_t)((current_target + 1U) % 3U);
        current_status = TUNING_STATUS_IDLE;
    }

    if (isButtonPressed(BUTTON_3) || isButtonLongPressed(BUTTON_3)) {
        if (*val < TUNING_MAX_SEC) {
            (*val)++;
        } else {
            *val = TUNING_MIN_SEC;
        }
        current_status = TUNING_STATUS_IDLE;
    }

    if (isButtonPressed(BUTTON_4) || isButtonLongPressed(BUTTON_4)) {
        if (*val > TUNING_MIN_SEC) {
            (*val)--;
        } else {
            *val = TUNING_MAX_SEC;
        }
        current_status = TUNING_STATUS_IDLE;
    }

    if (isButtonPressed(BUTTON_USER)) {
        if (fsm_tuning_is_valid(draft_timing.red_sec, draft_timing.green_sec, draft_timing.amber_sec)) {
            committed_timing = draft_timing;
            current_status = TUNING_STATUS_SAVED;
        } else {
            current_status = TUNING_STATUS_INVALID;
        }
    }
}

TuningTarget_t fsm_tuning_get_target(void)
{
    return current_target;
}

TuningStatus_t fsm_tuning_get_status(void)
{
    return current_status;
}

TrafficTiming_t fsm_tuning_get_draft(void)
{
    return draft_timing;
}

TrafficTiming_t fsm_tuning_get_committed(void)
{
    return committed_timing;
}
