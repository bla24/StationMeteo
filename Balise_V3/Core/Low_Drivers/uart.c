/**
 * Uart.c
 *
 *
 *  Created on: 9 sept. 2013
 *  Modified : 9 mars 2016 -> add interrupt support & comments.
 *      Author: tbouvier, spoiraud
 *
 */

#include "stm32wlxx_hal.h"
#include "uart.h"
#include "gpio.h"
#include "types.h"
#include "stdio.h"
#include <string.h>

#include "gestion_erreur_end.h"

/*
 * Ce module logiciel permet l'utilisation des p�riph�riques USART (Universal Synchronous/Asynchronous Receiver Transmitter)
 *
 * 	Un module UART permet d'envoyer des donn�es (i.e. des octets) sur une "liaison s�rie", c'est � dire sur un fil.
 * 	Les octets ainsi envoy�s sont d�coup�s en bits. Chaque bit est envoy� pendant une p�riode fix�e.
 *
 * 	Selon l'UART choisi, les broches correspondantes sont initialis�es et r�serv� pour cet usage :
 * 		(des 'defines' permettent pour chaque USART de choisir de remapper ou non les ports Rx et Tx)
 * 	USART1 : Rx=PA10 et Tx=PA9 		ou avec remap : Rx=PB7 et Tx=PB6
 * 	USART2 : Rx=PA3 et Tx=PA2 		ou avec remap : Rx=PD6 et Tx=PD5
 * 	USART3 : Rx=PB11 et Tx=PB10 	ou avec remap : Rx=PD9 et Tx=PD8
 *
 * 	On parle de liaison s�rie asynchrone lorsqu'aucune horloge n'accompagne la donn�e pour indiquer � celui qui la re�oit l'instant o� le bit est transmis.
 * 	Dans ces conditions, il faut imp�rativement que le r�cepteur s�che � quelle vitesse pr�cise les donn�es sont transmises.
 * 	Il "prend alors en photo" chaque bit, et reconstitue les octets.
 *
 * 	Au repos, la tension de la liaison s�rie est � l'�tat logique '1'.
 * 	Pour chaque octets (8 bits) � envoyer, l'UART envoie en fait 10 bits :
 * 		1 bit de start (toujours � 0), 8 bits de donn�es, 1 bit de stop (toujours � 1).
 * 	Ce passage par 0 avant l'envoi des donn�es permet au r�cepteur de comprendre que l'on va transmettre un octet.
 * 		(sinon il ne saurait d�tecter le d�but d'un octet commencant par le bit '1' !)
 *
 * 	Voici un exemple d'utilisation de ce module logiciel.
 *
 * 	si on souhaite initialiser l'UART1, � une vitesse de 115200 bits par seconde, puis envoyer et recevoir des donn�es sur cette liaison.
 *  Un exemple est �galement disponible dans la fonction UART_test()
 *
 * 	1-> Appeler la fonction UART_init(UART1_ID, 115200);
 * 	2-> Pour envoyer un octet 'A' sur l'UART1 : UART_putc(UART1_ID, 'A');
 * 	3-> Pour recevoir les octets qui auraient �t� re�us par l'UART1 :
 * 			if(UART_data_ready(UART1_ID))
 * 			{
 * 				uint8_t c;
 * 				c = UART_get_next_byte(UART1_ID);
 * 				//On peut faire ce qu'on souhaite avec l'octet c r�cup�r�.
 * 			}
 * 		Les octets re�us par les p�riph�riques UART initialis�s sont trait�s dans une routine d'interruption, puis m�moris�s dans un tableau (que l'on nomme un buffer),
 * 		jusqu'� l'appel � la fonction UART_get_next_byte().
 * 		Ce tableau peut m�moriser 128 octets. (BUFFER_RX_SIZE)
 * 		Cette m�thode permet au processeur de ne pas louper des donn�es arrivant sur ce p�riph�rique pendant qu'il est occup� � autre chose dans le programme.
 * 		Il est simplement interrompu tr�s bri�vement pour conserver l'octet re�u, et remettre � plus tard son traitement.
 *
 * 	4-> Il est �galement possible de profiter de la richesse propos�e par la fonction printf...
 * 		qui permet d'envoyer un texte 'variable', constitu� avec une chaine de format et des param�tres.
 * 			Pour cela :
 * 			Appelez au moins une fois, lors de l'initialisation, la fonction
 * 				SYS_set_std_usart(UART1_ID, UART1_ID, UART1_ID);   //indique qu'il faut utiliser l'UART1 pour sortir les donn�es du printf.
 * 			Puis :
 * 				uint32_t millivolt = 3245;	//une fa�on �l�guante d'exprimer le nombre 3,245 Volts
 * 				printf("Bonjour le monde, voici un joli nombre � virgule : %d,%03d V\n", millivolt/1000, millivolt%1000);
 *
 */

