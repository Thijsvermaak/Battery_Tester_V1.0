/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define NMOS1_Pin GPIO_PIN_2
#define NMOS1_GPIO_Port GPIOE
#define NMOS2_Pin GPIO_PIN_3
#define NMOS2_GPIO_Port GPIOE
#define NMOS3_Pin GPIO_PIN_4
#define NMOS3_GPIO_Port GPIOE
#define Test1_Pin GPIO_PIN_5
#define Test1_GPIO_Port GPIOE
#define Test2_Pin GPIO_PIN_6
#define Test2_GPIO_Port GPIOE
#define Test3_Pin GPIO_PIN_13
#define Test3_GPIO_Port GPIOC
#define Test4_Pin GPIO_PIN_14
#define Test4_GPIO_Port GPIOC
#define Bat1Current_Pin GPIO_PIN_0
#define Bat1Current_GPIO_Port GPIOC
#define Bat1__Pin GPIO_PIN_1
#define Bat1__GPIO_Port GPIOC
#define NTC1__Pin GPIO_PIN_2
#define NTC1__GPIO_Port GPIOC
#define Bat2Current_Pin GPIO_PIN_3
#define Bat2Current_GPIO_Port GPIOC
#define Bat2__Pin GPIO_PIN_0
#define Bat2__GPIO_Port GPIOA
#define NTC2__Pin GPIO_PIN_1
#define NTC2__GPIO_Port GPIOA
#define Bat3Current_Pin GPIO_PIN_2
#define Bat3Current_GPIO_Port GPIOA
#define Bat3__Pin GPIO_PIN_3
#define Bat3__GPIO_Port GPIOA
#define NTC3__Pin GPIO_PIN_4
#define NTC3__GPIO_Port GPIOA
#define Bat4Current_Pin GPIO_PIN_5
#define Bat4Current_GPIO_Port GPIOA
#define Bat4__Pin GPIO_PIN_6
#define Bat4__GPIO_Port GPIOA
#define NTC4__Pin GPIO_PIN_7
#define NTC4__GPIO_Port GPIOA
#define Bat5Current_Pin GPIO_PIN_4
#define Bat5Current_GPIO_Port GPIOC
#define Bat5__Pin GPIO_PIN_5
#define Bat5__GPIO_Port GPIOC
#define NTC5__Pin GPIO_PIN_0
#define NTC5__GPIO_Port GPIOB
#define Bat6Current_Pin GPIO_PIN_1
#define Bat6Current_GPIO_Port GPIOB
#define Bat6__Pin GPIO_PIN_7
#define Bat6__GPIO_Port GPIOE
#define NTC6__Pin GPIO_PIN_8
#define NTC6__GPIO_Port GPIOE
#define Bat7Current_Pin GPIO_PIN_9
#define Bat7Current_GPIO_Port GPIOE
#define Bat7__Pin GPIO_PIN_10
#define Bat7__GPIO_Port GPIOE
#define NMOS4_Pin GPIO_PIN_11
#define NMOS4_GPIO_Port GPIOE
#define DAC_NCS_Pin GPIO_PIN_12
#define DAC_NCS_GPIO_Port GPIOE
#define DAC_CLK_Pin GPIO_PIN_13
#define DAC_CLK_GPIO_Port GPIOE
#define DAC_MISO_Pin GPIO_PIN_14
#define DAC_MISO_GPIO_Port GPIOE
#define DAC_MOSI_Pin GPIO_PIN_15
#define DAC_MOSI_GPIO_Port GPIOE
#define NMOS5_Pin GPIO_PIN_10
#define NMOS5_GPIO_Port GPIOB
#define NMOS6_Pin GPIO_PIN_11
#define NMOS6_GPIO_Port GPIOB
#define NTC7__Pin GPIO_PIN_12
#define NTC7__GPIO_Port GPIOB
#define Bat8Current_Pin GPIO_PIN_13
#define Bat8Current_GPIO_Port GPIOB
#define Bat8__Pin GPIO_PIN_14
#define Bat8__GPIO_Port GPIOB
#define NTC8__Pin GPIO_PIN_15
#define NTC8__GPIO_Port GPIOB
#define LED1_Pin GPIO_PIN_8
#define LED1_GPIO_Port GPIOD
#define LED2_Pin GPIO_PIN_9
#define LED2_GPIO_Port GPIOD
#define LED3_Pin GPIO_PIN_10
#define LED3_GPIO_Port GPIOD
#define LED4_Pin GPIO_PIN_11
#define LED4_GPIO_Port GPIOD
#define LED5_Pin GPIO_PIN_12
#define LED5_GPIO_Port GPIOD
#define LED6_Pin GPIO_PIN_13
#define LED6_GPIO_Port GPIOD
#define LED7_Pin GPIO_PIN_14
#define LED7_GPIO_Port GPIOD
#define LED8_Pin GPIO_PIN_15
#define LED8_GPIO_Port GPIOD
#define Buzzer_Pin GPIO_PIN_6
#define Buzzer_GPIO_Port GPIOC
#define NMOS7_Pin GPIO_PIN_7
#define NMOS7_GPIO_Port GPIOC
#define NMOS8_Pin GPIO_PIN_8
#define NMOS8_GPIO_Port GPIOC
#define DischargeEN8_Pin GPIO_PIN_9
#define DischargeEN8_GPIO_Port GPIOC
#define DebugTE_Pin GPIO_PIN_8
#define DebugTE_GPIO_Port GPIOA
#define DebugTX_Pin GPIO_PIN_9
#define DebugTX_GPIO_Port GPIOA
#define DebugRX_Pin GPIO_PIN_10
#define DebugRX_GPIO_Port GPIOA
#define DebugNRE_Pin GPIO_PIN_11
#define DebugNRE_GPIO_Port GPIOA
#define ChargeEN8_Pin GPIO_PIN_12
#define ChargeEN8_GPIO_Port GPIOA
#define JTMS_SWDIO_Pin GPIO_PIN_13
#define JTMS_SWDIO_GPIO_Port GPIOA
#define JTCK_SWCLK_Pin GPIO_PIN_14
#define JTCK_SWCLK_GPIO_Port GPIOA
#define JTDI_Pin GPIO_PIN_15
#define JTDI_GPIO_Port GPIOA
#define DischargeEN7_Pin GPIO_PIN_10
#define DischargeEN7_GPIO_Port GPIOC
#define ChargeEN7_Pin GPIO_PIN_11
#define ChargeEN7_GPIO_Port GPIOC
#define DischargeEN6_Pin GPIO_PIN_12
#define DischargeEN6_GPIO_Port GPIOC
#define ChargeEN6_Pin GPIO_PIN_0
#define ChargeEN6_GPIO_Port GPIOD
#define DischargeEN5_Pin GPIO_PIN_1
#define DischargeEN5_GPIO_Port GPIOD
#define ChargeEN5_Pin GPIO_PIN_2
#define ChargeEN5_GPIO_Port GPIOD
#define LinkNRE_Pin GPIO_PIN_3
#define LinkNRE_GPIO_Port GPIOD
#define LinkTE_Pin GPIO_PIN_4
#define LinkTE_GPIO_Port GPIOD
#define LinkTX_Pin GPIO_PIN_5
#define LinkTX_GPIO_Port GPIOD
#define LinkRX_Pin GPIO_PIN_6
#define LinkRX_GPIO_Port GPIOD
#define DischargeEN4_Pin GPIO_PIN_7
#define DischargeEN4_GPIO_Port GPIOD
#define JTDO_Pin GPIO_PIN_3
#define JTDO_GPIO_Port GPIOB
#define NJTRST_Pin GPIO_PIN_4
#define NJTRST_GPIO_Port GPIOB
#define ChargeEN4_Pin GPIO_PIN_5
#define ChargeEN4_GPIO_Port GPIOB
#define DischargeEN3_Pin GPIO_PIN_6
#define DischargeEN3_GPIO_Port GPIOB
#define ChargeEN3_Pin GPIO_PIN_7
#define ChargeEN3_GPIO_Port GPIOB
#define DischargeEN2_Pin GPIO_PIN_8
#define DischargeEN2_GPIO_Port GPIOB
#define ChargeEN2_Pin GPIO_PIN_9
#define ChargeEN2_GPIO_Port GPIOB
#define DischargeEN1_Pin GPIO_PIN_0
#define DischargeEN1_GPIO_Port GPIOE
#define ChargeEN1_Pin GPIO_PIN_1
#define ChargeEN1_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */
void ADC_StartConversion(void);

//struct ADCvalue
//{
//	int ADCtemperature;
//	int ADCcurrent;
//	int ADCvoltage;
//};
//extern struct ADCvalue ADCbat1;
//extern struct ADCvalue Bat2;
//extern struct ADCvalue Bat3;
//extern struct ADCvalue Bat4;
//extern struct ADCvalue Bat5;
//extern struct ADCvalue Bat6;
//extern struct ADCvalue Bat7;
//extern struct ADCvalue Bat8;

struct BatteryValues
{
	float Temperature;
	float Current;
	float DisCurrent;
	float Voltage;
	float InternalR;
	float VinternalR;
	float Vstart;
	float Vend;
	float Vshunt;
	float IRcurrent;
	float Capacity;
	int ADCtemperature;
	int ADCcurrent;
	int ADCvoltage;
	int Detected;
	int ToLow;
	int ToHot;
	int Full;
};
extern struct BatteryValues Bat1;
extern struct BatteryValues Bat2;
extern struct BatteryValues Bat3;
extern struct BatteryValues Bat4;
extern struct BatteryValues Bat5;
extern struct BatteryValues Bat6;
extern struct BatteryValues Bat7;
extern struct BatteryValues Bat8;

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
