/*
 * button.h
 *
 *  Button driver with 10 ms polling, debouncing, short-press and long-press detection.
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"
#include <stdint.h>

#define NUM_BUTTONS             5U
#define BUTTON_PRESSED_STATE    GPIO_PIN_RESET  /* Change to GPIO_PIN_SET if active-high */
#define BUTTON_RELEASED_STATE   ((BUTTON_PRESSED_STATE == GPIO_PIN_RESET) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/* Long-press threshold in 10 ms ticks (100 * 10 ms = 1000 ms) */
#define BUTTON_LONG_PRESS_TICKS 100U

typedef enum {
    BUTTON_1 = 0,   /* D7  - PA8  */
    BUTTON_2 = 1,   /* D8  - PA9  */
    BUTTON_3 = 2,   /* D9  - PC7  */
    BUTTON_4 = 3,   /* D10 - PB6  */
    BUTTON_USER = 4 /* B1  - PC13 */
} ButtonId_t;

void button_init(void);
void button_reading(void);

uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonLongPressed(uint8_t index);

#endif /* INC_BUTTON_H_ */