//Les buffers de r�ception accumulent les donn�es re�ues, dans la limite de leur taille.
//Les emplacement occup�s par les octets re�us sont lib�r�s d�s qu'on les consulte.
#define BUFFER_RX_SIZE	128

static UART_HandleTypeDef UART_HandleStructure[UART_ID_NB];	//Ce tableau contient les structures qui sont utilis�es pour piloter chaque UART avec la librairie HAL.
static const USART_TypeDef * instance_array[UART_ID_NB] = {USART1, USART2};
static const IRQn_Type nvic_irq_array[UART_ID_NB] = {USART1_IRQn, USART2_IRQn};

//Buffers
static uint8_t buffer_rx[UART_ID_NB][BUFFER_RX_SIZE];
static uint8_t buffer_rx_write_index[UART_ID_NB] = {0};
static uint32_t buffer_rx_read_index[UART_ID_NB] = {0};
static volatile bool_e buffer_rx_data_ready[UART_ID_NB];
static volatile bool_e uart_initialized[UART_ID_NB] = {FALSE};

/**
 * @brief	Initialise l'USARTx - 8N1 - vitesse des bits (baudrate) indiqu� en param�tre
 * @func	void UART_init(uint8_t uart_id, uart_interrupt_mode_e mode)
 * @param	uart_id est le num�ro de l'UART concern� :
 * 				UART1_ID
 * 				UART2_ID
 * 				UART3_ID
 * @param	baudrate indique la vitesse en baud/sec
 * 				115200	vitesse propos�e par d�faut
 * 				9600	vitesse couramment utilis�e
 * 				19200	...
 * @post	Cette fonction initialise les broches suivante selon l'USART choisit en parametre :
 * 				USART1 : Rx=PA10 et Tx=PA9 		ou avec remap : Rx=PB7 et Tx=PB6
 * 				USART2 : Rx=PA3 et Tx=PA2 		ou avec remap : Rx=PD6 et Tx=PD5
 * 				USART3 : Rx=PB11 et Tx=PB10 	ou avec remap : Rx=PD9 et Tx=PD8
 * 				La gestion des envois et reception se fait en interruption.
 *
 */
void UART_init(uart_id_e uart_id, uint32_t baudrate)
{
	//assert(baudrate > 1000);
	//assert(uart_id < UART_ID_NB);

	buffer_rx_read_index[uart_id] = 0;
	buffer_rx_write_index[uart_id] = 0;
	buffer_rx_data_ready[uart_id] = FALSE;
	/* USARTx configured as follow:
		- Word Length = 8 Bits
		- One Stop Bit
		- No parity
		- Hardware flow control disabled (RTS and CTS signals)
		- Receive and transmit enabled
		- OverSampling: enable
	*/
	UART_HandleStructure[uart_id].Instance = (USART_TypeDef*)instance_array[uart_id];
	UART_HandleStructure[uart_id].Init.BaudRate = baudrate;
	UART_HandleStructure[uart_id].Init.WordLength = UART_WORDLENGTH_8B;//
	UART_HandleStructure[uart_id].Init.StopBits = UART_STOPBITS_1;//
	UART_HandleStructure[uart_id].Init.Parity = UART_PARITY_NONE;//
	UART_HandleStructure[uart_id].Init.HwFlowCtl = UART_HWCONTROL_NONE;//
	UART_HandleStructure[uart_id].Init.Mode = UART_MODE_TX_RX;//
	UART_HandleStructure[uart_id].Init.OverSampling = UART_OVERSAMPLING_16;//

	/*On applique les parametres d'initialisation ci-dessus */
	HAL_UART_Init(&UART_HandleStructure[uart_id]);

	/*Activation de l'UART */
	__HAL_UART_ENABLE(&UART_HandleStructure[uart_id]);

	// On fixe les priorit�s des interruptions de l'usart PreemptionPriority = 0, SubPriority = 1 et on autorise les interruptions
	HAL_NVIC_SetPriority(nvic_irq_array[uart_id] , 1, 1);
	HAL_NVIC_EnableIRQ(nvic_irq_array[uart_id]);
	HAL_UART_Receive_IT(&UART_HandleStructure[uart_id],&buffer_rx[uart_id][buffer_rx_write_index[uart_id]],1);	//Activation de la r�ception d'un caract�re

	//Config LibC: no buffering
	setvbuf(stdout, NULL, _IONBF, 0 );
	setvbuf(stderr, NULL, _IONBF, 0 );
	setvbuf(stdin, NULL, _IONBF, 0 );

	uart_initialized[uart_id] = TRUE;
}


