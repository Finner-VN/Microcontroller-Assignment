/*
 * button.c
 *
 *  Button driver with 10 ms polling, 3-sample debounce, short-press and long-press.
 */

#include "button.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} ButtonPinMap_t;

static const ButtonPinMap_t button_map[NUM_BUTTONS] = {
    {BTN_1_GPIO_Port, BTN_1_Pin},
    {BTN_2_GPIO_Port, BTN_2_Pin},
    {BTN_3_GPIO_Port, BTN_3_Pin},
    {BTN_4_GPIO_Port, BTN_4_Pin},
    {B1_GPIO_Port,    B1_Pin}
};

static GPIO_PinState key_reg0[NUM_BUTTONS];
static GPIO_PinState key_reg1[NUM_BUTTONS];
static GPIO_PinState key_reg2[NUM_BUTTONS];
static GPIO_PinState key_reg3[NUM_BUTTONS];

static uint16_t long_press_counter[NUM_BUTTONS];
static uint8_t button_flag[NUM_BUTTONS];
static uint8_t button_long_flag[NUM_BUTTONS];

void button_init(void)
{
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        key_reg0[i] = BUTTON_RELEASED_STATE;
        key_reg1[i] = BUTTON_RELEASED_STATE;
        key_reg2[i] = BUTTON_RELEASED_STATE;
        key_reg3[i] = BUTTON_RELEASED_STATE;
        long_press_counter[i] = 0;
        button_flag[i] = 0;
        button_long_flag[i] = 0;
    }
}

void button_reading(void)
{
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        key_reg2[i] = key_reg1[i];
        key_reg1[i] = key_reg0[i];
        key_reg0[i] = HAL_GPIO_ReadPin(button_map[i].port, button_map[i].pin);

        if ((key_reg1[i] == key_reg0[i]) && (key_reg1[i] == key_reg2[i])) {
            if (key_reg3[i] != key_reg2[i]) {
                key_reg3[i] = key_reg2[i];

                if (key_reg3[i] == BUTTON_PRESSED_STATE) {
                    button_flag[i] = 1;
                    long_press_counter[i] = BUTTON_LONG_PRESS_TICKS;
                } else {
                    long_press_counter[i] = 0;
                }
            } else {
                if (key_reg3[i] == BUTTON_PRESSED_STATE) {
                    if (long_press_counter[i] > 0) {
                        long_press_counter[i]--;
                        if (long_press_counter[i] == 0) {
                            button_long_flag[i] = 1;
                            long_press_counter[i] = BUTTON_LONG_PRESS_TICKS;
                        }
                    }
                }
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index)
{
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (button_flag[index] == 1) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index)
{
    if (index >= NUM_BUTTONS) {
        return 0;
    }
    if (button_long_flag[index] == 1) {
        button_long_flag[index] = 0;
        return 1;
    }
    return 0;
}
