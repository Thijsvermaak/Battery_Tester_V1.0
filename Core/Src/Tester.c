/*
 * Tester.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Main C file for the battery tester from BatReuse
 */
#include <stdint.h>
#include <stdbool.h>

#include "Main.h"
#include "Adc.h"
#include "Timer.h"
#include "UART.h"
#include "stm32l1xx_it.h"
#include "stdio.h"
#include "string.h"
#include "DAC60508M.h"

#define MinBatVoltage 		2.7
#define ChargeCurrent 		2.5
#define DischargeCurrent 	-8
#define StopChargePnt		0.3
#define MaxTemp				50

uint8_t IRcheck1 = 1;
uint8_t IRcheck2 = 1;
uint8_t IRcheck3 = 1;
uint8_t IRcheck4 = 1;
uint8_t IRcheck5 = 1;
uint8_t IRcheck6 = 1;
uint8_t IRcheck7 = 1;
uint8_t IRcheck8 = 1;

uint8_t LED1 = 0;
uint8_t LED2 = 0;
uint8_t LED3 = 0;
uint8_t LED4 = 0;
uint8_t LED5 = 0;
uint8_t LED6 = 0;
uint8_t LED7 = 0;
uint8_t LED8 = 0;

uint8_t TestBat1, TestBat2, TestBat3, TestBat4,
		TestBat5, TestBat6, TestBat7, TestBat8;

uint16_t DischargeVal1  = 500;
uint16_t DischargeVal2  = 500;
uint16_t DischargeVal3  = 500;
uint16_t DischargeVal4  = 500;
uint16_t DischargeVal5  = 500;
uint16_t DischargeVal6  = 500;
uint16_t DischargeVal7  = 500;
uint16_t DischargeVal8  = 500;

uint16_t ChargeVal1  = 2000;
uint16_t ChargeVal2  = 2000;
uint16_t ChargeVal3  = 3000;
uint16_t ChargeVal4  = 2000;
uint16_t ChargeVal5  = 2000;
uint16_t ChargeVal6  = 2000;
uint16_t ChargeVal7  = 2000;
uint16_t ChargeVal8  = 2000;

float DischargeCapacity1 = 0;
float DischargeCapacity2 = 0;
float DischargeCapacity3 = 0;
float DischargeCapacity4 = 0;
float DischargeCapacity5 = 0;
float DischargeCapacity6 = 0;
float DischargeCapacity7 = 0;
float DischargeCapacity8 = 0;

float ChargeCapacity1 = 0;
float ChargeCapacity2 = 0;
float ChargeCapacity3 = 0;
float ChargeCapacity4 = 0;
float ChargeCapacity5 = 0;
float ChargeCapacity6 = 0;
float ChargeCapacity7 = 0;
float ChargeCapacity8 = 0;



