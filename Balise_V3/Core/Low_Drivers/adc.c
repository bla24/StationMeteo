/*
 * adc.c
 *
 *  Created on: 13 mai 2021
 *      Author: nicol
 */

#include "adc.h"
#include "types.h"

#define ADC_RESOLUTION		ADC_RESOLUTION_10B
#define LENGHT_BUFFER_ADC	NB_ADC

#define TENSION_REF			3.3f
#define ADC_RESOLUTION_F	1024.0f

#define PERIODE_TRIGGER		5000 //ms

static ADC_HandleTypeDef adc_inst;
static DMA_HandleTypeDef dma_adc_inst;
static TIM_HandleTypeDef trigger_inst;

static uint16_t buffer_ADC[LENGHT_BUFFER_ADC];

static void init_DMA_ADC(void);
static void init_trigger(void);
static void init_watchdog_ADC(void);

void init_adc(void){

	static bool_e initialiser = FALSE;

	if(!initialiser){

		init_trigger();

		adc_inst.Instance = ADC;
		adc_inst.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
		adc_inst.Init.Resolution = ADC_RESOLUTION;
		adc_inst.Init.DataAlign = ADC_DATAALIGN_RIGHT;
		adc_inst.Init.ScanConvMode = ADC_SCAN_ENABLE;
		adc_inst.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
		adc_inst.Init.LowPowerAutoWait = DISABLE; // Can not use in DMA mode.
		adc_inst.Init.LowPowerAutoPowerOff = DISABLE; // TODO ENABLE
		adc_inst.Init.ContinuousConvMode = DISABLE;
		adc_inst.Init.NbrOfConversion = 4;
		adc_inst.Init.DiscontinuousConvMode = DISABLE;
		adc_inst.Init.ExternalTrigConv = ADC_EXTERNALTRIG_T2_TRGO;
		adc_inst.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
		adc_inst.Init.DMAContinuousRequests = ENABLE;
		adc_inst.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
		adc_inst.Init.SamplingTimeCommon1 = ADC_SAMPLETIME_1CYCLE_5;
		adc_inst.Init.SamplingTimeCommon2 = ADC_SAMPLETIME_1CYCLE_5;
		adc_inst.Init.OversamplingMode = DISABLE;
		adc_inst.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
		if (HAL_ADC_Init(&adc_inst) != HAL_OK){
			while(1);//Error_Handler() TODO;
		}

		init_DMA_ADC();

		HAL_NVIC_SetPriority(ADC_IRQn, 0, 0);
		HAL_NVIC_EnableIRQ(ADC_IRQn);

		HAL_ADC_Start_DMA(&adc_inst, (uint32_t*)buffer_ADC, LENGHT_BUFFER_ADC);

		init_watchdog_ADC();

		initialiser = TRUE;

	}

}

extern void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle){

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	ADC_ChannelConfTypeDef channel_ADC = {0};

	__HAL_RCC_ADC_CLK_ENABLE();

	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitStruct.Pin = GPIO_PIN_11;
	GPIO_InitStruct.Mode = GPIO_MODE_ANALOG; //TODO GPIO.
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	channel_ADC.Channel = ADC_CHANNEL_7;
	channel_ADC.Rank = ADC_REGULAR_RANK_1;
	channel_ADC.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	HAL_ADC_ConfigChannel(adcHandle, &channel_ADC);

	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	channel_ADC.Channel = ADC_CHANNEL_4;
	channel_ADC.Rank = ADC_REGULAR_RANK_2;
	channel_ADC.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	HAL_ADC_ConfigChannel(adcHandle, &channel_ADC);

	channel_ADC.Channel = ADC_CHANNEL_TEMPSENSOR;
	channel_ADC.Rank = ADC_REGULAR_RANK_3;
	channel_ADC.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
	HAL_ADC_ConfigChannel(adcHandle, &channel_ADC);

	channel_ADC.Channel = ADC_CHANNEL_VBAT;
	channel_ADC.Rank = ADC_REGULAR_RANK_4;
	channel_ADC.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
	HAL_ADC_ConfigChannel(adcHandle, &channel_ADC);

}

