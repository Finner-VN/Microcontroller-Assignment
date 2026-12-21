#include "global.h"

/* These variables are updated by the periodic software_timer_run task. */
static volatile uint32_t timer_counter[SOFT_TIMER_COUNT];
static volatile uint8_t  timer_flag[SOFT_TIMER_COUNT];

void software_timer_init(void)
{
    uint32_t i;

    for (i = 0U; i < SOFT_TIMER_COUNT; i++) {
        timer_counter[i] = 0U;
        timer_flag[i] = 0U;
    }
}

void software_timer_set(SoftwareTimerId timer_id, uint32_t duration_ms)
{
    uint32_t ticks;

    if (timer_id >= SOFT_TIMER_COUNT) {
        return;
    }

    ticks = duration_ms / SOFT_TIMER_TICK_MS;
    if ((duration_ms % SOFT_TIMER_TICK_MS) != 0U) {
        ticks++;
    }

    timer_counter[timer_id] = ticks;
    timer_flag[timer_id] = (ticks == 0U) ? 1U : 0U;
}

void software_timer_reset(SoftwareTimerId timer_id)
{
    if (timer_id >= SOFT_TIMER_COUNT) {
        return;
    }

    timer_counter[timer_id] = 0U;
    timer_flag[timer_id] = 0U;
}

uint8_t software_timer_is_expired(SoftwareTimerId timer_id)
{
    if (timer_id >= SOFT_TIMER_COUNT) {
        return 0U;
    }

    /* Auto-clear expired flag to avoid re-triggering on subsequent checks. */
    if (timer_flag[timer_id]) {
        timer_flag[timer_id] = 0U;
        return 1U;
    }
    return 0U;
}

uint32_t software_timer_get_remaining_ms(SoftwareTimerId timer_id)
{
    if (timer_id >= SOFT_TIMER_COUNT) {
        return 0U;
    }

    return timer_counter[timer_id] * SOFT_TIMER_TICK_MS;
}

void software_timer_run(void)
{
    SoftwareTimerId i;

    for (i = 0U; i < SOFT_TIMER_COUNT; i++) {
        if (timer_counter[i] > 0U) {
            timer_counter[i]--;

            if (timer_counter[i] == 0U) {
                timer_flag[i] = 1U;
            }
        }
    }
}
