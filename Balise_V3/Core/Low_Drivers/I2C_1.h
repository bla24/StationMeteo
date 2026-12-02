/*
 * I2C_1.h
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_I2C_1_H_
#define LOW_DRIVERS_I2C_1_H_

#include "stm32wlxx.h"

typedef enum _ETAT_I2C {
	I2C_OK = 0,
	I2C_ERREUR,
	I2C_BUZY,
	I2C_TIME_OUT
} etat_i2c_e;

void init_I2C(void);

etat_i2c_e i2c_write_byte(uint8_t address, uint8_t data);
etat_i2c_e i2c_write_block(uint8_t address, uint8_t* data, uint16_t count);
etat_i2c_e i2c_read_byte(uint8_t address, uint8_t* data);
etat_i2c_e i2c_read_block(uint8_t address, uint8_t* data, uint16_t count);

#endif /* LOW_DRIVERS_I2C_1_H_ */
