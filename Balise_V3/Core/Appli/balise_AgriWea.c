/*
 * balise_AgriWea.c
 *
 *  Created on: Apr 23, 2021
 *      Author: nicol
 */

#include "types.h"

#include "ssd1306.h"
#include "ihm.h"

#include "communication_pc.h"
#include "leds.h"

#include "communication_LoRa.h"
#include "types_trames_cayenne.h"

#include "anemometre.h"
#include "pluviometre.h"
#include "girouette.h"
#include "SHT20.h"
#include "BH1750.h"
#include "bme280.h"

#include "timer.h"

typedef enum _MAE_BALISE {
	INITIALISATION_SYSTEME,
	WAIT_EVENT,
	ANEMOMETRE,
	PLUVIOMETRE,
	GIROUETTE,
	LUMINO,
	SONDE_TEMPERATURE,
	SONDE_HUMIDITE,
	THERMOMETRE,
	HUMIDITE,
	PRESSION,
	SEND_DATA_RF
} state_systeme_e;

typedef enum _MODE_BALISE {
	NONE,
	MODE_COM_PC,
	MODE_COM_RF
} mode_systeme_e;

static void init_balise_AgriWea(void);
static void traitement_cmd_pc(char* buffer, void* parametre);
static void menu_ecran_process(void);

static volatile bool_e flag_update_screen = FALSE;
static UTIL_TIMER_Object_t Event_Update;
static void time_to_update(void* context);

static void time_to_update(void* context){
	flag_update_screen = TRUE;
}

void process_balise_AgriWea(void){

	static state_systeme_e state;
	static state_systeme_e previous_state;
	static mode_systeme_e mode = NONE;

	static bool_e join_led_passerelle_on = FALSE;

	float reel = 0;
	uint32_t entier = 0;

	bool_e entrance = (previous_state == state) ? FALSE : TRUE;

	previous_state = state;

	switch(state){

		case INITIALISATION_SYSTEME :

				init_balise_AgriWea();
				init_trame_cayenne();
				state = WAIT_EVENT;

				UTIL_TIMER_Create(&Event_Update,  0xFFFFFFFFU, UTIL_TIMER_ONESHOT, &time_to_update, NULL);
				UTIL_TIMER_SetPeriod(&Event_Update,  2000);
				UTIL_TIMER_Start(&Event_Update);

			break;

		case WAIT_EVENT :
			if(entrance){
				mode = NONE;
			}
			if(!is_join_passerrelle()){
				blinky_led(LED_VERTE);
			} else if(!join_led_passerelle_on){
				join_led_passerelle_on = TRUE;
				set_led(LED_VERTE, TRUE);
			}
			process_communication_pc(&traitement_cmd_pc, &state);
			menu_ecran_process();
			if(is_time_to_send()){
				state = ANEMOMETRE; // Envoi RF prio.
				mode = MODE_COM_RF;
			}
			else if(state != WAIT_EVENT) mode = MODE_COM_PC;
			//else if() // TODO on ecran ...
			break;

		case ANEMOMETRE :
			reel = get_valeur_anemo();
			switch(mode){
				case MODE_COM_PC :
					printf("Anemometre : %d,%d km/h\n", (uint16_t)reel, (uint16_t)((reel - (uint16_t)reel)*100));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_valeur_vitesse_vent((uint16_t)(reel*100));
					state = PLUVIOMETRE;
					break;
			}
			break;

		case PLUVIOMETRE :
			reel = get_valeur_pluvio();
			switch(mode){
				case MODE_COM_PC :
					printf("Pluviometre : %d,%d mm/h\n", (uint16_t)reel, (uint16_t)((reel - (uint16_t)reel)*100));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_valeur_pluie((uint16_t)(reel*100));
					state = GIROUETTE;
					break;
			}
			break;

		case GIROUETTE :
			entier = (uint32_t)get_valeur_girouette();
			switch(mode){
				case MODE_COM_PC :
					printf("Girouette : %d\n", entier);
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_valeur_sens_vent(entier*100);
					state = LUMINO;
					break;
			}
			break;

		case LUMINO :
			entier = BH1750FVI_readLuminosity();
			switch(mode){
				case MODE_COM_PC :
					printf("Lunimance : %d Lux\n", entier);
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_luminosite(entier);
					state = SONDE_TEMPERATURE;
					break;
			}
			break;

		case SONDE_TEMPERATURE :
			entier = SHT20_readTemperature();
			switch(mode){
				case MODE_COM_PC :
					printf("Temperature sonde : %d,%d °C\n", (uint16_t)entier, (uint8_t)((entier - (uint16_t)entier)*10));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_temperature_sonde((int16_t)(entier));
					state = SONDE_HUMIDITE;
					break;
			}
			break;

		case SONDE_HUMIDITE :
			reel = SHT20_readHumidity();
			state = SEND_DATA_RF;
			switch(mode){
				case MODE_COM_PC :
					printf("Humidite sonde : %d,%d %%\n", (uint8_t)reel, (uint8_t)((reel - (uint16_t)reel)*10));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_humidite_sonde((uint8_t)(reel * 2));
					state = THERMOMETRE;
					break;
			}
			break;

		case THERMOMETRE :
			entier = get_temperature_BME();
			switch(mode){
				case MODE_COM_PC :
					printf("Temperature : %d °C\n", (uint8_t)(entier/100));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_temperature_air((uint16_t)(entier/10));
					state = HUMIDITE;
					break;
			}
			break;

		case HUMIDITE :
			entier = get_humidite_BME();
			switch(mode){
				case MODE_COM_PC :
					printf("Humidite : %d \n", (uint16_t)(entier/1024));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_humidite_air((uint16_t)((entier*2)/1024));
					state = PRESSION;
					break;
			}
			break;

		case PRESSION :
			entier = get_pression_BME();
			switch(mode){
				case MODE_COM_PC :
					printf("Pression : %d \n", (uint16_t)(entier/100));
				case NONE :
					state = WAIT_EVENT;
					break;
				case MODE_COM_RF :
					set_pression((uint16_t)(entier/10));
					state = SEND_DATA_RF;
					break;
			}
			break;

		case SEND_DATA_RF :
			send_data_LoRa(get_trame_cayenne());
			state = WAIT_EVENT;
			break;

		default:
			// TODO erreur.
			break;

	}

	process_com_LoRa();

}

