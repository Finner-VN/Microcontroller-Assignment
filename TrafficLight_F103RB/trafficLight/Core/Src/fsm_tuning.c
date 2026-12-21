/*
 * fsm_tuning.c
 *
 *  FSM for tuning traffic light durations.
 *  Overrides the weak stubs in mode_manager.c.
 *  Button mapping:
 *    - BUTTON_2: cycle target (LIGHT_RED -> LIGHT_GREEN -> LIGHT_AMBER)
 *    - BUTTON_3: increment duration (short or long press)
 *    - BUTTON_4: decrement duration (short or long press)
 *    - BUTTON_USER: handled by mode_manager.c -> calls fsm_tuning_exit(1)
 *  Hardware-independent: no HAL_* calls.
 */

#include "fsm_tuning.h"

static uint16_t draft_red = 5U;
static uint16_t draft_green = 3U;
static uint16_t draft_amber = 2U;
static TuningStatus_t tuning_status = TUNING_STATUS_IDLE;

static uint16_t *get_draft_ptr(TrafficState_t target)
{
    switch (target) {
        case LIGHT_RED:
            return &draft_red;
        case LIGHT_GREEN:
            return &draft_green;
        case LIGHT_AMBER:
        default:
            return &draft_amber;
    }
}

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
    traffic_all_red();
    draft_red = time_red;
    draft_green = time_green;
    draft_amber = time_amber;
    tuning_target = LIGHT_RED;
    tuning_value = draft_red;
    tuning_status = TUNING_STATUS_IDLE;
}

/*
 * TODO (review): Refactor to match fsm_automatic.c / fsm_manual.c / LAB_3 style:
 *   - Add TuningState_t (TUNE_RED, TUNE_GREEN, TUNE_AMBER) + fsm_tuning_get_state().
 *   - Put switch (tuning_state) at the outermost level and write explicit
 *     state transitions in each case (remove get_draft_ptr() pointer indirection).
 *   - Move #include "global.h" from fsm_tuning.h into fsm_tuning.c and use Tabs.
 */
void fsm_tuning_run(void)
{
    uint16_t *val = get_draft_ptr(tuning_target);

    if (isButtonPressed(BUTTON_2) != 0U) {
        switch (tuning_target) {
            case LIGHT_RED:
                tuning_target = LIGHT_GREEN;
                break;
            case LIGHT_GREEN:
                tuning_target = LIGHT_AMBER;
                break;
            case LIGHT_AMBER:
            default:
                tuning_target = LIGHT_RED;
                break;
        }
        val = get_draft_ptr(tuning_target);
        tuning_value = *val;
        tuning_status = TUNING_STATUS_IDLE;
    }

    if (isButtonPressed(BUTTON_3) != 0U || isButtonLongPressed(BUTTON_3) != 0U) {
        if (*val < TUNING_MAX_SEC) {
            (*val)++;
        } else {
            *val = TUNING_MIN_SEC;
        }
        tuning_value = *val;
        tuning_status = TUNING_STATUS_IDLE;
    }

    if (isButtonPressed(BUTTON_4) != 0U || isButtonLongPressed(BUTTON_4) != 0U) {
        if (*val > TUNING_MIN_SEC) {
            (*val)--;
        } else {
            *val = TUNING_MAX_SEC;
        }
        tuning_value = *val;
        tuning_status = TUNING_STATUS_IDLE;
    }
}

/*
 * TODO (review): When draft values violate R == G + A, tuning_status is set
 * to TUNING_STATUS_INVALID, but mode_manager switches straight back to
 * MODE_AUTOMATIC and lcd_update() does not show a warning yet.
 */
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
            tuning_status = TUNING_STATUS_INVALID;
        }
    } else {
        tuning_status = TUNING_STATUS_IDLE;
    }
}

TuningStatus_t fsm_tuning_get_status(void)
{
    return tuning_status;
}
