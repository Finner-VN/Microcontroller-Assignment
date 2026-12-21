/*
 * lcd.h
 *
 *  I2C LCD (PCF8574 16x2) driver and centralized lcd_update() task.
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"
#include <stdint.h>

/* Common 7-bit addresses: 0x27 or 0x3F */
#define LCD_I2C_ADDR        (0x27U << 1)
#define LCD_I2C_TIMEOUT_MS  10U

void lcd_init(I2C_HandleTypeDef *hi2c);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_str(const char *str);
void lcd_print_int(int32_t val);
void lcd_print_float(float val, uint8_t decimals);
void lcd_update(void);

#endif /* INC_LCD_H_ */
