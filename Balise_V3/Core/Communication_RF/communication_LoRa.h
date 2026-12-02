/*
 * communication_LoRa.h
 *
 *  Created on: 29 avr. 2021
 *      Author: nicol
 */

#ifndef APPLI_COMMUNICATION_LORA_H_
#define APPLI_COMMUNICATION_LORA_H_

#include "types.h"
#include "types_trames_cayenne.h"



void init_com_LoRa(void);
void process_com_LoRa(void);

void start_com_RF(void);
void stop_com_RF(void);

bool_e is_join_passerrelle(void);

bool_e is_time_to_send(void);
bool_e send_data_LoRa(uint8_t* trame);

#endif /* APPLI_COMMUNICATION_LORA_H_ */
