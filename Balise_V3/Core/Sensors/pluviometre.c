/*
 * pluviometre.c
 *
 *  Created on: 5 avr. 2021
 *      Author: nicol
 */

#include "pluviometre.h"
#include "peripheriques.h"
#include "compteur.h"
#include "timer_compteur.h"

#define PERIODE_ECHANTIONNAGE_PLUVIO	(uint16_t)(30*60*1000)
#define COEF_PLUVIO						0.2794f // mm par implusion.

static void calcul_valeur_pluvio(void);

static float valeur_pluviometre = 0;

void init_pluviometre(void){
	init_compteur(COMPTEUR_PLUVIO);
	init_timer_compteur(TIMER_COMPTEUR_17, PERIODE_ECHANTIONNAGE_PLUVIO);
}

/**
 * En ms.
 */
static void calcul_valeur_pluvio(void){
	valeur_pluviometre = ((float)get_value_compteur(COMPTEUR_PLUVIO) * 1000 * COEF_PLUVIO / (float)(PERIODE_ECHANTIONNAGE_PLUVIO));
}

float get_valeur_pluvio(void){
	return valeur_pluviometre;
}

void IT_TIMER_COMPTEUR_17(void){
	calcul_valeur_pluvio();
}
