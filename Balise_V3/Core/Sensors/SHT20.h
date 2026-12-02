#ifndef __SHT20_H
#define __SHT20_H

#include "stm32wlxx.h"

void  init_SHT20();

void  SHT20_setResolution(uint8_t resBits);

uint8_t SHT20_readHumidity(void);
int16_t SHT20_readTemperature(void);



#endif /* __SHT20_H */
