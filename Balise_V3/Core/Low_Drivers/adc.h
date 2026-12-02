/*
 * adc.h
 *
 *  Created on: 13 mai 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_ADC_H_
#define LOW_DRIVERS_ADC_H_

#include "stm32wlxx.h"

typedef enum _LISTE_ADC {
	ADC_0 = 0,
	ADC_1,
	ADC_TEMPERATURE_CPU,
	ADC_TENSION_ALIM_CPU,
	NB_ADC
} adc_e;

void init_adc(void);

uint16_t get_valeur_brute(adc_e n_adc);

float get_valeur_adc(adc_e n_adc);

#endif /* LOW_DRIVERS_ADC_H_ */