void Check(void)
{
	// BATTERY 1
	if (Bat1.Voltage > 1 && Bat1.Voltage <= 4.130)
	{
		Bat1.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED1_Pin,0);
		if (Bat1.Voltage < MinBatVoltage)
		{
			Bat1.ToLow = 1;
		}
		else
			Bat1.ToLow = 0;

		if (Bat1.Temperature > MaxTemp)
		{
			Bat1.ToHot = 1;
		}
		else
			Bat1.ToHot = 0;

		if (Bat1.Voltage > 4.10 && Bat1.Current < StopChargePnt)
			{
				Bat1.Full = 1;
				HAL_GPIO_WritePin(GPIOE, ChargeEN1_Pin, 0); // Disable Buck  1
			}
	}
	else
	{
		Bat1.Detected 	= 0;
		Bat1.Full 		= 0;
		Bat1.ToHot      = 0;
		IRcheck1 		= 1;
		ChargeVal1	    = 2000;
		HAL_GPIO_WritePin(GPIOD, LED1_Pin,1);
		HAL_GPIO_WritePin(GPIOE, ChargeEN1_Pin, 0); // Disable Buck  1
	}

	// BATTERY 2
	if (Bat2.Voltage > 1 && Bat2.Voltage <= 4.130)
	{
		Bat2.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED2_Pin,0);
		if (Bat2.Voltage < MinBatVoltage)
		{
			Bat2.ToLow = 1;
		}
		else
			Bat2.ToLow = 0;

		if (Bat2.Temperature > MaxTemp)
		{
			Bat2.ToHot = 1;
		}
		else
			Bat2.ToHot = 0;

		if (Bat2.Voltage > 4.10 && Bat2.Current < StopChargePnt)
			{
				Bat2.Full = 1;
				HAL_GPIO_WritePin(GPIOB, ChargeEN2_Pin, 0); // Disable Buck  2
			}
	}
	else
	{
		Bat2.Detected 	= 0;
		Bat2.Full 		= 0;
		Bat2.ToHot      = 0;
		IRcheck2 		= 1;
		ChargeVal2 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED2_Pin,1);
		HAL_GPIO_WritePin(GPIOB, ChargeEN2_Pin, 0); // Disable Buck  2
	}

	// BATTERY 3
	if (Bat3.Voltage > 1 && Bat3.Voltage <= 4.130)
	{
		Bat3.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED3_Pin,0);
		if (Bat3.Voltage < MinBatVoltage)
		{
			Bat3.ToLow = 1;
		}
		else
			Bat3.ToLow = 0;

		if (Bat3.Temperature > MaxTemp)
		{
			Bat3.ToHot = 1;
		}
		else
			Bat3.ToHot = 0;

		if (Bat3.Voltage > 4.10 && Bat3.Current < StopChargePnt)
			{
				Bat3.Full = 1;
				HAL_GPIO_WritePin(GPIOB, ChargeEN3_Pin, 0); // Disable Buck  3
			}
	}
	else
	{
		Bat3.Detected 	= 0;
		Bat3.Full 		= 0;
		Bat3.ToHot      = 0;
		IRcheck3 		= 1;
		ChargeVal3 		= 3000;
		HAL_GPIO_WritePin(GPIOD, LED3_Pin,1);
		HAL_GPIO_WritePin(GPIOB, ChargeEN3_Pin, 0); // Disable Buck  3
	}

	// BATTERY 4
	if (Bat4.Voltage > 1 && Bat4.Voltage <= 4.130)
	{
		Bat4.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED4_Pin,0);
		if (Bat4.Voltage < MinBatVoltage)
		{
			Bat4.ToLow = 1;
		}
		else
			Bat4.ToLow = 0;

		if (Bat4.Temperature > MaxTemp)
		{
			Bat4.ToHot = 1;
		}
		else
			Bat4.ToHot = 0;

		if (Bat4.Voltage > 4.10 && Bat4.Current < StopChargePnt)
			{
				Bat4.Full = 1;
				HAL_GPIO_WritePin(GPIOB, ChargeEN4_Pin, 0); // Disable Buck  4
			}
	}
	else
	{
		Bat4.Detected 	= 0;
		Bat4.Full 		= 0;
		Bat4.ToHot      = 0;
		IRcheck4 		= 1;
		ChargeVal4 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED4_Pin,1);
		HAL_GPIO_WritePin(GPIOB, ChargeEN4_Pin, 0); // Disable Buck  4
	}

	// BATTERY 5
	if (Bat5.Voltage > 1 && Bat5.Voltage <= 4.130)
	{
		Bat5.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED5_Pin,0);
		if (Bat5.Voltage < MinBatVoltage)
		{
			Bat5.ToLow = 1;
		}
		else
			Bat5.ToLow = 0;

		if (Bat5.Temperature > MaxTemp)
		{
			Bat5.ToHot = 1;
		}
		else
			Bat5.ToHot = 0;

		if (Bat5.Voltage > 4.10 && Bat5.Current < StopChargePnt)
			{
				Bat5.Full = 1;
				HAL_GPIO_WritePin(GPIOD, ChargeEN5_Pin, 0); // Disable Buck  5
			}
	}
	else
	{
		Bat5.Detected 	= 0;
		Bat5.Full 		= 0;
		Bat5.ToHot      = 0;
		IRcheck5 		= 1;
		ChargeVal5 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED5_Pin,1);
		HAL_GPIO_WritePin(GPIOD, ChargeEN5_Pin, 0); // Disable Buck  5
	}

	// BATTERY 6
	if (Bat6.Voltage > 1 && Bat6.Voltage <= 4.130)
	{
		Bat6.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED6_Pin,0);
		if (Bat6.Voltage < MinBatVoltage)
		{
			Bat6.ToLow = 1;
		}
		else
			Bat6.ToLow = 0;

		if (Bat6.Temperature > MaxTemp)
		{
			Bat6.ToHot = 1;
		}
		else
			Bat6.ToHot = 0;

		if (Bat6.Voltage > 4.10 && Bat6.Current < StopChargePnt)
			{
				Bat6.Full = 1;
				HAL_GPIO_WritePin(GPIOD, ChargeEN6_Pin, 0); // Disable Buck  6
			}
	}
	else
	{
		Bat6.Detected 	= 0;
		Bat6.Full 		= 0;
		Bat6.ToHot      = 0;
		IRcheck6 		= 1;
		ChargeVal6 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED6_Pin,1);
		HAL_GPIO_WritePin(GPIOD, ChargeEN6_Pin, 0); // Disable Buck  6
	}

	// BATTERY 7
	if (Bat7.Voltage > 1 && Bat7.Voltage <= 4.130)
	{
		Bat7.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED7_Pin,0);
		if (Bat7.Voltage < MinBatVoltage)
		{
			Bat7.ToLow = 1;
		}
		else
			Bat7.ToLow = 0;

		if (Bat7.Temperature > MaxTemp)
		{
			Bat7.ToHot = 1;
		}
		else
			Bat7.ToHot = 0;

		if (Bat7.Voltage > 4.10 && Bat7.Current < StopChargePnt)
			{
				Bat7.Full = 1;
				HAL_GPIO_WritePin(GPIOC, ChargeEN7_Pin, 0); // Disable Buck  7
			}
	}
	else
	{
		Bat7.Detected 	= 0;
		Bat7.Full 		= 0;
		Bat7.ToHot      = 0;
		IRcheck7 		= 1;
		ChargeVal7 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED7_Pin,1);
		HAL_GPIO_WritePin(GPIOC, ChargeEN7_Pin, 0); // Disable Buck  7
	}

	// BATTERY 8
	if (Bat8.Voltage > 1 && Bat8.Voltage <= 4.130)
	{
		Bat8.Detected = 1;
		HAL_GPIO_WritePin(GPIOD, LED8_Pin,0);
		if (Bat8.Voltage < MinBatVoltage)
		{
			Bat8.ToLow = 1;
		}
		else
			Bat8.ToLow = 0;

		if (Bat8.Temperature > MaxTemp)
		{
			Bat8.ToHot = 1;
		}
		else
			Bat8.ToHot = 0;

		if (Bat8.Voltage > 4.10 && Bat8.Current < StopChargePnt)
			{
				Bat8.Full = 1;
				HAL_GPIO_WritePin(GPIOA, ChargeEN8_Pin, 0); // Disable Buck  8
			}
	}
	else
	{
		Bat8.Detected 	= 0;
		Bat8.Full 		= 0;
		Bat8.ToHot      = 0;
		IRcheck8 		= 1;
		ChargeVal8 		= 2000;
		HAL_GPIO_WritePin(GPIOD, LED8_Pin,1);
		HAL_GPIO_WritePin(GPIOA, ChargeEN8_Pin, 0); // Disable Buck  8
	}
}


