/*
 * Timer.h
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Header file for Timer.c
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_


	#include "stm32l1xx_hal.h"
	#define Flag1mS		1
	#define Flag20mS	32
	#define Flag250mS	64
	#define Flag500mS	128
	#define Flag1000mS	256

	void TimerReset();

	struct TMR
	{
		uint16_t cnt20mS;
		uint16_t cnt250mS;
		uint16_t cnt500mS;
		uint16_t cnt1000mS;
		uint16_t flags;

	};

	extern struct TMR softTimer;


#endif /* INC_TIMER_H_ */