/*
 * @brief	D�initialise l'USARTx
 * @param	uart_id est le num�ro de l'UART concern� :	UART1_ID, UART2_ID, UART3_ID
 */
void UART_DeInit(uart_id_e uart_id)
{
	assert(uart_id < UART_ID_NB);
	HAL_UART_DeInit(&UART_HandleStructure[uart_id]);
	uart_initialized[uart_id] = FALSE;
}

/*
 * @brief	Fonction permettant de savoir si le buffer de l'UART demand� est vide ou non.
 * @ret		Retourne VRAI si un ou des caract�res sont disponibles dans le buffer.
 * @ret		Retourne FAUX si aucun caract�re n'est disponible dans le buffer (le buffer est vide)
 * @param	uart_id est le num�ro de l'UART concern� :	UART1_ID, UART2_ID, UART3_ID
 */
bool_e UART_data_ready(uart_id_e uart_id)
{
	//assert(uart_id < UART_ID_NB);
	return buffer_rx_data_ready[uart_id];
}

/*
 * @brief	Fonction permettant de r�cup�rer le prochain caract�re re�u dans le buffer.
 * @ret 	Retourne le prochain caract�re re�u. Ou 0 si rien n'a �t� re�u.
 * @post 	Le caract�re renvoy� par cette fonction ne sera plus renvoy�.
 */
uint8_t UART_get_next_byte(uart_id_e uart_id)
{
	uint8_t ret;
	//assert(uart_id < UART_ID_NB);

	if(!buffer_rx_data_ready[uart_id])	//N'est jamais sens� se produire si l'utilisateur v�rifie que UART_data_ready() avant d'appeler UART_get_next_byte()
		return 0;

	ret =  buffer_rx[uart_id][buffer_rx_read_index[uart_id]];
	buffer_rx_read_index[uart_id] = (buffer_rx_read_index[uart_id] + 1) % BUFFER_RX_SIZE;

	//Section critique durant laquelle on d�sactive les interruptions... pour �viter une mauvaise pr�emption.
	NVIC_DisableIRQ(nvic_irq_array[uart_id]);
	if (buffer_rx_write_index[uart_id] == buffer_rx_read_index[uart_id])
		buffer_rx_data_ready[uart_id] = FALSE;
	NVIC_EnableIRQ(nvic_irq_array[uart_id]);
	return ret;
}


/**
 * @func 	char UART_getc(uart_id_e uart_id))
 * @brief	Fonction NON blocante qui retourne le dernier caractere re�u sur l'USARTx. Ou 0 si pas de caractere re�u.
 * @param	UART_Handle : UART_Handle.Instance = USART1, USART2 ou USART6
 * @post	Si le caractere re�u est 0, il n'est pas possible de faire la difference avec le cas o� aucun caractere n'est re�u.
 * @ret		Le caractere re�u, sur 8 bits.
 */
uint8_t UART_getc(uart_id_e uart_id)
{
	return UART_get_next_byte(uart_id);
}

/**
 * @func 	char UART_getc_blocking(uart_id_e uart_id, uint32_t timeout))
 * @brief	Fonction blocante !! qui retourne le dernier caractere re�u sur l'USARTx. Ou 0 si pas de caractere re�u au del� du timeout
 * @param	UART_Handle : UART_Handle.Instance = USART1, USART2 ou USART6
 * @param	timeout au del� duquel on abandonne le blocage, sauf si timeout vaut 0 (attente infinie)
 * @post	Si le caractere re�u est 0, il n'est pas possible de faire la difference avec le cas o� aucun caractere n'est re�u.
 * @ret		Le caractere re�u, sur 8 bits.
 */
