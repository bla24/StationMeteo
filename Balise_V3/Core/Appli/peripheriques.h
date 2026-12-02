/*
 * peripheriques.h
 *
 *  Created on: Apr 8, 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_PERIPHERIQUES_H_
#define LOW_DRIVERS_PERIPHERIQUES_H_

#include "GPIO.h"
#include "uart.h"
#include "compteur.h"
#include "adc.h"

/* ----------------------- Le choix de la carte -------------------- */

#define USE_NUCLEO				0
#define USE_BALISE_AGRIWEA		1

#if USE_NUCLEO && USE_BALISE_AGRIWEA
	#error "Il est impossible d'utiliser la nucleo et la balise en même temps !"
#elif !(USE_NUCLEO || USE_BALISE_AGRIWEA)
	#error "Il faut selectionner une carte !"
#endif

/* ------------------------------------------------------------------ */

/********************** RF - ADRESSE ***********************/

#define BALISE_1				0

#if BALISE_1
	#define EUI_BALISE			{ 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x07 }
#else
	#define EUI_BALISE			{ 0x18, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x07 }
#endif

#define EUI_PASSERELLE			{ 0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x04, 0x2C, 0x2E }//{ 0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x04, 0x3A, 0x13 }//
#define APP_CLEF				D3,BD,A5,37,5E,27,9B,65,4B,F8,31,C5,4A,FF,41,D7
#define PORT_COM_RF				2


/*************************	SPI	 ***************************/

// Le spi utilisé :
#define SPI_1_USE

// Les ports du spi :
#define SPI_MISO				(port_gpio_t){GPIOA, GPIO_PIN_6}
#define SPI_MOSI				(port_gpio_t){GPIOA, GPIO_PIN_7}
#define SPI_CLK					(port_gpio_t){GPIOA, GPIO_PIN_5}

// Les ports select :
#define SC_ECRAN				(port_gpio_t){GPIOB, GPIO_PIN_8}
#define SC_THERMO_BARO_HYDRO	(port_gpio_t){GPIOA, GPIO_PIN_8}

// Les broches de controle de l'ecran :
#define RST_ECRAN				(port_gpio_t){GPIOA, GPIO_PIN_15}
#define CMD_DATA_ECRAN			(port_gpio_t){GPIOA, GPIO_PIN_4}


/*************************	I2C	 ***************************/

// Le spi utilisé :
#define I2C_1_USE

// Les ports du spi :
#define I2C_SDA					(port_gpio_t){GPIOB, GPIO_PIN_7}
#define I2C_SCL					(port_gpio_t){GPIOB, GPIO_PIN_6}

// Les adresses :
#define ADRESSE_CAPTEUR_LUMIERE	0x23
#define ADRESSE_SONDE_HUMIDITE	0x40


/*************************	UART  ***************************/

#define UART_PC					UART2_ID	// Note : l'UART_PC definit la sortie printf.
#define BAUDRATE_UART_PC		115200

#define UART_GPS				UART1_ID
#define BAUDRATE_UART_GPS		9600


/***********************  SWITCH_RF  *************************/

#if USE_BALISE_AGRIWEA

#define SWITCH_RF				(port_gpio_t){GPIOH, GPIO_PIN_3}

#elif USE_NUCLEO

#define SWITCH_RF				(port_gpio_t){GPIOC, GPIO_PIN_5}  // CTRL2
#define SWITCH_RF_CTRL1			(port_gpio_t){GPIOC, GPIO_PIN_4}
#define SWITCH_RF_CTRL3			(port_gpio_t){GPIOC, GPIO_PIN_3}

#endif


/***********************  LED 1 & 2  *************************/

#if USE_BALISE_AGRIWEA

#define PORT_LED_VERTE			(port_gpio_t){GPIOC, GPIO_PIN_13}
#define PORT_LED_ROUGE			(port_gpio_t){GPIOB, GPIO_PIN_12}

#elif USE_NUCLEO

#define PORT_LED_ROUGE			(port_gpio_t){GPIOB, GPIO_PIN_11}
#define PORT_LED_VERTE			(port_gpio_t){GPIOB, GPIO_PIN_15}

#endif


/*****************  Rotary Encoder (timer 2)  *****************/

#define BOUTON_OK				(port_gpio_t){GPIOB, GPIO_PIN_4}
#define ENCODEUR_A				(port_gpio_t){GPIOA, GPIO_PIN_0}
#define ENCODEUR_B				(port_gpio_t){GPIOA, GPIO_PIN_1}


/***************************  ADC  ***************************/

#define PORT_ADC_0				(port_gpio_t){GPIOA, GPIO_PIN_11}
#define PORT_ADC_1				(port_gpio_t){GPIOB, GPIO_PIN_2}

#define ADC_BATTERIE			ADC_1
#define ADC_GIROUETTE			ADC_0


/****************** Anemometre / Pluviometre *****************/

#define COMPTEUR_ANEMO			COMPTEUR_L3
#define COMPTEUR_PLUVIO			COMPTEUR_L1


#endif /* LOW_DRIVERS_PERIPHERIQUES_H_ */
