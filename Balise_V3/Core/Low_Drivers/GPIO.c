/*
 * GPIO.c
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#include "GPIO.h"

static void init_GPIO_clocks(void);

void init_GPIO(port_gpio_t port, uint32_t mode, uint32_t fonction, uint32_t pull, uint32_t speed){

	init_GPIO_clocks();

	GPIO_InitTypeDef GPIO_InitStruct = {0};

	GPIO_InitStruct.Pin = port.numero;
	GPIO_InitStruct.Mode = mode;
	GPIO_InitStruct.Pull = pull;
	GPIO_InitStruct.Speed = speed;
	GPIO_InitStruct.Alternate = fonction;

	HAL_GPIO_Init(port.lettre, &GPIO_InitStruct);

}

static void init_GPIO_clocks(void){

	static bool_e init_clock_nok = TRUE;

	if(init_clock_nok){

		// Les clocks :
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		__HAL_RCC_GPIOC_CLK_ENABLE();
		__HAL_RCC_GPIOH_CLK_ENABLE();

	}

}

void init_GPIO_simple(port_gpio_t port, uint32_t mode){
	init_GPIO(port, mode, 0, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
}

void init_GPIO_alt_simple(port_gpio_t port, uint32_t mode, uint32_t fonction){
	init_GPIO(port, mode, fonction, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
}

void GPIO_high(port_gpio_t port){
	HAL_GPIO_WritePin(port.lettre, port.numero, SET);
}

void GPIO_low(port_gpio_t port){
	HAL_GPIO_WritePin(port.lettre, port.numero, RESET);
}

void GPIO_set_state(port_gpio_t port, bool_e state){
	HAL_GPIO_WritePin(port.lettre, port.numero, state);
}

bool_e GPIO_read_state(port_gpio_t port){
	return HAL_GPIO_ReadPin(port.lettre, port.numero);
}

