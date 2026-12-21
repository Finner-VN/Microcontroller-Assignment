/*
 * dht20.h
 *
 *  Non-blocking two-phase DHT20 temperature & humidity driver over I2C1.
 *  Updates shared global dht20_data defined in global.h / global.c.
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"
#include "global.h"
#include <stdint.h>

#define DHT20_I2C_ADDR          (0x38U << 1)
#define DHT20_I2C_TIMEOUT_MS    10U

void dht20_init(I2C_HandleTypeDef *hi2c);
uint8_t dht20_trigger_measurement(void);
uint8_t dht20_read_result(void);
void dht20_task_trigger(void);
void dht20_task_read(void);
uint8_t dht20_is_busy(void);
DHT20_Data_t dht20_get_data(void);

#endif /* INC_DHT20_H_ */
