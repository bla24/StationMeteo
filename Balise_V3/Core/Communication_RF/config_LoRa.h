/*
 * config_LoRa.h
 *
 *  Created on: 8 mai 2021
 *      Author: nicol
 */

#ifndef APPLI_CONFIG_LORA_H_
#define APPLI_CONFIG_LORA_H_

#include "LoRaMac.h"
#include "Region.h"
#include "peripheriques.h"

/* Extract from Lora_app.h */

/* LoraWAN application configuration  */
#define ACTIVE_REGION                               LORAMAC_REGION_EU868

/*!
 * Defines the application data transmission duty cycle. 30min, value in [ms].
 */
#define APP_TX_DUTYCYCLE                            30000 //1800000


#define JOIN_TRY_DUTYCYCLE							5000 //ms

/*!
 * LoRaWAN User application port
 * @note do not use 224. It is reserved for certification
 */
#define LORAWAN_USER_APP_PORT                       PORT_COM_RF

/*!
 * LoRaWAN default endNode class port
 */
#define LORAWAN_DEFAULT_CLASS                       CLASS_A

/*!
 * LoRaWAN default confirm state
 */
#define LORAWAN_DEFAULT_CONFIRMED_MSG_STATE         LORAMAC_HANDLER_UNCONFIRMED_MSG

/*!
 * LoRaWAN Adaptive Data Rate
 * @note Please note that when ADR is enabled the end-device should be static
 */
#define LORAWAN_ADR_STATE                           LORAMAC_HANDLER_ADR_ON

/*!
 * LoRaWAN Default data Rate Data Rate
 * @note Please note that LORAWAN_DEFAULT_DATA_RATE is used only when LORAWAN_ADR_STATE is disabled
 */
#define LORAWAN_DEFAULT_DATA_RATE                   DR_0

/*!
 * LoRaWAN default activation type
 */
#define LORAWAN_DEFAULT_ACTIVATION_TYPE             ACTIVATION_TYPE_OTAA

/*!
 * User application data buffer size
 */
#define LORAWAN_APP_DATA_BUFFER_MAX_SIZE            242

/*!
 * Default Unicast ping slots periodicity
 *
 * \remark periodicity is equal to 2^LORAWAN_DEFAULT_PING_SLOT_PERIODICITY seconds
 *         example: 2^3 = 8 seconds. The end-device will open an Rx slot every 8 seconds.
 */
#define LORAWAN_DEFAULT_PING_SLOT_PERIODICITY       4

#endif /* APPLI_CONFIG_LORA_H_ */
