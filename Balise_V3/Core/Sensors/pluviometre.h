/*
 * pluviometre.h
 *
 *  Created on: 5 avr. 2021
 *      Author: nicol
 */

#ifndef SENSORS_PLUVIOMETRE_H_
#define SENSORS_PLUVIOMETRE_H_

#include "stm32wlxx.h"

void init_pluviometre(void);

float get_valeur_pluvio(void);

#endif /* SENSORS_PLUVIOMETRE_H_ */
