/*
 * Systick_utility.c
 *
 *  Created on: 28 avr. 2021
 *      Author: nicol
 */

#include "systick_utility.h"
#include "stm32wlxx.h"

#define MAX_PROCESS	10

static process_ms tableau_process[MAX_PROCESS];
static uint8_t nb_process = 0;

void add_process_systick(process_ms fonction_ms){

	if(nb_process < MAX_PROCESS){
		tableau_process[nb_process] = fonction_ms;
		nb_process++;
	}

}

void exe_process_systick(void){

	for(uint8_t i=0;i<nb_process;i++){
		tableau_process[i]();
	}

}
