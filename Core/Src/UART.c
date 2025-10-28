/*
 * UART.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Transmit data with UART
 */

#include "main.h"
#include "Adc.h"
#include "Timer.h"
#include "UART.h"
#include "string.h"
#include <stdio.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>

extern UART_HandleTypeDef huart1;

char TX_DATA[1000];
uint32_t RX_DATA[1000];




void TransmitData (const char *data)
{
	HAL_GPIO_WritePin(GPIOA, DebugTE_Pin, GPIO_PIN_SET);
	HAL_UART_Transmit(&huart1, (const uint8_t *)data, strlen(data), 50);
	HAL_GPIO_WritePin(GPIOA, DebugTE_Pin, GPIO_PIN_RESET);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart1, RX_DATA, 1000);
}

void SendUART(float msg11, float msg12,  float msg13, float msg14,  float msg15,
			  float msg21, float msg22,  float msg23, float msg24,  float msg25,
		      float msg31, float msg32,  float msg33, float msg34,  float msg35,
		      float msg41, float msg42,  float msg43, float msg44,  float msg45,
		      float msg51, float msg52,  float msg53, float msg54,  float msg55,
		      float msg61, float msg62,  float msg63, float msg64,  float msg65,
		      float msg71, float msg72,  float msg73, float msg74,  float msg75,
		      float msg81, float msg82,  float msg83, float msg84,  float msg85)
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart1, RX_DATA, 1000);



	sprintf(TX_DATA,"%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f,%.1f,%.2f,%.2f,%.2f,%.1f, %.1f\r\n",
			msg11, msg12, msg13, msg14, msg15,
			msg21, msg22, msg23, msg24, msg25,
			msg31, msg32, msg33, msg34, msg35,
			msg41, msg42, msg43, msg44, msg45,
			msg51, msg52, msg53, msg54, msg55,
			msg61, msg62, msg63, msg64, msg65,
			msg71, msg72, msg73, msg74, msg75,
			msg81, msg82, msg83, msg84, msg85);
	TransmitData (TX_DATA);
}

