/*
 * Adc.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Set all ADC values and calculate temperature, voltage and current
 */

#include "main.h"
#include "Adc.h"
#include "Timer.h"

#include <stdio.h>
#include <math.h>

#define NumOfChannels 	 24
#define VchargeMax	 	 6.71
#define VADCMax		 	 3.34
#define ADCvalMax	 	 4095
#define CurrentOffSet1 	 2146.2
#define CurrentOffSet2 	 2130
#define CurrentOffSet3 	 2126.3
#define CurrentOffSet4 	 2136.2
#define CurrentOffSet5 	 2133.8
#define CurrentOffSet6 	 2140
#define CurrentOffSet7	 2132.5
#define CurrentOffSet8 	 2140
#define DisCurrentOffSet 1.65
#define BufSize			 50
#define NTC_R25			 10000
#define NTC_R1			 10000
#define NTC_Beta		 3977
#define NTC_T25			 298.15
#define KelvinToCelcius  272.15

// Declared in main.c
extern ADC_HandleTypeDef hadc;

struct BatteryValues Bat1;
struct BatteryValues Bat2;
struct BatteryValues Bat3;
struct BatteryValues Bat4;
struct BatteryValues Bat5;
struct BatteryValues Bat6;
struct BatteryValues Bat7;
struct BatteryValues Bat8;

int ADCcomplete = 1;  // set by callback
static uint32_t ADC_VAL[NumOfChannels];

int indx = 0;
int TempBat1;
unsigned int TempVariable = 0;
unsigned int TempConstant = 0;
int test = 0;

float BuckEN = 4.9;
float Temperaturebuf[BufSize];
float Voltagebuf[BufSize];
float Currentbuf[BufSize];
float Sum;
float TestCurrent;
int i;

float rounded;

void GetAllADC(void)
{
	if (softTimer.flags & Flag20mS)
	{
		softTimer.flags &= ~Flag20mS;

		if (ADCcomplete)
		{
			ADCcomplete = 0;
			HAL_ADC_Start_DMA(&hadc, ADC_VAL, NumOfChannels);
		}
	}
	Bat1.ADCcurrent 	= ADC_VAL[0];
	Bat1.ADCvoltage 	= ADC_VAL[1];
	Bat1.ADCtemperature	= ADC_VAL[2];
	Bat2.ADCcurrent 	= ADC_VAL[3];
	Bat2.ADCvoltage 	= ADC_VAL[4];
	Bat2.ADCtemperature	= ADC_VAL[5];
	Bat3.ADCcurrent 	= ADC_VAL[6];
	Bat3.ADCvoltage 	= ADC_VAL[7];
	Bat3.ADCtemperature	= ADC_VAL[8];
	Bat4.ADCcurrent		= ADC_VAL[9];
	Bat4.ADCvoltage 	= ADC_VAL[10];
	Bat4.ADCtemperature	= ADC_VAL[11];
	Bat5.ADCcurrent 	= ADC_VAL[12];
	Bat5.ADCvoltage 	= ADC_VAL[13];
	Bat5.ADCtemperature	= ADC_VAL[14];
	Bat6.ADCcurrent 	= ADC_VAL[15];
	Bat6.ADCvoltage 	= ADC_VAL[16];
	Bat6.ADCtemperature	= ADC_VAL[17];
	Bat7.ADCcurrent 	= ADC_VAL[18];
	Bat7.ADCvoltage 	= ADC_VAL[19];
	Bat7.ADCtemperature	= ADC_VAL[20];
	Bat8.ADCcurrent 	= ADC_VAL[21];
	Bat8.ADCvoltage 	= ADC_VAL[22];
	Bat8.ADCtemperature	= ADC_VAL[23];

	GetTemp();
	GetCurrent();
	GetVoltage();
}


