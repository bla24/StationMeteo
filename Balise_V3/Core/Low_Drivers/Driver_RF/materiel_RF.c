/*
 * materiel_RF.c
 *
 *  Created on: Apr 21, 2021
 *      Author: nicol
 */

#include "materiel_RF.h"
#include "peripheriques.h"
#include "GPIO.h"

#include "types.h"

#define LOW_POWER_S		FALSE
#define HIGH_POWER_S	TRUE

#define TX_SWITCH		TRUE
#define RX_SWITCH		FALSE

static void set_switch_position(bool_e switch_dir, bool_e switch_power);
static void set_switch_power(bool_e switch_power);
static void set_switch_dir(bool_e switch_dir);


void init_materiel_RF(void){

	// Initialisation du switch :
	init_GPIO_simple(SWITCH_RF, GPIO_MODE_OUTPUT_PP);
	#if USE_NUCLEO
		init_GPIO_simple(SWITCH_RF_CTRL1, GPIO_MODE_OUTPUT_PP);
		init_GPIO_simple(SWITCH_RF_CTRL3, GPIO_MODE_OUTPUT_PP);
	#endif

	// Set switch transmission LP :
	set_switch_position(TX_SWITCH, LOW_POWER_S);

}

void set_switch_RF(switch_RF_e switch_RF){
	switch(switch_RF){
		case SWITCH_OFF :
		case SWITCH_RX :
			set_switch_position(RX_SWITCH, LOW_POWER_S);
			break;
		case SWITCH_RFO_LP :
			set_switch_position(TX_SWITCH, LOW_POWER_S);
			break;
		case SWITCH_RFO_HP :
			// TODO erreur ...
			break;
	}
}

static void set_switch_position(bool_e switch_dir, bool_e switch_power){

	#if DEBUG_RF
		printf("Materiel RF :\n");
	#endif

	set_switch_dir(switch_dir);
	set_switch_power(switch_power);

}

static void set_switch_power(bool_e switch_power){

	#if USE_NUCLEO
		GPIO_set_state(SWITCH_RF_CTRL1, switch_power);
	#endif

	#if DEBUG_RF
		printf("  - High power : %d\n", switch_power);
	#endif

}

static void set_switch_dir(bool_e switch_dir){

	GPIO_set_state(SWITCH_RF, switch_dir);

	#if DEBUG_RF
		printf("  - TX = %d\n", switch_dir);
	#endif

}
