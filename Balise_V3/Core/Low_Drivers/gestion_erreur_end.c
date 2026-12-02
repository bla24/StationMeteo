/*
 * gestion_erreur_end.c
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#include "stm32wlxx.h"
#include <stdio.h>
#include "leds.h"

void erreur_instance(char* info){
	printf("%s\n", info);
	set_led(LED_ROUGE, TRUE);
	__disable_irq();
	while(1);
}
