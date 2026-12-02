/*
 * materiel_RF.h
 *
 *  Created on: Apr 21, 2021
 *      Author: nicol
 */

#ifndef LOW_DIVERS_MATERIEL_RF_H_
#define LOW_DIVERS_MATERIEL_RF_H_

#define TX_CONFIG	CONF_RFO_LP

typedef enum _TYPE_CONFIG_TX {
	CONF_RFO_LP_HP,
	CONF_RFO_LP,
	CONF_RFO_HP
} type_config_tx_e;

typedef enum _SWITCH_RF {
	SWITCH_OFF = 0,
	SWITCH_RX,
	SWITCH_RFO_LP,
	SWITCH_RFO_HP,
} switch_RF_e;

void init_materiel_RF(void);

void set_switch_RF(switch_RF_e switch_RF);

#endif /* LOW_DIVERS_MATERIEL_RF_H_ */