void InternalR(uint8_t Bat)
{
	for(int i = 0; i < 5; i++)
	{
		GetAllADC();
	}

	switch (Bat)
		{

			case 1: // Battery 1
					HAL_GPIO_WritePin(GPIOE, DischargeEN1_Pin, 0);	// Disable Boost 1
					HAL_GPIO_WritePin(GPIOE, ChargeEN1_Pin, 0); 	// Disable Buck  1
					HAL_Delay(100);
					Bat1.Vstart = Bat1.Voltage;
					HAL_GPIO_WritePin(GPIOE, NMOS1_Pin, 1); 		// Turn on MOSFET 1
					HAL_Delay(2000);
					IRcheck1 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat1.Vend 		= Bat1.Voltage;
					Bat1.VinternalR = Bat1.Vstart - Bat1.Vend;
					Bat1.IRcurrent 	= Bat1.Vend / 10;
					Bat1.InternalR 	= (Bat1.VinternalR / Bat1.IRcurrent) * 1000; // In milli-Ohm
					if (Bat1.InternalR > 1000 || Bat1.InternalR < -1000)
						Bat1.InternalR = 1;
					HAL_GPIO_WritePin(GPIOE, NMOS1_Pin, 0); 		// Turn off MOSFET 1
			break;

			case 2: // Battery 2
					HAL_GPIO_WritePin(GPIOB, DischargeEN1_Pin, 0);	// Disable Boost 2
					HAL_GPIO_WritePin(GPIOB, ChargeEN1_Pin, 0); 	// Disable Buck  2
					HAL_Delay(100);
					Bat2.Vstart = Bat2.Voltage;
					HAL_GPIO_WritePin(GPIOE, NMOS2_Pin, 1); 		// Turn on MOSFET 2
					HAL_Delay(2000);
					IRcheck2 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat2.Vend 		= Bat2.Voltage;
					Bat2.VinternalR = Bat2.Vstart - Bat2.Vend;
					Bat2.IRcurrent 	= Bat2.Vend / 10;
					Bat2.InternalR 	= (Bat2.VinternalR / Bat2.IRcurrent) * 1000; // In milli-Ohm
					if (Bat2.InternalR > 1000 || Bat2.InternalR < -1000)
						Bat2.InternalR = 1;
					HAL_GPIO_WritePin(GPIOE, NMOS2_Pin, 0); 		// Turn off MOSFET 2
			break;

			case 3: // Battery 3
					HAL_GPIO_WritePin(GPIOB, DischargeEN1_Pin, 0);	// Disable Boost 3
					HAL_GPIO_WritePin(GPIOB, ChargeEN1_Pin, 0); 	// Disable Buck  3
					HAL_Delay(100);
					Bat3.Vstart = Bat3.Voltage;
					HAL_GPIO_WritePin(GPIOE, NMOS3_Pin, 1); 		// Turn on MOSFET 3
					HAL_Delay(2000);
					IRcheck3 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat3.Vend 		= Bat3.Voltage;
					Bat3.VinternalR = Bat3.Vstart - Bat3.Vend;
					Bat3.IRcurrent 	= Bat3.Vend / 10;
					Bat3.InternalR 	= (Bat3.VinternalR / Bat3.IRcurrent) * 1000; // In milli-Ohm
					if (Bat3.InternalR > 1000 || Bat3.InternalR < -1000)
						Bat3.InternalR = 1;
					HAL_GPIO_WritePin(GPIOE, NMOS3_Pin, 0); 		// Turn off MOSFET 3

			break;

			case 4: // Battery 4
					HAL_GPIO_WritePin(GPIOD, DischargeEN1_Pin, 0);	// Disable Boost 4
					HAL_GPIO_WritePin(GPIOB, ChargeEN1_Pin, 0); 	// Disable Buck  4
					HAL_Delay(100);
					Bat4.Vstart = Bat4.Voltage;
					HAL_GPIO_WritePin(GPIOE, NMOS4_Pin, 1); 		// Turn on MOSFET 4
					HAL_Delay(2000);
					IRcheck4 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat4.Vend 		= Bat4.Voltage;
					Bat4.VinternalR = Bat4.Vstart - Bat4.Vend;
					Bat4.IRcurrent 	= Bat4.Vend / 10;
					Bat4.InternalR 	= (Bat4.VinternalR / Bat4.IRcurrent) * 1000; // In milli-Ohm
					if (Bat4.InternalR > 1000 || Bat4.InternalR < -1000)
						Bat4.InternalR = 1;
					HAL_GPIO_WritePin(GPIOE, NMOS4_Pin, 0); 		// Turn off MOSFET 4
			break;

			case 5: // Battery 5
					HAL_GPIO_WritePin(GPIOD, DischargeEN1_Pin, 0);	// Disable Boost 5
					HAL_GPIO_WritePin(GPIOD, ChargeEN1_Pin, 0); 	// Disable Buck  5
					HAL_Delay(100);
					Bat5.Vstart = Bat5.Voltage;
					HAL_GPIO_WritePin(GPIOB, NMOS5_Pin, 1); 		// Turn on MOSFET 5
					HAL_Delay(2000);
					IRcheck5 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat5.Vend 		= Bat5.Voltage;
					Bat5.VinternalR = Bat5.Vstart - Bat5.Vend;
					Bat5.IRcurrent 	= Bat5.Vend / 10;
					Bat5.InternalR 	= (Bat5.VinternalR / Bat5.IRcurrent) * 1000; // In milli-Ohm
					if (Bat5.InternalR > 1000 || Bat5.InternalR < -1000)
						Bat5.InternalR = 1;
					HAL_GPIO_WritePin(GPIOB, NMOS5_Pin, 0); 		// Turn off MOSFET 5
			break;

			case 6: // Battery 6
					HAL_GPIO_WritePin(GPIOC, DischargeEN1_Pin, 0);	// Disable Boost 6
					HAL_GPIO_WritePin(GPIOD, ChargeEN1_Pin, 0); 	// Disable Buck  6
					HAL_Delay(100);
					Bat6.Vstart = Bat6.Voltage;
					HAL_GPIO_WritePin(GPIOB, NMOS6_Pin, 1); 		// Turn on MOSFET 6
					HAL_Delay(2000);
					IRcheck6 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat6.Vend 		= Bat6.Voltage;
					Bat6.VinternalR = Bat6.Vstart - Bat6.Vend;
					Bat6.IRcurrent 	= Bat6.Vend / 10;
					Bat6.InternalR 	= (Bat6.VinternalR / Bat6.IRcurrent) * 1000; // In milli-Ohm
					if (Bat6.InternalR > 1000 || Bat6.InternalR < -1000)
						Bat6.InternalR = 1;
					HAL_GPIO_WritePin(GPIOB, NMOS6_Pin, 0); 		// Turn off MOSFET 6
			break;

			case 7: // Battery 7
					HAL_GPIO_WritePin(GPIOC, DischargeEN1_Pin, 0);	// Disable Boost 7
					HAL_GPIO_WritePin(GPIOC, ChargeEN1_Pin, 0); 	// Disable Buck  7
					HAL_Delay(100);
					Bat7.Vstart = Bat7.Voltage;
					HAL_GPIO_WritePin(GPIOC, NMOS7_Pin, 1); 		// Turn on MOSFET 7
					HAL_Delay(2000);
					IRcheck7 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat7.Vend 		= Bat7.Voltage;
					Bat7.VinternalR = Bat7.Vstart - Bat7.Vend;
					Bat7.IRcurrent 	= Bat7.Vend / 10;
					Bat7.InternalR 	= (Bat7.VinternalR / Bat7.IRcurrent) * 1000; // In milli-Ohm
					if (Bat7.InternalR > 1000 || Bat7.InternalR < -1000)
						Bat7.InternalR = 1;
					HAL_GPIO_WritePin(GPIOC, NMOS7_Pin, 0); 		// Turn off MOSFET 7
			break;

			case 8: // Battery 8
					HAL_GPIO_WritePin(GPIOC, DischargeEN1_Pin, 0);	// Disable Boost 8
					HAL_GPIO_WritePin(GPIOA, ChargeEN1_Pin, 0); 	// Disable Buck  8
					HAL_Delay(100);
					Bat8.Vstart = Bat8.Voltage;
					HAL_GPIO_WritePin(GPIOC, NMOS8_Pin, 1); 		// Turn on MOSFET 8
					HAL_Delay(2000);
					IRcheck8 = 0;
					for(int i = 0; i < 5; i++)
					{
						GetAllADC();
					}
					Bat8.Vend 		= Bat8.Voltage;
					Bat8.VinternalR = Bat8.Vstart - Bat8.Vend;
					Bat8.IRcurrent 	= Bat8.Vend / 10;
					Bat8.InternalR 	= (Bat8.VinternalR / Bat8.IRcurrent) * 1000; // In milli-Ohm
					if (Bat8.InternalR > 1000 || Bat8.InternalR < -1000)
						Bat8.InternalR = 1;
					HAL_GPIO_WritePin(GPIOC, NMOS8_Pin, 0); 		// Turn off MOSFET 8
			break;
			default:
		}
}


