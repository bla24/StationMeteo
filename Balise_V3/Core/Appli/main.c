/*
 * main.c
 *
 *  Created on: 8 avr. 2021
 *      Author: nicol
 */

#include "stm32wlxx.h"
#include "tree_clock.h"

#include "balise_AgriWea.h"
#include "tests.h"

#define UNDER_TEST 	0

int main(void){

	HAL_Init();

	init_clock_system();

	#if UNDER_TEST
		init_test();
	#endif

	while(1){

		#if UNDER_TEST
			process_test();
		#else
			process_balise_AgriWea();
		#endif

	}

}
