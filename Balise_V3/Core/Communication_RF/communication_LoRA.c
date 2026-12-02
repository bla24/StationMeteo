/*
 * communication_LoRA.c
 *
 *  Created on: 29 avr. 2021
 *      Author: nicol
 */

#include "stm32wlxx.h"
#include <stdio.h>
#include "communication_LoRa.h"
#include "config_LoRa.h"
#include "LmHandler.h"
#include "lora_info.h"
#include "utilities_conf.h"
#include "utilities_def.h"

#include "leds.h"

static uint8_t GetBatteryLevel(void);
static uint16_t GetTemperature(void);
static void OnMacProcess(void);
static void OnJoinRequest(LmHandlerJoinParams_t *params);
static void OnTxData(LmHandlerTxParams_t *params);
static void OnRxData(LmHandlerAppData_t *appData, LmHandlerRxParams_t *params);

static void OnTxTimerEvent(void* context); // Appeler par le timer.
static void OnJoinTryEvent(void* context);

static volatile bool_e flag_process_RF = FALSE;
static volatile bool_e flag_join_ok = FALSE;
static volatile bool_e flag_timer_to_send = FALSE;

static uint8_t buffer_app_data[LORAWAN_APP_DATA_BUFFER_MAX_SIZE];

/**
  * @brief User application data structure
  */
static LmHandlerAppData_t AppData = { 0, 0, buffer_app_data };

/**
  * @brief Timer to handle the application Tx
  */
static UTIL_TIMER_Object_t TxTimer, JoinTryTimer;

uint8_t buffer[2] = {8,5};

void init_com_LoRa(void){

	UTIL_TIMER_Init();

	LoraInfo_Init();

	init_leds();

	LmHandlerCallbacks_t callback_inst;
	callback_inst.GetBatteryLevel = &GetBatteryLevel;
	callback_inst.GetTemperature = &GetTemperature;
	callback_inst.OnJoinRequest = &OnJoinRequest;
	callback_inst.OnMacProcess = &OnMacProcess;
	callback_inst.OnRxData = &OnRxData;
	callback_inst.OnTxData = &OnTxData;

	/* Init the Lora Stack*/
		LmHandlerInit(&callback_inst);

	LmHandlerParams_t parametres;
	parametres.ActiveRegion = ACTIVE_REGION;
	parametres.AdrEnable = LORAWAN_ADR_STATE;
	parametres.DefaultClass = LORAWAN_DEFAULT_CLASS;
	parametres.DutyCycleEnabled = FALSE;
	parametres.TxDatarate = LORAWAN_DEFAULT_DATA_RATE;
	parametres.PingPeriodicity = LORAWAN_DEFAULT_PING_SLOT_PERIODICITY;
	LmHandlerConfigure(&parametres);

	/* send every time timer elapses */
	UTIL_TIMER_Create(&TxTimer,  0xFFFFFFFFU, UTIL_TIMER_ONESHOT, &OnTxTimerEvent, NULL);
	UTIL_TIMER_SetPeriod(&TxTimer,  APP_TX_DUTYCYCLE);

	UTIL_TIMER_Create(&JoinTryTimer,  0xFFFFFFFFU, UTIL_TIMER_ONESHOT, &OnJoinTryEvent, NULL);
	UTIL_TIMER_SetPeriod(&JoinTryTimer,  JOIN_TRY_DUTYCYCLE);

	LmHandlerJoin(LORAWAN_DEFAULT_ACTIVATION_TYPE);

}

void start_com_RF(void){
	if(is_join_passerrelle()){
		UTIL_TIMER_Start(&TxTimer);
	}
}

void stop_com_RF(void){
	UTIL_TIMER_Stop(&TxTimer);
}

void process_com_LoRa(void){
	if(flag_process_RF){
		flag_process_RF = FALSE;
		LmHandlerProcess();
	}
}

bool_e is_time_to_send(void){
	return flag_timer_to_send;
}

bool_e is_join_passerrelle(void){
	return flag_join_ok;
}

static void OnJoinTryEvent(void* context){

	LmHandlerJoin(LORAWAN_DEFAULT_ACTIVATION_TYPE);

}

static void OnTxTimerEvent(void *context){

	flag_timer_to_send = TRUE;
	UTIL_TIMER_Start(&TxTimer);

}

bool_e send_data_LoRa(uint8_t* trame){

	UTIL_TIMER_Time_t nextTxIn = 0;
	bool_e send_ok = FALSE;

	AppData.Port = LORAWAN_USER_APP_PORT;

	AppData.Buffer = trame;

	AppData.BufferSize = TAILLE_INFO_DATA;

	if (LORAMAC_HANDLER_SUCCESS == LmHandlerSend(&AppData, LORAWAN_DEFAULT_CONFIRMED_MSG_STATE, &nextTxIn, false)){
		send_ok = TRUE;
	}

	AppData.Buffer = buffer_app_data;

	flag_timer_to_send = FALSE;

	return send_ok;
}

