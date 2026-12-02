/*
 * SPI_1.h
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_SPI_1_H_
#define LOW_DRIVERS_SPI_1_H_

#include "stm32wlxx.h"
#include "types.h"

typedef enum _SPI_PERIPHERIQUE {
	ECRAN,
	THERMO_BARO_HYDRO
} spi_peripherique_e;

void init_SPI(void);

void spi_select(spi_peripherique_e spi_peripherique, bool_e active);

void spi_send_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes, uint8_t taille);

void spi_read_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes, uint8_t taille);

void spi_send_read_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes_in, uint8_t* bytes_out, uint8_t taille);

#endif /* LOW_DRIVERS_SPI_1_H_ */
