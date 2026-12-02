/*
 * led.c
 *
 *  Created on: 22 avr. 2021
 *      Author: nicol
 */

#include "leds.h"

#include "gpio.h"
#include "systick_utility.h"
#include "peripheriques.h"

#define DEMI_PERIODE_BLINKY		500  //ms

static bool_e initialise = FALSE;

static volatile bool_e flag_blinky[NB_LED][2] = {FALSE};

static void blinky_timer(void);

void init_leds(void){
	if(!initialise){
		init_GPIO_simple(PORT_LED_VERTE, GPIO_MODE_OUTPUT_PP);
		init_GPIO_simple(PORT_LED_ROUGE, GPIO_MODE_OUTPUT_PP);
		add_process_systick(&blinky_timer);
		initialise = TRUE;
	}
}

void set_led(led_e led, bool_e etat){
	GPIO_set_state((led == LED_VERTE) ? PORT_LED_VERTE : PORT_LED_ROUGE, etat);
}

void blinky_led(led_e led){
	if(flag_blinky[led][0]){
		flag_blinky[led][0] = FALSE;
		flag_blinky[led][1] = !flag_blinky[led][1];
		set_led(led, flag_blinky[led][1]);
	}
}

static void blinky_timer(void){
	static uint16_t compteur_timer = DEMI_PERIODE_BLINKY;
	if(!compteur_timer){
		compteur_timer = DEMI_PERIODE_BLINKY;
		for(uint8_t i=0;i<NB_LED;i++){
			flag_blinky[i][0] = TRUE;
		}
	}
	else {
		compteur_timer--;
	}
}