uint8_t UART_getc_blocking(uart_id_e uart_id, uint32_t timeout)
{
	uint32_t initial = HAL_GetTick();
	uint8_t c = 0;
	do
	{
		if(UART_data_ready(uart_id))
		{
			c = UART_get_next_byte(uart_id);
			break;
		}
	}while(timeout==0 || HAL_GetTick() - initial < timeout);
	return c;
}


/*
 * @func
 * @brief	Lit "len" caract�res re�us, s'ils existent...
 * @post	Fonction non blocante : s'il n'y a plus de caract�re re�u, cette fonction renvoit la main
 * @ret		Le nombre de caract�res lus.
 */
uint32_t UART_gets(uart_id_e uart_id, uint8_t * datas, uint32_t len)
{
	uint32_t i;
	for(i=0; i<len ; i++)
	{
		if(UART_data_ready(uart_id))
			datas[i] = UART_get_next_byte(uart_id);
		else
			break;
	}
	return i;
}

/**
 * @func 	uint32_t UART_gets_blocking(uart_id_e uart_id, uint8_t * datas, uint32_t len, uint32_t timeout)
 * @brief	Fonction blocante !! qui retourne "len" caracteres re�us sur l'USARTx
 * @param	les caract�res re�us sont rang�s dans le buffer datas.
 * @param	UART_Handle : UART_Handle.Instance = USART1, USART2 ou USART6
 * @param	timeout au del� duquel on abandonne le blocage, sauf si timeout vaut 0 (attente infinie)
 * @ret		Le nombre de caracteres re�us
 */
uint32_t UART_gets_blocking(uart_id_e uart_id, uint8_t * datas, uint32_t len, uint32_t timeout)
{
	uint32_t i;
	uint32_t initial = HAL_GetTick();
	for(i=0; i<len ; i++)
	{
		if(UART_data_ready(uart_id))
			datas[i] = UART_get_next_byte(uart_id);
		else
		{
			while(!UART_data_ready(uart_id) || timeout==0 || (HAL_GetTick() - initial < timeout));
		}
	}
	return i;
}

/**
 * @brief	Envoi un caractere sur l'USARTx. Fonction BLOCANTE si un caractere est deja en cours d'envoi.
 * @func 	void UART_putc(UART_HandleTypeDef * UART_Handle, char c)
 * @param	c : le caractere a envoyer
 * @param	USARTx : USART1, USART2 ou USART6
 */
void UART_putc(uart_id_e uart_id, uint8_t c)
{
	HAL_StatusTypeDef state;
	//assert(uart_id < UART_ID_NB);
	if(uart_initialized[uart_id])
	{
		do
		{
			NVIC_DisableIRQ(nvic_irq_array[uart_id]);
			state = HAL_UART_Transmit(&UART_HandleStructure[uart_id], &c, 1, 100);
			NVIC_EnableIRQ(nvic_irq_array[uart_id]);
		}while(state == HAL_BUSY);
	}
}

/**
 * @brief	Envoi une chaine de caractere sur l'USARTx. Fonction BLOCANTE si un caractere est deja en cours d'envoi.
 * @func 	void UART_putc(UART_HandleTypeDef * UART_Handle, char c)
 * @param	str : la chaine de caract�re � envoyer
 * @param	USARTx : USART1, USART2 ou USART6
 */
void UART_puts(uart_id_e uart_id, uint8_t * str, uint32_t len)
{
	HAL_StatusTypeDef state;
	HAL_UART_StateTypeDef uart_state;
	assert(uart_id < UART_ID_NB);
	if(uart_initialized[uart_id])
	{
		if(!len)
			len = strlen((char*)str);
		do
		{
			NVIC_DisableIRQ(nvic_irq_array[uart_id]);
			state = HAL_UART_Transmit_IT(&UART_HandleStructure[uart_id], str, (uint16_t)len);
			NVIC_EnableIRQ(nvic_irq_array[uart_id]);
		}while(state == HAL_BUSY);

		do{
			uart_state = HAL_UART_GetState(&UART_HandleStructure[uart_id]);
		}while(uart_state == HAL_UART_STATE_BUSY_TX || uart_state == HAL_UART_STATE_BUSY_TX_RX);	//Blocant.
	}
}
/*
 * @brief Fonction blocante qui pr�sente un exemple d'utilisation de ce module logiciel.
 */
