/*
 * anemometre.h
 *
 *  Created on: 28 avr. 2021
 *      Author: nicol
 */

#ifndef SENSORS_ANEMOMETRE_H_
#define SENSORS_ANEMOMETRE_H_

#include "stm32wlxx.h"

void init_anemometre(void);

float get_valeur_anemo(void);

#endif /* SENSORS_ANEMOMETRE_H_ */