void Charge(uint8_t Bat)
{
	GetAllADC();
	Check();

	switch (Bat)
	{
		case 1: // Battery 1
				HAL_GPIO_WritePin(GPIOE, DischargeEN1_Pin, 0);		// Disable Boost 1
				if (Bat1.Detected == 1 && Bat1.ToLow == 0)
					{
						HAL_GPIO_WritePin(GPIOE, ChargeEN1_Pin, 1); // Enable Buck 1
						if (Bat1.Current > ChargeCurrent || Bat1.Voltage > 4.120)
						{
							ChargeVal1++;
							dac_setDACchannel(0, ChargeVal1);
						}
						if (Bat1.Current < ChargeCurrent && Bat1.Voltage < 4.120)
						{
							ChargeVal1--;
							dac_setDACchannel(0, ChargeVal1);
						}
					}
		break;

		case 2: // Battery 2
				HAL_GPIO_WritePin(GPIOB, DischargeEN2_Pin, 0);  // Disable Boost 2
				if (Bat2.Detected == 1 && Bat2.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOB, ChargeEN2_Pin, 1); // Enable Buck  2
					if (Bat2.Current > ChargeCurrent || Bat2.Voltage > 4.110)
					{
						ChargeVal2++;
						dac_setDACchannel(1, ChargeVal2);
					}
					if (Bat2.Current < ChargeCurrent && Bat2.Voltage < 4.110)
					{
						ChargeVal2--;
						dac_setDACchannel(1, ChargeVal2);
					}
				}
		break;

		case 3: // Battery 3
				HAL_GPIO_WritePin(GPIOB, DischargeEN3_Pin, 0);	// Disable Boost 3
				if (Bat3.Detected == 1 && Bat3.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOB, ChargeEN3_Pin, 1); // Enable Buck  3
					if (Bat3.Current > ChargeCurrent || Bat3.Voltage > 4.110)
					{
						ChargeVal3++;
						dac_setDACchannel(2, ChargeVal3);
					}
					if (Bat3.Current < ChargeCurrent && Bat3.Voltage < 4.110)
					{
						ChargeVal3--;
						dac_setDACchannel(2, ChargeVal3);
					}
				}
		break;

		case 4: // Battery 4
				HAL_GPIO_WritePin(GPIOD, DischargeEN4_Pin, 0);  // Disable Boost 4
				if (Bat4.Detected == 1 && Bat4.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOB, ChargeEN4_Pin, 1); // Enable Buck  4
					if (Bat4.Current > ChargeCurrent || Bat4.Voltage >= 4.120)
					{
						ChargeVal4++;
						dac_setDACchannel(3, ChargeVal4);
					}
					if (Bat4.Current < ChargeCurrent && Bat4.Voltage < 4.120)
					{
						ChargeVal4--;
						dac_setDACchannel(3, ChargeVal4);
					}
				}
		break;

		case 5: // Battery 5
				HAL_GPIO_WritePin(GPIOD, DischargeEN5_Pin, 0);	// Disable Boost 5
				if (Bat5.Detected == 1 && Bat5.ToLow == 0)//
				{
					HAL_GPIO_WritePin(GPIOD, ChargeEN5_Pin, 1); // Enable Buck  5
					if (Bat5.Current > ChargeCurrent || Bat5.Voltage > 4.110)
					{
						ChargeVal5++;
						dac_setDACchannel(4, ChargeVal5);
					}
					if (Bat5.Current < ChargeCurrent && Bat5.Voltage < 4.110)
					{
						ChargeVal5--;
						dac_setDACchannel(4, ChargeVal5);
					}
				}
		break;

		case 6: // Battery 6
				HAL_GPIO_WritePin(GPIOC, DischargeEN6_Pin, 0);  // Disable Boost 6
				if (Bat6.Detected == 1 && Bat6.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOD, ChargeEN6_Pin, 1); // Enable Buck  6
					if (Bat6.Current > ChargeCurrent || Bat6.Voltage >= 4.110)
					{
						ChargeVal6++;
						dac_setDACchannel(5, ChargeVal6);
					}
					if (Bat6.Current < ChargeCurrent && Bat6.Voltage < 4.110)
					{
						ChargeVal6--;
						dac_setDACchannel(5, ChargeVal6);
					}
				}
		break;

		case 7: // Battery 7
				HAL_GPIO_WritePin(GPIOC, DischargeEN7_Pin, 0);  // Disable Boost 7
				if (Bat7.Detected == 1 && Bat7.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOC, ChargeEN7_Pin, 1); // Enable Buck  7
					if (Bat7.Current > ChargeCurrent || Bat7.Voltage > 4.110)
					{
						ChargeVal7++;
						dac_setDACchannel(6, ChargeVal7);
					}
					if (Bat7.Current < ChargeCurrent && Bat7.Voltage < 4.110)
					{
						ChargeVal7--;
						dac_setDACchannel(6, ChargeVal7);
					}
				}
		break;

		case 8: // Battery 8
				HAL_GPIO_WritePin(GPIOC, DischargeEN8_Pin, 0);  // Disable Boost 8
				if (Bat8.Detected == 1 && Bat8.ToLow == 0)
				{
					HAL_GPIO_WritePin(GPIOA, ChargeEN8_Pin, 1); // Enable Buck  8
					if (Bat8.Current > ChargeCurrent || Bat8.Voltage > 4.110)
					{
						ChargeVal8++;
						dac_setDACchannel(7, ChargeVal8);
					}
					if (Bat8.Current < ChargeCurrent && Bat8.Voltage < 4.110)
					{
						ChargeVal8--;
						dac_setDACchannel(7, ChargeVal8);
					}
				}
		break;
		default:
	}
}