static void init_balise_AgriWea(void){

	// Démarage de l'IHM :
	init_communication_pc();
	init_leds();
	ssd1306_Init();
	init_IHM();

	// Démarage de la communication RF en LoRa :
	init_com_LoRa();

	// Démarage des capteurs :
	init_anemometre();
	init_pluviometre();
	init_girouette();
	init_SHT20();
	BH1750FVI_init();
	BH1750FVI_powerOn();
	BH1750FVI_measureMode(BH1750FVI_CON_L);
	init_bme280();

}

static void traitement_cmd_pc(char* buffer, void* parametre){

	state_systeme_e* p_state = (state_systeme_e*)parametre;
	uint8_t index = 0;

	if(contient(buffer, "get", &index)){

		if(contient(buffer, "Anemo", &index)) *p_state = ANEMOMETRE;
		else if(contient(buffer, "Pluvio", &index)) *p_state = PLUVIOMETRE;
		else if(contient(buffer, "Giro", &index)) *p_state = GIROUETTE;
		else if(contient(buffer, "Anemo", &index)) *p_state = ANEMOMETRE;
		else if(contient(buffer, "Lumino", &index)) *p_state = LUMINO;
		else if(contient(buffer, "Pression", &index)) *p_state = PRESSION;
		else if(contient(buffer, "Humidite", &index)) {
			if(contient(buffer, "Sonde", &index)) *p_state = SONDE_HUMIDITE;
			else if(contient(buffer, "Air", &index)) *p_state = HUMIDITE;
			else printf("L'humidite : Sonde ou Air.\n");
		}
		else if(contient(buffer, "Temperature", &index)) {
			if(contient(buffer, "Sonde", &index)) *p_state = SONDE_TEMPERATURE;
			else if(contient(buffer, "Air", &index)) *p_state = THERMOMETRE;
			else printf("La temperature : Sonde ou Air.\n");
		}
		else printf("Capteur inconnu !\n");
	}

	else printf("commande inconnue !\n");

}

extern capteur capteur_teste;

static void menu_ecran_process(void){
	if(flag_update_screen){
		switch(capteur_teste){
			case BME280 : testBME280(0); break;
			case GPS_ : testGPS(0); break;
			case BH1750 : testBH1750(0); break;
			case SHT20 : testSHT20(0); break;
			default : break;
		}
		flag_update_screen = FALSE;
		UTIL_TIMER_Start(&Event_Update);
	}
}
