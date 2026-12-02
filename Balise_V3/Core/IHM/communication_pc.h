/*
 * communication_pc.h
 *
 *  Created on: Apr 23, 2021
 *      Author: nicol
 */

#ifndef IHM_COMMUNICATION_PC_H_
#define IHM_COMMUNICATION_PC_H_

#include "types.h"
#include "stm32wlxx.h"
#include <stdio.h>

typedef void(*fonction_process_commandes)(char* buffer, void* parametre);

void init_communication_pc(void);

void process_communication_pc(fonction_process_commandes fonction_traitement, void* parametre);

bool_e contient(char* buffer, char* mot, uint8_t* index);

uint16_t get_nombre(char* buffer, uint8_t* index);

#endif /* IHM_COMMUNICATION_PC_H_ */
