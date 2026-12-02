/*
 * girouette.c
 *
 *  Created on: 14 mai 2021
 *      Author: nicol
 */

#include "girouette.h"
#include "adc.h"
#include "peripheriques.h"

#define OFFSET_GIRO					20
#define RESUSTANCE_UP				10000

#define RESISTANCE_NORD				33000	// 13
#define RESISTANCE_NORD_EST_N		6570	// 8
#define RESISTANCE_NORD_EST			8200	// 9
#define RESISTANCE_NORD_EST_E		891		// 2
#define RESISTANCE_EST				1000	// 3
#define RESISTANCE_SUD_EST_E		688		// 1
#define RESISTANCE_SUD_EST			2200	// 5
#define RESISTANCE_SUD_EST_S		1410	// 4
#define RESISTANCE_SUD				3900	// 7
#define RESISTANCE_SUD_OUEST_S		3140	// 6
#define RESISTANCE_SUD_OUEST		16000	// 11
#define RESISTANCE_SUD_OUEST_O		14120	// 10
#define RESISTANCE_OUEST			120000  // 16
#define RESISTANCE_NORD_OUEST_O		42120	// 14
#define RESISTANCE_NORD_OUEST		64900	// 15
#define RESISTANCE_NORD_OUEST_N		21880	// 12

#define TENSION_DIV_R(R)			((R)/((R)+RESUSTANCE_UP)) //((R)*3.3)/((R)+RESUSTANCE_UP)

#define VALEUR_ADC(R)				(((1024)*(R))/((R)+RESUSTANCE_UP))

#define SENS_CASE_1(mesure, sens)	if (mesure <= (uint32_t)(VALEUR_ADC(RESISTANCE_##sens)+OFFSET_GIRO)) return (sens)
#define SENS_CASE_x(mesure, sens)	else if (mesure <= (uint32_t)(VALEUR_ADC(RESISTANCE_##sens)+OFFSET_GIRO)) return (sens)

void init_girouette(void){

	init_adc();

}

sens_girouette_e get_sens_girouette(void){

	uint16_t mesure = get_valeur_brute(ADC_GIROUETTE);

	SENS_CASE_1(mesure, SUD_EST_E);
	SENS_CASE_x(mesure, NORD_EST_E);
	SENS_CASE_x(mesure, EST);
	SENS_CASE_x(mesure, SUD_EST_S);
	SENS_CASE_x(mesure, SUD_EST);
	SENS_CASE_x(mesure, SUD_OUEST_S);
	SENS_CASE_x(mesure, SUD);
	SENS_CASE_x(mesure, NORD_EST_N);
	SENS_CASE_x(mesure, NORD_EST);
	SENS_CASE_x(mesure, SUD_OUEST_O);
	SENS_CASE_x(mesure, SUD_OUEST);
	SENS_CASE_x(mesure, NORD_OUEST_N);
	SENS_CASE_x(mesure, NORD);
	SENS_CASE_x(mesure, NORD_OUEST_O);
	SENS_CASE_x(mesure, NORD_OUEST);

	else return OUEST;

}

uint8_t get_valeur_girouette(void){

	return (uint8_t)get_sens_girouette();

}

