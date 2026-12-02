/*
 * ihm.h
 *
 *  Created on: Apr 12, 2021
 *      Author: vince
 */


#ifndef IHM_OLED_IHM_H_
#define IHM_OLED_IHM_H_
//#include "menus.h"
typedef enum {RIEN, GPS_,BME280, BH1750, SHT20, RF} capteur;
extern capteur capteur_teste;

void init_IHM(void);
void init_menus();
void entree_prec(void);
void entree_suivante(void);

#endif /* IHM_OLED_IHM_H_ */
