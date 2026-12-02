/*
 * types_trames_cayenne.c
 *
 *  Created on: Jun 15, 2021
 *      Author: nicol
 */

#include "types_trames_cayenne.h"

#define LPP_DIGITAL_INPUT       		0       // 1 byte
#define LPP_DIGITAL_OUTPUT      		1       // 1 byte
#define LPP_ANALOG_INPUT        		2       // 2 bytes, 0.01 signed
#define LPP_ANALOG_OUTPUT       		3       // 2 bytes, 0.01 signed
#define LPP_LUMINOSITY          		101     // 2 bytes, 1 lux unsigned
#define LPP_PRESENCE            		102     // 1 byte, 1
#define LPP_TEMPERATURE         		103     // 2 bytes, 0.1°C signed
#define LPP_RELATIVE_HUMIDITY   		104     // 1 byte, 0.5% unsigned
#define LPP_ACCELEROMETER       		113     // 2 bytes per axis, 0.001G
#define LPP_BAROMETRIC_PRESSURE 		115     // 2 bytes 0.1 hPa Unsigned
#define LPP_GYROMETER           		134     // 2 bytes per axis, 0.01 °/s
#define LPP_GPS                 		136     // 3 byte lon/lat 0.0001 °, 3 bytes alt 0.01m

// Data ID + Data Type + Data Size
#define LPP_DIGITAL_INPUT_SIZE       	1
#define LPP_DIGITAL_OUTPUT_SIZE      	1
#define LPP_ANALOG_INPUT_SIZE        	2
#define LPP_ANALOG_OUTPUT_SIZE       	2
#define LPP_LUMINOSITY_SIZE          	2
#define LPP_PRESENCE_SIZE            	1
#define LPP_TEMPERATURE_SIZE         	2
#define LPP_RELATIVE_HUMIDITY_SIZE   	1
#define LPP_ACCELEROMETER_SIZE       	6
#define LPP_BAROMETRIC_PRESSURE_SIZE 	2
#define LPP_GYROMETER_SIZE           	6
#define LPP_GPS_SIZE                 	9

typedef struct _DATA_TYPE {
	uint8_t numero;
	uint8_t type;
} data_type_t;

typedef struct _LISTE_DATA_SEND {

	data_type_t type_temperature_air;
	uint8_t temperature_air[LPP_TEMPERATURE_SIZE];

	data_type_t type_temperature_sonde;
	uint8_t temperature_sonde[LPP_TEMPERATURE_SIZE];

	data_type_t type_humidite_sonde;
	uint8_t humidite_sonde[LPP_RELATIVE_HUMIDITY_SIZE];

	data_type_t type_luminosite;
	uint8_t luminosite[LPP_LUMINOSITY_SIZE];

	data_type_t type_sens_vent;
	uint8_t sens_vent[LPP_ANALOG_INPUT_SIZE];

	data_type_t type_pluie;
	uint8_t pluie[LPP_ANALOG_INPUT_SIZE];

	data_type_t type_vitesse_vent;
	uint8_t vitesse_vent[LPP_ANALOG_INPUT_SIZE];

	data_type_t type_humidite_air;
	uint8_t humidite_air[LPP_RELATIVE_HUMIDITY_SIZE];

	data_type_t type_pression;
	uint8_t pression[LPP_BAROMETRIC_PRESSURE_SIZE];

} data_info_t;

static data_info_t trame_cayenne;

static void set_1Byte(uint8_t* data_info, uint8_t nombre);
static void set_2Bytes(uint8_t* data_info, uint16_t nombre);

void init_trame_cayenne(void){

	uint8_t index = 0x01;

	trame_cayenne.type_temperature_air.numero = index++;
	trame_cayenne.type_temperature_air.type = LPP_TEMPERATURE;

	trame_cayenne.type_temperature_sonde.numero = index++;
	trame_cayenne.type_temperature_sonde.type = LPP_TEMPERATURE;

	trame_cayenne.type_humidite_sonde.numero = index++;
	trame_cayenne.type_humidite_sonde.type = LPP_RELATIVE_HUMIDITY;

	trame_cayenne.type_luminosite.numero = index++;
	trame_cayenne.type_luminosite.type = LPP_LUMINOSITY;

	trame_cayenne.type_pluie.numero = index++;
	trame_cayenne.type_pluie.type = LPP_ANALOG_INPUT;

	trame_cayenne.type_sens_vent.numero = index++;
	trame_cayenne.type_sens_vent.type = LPP_ANALOG_INPUT;

	trame_cayenne.type_vitesse_vent.numero = index++;
	trame_cayenne.type_vitesse_vent.type = LPP_ANALOG_INPUT;

	trame_cayenne.type_humidite_air.numero = index++;
	trame_cayenne.type_humidite_air.type = LPP_RELATIVE_HUMIDITY;

	trame_cayenne.type_pression.numero = index++;
	trame_cayenne.type_pression.type = LPP_BAROMETRIC_PRESSURE;

}

static void set_1Byte(uint8_t* data_info, uint8_t nombre){
	data_info[0] = nombre;
}

static void set_2Bytes(uint8_t* data_info, uint16_t nombre){
	data_info[0] = (uint8_t)(nombre >> 8);
	data_info[1] = (uint8_t)(nombre);
}

void set_temperature_air(int16_t temperature){
	set_2Bytes(trame_cayenne.temperature_air, temperature);
}

void set_temperature_sonde(int16_t temperature){
	set_2Bytes(trame_cayenne.temperature_sonde, temperature);
}

void set_humidite_sonde(uint8_t humidite){
	set_1Byte(trame_cayenne.humidite_sonde, humidite);
}

void set_valeur_pluie(uint16_t analog){
	set_2Bytes(trame_cayenne.pluie, analog);
}

void set_valeur_sens_vent(uint16_t analog){
	set_2Bytes(trame_cayenne.sens_vent, analog);
}

void set_valeur_vitesse_vent(uint16_t analog){
	set_2Bytes(trame_cayenne.vitesse_vent, analog);
}

void set_luminosite(uint16_t luminosite){
	set_2Bytes(trame_cayenne.luminosite, luminosite);
}

void set_humidite_air(uint8_t humidite){
	set_1Byte(trame_cayenne.humidite_air, humidite);
}

void set_pression(uint16_t pression){
	set_2Bytes(trame_cayenne.pression, pression);
}

uint8_t* get_trame_cayenne(void){
	return (uint8_t*)(&trame_cayenne);
}
