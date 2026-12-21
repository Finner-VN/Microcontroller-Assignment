/*
 * lcd.c
 *
 *  I2C LCD (PCF8574 4-bit mode) driver.
 */

#include "lcd.h"
#include <stdio.h>

#define LCD_RS_BIT          0x01U
#define LCD_EN_BIT          0x04U
#define LCD_BACKLIGHT_BIT   0x08U

static I2C_HandleTypeDef *lcd_hi2c = NULL;

static void lcd_write_nibble(uint8_t nibble, uint8_t mode)
{
    if (lcd_hi2c == NULL) {
        return;
    }

    uint8_t data = (nibble & 0xF0U) | mode | LCD_BACKLIGHT_BIT;
    uint8_t seq[2] = {
        (uint8_t)(data | LCD_EN_BIT),
        (uint8_t)(data & ~LCD_EN_BIT)
    };
    HAL_I2C_Master_Transmit(lcd_hi2c, LCD_I2C_ADDR, seq, 2, LCD_I2C_TIMEOUT_MS);
}

static void lcd_send_cmd(uint8_t cmd)
{
    lcd_write_nibble(cmd & 0xF0U, 0x00U);
    lcd_write_nibble((uint8_t)(cmd << 4), 0x00U);
}

static void lcd_send_data(uint8_t data)
{
    lcd_write_nibble(data & 0xF0U, LCD_RS_BIT);
    lcd_write_nibble((uint8_t)(data << 4), LCD_RS_BIT);
}

void lcd_init(I2C_HandleTypeDef *hi2c)
{
    lcd_hi2c = hi2c;
    if (lcd_hi2c == NULL) {
        return;
    }

    HAL_Delay(50);
    lcd_write_nibble(0x30U, 0x00U);
    HAL_Delay(5);
    lcd_write_nibble(0x30U, 0x00U);
    HAL_Delay(1);
    lcd_write_nibble(0x30U, 0x00U);
    HAL_Delay(1);
    lcd_write_nibble(0x20U, 0x00U);
    HAL_Delay(1);

    lcd_send_cmd(0x28U); /* 4-bit, 2 lines, 5x8 font */
    lcd_send_cmd(0x0CU); /* Display ON, cursor OFF */
    lcd_send_cmd(0x06U); /* Entry mode: increment */
    lcd_clear();
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01U);
    HAL_Delay(2);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0U) ? (0x80U + col) : (0xC0U + col);
    lcd_send_cmd(addr);
}

void lcd_print_str(const char *str)
{
    if (str == NULL) {
        return;
    }
    while (*str != '\0') {
        lcd_send_data((uint8_t)(*str));
        str++;
    }
}

void lcd_print_int(int32_t val)
{
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)val);
    lcd_print_str(buf);
}

void lcd_print_float(float val, uint8_t decimals)
{
    char buf[20];
    int32_t scale = 1;
    for (uint8_t i = 0; i < decimals; i++) {
        scale *= 10;
    }
    int32_t scaled = (int32_t)(val * (float)scale + (val >= 0.0f ? 0.5f : -0.5f));
    int32_t whole = scaled / scale;
    int32_t frac = scaled % scale;
    if (frac < 0) {
        frac = -frac;
    }
    if (decimals == 0U) {
        snprintf(buf, sizeof(buf), "%ld", (long)whole);
    } else {
        snprintf(buf, sizeof(buf), "%ld.%0*ld", (long)whole, decimals, (long)frac);
    }
    lcd_print_str(buf);
}
