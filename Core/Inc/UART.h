/*
 * UART.h
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Header file for UART.c
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include "stm32l1xx_hal.h"
#include "main.h"
#include <stdint.h>
#include <stdbool.h>

void TransmitData (const char *data);
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);
void SendUART(float msg11, float msg12,  float msg13, float msg14,  float msg15,
			  float msg21, float msg22,  float msg23, float msg24,  float msg25,
		      float msg31, float msg32,  float msg33, float msg34,  float msg35,
		      float msg41, float msg42,  float msg43, float msg44,  float msg45,
		      float msg51, float msg52,  float msg53, float msg54,  float msg55,
		      float msg61, float msg62,  float msg63, float msg64,  float msg65,
		      float msg71, float msg72,  float msg73, float msg74,  float msg75,
		      float msg81, float msg82,  float msg83, float msg84,  float msg85);


#endif /* INC_UART_H_ */
