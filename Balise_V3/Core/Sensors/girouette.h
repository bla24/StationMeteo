/*
 * girouette.h
 *
 *  Created on: 14 mai 2021
 *      Author: nicol
 */

#ifndef SENSORS_GIROUETTE_H_
#define SENSORS_GIROUETTE_H_

#include "stm32wlxx.h"

typedef enum _SENS_GIROUETTE {
	NORD = 0,
	NORD_EST_N,
	NORD_EST,
	NORD_EST_E,
	EST,
	SUD_EST_E,
	SUD_EST,
	SUD_EST_S,
	SUD,
	SUD_OUEST_S,
	SUD_OUEST,
	SUD_OUEST_O,
	OUEST,
	NORD_OUEST_O,
	NORD_OUEST,
	NORD_OUEST_N
} sens_girouette_e;

void init_girouette(void);

sens_girouette_e get_sens_girouette(void);
uint8_t get_valeur_girouette(void);

#endif /* SENSORS_GIROUETTE_H_ */
