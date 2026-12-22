/*
 * dht20.c
 *
 *  Non-blocking two-phase DHT20 driver.
 *  HAL_Delay() is ONLY used in dht20_init() before the scheduler starts.
 */

#include "dht20.h"

static I2C_HandleTypeDef *dht20_hi2c = NULL;
static uint8_t dht20_present = 0U;
static uint8_t dht20_busy = 0U;

void dht20_init(I2C_HandleTypeDef *hi2c)
{
    uint8_t status = 0;
    dht20_hi2c = hi2c;
    dht20_present = 0U;
    dht20_busy = 0U;
    dht20_data.valid = false;

    if (dht20_hi2c == NULL) {
        return;
    }

    if (HAL_I2C_IsDeviceReady(dht20_hi2c, DHT20_I2C_ADDR, 1U, DHT20_I2C_TIMEOUT_MS) != HAL_OK) {
        return;
    }
    dht20_present = 1U;

    HAL_Delay(100);
    uint8_t cmd = 0x71U;
    HAL_I2C_Master_Transmit(dht20_hi2c, DHT20_I2C_ADDR, &cmd, 1, DHT20_I2C_TIMEOUT_MS);
    HAL_I2C_Master_Receive(dht20_hi2c, DHT20_I2C_ADDR, &status, 1, DHT20_I2C_TIMEOUT_MS);
}

uint8_t dht20_trigger_measurement(void)
{
    if (dht20_hi2c == NULL || dht20_present == 0U || dht20_busy) {
        return 0U;
    }

    uint8_t cmd[3] = {0xACU, 0x33U, 0x00U};
    if (HAL_I2C_Master_Transmit(dht20_hi2c, DHT20_I2C_ADDR, cmd, 3, DHT20_I2C_TIMEOUT_MS) != HAL_OK) {
        return 0U;
    }

    dht20_busy = 1U;
    return 1U;
}

uint8_t dht20_read_result(void)
{
    if (dht20_hi2c == NULL) {
        dht20_busy = 0U;
        return 0U;
    }

    uint8_t buf[7] = {0};
    if (HAL_I2C_Master_Receive(dht20_hi2c, DHT20_I2C_ADDR, buf, 7, DHT20_I2C_TIMEOUT_MS) != HAL_OK) {
        dht20_busy = 0U;
        return 0U;
    }

    /* Bit 7 of status byte must be 0 when measurement is ready */
    if ((buf[0] & 0x80U) != 0U) {
        dht20_busy = 0U;
        return 0U;
    }

    uint32_t raw_hum = ((uint32_t)buf[1] << 12) |
                       ((uint32_t)buf[2] << 4)  |
                       ((uint32_t)buf[3] >> 4);

    uint32_t raw_temp = (((uint32_t)buf[3] & 0x0FU) << 16) |
                        ((uint32_t)buf[4] << 8)            |
                        ((uint32_t)buf[5]);

    dht20_data.humidity = ((float)raw_hum * 100.0f) / 1048576.0f;
    dht20_data.temperature = (((float)raw_temp * 200.0f) / 1048576.0f) - 50.0f;
    dht20_data.valid = true;
    dht20_busy = 0U;

    return 1U;
}

uint8_t dht20_is_busy(void)
{
    return dht20_busy;
}

void dht20_task_read(void)
{
    (void)dht20_read_result();
}

void dht20_task_trigger(void)
{
    if (dht20_trigger_measurement() != 0U) {
        /* 8 ticks * 10 ms = 80 ms one-shot conversion wait */
        if (SCH_Add_Task(dht20_task_read, 8U, 0U) == NO_TASK_ID) {
            dht20_busy = 0U;
        }
    }
}

DHT20_Data_t dht20_get_data(void)
{
    return dht20_data;
}
