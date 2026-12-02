/*
 * bme280.h
 *
 *  Created on: 13 juin 2021
 *      Author: nicol
 */

#ifndef SENSORS_BME280_THERMO_HYGRO_BARO__BME280_H_
#define SENSORS_BME280_THERMO_HYGRO_BARO__BME280_H_

#include "stm32wlxx.h"

void init_bme280(void);

void get_valeurs_bme280(uint32_t* pression, int32_t* temperature, uint32_t* humidite);

uint32_t get_pression_BME(void);
uint32_t get_humidite_BME(void);
uint32_t get_temperature_BME(void);

#endif /* SENSORS_BME280_THERMO_HYGRO_BARO__BME280_H_ */
