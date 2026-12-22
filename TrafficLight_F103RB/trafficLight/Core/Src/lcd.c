/*
 * lcd.c
 *
 *  I2C LCD (PCF8574 4-bit mode) driver and centralized lcd_update() task.
 */

#include "lcd.h"
#include "global.h"
#include "fsm_tuning.h"
#include <stdio.h>

#define LCD_RS_BIT          0x01U
#define LCD_EN_BIT          0x04U
#define LCD_BACKLIGHT_BIT   0x08U

static I2C_HandleTypeDef *lcd_hi2c = NULL;
static uint16_t lcd_addr = LCD_I2C_ADDR;
static uint8_t lcd_present = 0U;

static void lcd_write_nibble(uint8_t nibble, uint8_t mode)
{
    if (lcd_hi2c == NULL || lcd_present == 0U) {
        return;
    }

    uint8_t data = (nibble & 0xF0U) | mode | LCD_BACKLIGHT_BIT;
    uint8_t seq[2] = {
        (uint8_t)(data | LCD_EN_BIT),
        (uint8_t)(data & ~LCD_EN_BIT)
    };
    HAL_I2C_Master_Transmit(lcd_hi2c, lcd_addr, seq, 2, LCD_I2C_TIMEOUT_MS);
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

static char state_to_char(TrafficState_t state)
{
    switch (state) {
        case LIGHT_RED:   return 'R';
        case LIGHT_GREEN: return 'G';
        case LIGHT_AMBER: return 'A';
        default:          return '-';
    }
}

static const char *state_to_str3(TrafficState_t state)
{
    switch (state) {
        case LIGHT_RED:   return "RED";
        case LIGHT_GREEN: return "GRN";
        case LIGHT_AMBER: return "AMB";
        default:          return "OFF";
    }
}

void lcd_init(I2C_HandleTypeDef *hi2c)
{
    lcd_hi2c = hi2c;
    lcd_present = 0U;
    if (lcd_hi2c == NULL) {
        return;
    }

    HAL_Delay(100);
    for (uint8_t addr = 0x20U; addr <= 0x27U; addr++) {
        if (HAL_I2C_IsDeviceReady(lcd_hi2c, (uint16_t)(addr << 1), 1U, LCD_I2C_TIMEOUT_MS) == HAL_OK) {
            lcd_addr = (uint16_t)(addr << 1);
            lcd_present = 1U;
            break;
        }
    }
    if (lcd_present == 0U) {
        for (uint8_t addr = 0x39U; addr <= 0x3FU; addr++) {
            if (HAL_I2C_IsDeviceReady(lcd_hi2c, (uint16_t)(addr << 1), 1U, LCD_I2C_TIMEOUT_MS) == HAL_OK) {
                lcd_addr = (uint16_t)(addr << 1);
                lcd_present = 1U;
                break;
            }
        }
    }
    if (lcd_present == 0U) {
        return;
    }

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

/*
 * Pad/truncate a string to exactly 16 columns and overwrite the whole row.
 * Replaces lcd_clear() (which calls HAL_Delay(2)) inside lcd_update() so
 * mode changes stay clean without blocking the 10 ms scheduler tick.
 * lcd_clear() is kept solely for lcd_init() before the scheduler starts.
 */
static void lcd_print_line16(uint8_t row, const char *str)
{
    char padded[17];
    uint8_t i = 0U;

    if (str != NULL) {
        while (i < 16U && str[i] != '\0') {
            padded[i] = str[i];
            i++;
        }
    }
    while (i < 16U) {
        padded[i] = ' ';
        i++;
    }
    padded[16] = '\0';

    lcd_set_cursor(row, 0U);
    lcd_print_str(padded);
}

void lcd_update(void)
{
    if (lcd_hi2c == NULL || lcd_present == 0U) {
        return;
    }

    char line0[17];
    char line1[17];

    switch (system_mode) {
        case MODE_AUTOMATIC:
            snprintf(line0, sizeof(line0), "AUTO 1:%c%02u 2:%c%02u",
                     state_to_char(lane1_state), (unsigned)(counter_lane1 % 100U),
                     state_to_char(lane2_state), (unsigned)(counter_lane2 % 100U));
            break;

        case MODE_MANUAL:
            snprintf(line0, sizeof(line0), "MAN 1:%s 2:%s",
                     state_to_str3(lane1_state),
                     state_to_str3(lane2_state));
            break;

        case MODE_TUNING:
            snprintf(line0, sizeof(line0), "TUNE:%s  V:%02us",
                     state_to_str3(tuning_target),
                     (unsigned)(tuning_value % 100U));
            break;

        default:
            snprintf(line0, sizeof(line0), "MODE: UNKNOWN");
            break;
    }

    static uint8_t err_ticks = 0U;

    if (fsm_tuning_get_status() == TUNING_STATUS_INVALID) {
        if (err_ticks == 0U) {
            err_ticks = 6U;
        }
        snprintf(line1, sizeof(line1), "ERR: R!=G+A!");
        err_ticks--;
        if (err_ticks == 0U) {
            fsm_tuning_clear_status();
        }
    } else {
        err_ticks = 0U;
        if (dht20_data.valid) {
            int t10 = (int)(dht20_data.temperature * 10.0f + 0.5f);
            int h10 = (int)(dht20_data.humidity * 10.0f + 0.5f);
            snprintf(line1, sizeof(line1), "T:%2d.%1dC H:%2d.%1d%%",
                     t10 / 10, (t10 < 0 ? -(t10 % 10) : (t10 % 10)),
                     h10 / 10, (h10 < 0 ? -(h10 % 10) : (h10 % 10)));
        } else {
            snprintf(line1, sizeof(line1), "DHT20: READING..");
        }
    }

    lcd_print_line16(0U, line0);
    lcd_print_line16(1U, line1);
}
