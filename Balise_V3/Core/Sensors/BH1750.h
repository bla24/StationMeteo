/*
 * bh1750fvi.h
 *
 *  Created on: 24 nov. 2016
 *      Author: C�cile Lebrun
 */

#ifndef SENSORS_BH1750_H_
#define SENSORS_BH1750_H_

#include "types.h"
#include "stm32wlxx.h"

//Modes de mesure
#define BH1750FVI_CON_H1	0x10	//Mesure continue, haute r�solution (1 lx)
#define BH1750FVI_CON_H2	0x11	//Mesure continue, haute r�solution (0.5 lx)
#define BH1750FVI_CON_L		0x13	//Mesure continue, basse r�solution (4 lx)
#define BH1750FVI_OT_H1		0x20
#define BH1750FVI_OT_H2		0x21
#define BH1750FVI_OT_L		0x23	//Une seule mesure, basse r�solution (4 lx)

void BH1750FVI_demo(void);

void BH1750FVI_init(void);
void BH1750FVI_powerOn(void);
void BH1750FVI_powerDown(void);
void BH1750FVI_reset(void);
void BH1750FVI_measureMode(uint8_t mode);
uint16_t BH1750FVI_readLuminosity();

#endif /* SENSORS_BH1750_H_ */