static void init_DMA_ADC(void){

	__HAL_RCC_DMAMUX1_CLK_ENABLE();
	__HAL_RCC_DMA1_CLK_ENABLE();

	dma_adc_inst.Instance = DMA1_Channel1;
	dma_adc_inst.Init.Request = DMA_REQUEST_ADC;
	dma_adc_inst.Init.Direction = DMA_PERIPH_TO_MEMORY;
	dma_adc_inst.Init.PeriphInc = DMA_PINC_DISABLE;
	dma_adc_inst.Init.MemInc = DMA_MINC_ENABLE;
	dma_adc_inst.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
	dma_adc_inst.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
	dma_adc_inst.Init.Mode = DMA_CIRCULAR;
	dma_adc_inst.Init.Priority = DMA_PRIORITY_LOW;


	/*if (HAL_DMA_ConfigChannelAttributes(&dma_adc_inst, DMA_CHANNEL_NPRIV) != HAL_OK){
		while(1);//Error_Handler();
	}*/

	__HAL_LINKDMA(&adc_inst, DMA_Handle, dma_adc_inst);

	if (HAL_DMA_Init(&dma_adc_inst) != HAL_OK){
			while(1);//Error_Handler();
		}

	HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

}

static void init_trigger(void){

	__HAL_RCC_TIM2_CLK_ENABLE();

	uint32_t frequence = HAL_RCC_GetPCLK1Freq(); // Car APB1_TIMx = PCLK1 x 1 (Voir clock_tree.c)

	uint64_t periode = PERIODE_TRIGGER * (uint64_t)(frequence) / 1000;

	uint32_t prescaler = 1;

	if(periode > 0xFFFFFFFF){
		while(periode > 0xFFFFFFFF){
			prescaler *= 2;
			periode /= 2;
		}
	}

	trigger_inst.Instance = TIM2;
	trigger_inst.Init.CounterMode = TIM_COUNTERMODE_UP;
	trigger_inst.Init.Prescaler = prescaler - 1;
	trigger_inst.Init.ClockDivision = TIM_CLEARINPUTPRESCALER_DIV1;
	trigger_inst.Init.Period = (uint32_t)(periode - 1);
	HAL_TIM_Base_Init(&trigger_inst);

	HAL_TIM_Base_Start(&trigger_inst);

	__HAL_TIM_ENABLE(&trigger_inst);

	TIM_MasterConfigTypeDef sMasterConfig;
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_OC1;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_ENABLE;
	HAL_TIMEx_MasterConfigSynchronization(&trigger_inst, &sMasterConfig);
	HAL_TIM_GenerateEvent(&trigger_inst,TIM_EVENTSOURCE_TRIGGER);

}

static void init_watchdog_ADC(void){
	//TODO WD.
}

uint16_t get_valeur_brute(adc_e n_adc){
	return buffer_ADC[n_adc];
}

float get_valeur_adc(adc_e n_adc){
	return (((float)(buffer_ADC[n_adc]) * TENSION_REF) / ADC_RESOLUTION_F);
}


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *AdcHandle)
{

}
/**
  * @brief  Conversion DMA half-transfer callback in non blocking mode
  * @param  hadc: ADC handle
  * @retval None
  */
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef* hadc)
{

}

/**
  * @brief  Analog watchdog callback in non blocking mode.
  * @param  hadc: ADC handle
  * @retval None
  */
void HAL_ADC_LevelOutOfWindowCallback(ADC_HandleTypeDef* hadc)
{
  /* Set variable to report analog watchdog out of window status to main      */
  /* program.                                                                 */

}

/**
  * @brief  ADC error callback in non blocking mode
  *        (ADC conversion with interruption or transfer by DMA)
  * @param  hadc: ADC handle
  * @retval None
  */
void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
  /* In case of ADC error, call main error handler */
  //Error_Handler();
}

void DMA1_Channel1_IRQHandler(void)
{
  /* USER CODE BEGIN DMA1_Channel1_IRQn 0 */

  /* USER CODE END DMA1_Channel1_IRQn 0 */
  HAL_DMA_IRQHandler(&dma_adc_inst);
  /* USER CODE BEGIN DMA1_Channel1_IRQn 1 */

  /* USER CODE END DMA1_Channel1_IRQn 1 */
}

/**
  * @brief This function handles ADC Interrupt.
  */
void ADC_IRQHandler(void)
{
  /* USER CODE BEGIN ADC_IRQn 0 */

  /* USER CODE END ADC_IRQn 0 */
  HAL_ADC_IRQHandler(&adc_inst);
  /* USER CODE BEGIN ADC_IRQn 1 */

  /* USER CODE END ADC_IRQn 1 */
}
