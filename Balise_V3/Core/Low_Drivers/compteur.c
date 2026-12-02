/*
 * compteur.c
 *
 *  Created on: 5 avr. 2021
 *      Author: nicol
 */

#include "compteur.h"
#include "gestion_erreur_end.h"
#include "types.h"

#define START_COMPTEUR 		0xFFFF

static LPTIM_HandleTypeDef timers[NB_COMPTEUR];
static uint32_t valeur_pre[NB_COMPTEUR] = {0};
static bool_e overflow_compteur[NB_COMPTEUR] = {0};
static void init_low_timer(numero_compteur_e numero_compteur);

void init_compteur(numero_compteur_e numero_compteur){

	init_low_timer(numero_compteur);

	HAL_LPTIM_Counter_Start_IT(&timers[numero_compteur], START_COMPTEUR);

	__HAL_LPTIM_DISABLE_IT(&timers[numero_compteur], LPTIM_IT_ARROK);

}

uint32_t get_value_compteur(numero_compteur_e numero_compteur){
	uint32_t value_counter, deplacement;
	value_counter = HAL_LPTIM_ReadCounter(&timers[numero_compteur]);
	if(!overflow_compteur[numero_compteur]){
		deplacement = value_counter - valeur_pre[numero_compteur];
	} else {
		deplacement = START_COMPTEUR + value_counter - valeur_pre[numero_compteur];
		overflow_compteur[numero_compteur] = FALSE;
	}
	valeur_pre[numero_compteur] = value_counter;
	return deplacement;
}

void HAL_LPTIM_MspInit(LPTIM_HandleTypeDef* lptimHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(lptimHandle->Instance==LPTIM1)
  {

	   //Force the LPTIM Peripheral Clock Reset
	      __HAL_RCC_LPTIM1_FORCE_RESET();

	      // Release the LPTIM Peripheral Clock Reset
	      __HAL_RCC_LPTIM1_RELEASE_RESET();

   /*USER CODE END LPTIM1_MspInit 0*/
  /* Initializes the peripherals clocks*/

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LPTIM1;
    PeriphClkInitStruct.Lptim1ClockSelection = RCC_LPTIM1CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      //Error_Handler();
    }

     //LPTIM1 clock enable
    __HAL_RCC_LPTIM1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /*LPTIM1 GPIO Configuration
    PB5     ------> LPTIM1_IN1*/

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_LPTIM1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(LPTIM1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(LPTIM1_IRQn);


  }

  // TODO LPTIM 2 ...

  else if(lptimHandle->Instance==LPTIM3)
  {


    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LPTIM3;
    PeriphClkInitStruct.Lptim3ClockSelection = RCC_LPTIM3CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      //Error_Handler();
    }


    __HAL_RCC_LPTIM3_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();


    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF3_LPTIM3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(LPTIM3_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(LPTIM3_IRQn);

  }
}

static void init_low_timer(numero_compteur_e numero_compteur){

	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

	switch(numero_compteur){

		case COMPTEUR_L1 :
			timers[numero_compteur].Instance = LPTIM1;
			PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LPTIM1;
			PeriphClkInitStruct.Lptim1ClockSelection = RCC_LPTIM1CLKSOURCE_PCLK1;
			if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
			{
				//Error_Handler();
			}
			__HAL_RCC_LPTIM1_CLK_ENABLE();
			break;

		case COMPTEUR_L2 :
			timers[numero_compteur].Instance = LPTIM2;
			break;

		case COMPTEUR_L3 :
			timers[numero_compteur].Instance = LPTIM3;
			PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LPTIM3;
			PeriphClkInitStruct.Lptim3ClockSelection = RCC_LPTIM3CLKSOURCE_PCLK1;
			if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
			{
				//Error_Handler();
			}
			__HAL_RCC_LPTIM3_CLK_ENABLE();
			break;

		default :
			break;
			//Error_Handler();

	}

	timers[numero_compteur].Init.Clock.Source = LPTIM_CLOCKSOURCE_APBCLOCK_LPOSC;
	timers[numero_compteur].Init.Clock.Prescaler = LPTIM_PRESCALER_DIV1;
	timers[numero_compteur].Init.UltraLowPowerClock.Polarity = LPTIM_CLOCKPOLARITY_RISING;
	timers[numero_compteur].Init.UltraLowPowerClock.SampleTime = LPTIM_CLOCKSAMPLETIME_DIRECTTRANSITION;
	timers[numero_compteur].Init.Trigger.Source = LPTIM_TRIGSOURCE_SOFTWARE;
	timers[numero_compteur].Init.OutputPolarity = LPTIM_OUTPUTPOLARITY_HIGH;
	timers[numero_compteur].Init.UpdateMode = LPTIM_UPDATE_IMMEDIATE;
	timers[numero_compteur].Init.CounterSource = LPTIM_COUNTERSOURCE_EXTERNAL;
	timers[numero_compteur].Init.Input1Source = LPTIM_INPUT1SOURCE_GPIO;
	timers[numero_compteur].Init.Input2Source = 0;

	if (HAL_LPTIM_Init(&timers[numero_compteur]) != HAL_OK)
	{
		//Error_Handler();
	}

}

void HAL_LPTIM_AutoReloadMatchCallback(LPTIM_HandleTypeDef *hlptim){

	if(hlptim->Instance==LPTIM1) 		overflow_compteur[COMPTEUR_L1] = TRUE;
	else if(hlptim->Instance==LPTIM2) 	overflow_compteur[COMPTEUR_L2] = TRUE;
	else if(hlptim->Instance==LPTIM3) 	overflow_compteur[COMPTEUR_L3] = TRUE;

}

void LPTIM1_IRQHandler(void){
	HAL_LPTIM_IRQHandler(&timers[0]);
}

void LPTIM2_IRQHandler(void){
	HAL_LPTIM_IRQHandler(&timers[1]);
}

void LPTIM3_IRQHandler(void){
	HAL_LPTIM_IRQHandler(&timers[2]);
}