void Discharge(int Bat)
{
	switch (Bat)
	{
		case 1: // Battery 1
				HAL_GPIO_WritePin(GPIOE, ChargeEN1_Pin, 0); 		// Disable Buck  1
				if (Bat1.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOE, DischargeEN1_Pin, 1);	// Enable Boost 1

					if (Bat1.Current >= DischargeCurrent && Bat1.Voltage > MinBatVoltage)
					{
						dac_setDACchannel(0, DischargeVal1);
						DischargeVal1--;
					}

					if (Bat1.Current < DischargeCurrent-0.150 || Bat1.Voltage < MinBatVoltage)
					{
						DischargeVal1++;
						dac_setDACchannel(0, DischargeVal1);
					}
				}
				else
				{
					DischargeVal1 = 500;
				}
		break;

		case 2: // Battery 2
				HAL_GPIO_WritePin(GPIOB, ChargeEN2_Pin, 0); 		// Disable Buck  2
				if (Bat2.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOB, DischargeEN2_Pin, 1);	// Enable Boost 2

					if (Bat2.Current >= DischargeCurrent)
					{
						dac_setDACchannel(1, DischargeVal2);
						DischargeVal2--;
					}

					if (Bat2.Current < DischargeCurrent-0.150)
					{
						DischargeVal2++;
						dac_setDACchannel(1, DischargeVal2);
					}
				}
				else
				{
					DischargeVal2 = 500;
				}
		break;

		case 3: // Battery 3
				HAL_GPIO_WritePin(GPIOB, ChargeEN3_Pin, 0); 		// Disable Buck  3
				if (Bat3.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOB, DischargeEN3_Pin, 1);	// Enable Boost 3

					if (Bat3.Current >= DischargeCurrent)
					{
						dac_setDACchannel(2, DischargeVal3);
						DischargeVal3--;
					}

					if (Bat3.Current < DischargeCurrent-0.150)
					{
						DischargeVal3++;
						dac_setDACchannel(2, DischargeVal3);
					}
				}
				else
				{
					DischargeVal3 = 500;
				}
		break;

		case 4: // Battery 4
				HAL_GPIO_WritePin(GPIOB, ChargeEN4_Pin, 0); 		// Disable Buck  4
				if (Bat4.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOD, DischargeEN4_Pin, 1);	// Enable Boost 4
					if (Bat4.Current >= DischargeCurrent)
					{
						dac_setDACchannel(3, DischargeVal4);
						DischargeVal4--;
					}

					if (Bat4.Current < DischargeCurrent-0.150)
					{
						DischargeVal4++;
						dac_setDACchannel(3, DischargeVal4);
					}
				}
				else
				{
					DischargeVal4 = 500;
				}
		break;

		case 5: // Battery 5
				HAL_GPIO_WritePin(GPIOD, ChargeEN5_Pin, 0); 		// Disable Buck  5
				if (Bat5.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOD, DischargeEN5_Pin, 1);	// Enable Boost 5
					if (Bat5.Current >= DischargeCurrent)
					{
						dac_setDACchannel(4, DischargeVal5);
						DischargeVal5--;
					}

					if (Bat5.Current < DischargeCurrent-0.150)
					{
						DischargeVal5++;
						dac_setDACchannel(4, DischargeVal5);
					}
				}
				else
				{
					DischargeVal5 = 500;
				}
		break;

		case 6: // Battery 6
				HAL_GPIO_WritePin(GPIOD, ChargeEN6_Pin, 0); 		// Disable Buck  6
				if (Bat6.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOC, DischargeEN6_Pin, 1);  // Enable Boost 6
					if (Bat6.Current >= DischargeCurrent)
					{
						dac_setDACchannel(5, DischargeVal6);
						DischargeVal6--;
					}

					if (Bat6.Current < DischargeCurrent-0.150)
					{
						DischargeVal6++;
						dac_setDACchannel(5, DischargeVal6);
					}
				}
				else
				{
					DischargeVal6 = 500;
				}
		break;

		case 7: // Battery 7
			 	HAL_GPIO_WritePin(GPIOC, ChargeEN7_Pin, 0); 		// Disable Buck  7
			 	if (Bat7.Detected == 1)
			 	{
			 		HAL_GPIO_WritePin(GPIOC, DischargeEN7_Pin, 1);	// Enable Boost 7
			 		if (Bat7.Current >= DischargeCurrent)
			 		{
			 			dac_setDACchannel(6, DischargeVal7);
			 			DischargeVal7--;
			 		}

			 		if (Bat7.Current < DischargeCurrent-0.150)
			 		{
			 			DischargeVal7++;
			 			dac_setDACchannel(6, DischargeVal7);
			 		}
			 	}
			 	else
			 	{
			 		DischargeVal7 = 500;
			 	}
		break;

		case 8: // Battery 8
				HAL_GPIO_WritePin(GPIOA, ChargeEN8_Pin, 0); 		// Disable Buck  8
				if (Bat8.Detected == 1)
				{
					HAL_GPIO_WritePin(GPIOC, DischargeEN8_Pin, 1);	// Enable Boost 8
					if (Bat8.Current >= DischargeCurrent)
					{
						dac_setDACchannel(7, DischargeVal8);
						DischargeVal8--;
					}

					if (Bat8.Current < DischargeCurrent-0.150)
					{
						DischargeVal8++;
						dac_setDACchannel(7, DischargeVal8);
					}
				}
				else
				{
					DischargeVal8 = 500;
				}
		break;

		default:
	}
}


