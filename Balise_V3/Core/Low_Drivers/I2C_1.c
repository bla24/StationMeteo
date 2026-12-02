/*
 * I2C_1.c
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#include "gestion_erreur_end.h"
#include "GPIO.h"
#include "I2C_1.h"
#include "peripheriques.h"
#include "types.h"

#if defined(I2C_1_USE)
	#define I2C_INSTANCE		I2C1
#endif

#define ALTERNATE_FONCT_I2C 	GPIO_AF4_I2C1
#define ADRESSE_MODE			I2C_ADDRESSINGMODE_7BIT
#define MAX_TIME_OUT_I2C		250

static I2C_HandleTypeDef i2c_inst;

void init_I2C(void){

	static bool_e i2c_initialiser = FALSE;

	if(!i2c_initialiser){

		bool_e init_nok = FALSE;
		i2c_initialiser = TRUE;

		i2c_inst.Instance = I2C_INSTANCE;
		i2c_inst.Init.Timing = 0x00000E14;

		i2c_inst.Init.OwnAddress1 = 0;
		i2c_inst.Init.AddressingMode = ADRESSE_MODE;
		i2c_inst.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;

		i2c_inst.Init.OwnAddress2 = 0;
		i2c_inst.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
		i2c_inst.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
		i2c_inst.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

		init_nok |= HAL_I2C_Init(&i2c_inst);

		init_nok |= HAL_I2CEx_ConfigAnalogFilter(&i2c_inst, I2C_ANALOGFILTER_ENABLE);

		init_nok |= HAL_I2CEx_ConfigDigitalFilter(&i2c_inst, 0);

		if (init_nok){
			erreur_instance("Initialisation de l'instance du I2C");
		}

	}

}

extern void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle){

	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

		PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I2C1;
		PeriphClkInitStruct.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
		if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK){
			erreur_instance("Initialisation de l'arbre des clocks.");
		}

	__HAL_RCC_I2C1_CLK_ENABLE();

	init_GPIO(I2C_SDA, GPIO_MODE_AF_OD, ALTERNATE_FONCT_I2C, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
	init_GPIO(I2C_SCL, GPIO_MODE_AF_OD, ALTERNATE_FONCT_I2C, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);

}

etat_i2c_e i2c_write_byte(uint8_t address, uint8_t data){
	return (etat_i2c_e)HAL_I2C_Master_Transmit(&i2c_inst, address, &data, 1, MAX_TIME_OUT_I2C);
}

etat_i2c_e i2c_write_block(uint8_t address, uint8_t* data, uint16_t count){
	return (etat_i2c_e)HAL_I2C_Master_Transmit(&i2c_inst, address, data, count, MAX_TIME_OUT_I2C);
}

etat_i2c_e i2c_read_byte(uint8_t address, uint8_t* data){
	return (etat_i2c_e)HAL_I2C_Master_Receive(&i2c_inst, address, data, 1, MAX_TIME_OUT_I2C);
}

etat_i2c_e i2c_read_block(uint8_t address, uint8_t* data, uint16_t count){
	return (etat_i2c_e)HAL_I2C_Master_Receive(&i2c_inst, address, data, count, MAX_TIME_OUT_I2C);
}

// TODO devise connecte ...
