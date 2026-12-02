/*
 * types.h
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#ifndef SRC_TYPES_H_
#define SRC_TYPES_H_

#include "stm32wlxx.h"

typedef enum {
	FALSE = 0,
	TRUE
} bool_e;

typedef enum _POSITION_DEMANDE_GPIO {
	GPIO_LED = 0,
	GPIO_SWITCH_RF_DIR,
	GPIO_SWITCH_RF_POWER
} d_gpio_e;

typedef struct _DEMANDE_GPIO_TEMPLATE {
	uint8_t numero_gpio:6;
	uint8_t etat_gpio:1;
	uint8_t validation:1;
} template_demande_gpio;

typedef enum _STATUS_CPU {
	INITIALISATION_EN_COURS = 0x00,
	IN_IDLE,
	WAIT_DATA_TO_SEND,
	WORKING,
	ERREUR_INCONUE = 0x80,
	ERREUR_INITALISATION // TODO Preciser les erreurs ...
} status_cpu_e;

typedef struct _LISTE_CPU {
	uint8_t cpu_1;
	uint8_t cpu_2;
} liste_cpu_t;

typedef struct {
	int16_t Integer;   /*!< Integer part of float number. */
	uint16_t Decimal;  /*!< Decimal part of float number, in integer format. */
} Float_t;

#define MASQUE_ERREUR	0x80

#define DEBUG_RF		0

#endif /* SRC_TYPES_H_ */
