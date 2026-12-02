/*
 * compteur.h
 *
 *  Created on: 5 avr. 2021
 *      Author: nicol
 */

#ifndef SENSORS_COMPTEUR_H_
#define SENSORS_COMPTEUR_H_

#include "stm32wlxx.h"

typedef enum _NUMERO_COMPTEUR {
	COMPTEUR_L1 = 0,
	COMPTEUR_L2,
	COMPTEUR_L3,
	NB_COMPTEUR
} numero_compteur_e;

void init_compteur(numero_compteur_e numero_compteur);
uint32_t get_value_compteur(numero_compteur_e numero_compteur);

#endif /* SENSORS_COMPTEUR_H_ */
