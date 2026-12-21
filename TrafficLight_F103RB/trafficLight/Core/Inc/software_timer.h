#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define SOFT_TIMER_TICK_MS 10U

/* Each application function owns one independent software-timer channel. */
typedef enum {
    SOFT_TIMER_AUTO_PHASE = 0,  /* Time remaining in the current automatic phase. */
    SOFT_TIMER_AUTO_1S,         /* 1-second tick for countdown updates. */
    SOFT_TIMER_BLINK,           /* Blink interval for manual/tuning feedback. */
    SOFT_TIMER_MODE_TIMEOUT,    /* Idle timeout for returning from temporary modes. */
    SOFT_TIMER_COUNT
} SoftwareTimerId;

/**
 * Initialize all software timers.
 * Call this before starting the TIM2 interrupt.
 */
void software_timer_init(void);

/**
 * Start or restart a one-shot software timer.
 *
 * timer_id:     Timer index in the range [0, SOFT_TIMER_COUNT - 1].
 * duration_ms:  Requested duration in milliseconds.
 *
 * A duration of 0 expires immediately. Durations that are not an exact
 * multiple of SOFT_TIMER_TICK_MS are rounded up to the next tick.
 */
void software_timer_set(SoftwareTimerId timer_id, uint32_t duration_ms);

/**
 * Stop and clear a software timer (counter and expired flag set to 0).
 */
void software_timer_reset(SoftwareTimerId timer_id);

/**
 * Return 1 when the timer has expired, otherwise return 0.
 * Reading 1 automatically clears the expired flag back to 0.
 */
uint8_t software_timer_is_expired(SoftwareTimerId timer_id);

/**
 * Return the timer's remaining duration in milliseconds, rounded down to
 * the timer tick. Returns 0 for an invalid timer ID or an expired timer.
 */
uint32_t software_timer_get_remaining_ms(SoftwareTimerId timer_id);

/**
 * Update all software timers by one tick.
 * Call this function periodically every SOFT_TIMER_TICK_MS via the scheduler.
 */
void software_timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