void Test(void)
{


	if (softTimer.flags & Flag20mS)
	{
		GetAllADC();
		Check();

		if (Bat1.Detected && IRcheck1)
			TestBat1 = 1;
		else if (Bat1.Detected == 0 || Bat1.ToLow || Bat1.ToHot)
		{
			TestBat1 = 0;
			LED1  	 = 1;
		}


		if (Bat2.Detected && IRcheck2)
			TestBat2 = 1;
		else if (Bat2.Detected == 0 || Bat2.ToLow || Bat2.ToHot)
		{
			TestBat2 = 0;
			LED2     = 1;
		}

		if (Bat3.Detected && IRcheck3)
			TestBat3 = 1;
		else if (Bat3.Detected == 0 || Bat3.ToLow || Bat3.ToHot)
		{
			TestBat3 = 0;
			LED3     = 1;
		}

		if (Bat4.Detected && IRcheck4)
			TestBat4 = 1;
		else if (Bat4.Detected == 0 || Bat4.ToLow || Bat4.ToHot)
		{
			TestBat4 = 0;
			LED4     = 1;
		}

		if (Bat5.Detected && IRcheck5)
			TestBat5 = 1;
		else if (Bat5.Detected == 0 || Bat5.ToLow || Bat5.ToHot)
		{
			TestBat5 = 0;
			LED5     = 1;
		}

		if (Bat6.Detected && IRcheck6)
			TestBat6 = 1;
		else if (Bat6.Detected == 0 || Bat6.ToLow || Bat6.ToHot)
		{
			TestBat6 = 0;
			LED6     = 1;
		}

		if (Bat7.Detected  && IRcheck7)
			TestBat7 = 1;
		else if (Bat7.Detected == 0 || Bat7.ToLow || Bat7.ToHot)
		{
			TestBat7 = 0;
			LED7     = 1;
		}

		if (Bat8.Detected && IRcheck8)
			TestBat8 = 1;
		else if (Bat8.Detected == 0 || Bat8.ToLow || Bat8.ToHot)
		{
			TestBat8 = 0;
			LED8     = 1;
		}

		switch (TestBat1)
		{
			case 1: // Internal Resistance
					InternalR(1);
					if (Bat1.Detected && Bat1.Full == 0)
						TestBat1 = 2;
			break;

			case 2: // Charge
					Charge(1);
					Bat1.Capacity = Bat1.Capacity + (Bat1.Current / 180);
					if (Bat1.Full)
						TestBat1 = 3;
			break;

			case 3: // Discharge
					if (Bat1.Capacity > 10)
					{
						ChargeCapacity1 = Bat1.Capacity;
						InternalR(1);
						Bat1.Capacity = 0;
					}
					Discharge(1);
					Bat1.Capacity = Bat1.Capacity + (Bat1.Current / 180);
			break;
			default:
		}

		switch (TestBat2)
		{
			case 1: // Internal Resistance
					InternalR(2);
					if (Bat2.Detected && Bat2.Full == 0)
						TestBat2 = 2;
			break;

			case 2: // Charge
					Charge(2);
					LED2 = 1;
					Bat2.Capacity = Bat2.Capacity + (Bat2.Current / 180);
					if (Bat2.Full)
						TestBat2 = 3;
			break;

			case 3: // Discharge
					LED2 = 1;
					if (Bat2.Capacity > 10)
					{
						ChargeCapacity2 = Bat2.Capacity;
						InternalR(2);
						Bat2.Capacity = 0;
					}
					Discharge(2);
					Bat2.Capacity = Bat2.Capacity + (Bat2.Current / 180);
			break;
			default:
		}

		switch (TestBat3)
		{
			case 1: // Internal Resistance
					InternalR(3);
					if (Bat3.Detected && Bat3.Full == 0)
						TestBat3 = 2;
			break;

			case 2: // Charge
					Charge(3);
					LED3 = 1;
					Bat3.Capacity = Bat3.Capacity + (Bat3.Current / 180);
					if (Bat3.Full)
						TestBat3 = 3;
			break;

			case 3: // Discharge
					LED3 = 1;
					if (Bat3.Capacity > 10)
					{
						ChargeCapacity3 = Bat3.Capacity;
						InternalR(3);
						Bat3.Capacity = 0;
					}
					Discharge(3);
					Bat3.Capacity = Bat3.Capacity + (Bat3.Current / 180);
			break;
			default:
		}

		switch (TestBat4)
		{

			case 1: // Internal Resistance
					InternalR(4);
					if (Bat4.Detected && Bat4.Full == 0)
						TestBat4 = 2;
			break;

			case 2: // Charge
					Charge(4);
					LED4 = 1;
					Bat4.Capacity = Bat4.Capacity + (Bat4.Current / 180);
					if (Bat4.Full)
						TestBat4 = 3;
			break;

			case 3: // Discharge
					LED4 = 1;
					if (Bat4.Capacity > 10)
					{
						ChargeCapacity4 = Bat4.Capacity;
						InternalR(4);
						Bat4.Capacity = 0;
					}
					Discharge(4);
					Bat4.Capacity = Bat4.Capacity + (Bat4.Current / 180);
			break;
			default:
		}

		switch (TestBat5)
		{

			case 1: // Internal Resistance
					InternalR(5);
					if (Bat5.Detected && Bat5.Full == 0)
						TestBat5 = 2;
			break;

			case 2: // Charge
					Charge(5);
					LED5 = 1;
					Bat5.Capacity = Bat5.Capacity + (Bat5.Current / 180);
					if (Bat5.Full)
						TestBat5 = 3;
			break;

			case 3: // Discharge
					LED5 = 1;
					if (Bat5.Capacity > 10)
					{
						ChargeCapacity5 = Bat5.Capacity;
						InternalR(5);
						Bat5.Capacity = 0;
					}
					Discharge(5);
					Bat5.Capacity = Bat5.Capacity + (Bat5.Current / 180);
			break;
			default:
		}

		switch (TestBat6)
		{
			case 1: // Internal Resistance
					InternalR(6);
					if (Bat6.Detected && Bat6.Full == 0)
						TestBat6 = 2;
			break;

			case 2: // Charge
					Charge(6);
					LED6 = 1;
					Bat6.Capacity = Bat6.Capacity + (Bat6.Current / 180);
					if (Bat6.Full)
						TestBat6 = 3;
			break;

			case 3: // Discharge
					LED6 = 1;
					if (Bat6.Capacity > 10)
					{
						ChargeCapacity6 = Bat6.Capacity;
						InternalR(6);
						Bat6.Capacity = 0;
					}
					Discharge(6);
					Bat6.Capacity = Bat6.Capacity + (Bat6.Current / 180);
			break;
			default:
		}

		switch (TestBat7)
		{
			case 1: // Internal Resistance
					InternalR(7);
					if (Bat7.Detected && Bat7.Full == 0)
						TestBat7 = 2;
			break;

			case 2: // Charge
					Charge(7);
					LED7 = 1;
					Bat7.Capacity = Bat7.Capacity + (Bat7.Current / 180);
					if (Bat7.Full)
						TestBat7 = 3;
			break;

			case 3: // Discharge
					LED7 = 1;
					if (Bat7.Capacity > 10)
					{
						ChargeCapacity7 = Bat7.Capacity;
						InternalR(7);
						Bat7.Capacity = 0;
					}
					Discharge(7);
					Bat7.Capacity = Bat7.Capacity + (Bat7.Current / 180);
			break;
			default:
		}

		switch (TestBat8)
		{

			case 1: // Internal Resistance
					InternalR(8);
					if (Bat8.Detected && Bat8.Full == 0)
						TestBat8 = 2;
			break;

			case 2: // Charge
					Charge(8);
					LED8 = 1;
					Bat8.Capacity = Bat8.Capacity + (Bat8.Current / 180);
					if (Bat8.Full)
						TestBat8 = 3;
			break;

			case 3: // Discharge
					LED8 = 1;
					if (Bat8.Capacity > 10)
					{
						ChargeCapacity8 = Bat8.Capacity;
						InternalR(8);
						Bat8.Capacity = 0;
					}
					Discharge(8);
					Bat8.Capacity = Bat8.Capacity + (Bat8.Current / 180);
			break;
			default:
		}
		softTimer.flags &= ~Flag20mS;
	}

	if (softTimer.flags & Flag1000mS)
	{
		SendUART(Bat1.Voltage, Bat1.Current, Bat1.Temperature, Bat1.InternalR, Bat1.Capacity,
				 Bat2.Voltage, Bat2.Current, Bat2.Temperature, Bat2.InternalR, Bat2.Capacity,
				 Bat3.Voltage, Bat3.Current, Bat3.Temperature, Bat3.InternalR, Bat3.Capacity,
				 Bat4.Voltage, Bat4.Current, Bat4.Temperature, Bat4.InternalR, Bat4.Capacity,
				 Bat5.Voltage, Bat5.Current, Bat5.Temperature, Bat5.InternalR, Bat5.Capacity,
				 Bat6.Voltage, Bat6.Current, Bat6.Temperature, Bat6.InternalR, Bat6.Capacity,
				 Bat7.Voltage, Bat7.Current, Bat7.Temperature, Bat7.InternalR, Bat7.Capacity,
				 Bat8.Voltage, Bat8.Current, Bat8.Temperature, Bat8.InternalR, Bat8.Capacity);

		HAL_Delay(1);
		softTimer.flags &= ~Flag1000mS;
	}
}
