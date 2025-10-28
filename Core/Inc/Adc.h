#ifndef INC_ADC_H_
#define INC_ADC_H_

#include "stm32l1xx_hal.h"
#include "main.h"
#include <stdint.h>
#include <stdbool.h>


void GetTemp (void);
void GetAllADC(void);
void GetVoltage(void);
void GetCurrent(void);



#endif /* INC_TIMERS_H_ */




//	#define BUFF_1_SIZE 		3				// buffer size for running avg. filter 1 (noise reduction)
//	#define BUFF_2_SIZE 		15				// buffer size for running avg. filter 2 (slow filter)
//
//	#define ACCU_DROP_DIFF		(-95)			// voltage drop after engine start
//	#define ACCU_RISE_DIFF		60				// voltage rise after ignition key release
//	#define ENGINE_OFF_DIFF		(-25)			// voltage drop after engine turned off
//	#define RISE_MINIMUM		270				// minimum value above drop value to detect rise
//	#define DROP_SAMPLES		4				// minimal amount of samples for drop duration
//	#define RISE_SAMPLES		2				// minimal amount of samples for rise duration after key release
//
//	#define NO_CHARGE_TIMEOUT	400				// timer counter limit after ignition key release (in ms)
//	#define DROP_MINIMAL_SLEEP	(-40)			// minimal drop value to trigger MCU to get out of sleep mode
//
//	// ADC statemachine defines
//	#define ENGINE_IDLE			1				// battery voltage idle --> engine off
//	#define ENGINE_DROP			2				// battery voltage drop --> possible turning iginition key
//	#define ENGINE_KEYREL		3				// battery voltage rise after drop --> possible key release after engine start
//	#define ENGINE_RUNNING		4				// battery voltage rise above idle level --> battery charging from alternator (engine runs)
//


//	extern ADC_HandleTypeDef hadc;

//	void AdcInit();
//	void ADC_StateMachine(signed short filter_diff, uint16_t fast_filter_out);
//	uint16_t Filter_runningAvg(CIRCBUFFER *buff, uint16_t new_value);
//	void GetTemperature();
//	void CheckBattery();
//	void CheckPowerTemp();

//	uint16_t adc_val;
//	uint16_t adc_buff1[BUFF_1_SIZE];
//	uint16_t adc_buff2[BUFF_2_SIZE];

//	uint16_t filter1_out;
//	uint16_t filter2_out;
//	signed short filter_diff; 		// needs to be signed for negative values!


//	typedef struct {
//		uint16_t 		AdcVal;
//		uint16_t 		CurrentVoltage;
//		uint16_t 		CurrentVoltageMin;
//		float 			ADCxFactorIsVolt;
//		uint16_t 		ToLowTriggerTmr;
//		uint16_t 		ToLowRecoverTmr;
//	}BAT;
//
//	BAT battery;

/*	typedef struct {
		unsigned char 	Status;
		uint8_t 		drop_timer;	   			// for counting the samples during drop phase
		uint8_t 		rise_timer;	   			// for counting the samples during rise phase (after key release)
		uint16_t 		pre_drop_val; 			// for storing adc_val before voltage drop (start at maximum)
		uint16_t 		drop_val;				// for storing the adc_val of voltage drop (approximation of minimum)
		uint16_t 		half_drop_depth;		// for storing the depth of half the drop
		uint16_t		no_charge_tmr;			// to check if the motor went off after start
	}ENGINE;

	ENGINE Engine;

	typedef struct
	{
		uint16_t * elements;	// pointer to buffer-array (const, so pointer value can't be modified)
		uint8_t size;       		// size of buffer
		uint8_t curr_index; 		// current index of last element in buffer
		uint32_t sum;				// sum of all the elements in the buffer
	} CIRCBUFFER;

	CIRCBUFFER circ_buff1;
	CIRCBUFFER circ_buff2;
*/


//#endif /* INC_ADC_H_ */
