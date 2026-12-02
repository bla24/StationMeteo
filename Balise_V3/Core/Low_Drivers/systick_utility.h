/*
 * systick_utility.h
 *
 *  Created on: 28 avr. 2021
 *      Author: nicol
 */

#ifndef LOW_DRIVERS_SYSTICK_UTILITY_H_
#define LOW_DRIVERS_SYSTICK_UTILITY_H_

typedef void (*process_ms)(void);

void add_process_systick(process_ms fonction_ms);

void exe_process_systick(void);

#endif /* LOW_DRIVERS_SYSTICK_UTILITY_H_ */
