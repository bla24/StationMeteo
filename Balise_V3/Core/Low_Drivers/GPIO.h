/*
 * GPIO.h
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_GPIO_H_
#define LOW_DRIVERS_GPIO_H_

#include "stm32wlxx.h"
#include "types.h"

typedef struct _PORT_GPIO {
	GPIO_TypeDef* lettre;
	uint32_t numero;
} port_gpio_t;

void init_GPIO(port_gpio_t port, uint32_t mode, uint32_t fonction, uint32_t pull, uint32_t speed);
void init_GPIO_simple(port_gpio_t port, uint32_t mode);
void init_GPIO_alt_simple(port_gpio_t port, uint32_t mode, uint32_t fonction);

void GPIO_high(port_gpio_t port);
void GPIO_low(port_gpio_t port);
void GPIO_set_state(port_gpio_t port, bool_e state);

bool_e GPIO_read_state(port_gpio_t port);

#endif /* LOW_DRIVERS_GPIO_H_ */