void UART_test(void)
{
	UART_init(UART1_ID,115200);
	UART_init(UART2_ID,115200);
	uint8_t c;
	while(1)
	{
		if(UART_data_ready(UART1_ID))
		{
			c = UART_get_next_byte(UART1_ID);
			UART_putc(UART1_ID,c);					//Echo du caract�re re�u sur l'UART 1.
		}

		if(UART_data_ready(UART2_ID))
		{
			c = UART_get_next_byte(UART2_ID);
			UART_putc(UART2_ID,c);					//Echo du caract�re re�u sur l'UART 2.
		}
	}
}

/////////////////  ROUTINES D'INTERRUPTION  //////////////////////////////

void USART1_IRQHandler(void)
{
	HAL_UART_IRQHandler(&UART_HandleStructure[UART1_ID]);
	callback_UART1();
}

void USART2_IRQHandler(void)
{
	HAL_UART_IRQHandler(&UART_HandleStructure[UART2_ID]);
}



/*
 * @brief	Cette fonction est appel�e en interruption UART par le module HAL_UART.
 * @post	L'octet re�u est rang� dans le buffer correspondant.
 * @post	La r�ception en IT du prochain octet est r�-activ�e.
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	uint8_t uart_id;
	if(huart->Instance == USART1)		uart_id = UART1_ID;
	else if(huart->Instance == USART2)	uart_id = UART2_ID;
	else return;

	buffer_rx_data_ready[uart_id] = TRUE;	//Le buffer n'est pas (ou plus) vide.
	buffer_rx_write_index[uart_id] = (uint8_t)((buffer_rx_write_index[uart_id] + 1) % BUFFER_RX_SIZE);						//D�placement pointeur en �criture
	HAL_UART_Receive_IT(&UART_HandleStructure[uart_id],&buffer_rx[uart_id][buffer_rx_write_index[uart_id]],1);	//R�activation de la r�ception d'un caract�re
}

/*
 * @brief	Cette fonction est appel�e par la fonction d'initialisation HAL_UART_Init().
 * 			Selon le num�ro de l'UART, on y defini la configuration des broches correspondantes (voir la doc)
 * @param	huart: uart handler utilis�
 */
void HAL_UART_MspInit(UART_HandleTypeDef *uartHandle)
{

	// TODO Modifier ....

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
	  if(uartHandle->Instance==USART1)
	  {
	  /* USER CODE BEGIN USART1_MspInit 0 */

	  /* USER CODE END USART1_MspInit 0 */
	  /** Initializes the peripherals clocks
	  */
	    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USART1;
	    PeriphClkInitStruct.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
	    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
	    {

	    }

	    /* USART1 clock enable */
	    __HAL_RCC_USART1_CLK_ENABLE();

	    __HAL_RCC_GPIOA_CLK_ENABLE();
	    /**USART1 GPIO Configuration
	    PA9     ------> USART1_TX
	    PA10     ------> USART1_RX
	    */
	    GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
	    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	  /* USER CODE BEGIN USART1_MspInit 1 */

	  /* USER CODE END USART1_MspInit 1 */
	  }
	  else if(uartHandle->Instance==USART2)
	  {
	  /* USER CODE BEGIN USART2_MspInit 0 */

	  /* USER CODE END USART2_MspInit 0 */

	  /** Initializes the peripherals clocks
	  */
	    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USART2;
	    PeriphClkInitStruct.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
	    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
	    {

	    }

	    /* USART2 clock enable */
	    __HAL_RCC_USART2_CLK_ENABLE();

	    __HAL_RCC_GPIOA_CLK_ENABLE();
	    /**USART2 GPIO Configuration
	    PA2     ------> USART2_TX
	    PA3     ------> USART2_RX
	    */
	    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
	    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	  /* USER CODE BEGIN USART2_MspInit 1 */

	  /* USER CODE END USART2_MspInit 1 */
	  }
}

/*
 * @brief	Function called when the uart throws an error
 * @param	huart handler used to throw errors
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->ErrorCode == HAL_UART_ERROR_ORE){
        // remove the error condition
        huart->ErrorCode = HAL_UART_ERROR_NONE;
        // set the correct state, so that the UART_RX_IT works correctly
        huart->RxState = HAL_UART_STATE_BUSY_RX;
    }

}





