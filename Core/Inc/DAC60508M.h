/*
 * DAC60508M.h
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Header file for DAC60508M.c
 */

#ifndef DAC60508M_H__
#define DAC60508M_H__

	#include <stdint.h>
	#include <stdbool.h>

	#define DAC_CHANNELS_MAX 8

	// Register enumerations
	typedef enum
	{
		DAC_REG_NOP			= 0x00,
		DAC_REG_ID			= 0x01,
		DAC_REG_SYNC		= 0x02,
		DAC_REG_CONFIG		= 0x03,
		DAC_REG_GAIN		= 0x04,
		DAC_REG_TRIGGER		= 0x05,
		DAC_REG_BROADCAST	= 0x06,
		DAC_REG_STATUS		= 0x07,
		DAC_REG_CH0			= 0x08,
		DAC_REG_CH1			= 0x09,
		DAC_REG_CH2			= 0x0A,
		DAC_REG_CH3			= 0x0B,
		DAC_REG_CH4			= 0x0C,
		DAC_REG_CH5			= 0x0D,
		DAC_REG_CH6			= 0x0E,
		DAC_REG_CH7			= 0x0F,
	}DAC_REGISTERS_e;


	void dac_write(uint8_t reg, uint16_t data);
	uint16_t dac_read(uint8_t reg);
	void dac_reset(void);
	void dac_gain(void);
	void dac_broadcast(uint16_t adcVal);
	void dac_setDACchannel(uint8_t channel, uint16_t adcVal);
	uint16_t dac_read_id(void);
	void DAC_Init(void);

#endif // DAC60508M_H__
