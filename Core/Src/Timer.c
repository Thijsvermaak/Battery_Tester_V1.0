/*
 * Timer.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 */

#include "main.h"
#include "Timer.h"
#include "stm32l1xx_it.h"

struct TMR softTimer;


void TimerReset()
{
	softTimer.cnt20mS = 0;
	softTimer.cnt500mS = 0;
	softTimer.cnt1000mS = 0;
	softTimer.flags = 0;
}