void GetTemp (void)
{
	float NTC1voltage = (VADCMax/ADCvalMax) * Bat1.ADCtemperature;
	double NTC1_R = (NTC1voltage * NTC_R1) / (VADCMax - NTC1voltage);

	float NTC2voltage = (VADCMax/ADCvalMax) * Bat2.ADCtemperature;
	double NTC2_R = (NTC2voltage * NTC_R1) / (VADCMax - NTC2voltage);

	float NTC3voltage = (VADCMax/ADCvalMax) * Bat3.ADCtemperature;
	double NTC3_R = (NTC3voltage * NTC_R1) / (VADCMax - NTC3voltage);

	float NTC4voltage = (VADCMax/ADCvalMax) * Bat4.ADCtemperature;
	double NTC4_R = (NTC4voltage * NTC_R1) / (VADCMax - NTC4voltage);

	float NTC5voltage = (VADCMax/ADCvalMax) * Bat5.ADCtemperature;
	double NTC5_R = (NTC5voltage * NTC_R1) / (VADCMax - NTC5voltage);

	float NTC6voltage = (VADCMax/ADCvalMax) * Bat6.ADCtemperature;
	double NTC6_R = (NTC6voltage * NTC_R1) / (VADCMax - NTC6voltage);

	float NTC7voltage = (VADCMax/ADCvalMax) * Bat7.ADCtemperature;
	double NTC7_R = (NTC7voltage * NTC_R1) / (VADCMax - NTC7voltage);

	float NTC8voltage = (VADCMax/ADCvalMax) * Bat8.ADCtemperature;
	double NTC8_R = (NTC8voltage * NTC_R1) / (VADCMax - NTC8voltage);

	// Temperature Battery 1
	if (HAL_GPIO_ReadPin(GPIOE, ChargeEN1_Pin))
		Bat1.Temperature = (1 / ((log(NTC1_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius + 0.25;
	else
		Bat1.Temperature = (1 / ((log(NTC1_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.34;

	// Temperature Battery 2
	if (HAL_GPIO_ReadPin(GPIOB, ChargeEN2_Pin))
		Bat2.Temperature = (1 / ((log(NTC2_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius;
	else
		Bat2.Temperature = (1 / ((log(NTC2_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.55;

	// Temperature Battery 3
	if (HAL_GPIO_ReadPin(GPIOB, ChargeEN3_Pin))
		Bat3.Temperature = (1 / ((log(NTC3_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 0.14;
	else
		Bat3.Temperature = (1 / ((log(NTC3_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.70;

	// Temperature Battery 4
	if (HAL_GPIO_ReadPin(GPIOB, ChargeEN4_Pin))
		Bat4.Temperature = (1 / ((log(NTC4_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 0.02;
	else
		Bat4.Temperature = (1 / ((log(NTC4_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.55;

	// Temperature Battery 5
	if (HAL_GPIO_ReadPin(GPIOD, ChargeEN5_Pin))
		Bat5.Temperature = (1 / ((log(NTC5_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius;
	else
		Bat5.Temperature = (1 / ((log(NTC5_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.6;

	// Temperature Battery 6
	if (HAL_GPIO_ReadPin(GPIOD, ChargeEN6_Pin))
		Bat6.Temperature = (1 / ((log(NTC6_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius + 0.19;
	else
		Bat6.Temperature = (1 / ((log(NTC6_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.41;

	// Temperature Battery 7
	if (HAL_GPIO_ReadPin(GPIOC, ChargeEN7_Pin))
		Bat7.Temperature = (1 / ((log(NTC7_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius + 0.15;
	else
		Bat7.Temperature = (1 / ((log(NTC7_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.38;

	// Temperature Battery 8
	if (HAL_GPIO_ReadPin(GPIOA, ChargeEN8_Pin))
		Bat8.Temperature = (1 / ((log(NTC8_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius + 0.21;
	else
		Bat8.Temperature = (1 / ((log(NTC8_R / NTC_R25) / NTC_Beta) + (1 / NTC_T25))) - KelvinToCelcius - 4.39;
}


void GetCurrent(void)
{
	Bat1.Current = (Bat1.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat2.Current = (Bat2.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat3.Current = (Bat3.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat4.Current = (Bat4.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat5.Current = (Bat5.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat6.Current = (Bat6.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat7.Current = (Bat7.ADCcurrent - 2052) / (-155.8) * (-1);
	Bat8.Current = (Bat8.ADCcurrent - 2052) / (-155.8) * (-1);
}


void GetVoltage(void)
{
	Bat1.Vshunt = Bat1.Current / 100;
	Bat2.Vshunt = Bat2.Current / 100;
	Bat3.Vshunt = Bat3.Current / 100;
	Bat4.Vshunt = Bat4.Current / 100;
	Bat5.Vshunt = Bat5.Current / 100;
	Bat6.Vshunt = Bat6.Current / 100;
	Bat7.Vshunt = Bat7.Current / 100;
	Bat8.Vshunt = Bat8.Current / 100;

	Bat1.Voltage = (VchargeMax/ADCvalMax)*Bat1.ADCvoltage - Bat1.Vshunt;
	Bat2.Voltage = (VchargeMax/ADCvalMax)*Bat2.ADCvoltage - Bat2.Vshunt;
	Bat3.Voltage = (VchargeMax/ADCvalMax)*Bat3.ADCvoltage - Bat3.Vshunt;
	Bat4.Voltage = (VchargeMax/ADCvalMax)*Bat4.ADCvoltage - Bat4.Vshunt;
	Bat5.Voltage = (VchargeMax/ADCvalMax)*Bat5.ADCvoltage - Bat5.Vshunt;
	Bat6.Voltage = (VchargeMax/ADCvalMax)*Bat6.ADCvoltage - Bat6.Vshunt;
	Bat7.Voltage = (VchargeMax/ADCvalMax)*Bat7.ADCvoltage - Bat7.Vshunt;
	Bat8.Voltage = (VchargeMax/ADCvalMax)*Bat8.ADCvoltage - Bat8.Vshunt;
}
