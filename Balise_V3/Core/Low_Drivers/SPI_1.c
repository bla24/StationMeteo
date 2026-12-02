/*
 * SPI_1.c
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#include "gestion_erreur_end.h"
#include "GPIO.h"
#include "peripheriques.h"
#include "SPI_1.h"
#include "types.h"

#if defined(SPI_1_USE)
	#define ALTERNATE_FONCT		GPIO_AF5_SPI1
	#define INSTANCE_SPI		SPI1
	#define CLK_SPI_ENABLE		__HAL_RCC_SPI1_CLK_ENABLE
#elif defined(SPI_2_USE)
	#define ALTERNATE_FONCT		GPIO_AF5_SPI2
	#define INSTANCE_SPI		SPI2
	#define CLK_SPI_ENABLE		__HAL_RCC_SPI2_CLK_ENABLE
#else
	#warning "Aucun spi selectionné."
#endif

#define SPI_BAUDRATE_PRE		SPI_BAUDRATEPRESCALER_4
#define DATA_SIZE				SPI_DATASIZE_8BIT
#define TIME_OUT				1024

static void init_interface_spi(void);
static void init_ports_select(void);
static void init_ports_select(void);

static SPI_HandleTypeDef spi_inst;

void init_SPI(void){
	static bool_e init_ok = FALSE;
	if(!init_ok){
		init_interface_spi();
		init_ports_select();
		init_ok = TRUE;
	}
}

static void init_interface_spi(void){

	spi_inst.Instance = INSTANCE_SPI;
	spi_inst.Init.Mode = SPI_MODE_MASTER;
	spi_inst.Init.BaudRatePrescaler = SPI_BAUDRATE_PRE;
	spi_inst.Init.Direction = SPI_DIRECTION_2LINES;
	spi_inst.Init.DataSize = DATA_SIZE;
	spi_inst.Init.FirstBit = SPI_FIRSTBIT_MSB;
	spi_inst.Init.TIMode = SPI_TIMODE_DISABLE;

	spi_inst.Init.CLKPolarity = SPI_POLARITY_HIGH;
	spi_inst.Init.CLKPhase = SPI_PHASE_2EDGE;

	spi_inst.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	spi_inst.Init.CRCPolynomial = 7;
	spi_inst.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;

	spi_inst.Init.NSS = SPI_NSS_SOFT;
	spi_inst.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;

	if (HAL_SPI_Init(&spi_inst) != HAL_OK){
		erreur_instance("Initialisation de l'instance du SPI");
	}

}

extern void HAL_SPI_MspInit(SPI_HandleTypeDef* spiHandle) {

	CLK_SPI_ENABLE();

	init_GPIO(SPI_MISO, GPIO_MODE_AF_PP, ALTERNATE_FONCT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
	init_GPIO(SPI_MOSI, GPIO_MODE_AF_PP, ALTERNATE_FONCT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);
	init_GPIO(SPI_CLK, GPIO_MODE_AF_PP, ALTERNATE_FONCT, GPIO_NOPULL, GPIO_SPEED_FREQ_HIGH);

}

static void init_ports_select(void){
	init_GPIO_simple(SC_ECRAN, GPIO_MODE_OUTPUT_PP);
	init_GPIO_simple(SC_THERMO_BARO_HYDRO, GPIO_MODE_OUTPUT_PP);
}

void spi_select(spi_peripherique_e spi_peripherique, bool_e active){
	switch(spi_peripherique){
		case ECRAN :
			GPIO_set_state(SC_ECRAN, !active);
			break;
		case THERMO_BARO_HYDRO :
			GPIO_set_state(SC_THERMO_BARO_HYDRO, !active);
			break;
	}
}

void spi_send_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes, uint8_t taille){
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, TRUE);
	HAL_SPI_Transmit(&spi_inst, bytes, taille, TIME_OUT);
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, FALSE);
}

void spi_read_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes, uint8_t taille){
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, TRUE);
	HAL_SPI_Receive(&spi_inst, bytes, taille, TIME_OUT);
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, FALSE);
}

void spi_send_read_bytes(spi_peripherique_e spi_peripherique, uint8_t* bytes_in, uint8_t* bytes_out, uint8_t taille){
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, TRUE);
	HAL_SPI_TransmitReceive(&spi_inst, bytes_in, bytes_out, taille, TIME_OUT);
	while( spi_inst.State == HAL_SPI_STATE_BUSY );
	spi_select(spi_peripherique, FALSE);
}
