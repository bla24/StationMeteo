/*
 * Anemometre.c
 *
 *  Created on: 28 avr. 2021
 *      Author: nicol
 */

#include "anemometre.h"
#include "peripheriques.h"
#include "compteur.h"
#include "timer_compteur.h"

#define PERIODE_ECHANTIONNAGE_ANEMO		1*60*1000  // = 1 min
#define COEF_ANEMO						2.4f // 2.4km/h causes => once per second

static void calcul_valeur_anemo(void);

static float valeur_anemometre = 0;

void init_anemometre(void){
	init_compteur(COMPTEUR_ANEMO);
	init_timer_compteur(TIMER_COMPTEUR_16, PERIODE_ECHANTIONNAGE_ANEMO);
}

float get_valeur_anemo(void){
	return valeur_anemometre;
}

/**
 * En ms.
 */
static void calcul_valeur_anemo(void){
	valeur_anemometre = ((float)get_value_compteur(COMPTEUR_ANEMO) * 1000 * COEF_ANEMO / (float)(PERIODE_ECHANTIONNAGE_ANEMO));
}

void IT_TIMER_COMPTEUR_16(void){
	calcul_valeur_anemo();
}
