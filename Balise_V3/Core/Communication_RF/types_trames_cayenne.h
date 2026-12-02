/*
 * types_trames_cayenne.h
 *
 *  Created on: Jun 15, 2021
 *      Author: nicol
 */

#ifndef COMMUNICATION_RF_TYPES_TRAMES_CAYENNE_H_
#define COMMUNICATION_RF_TYPES_TRAMES_CAYENNE_H_

#include "stm32wlxx.h"

// Data ID + Data Type + Data Size      //octets.
#define TAILLE_DIGITAL_INPUT_DATA       	3
#define TAILLE_DIGITAL_OUTPUT_DATA      	3
#define TAILLE_ANALOG_INPUT_DATA        	4
#define TAILLE_ANALOG_OUTPUT_DATA       	4
#define TAILLE_LUMINOSITY_DATA          	4
#define TAILLE_PRESENCE_DATA            	3
#define TAILLE_TEMPERATURE_DATA         	4
#define TAILLE_RELATIVE_HUMIDITY_DATA   	3
#define TAILLE_ACCELEROMETER_DATA      		8
#define TAILLE_BAROMETRIC_PRESSURE_DATA 	4
#define TAILLE_GYROMETER_DATA           	8
#define TAILLE_GPS_DATA                 	11

#define TAILLE_INFO_DATA	2 * TAILLE_TEMPERATURE_DATA\
						+ 	2 * TAILLE_RELATIVE_HUMIDITY_DATA\
						+	1 * TAILLE_LUMINOSITY_DATA\
						+	3 * TAILLE_ANALOG_INPUT_DATA\
						+	1 * TAILLE_BAROMETRIC_PRESSURE_DATA

void init_trame_cayenne(void);

void set_temperature_air(int16_t temperature);

void set_temperature_sonde(int16_t temperature);

void set_humidite_sonde(uint8_t humidite);

void set_valeur_pluie(uint16_t analog);

void set_valeur_sens_vent(uint16_t analog);

void set_valeur_vitesse_vent(uint16_t analog);

void set_luminosite(uint16_t luminosite);

void set_humidite_air(uint8_t humidite);

void set_pression(uint16_t pression);

uint8_t* get_trame_cayenne(void);

#endif /* COMMUNICATION_RF_TYPES_TRAMES_CAYENNE_H_ */
