/*
 * led.h
 *
 *  Created on: 22 avr. 2021
 *      Author: nicol
 */

#ifndef IHM_LEDS_H_
#define IHM_LEDS_H_

#include "types.h"

typedef enum _LEDS {
	LED_VERTE,
	LED_ROUGE,
	NB_LED
} led_e;

void init_leds(void);

void set_led(led_e led, bool_e etat);

void blinky_led(led_e led);

#endif /* IHM_LEDS_H_ */