static uint8_t GetBatteryLevel(void){
	return 0; //TODO batterie;
}

static uint16_t GetTemperature(void){
	return 0; //TODO temperature;
}

static void OnMacProcess(void){
	flag_process_RF = TRUE;
}

static void OnJoinRequest(LmHandlerJoinParams_t *params){

	if (params != NULL){

		if (params->Status == LORAMAC_HANDLER_SUCCESS){

			flag_join_ok = TRUE;

			start_com_RF();

			/*if (params->Mode == ACTIVATION_TYPE_ABP) printf("Type : ABP.\n");
			else printf("Type : OTAA.\n");*/

		} else {

			flag_join_ok = FALSE;

			UTIL_TIMER_Start(&JoinTryTimer);

		}

	}

}

static void OnTxData(LmHandlerTxParams_t *params){
	if ((params != NULL) && (params->IsMcpsConfirm != 0))
	  {

	    /*APP_LOG(TS_OFF, VLEVEL_M, "\r\n###### ========== MCPS-Confirm =============\r\n");
	    APP_LOG(TS_OFF, VLEVEL_H, "###### U/L FRAME:%04d | PORT:%d | DR:%d | PWR:%d", params->UplinkCounter,
	            params->AppData.Port, params->Datarate, params->TxPower);

	    APP_LOG(TS_OFF, VLEVEL_H, " | MSG TYPE:");
	    if (params->MsgType == LORAMAC_HANDLER_CONFIRMED_MSG)
	    {
	      APP_LOG(TS_OFF, VLEVEL_H, "CONFIRMED [%s]\r\n", (params->AckReceived != 0) ? "ACK" : "NACK");
	    }
	    else
	    {
	      APP_LOG(TS_OFF, VLEVEL_H, "UNCONFIRMED\r\n");
	    }*/
	  }
}

static void OnRxData(LmHandlerAppData_t *appData, LmHandlerRxParams_t *params){
	/*if ((appData != NULL) && (params != NULL))
	  {
	#if defined(USE_BSP_DRIVER)
	    BSP_LED_On(LED_BLUE) ;
	#elif defined(MX_BOARD_PSEUDODRIVER)
	    SYS_LED_On(SYS_LED_BLUE) ;
	#endif  USE_BSP_DRIVER || MX_BOARD_PSEUDODRIVER
	    UTIL_TIMER_Start(&RxLedTimer);

	    static const char *slotStrings[] = { "1", "2", "C", "C Multicast", "B Ping-Slot", "B Multicast Ping-Slot" };

	    APP_LOG(TS_OFF, VLEVEL_M, "\r\n###### ========== MCPS-Indication ==========\r\n");
	    APP_LOG(TS_OFF, VLEVEL_H, "###### D/L FRAME:%04d | SLOT:%s | PORT:%d | DR:%d | RSSI:%d | SNR:%d\r\n",
	            params->DownlinkCounter, slotStrings[params->RxSlot], appData->Port, params->Datarate, params->Rssi, params->Snr);
	    switch (appData->Port)
	    {
	      case LORAWAN_SWITCH_CLASS_PORT:
	        this port switches the class
	        if (appData->BufferSize == 1)
	        {
	          switch (appData->Buffer[0])
	          {
	            case 0:
	            {
	              LmHandlerRequestClass(CLASS_A);
	              break;
	            }
	            case 1:
	            {
	              LmHandlerRequestClass(CLASS_B);
	              break;
	            }
	            case 2:
	            {
	              LmHandlerRequestClass(CLASS_C);
	              break;
	            }
	            default:
	              break;
	          }
	        }
	        break;
	      case LORAWAN_USER_APP_PORT:
	        if (appData->BufferSize == 1)
	        {
	          AppLedStateOn = appData->Buffer[0] & 0x01;
	          if (AppLedStateOn == RESET)
	          {
	            APP_LOG(TS_OFF, VLEVEL_H,   "LED OFF\r\n");

	#if defined(USE_BSP_DRIVER)
	            BSP_LED_Off(LED_RED) ;
	#elif defined(MX_BOARD_PSEUDODRIVER)
	            SYS_LED_Off(SYS_LED_RED) ;
	#endif  USE_BSP_DRIVER || MX_BOARD_PSEUDODRIVER
	          }
	          else
	          {
	            APP_LOG(TS_OFF, VLEVEL_H, "LED ON\r\n");
	#if defined(USE_BSP_DRIVER)
	            BSP_LED_On(LED_RED) ;
	#elif defined(MX_BOARD_PSEUDODRIVER)
	            SYS_LED_On(SYS_LED_RED) ;
	#endif  USE_BSP_DRIVER || MX_BOARD_PSEUDODRIVER
	          }
	        }
	        break;
	     USER CODE BEGIN OnRxData_Switch_case

	     USER CODE END OnRxData_Switch_case
	      default:
	     USER CODE BEGIN OnRxData_Switch_default

	     USER CODE END OnRxData_Switch_default
	        break;
	    }
	  }*/
}
