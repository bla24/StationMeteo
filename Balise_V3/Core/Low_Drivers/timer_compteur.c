/*
 * time_compteur.c
 *
 *  Created on: 21 mai 2021
 *      Author: nicol
 */

#include "timer_compteur.h"
#include "stm32wlxx.h"

static TIM_HandleTypeDef timers_inst[NB_TIMER_COMPTEUR];
static uint16_t coeff_conv_timer[NB_TIMER_COMPTEUR];

void init_timer_compteur(timer_compteur_e timer_compteur, uint16_t time){

	uint32_t frequence = HAL_RCC_GetPCLK2Freq();

	uint64_t periode = time * (uint64_t)(frequence) / 1000;

	uint16_t prescaler = 1;

	if(periode > 0xFFFF){
		while(periode > 0xFFFF){
			prescaler *= 2;
			periode /= 2;
		}
	}

	coeff_conv_timer[timer_compteur] = time / periode;

	switch(timer_compteur){

		case TIMER_COMPTEUR_16 :
			__HAL_RCC_TIM16_CLK_ENABLE();
			timers_inst[timer_compteur].Instance = TIM16;
			HAL_NVIC_SetPriority(TIM16_IRQn, 0, 0);
			HAL_NVIC_EnableIRQ(TIM16_IRQn);
			break;

		case TIMER_COMPTEUR_17 :
			__HAL_RCC_TIM17_CLK_ENABLE();
			timers_inst[timer_compteur].Instance = TIM17;
			HAL_NVIC_SetPriority(TIM17_IRQn, 0, 0);
			HAL_NVIC_EnableIRQ(TIM17_IRQn);
			break;

		default :
			break;

	}

	timers_inst[timer_compteur].Init.CounterMode = TIM_COUNTERMODE_UP;
	timers_inst[timer_compteur].Init.Prescaler = prescaler - 1;
	timers_inst[timer_compteur].Init.ClockDivision = TIM_CLEARINPUTPRESCALER_DIV1;
	timers_inst[timer_compteur].Init.Period = (uint16_t)(periode - 1);
	HAL_TIM_Base_Init(&timers_inst[timer_compteur]);

	HAL_TIM_Base_Start_IT(&timers_inst[timer_compteur]);

	__HAL_TIM_ENABLE(&timers_inst[timer_compteur]);

}

uint16_t get_time_compter(timer_compteur_e timer_compteur){
	return coeff_conv_timer[timer_compteur] * __HAL_TIM_GET_COUNTER(&timers_inst[timer_compteur]);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* tim_handle){
	if(tim_handle->Instance == TIM16){
		IT_TIMER_COMPTEUR_16();
	}
	else if(tim_handle->Instance == TIM17){
		IT_TIMER_COMPTEUR_17();
	}
}

void TIM16_IRQHandler(void){
	HAL_TIM_IRQHandler(&timers_inst[0]);
}

void TIM17_IRQHandler(void){
	HAL_TIM_IRQHandler(&timers_inst[1]);
}

__weak void IT_TIMER_COMPTEUR_16(void){

}

__weak void IT_TIMER_COMPTEUR_17(void){

}
