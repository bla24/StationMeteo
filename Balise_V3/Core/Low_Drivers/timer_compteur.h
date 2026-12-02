/*
 * time_compteur.h
 *
 *  Created on: 21 mai 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_TIMER_COMPTEUR_H_
#define LOW_DRIVERS_TIMER_COMPTEUR_H_

#include "stm32wlxx.h"

typedef enum _LISTE_TIMER_COMPTEUR {
	TIMER_COMPTEUR_16 = 0,
	TIMER_COMPTEUR_17,
	NB_TIMER_COMPTEUR
} timer_compteur_e;

void init_timer_compteur(timer_compteur_e timer_compteur, uint16_t time);

// CallBacks :
void IT_TIMER_COMPTEUR_16(void);
void IT_TIMER_COMPTEUR_17(void);

#endif /* LOW_DRIVERS_TIMER_COMPTEUR_H_ */
