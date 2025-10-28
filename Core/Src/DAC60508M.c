/*
 * DAC60508M.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Thijs Vermaak
 *     Company: BatReuse
 * Discription: Initialise the DAC and set registers
 */

#include "DAC60508M.h"
#include "main.h"

// Declared in main.c
extern SPI_HandleTypeDef hspi1;


/**
 * @brief Write a register with a given value. See enum DAC_REGISTERS_e for register definitions.
 */
void dac_write(uint8_t reg, uint16_t data)
{
	static uint8_t write_msg[3] = {0, 0, 0};
	write_msg[0] = reg;
	write_msg[1] = (data >> 8);
	write_msg[2] = (data >> 0);

	HAL_GPIO_WritePin(DAC_NCS_GPIO_Port, DAC_NCS_Pin, 0);
	HAL_SPI_Transmit(&hspi1, write_msg, sizeof(write_msg), 100);
	HAL_GPIO_WritePin(DAC_NCS_GPIO_Port, DAC_NCS_Pin, 1);
}


/**
 * @brief Read a register and return the uint16_t value. See enum DAC_REGISTERS_e for register definitions.
 */
uint16_t dac_read(uint8_t reg)
{
	static uint8_t tx[3] = {0, 0, 0};
	static uint8_t rx[3] = {0, 0, 0};

	// Set read bit for read operation with the register value and write 0x0000 as payload
	dac_write(reg | 0x80, 0x00);

	HAL_Delay(1);

	// Send an empty message to retrieve the requested data
	HAL_GPIO_WritePin(GPIOE, DAC_NCS_Pin, 0);
	const HAL_StatusTypeDef ret = HAL_SPI_TransmitReceive(&hspi1, tx, rx, sizeof(tx), 1000);  //0xFFFF
	HAL_GPIO_WritePin(GPIOE, DAC_NCS_Pin, 1);

	(void) ret;

	// Create the uint16_t result from the received bytes
	return ((uint16_t)rx[1]) << 8 | ((uint16_t)rx[2]);
}


/***
 * @brief Software reset the DAC
 */
void dac_reset(void)
{
	// 0x05, 0x01, 0x0A
	dac_write(DAC_REG_TRIGGER, 0x000A);
	HAL_Delay(100);
}


/***
 * @brief Software gain register of the DAC
 * Reference divider is 2
 * Gain is 1
 */
void dac_gain(void)
{
	dac_write(DAC_REG_GAIN, 0x0100);
	HAL_Delay(100);
}


/***
 * @brief Sets all channels to the given value
 * @input Give the 12-bit ADC value to set on all channels
 */
void dac_broadcast(uint16_t adcVal)
{
	if(adcVal > 4095)
	{
		adcVal = 4095;
	}

	// Shift by four bytes to MSB align the 12-bit ADC value
	adcVal = adcVal << 4;

	dac_write(DAC_REG_BROADCAST, adcVal);
}


/***
 * @brief set the ADC channel to the given value
 * @input channel 0 - 8
 * 		  adcValue 0-4095 12bit ADC range
 */
void dac_setDACchannel(uint8_t channel, uint16_t adcVal)
{
	if(channel > 8)
	{
		channel = 0;
	}

	if(adcVal > 4095)
	{
		adcVal = 4095;
	}

	// Shift by four bytes, since the ADC is MSB aligned
	adcVal = adcVal << 4;

	dac_write(DAC_REG_CH0 + channel, adcVal);
}


/**
 * @Brief function to read the SPI DAC's Device ID register
 */
inline uint16_t dac_read_id(void)
{
	/**
	 * 15:   0
	 * 14:12 010 12-bit
	 * 11:8  1000 8 channels
	 * 7	 1 reset to mid-scale
	 * 6:2	 00101 Reserved
	 * 1:0	 10 Version id
	 *
	 * 0 010 1000 1 00101 10
	 * 0010 1000 1001 0110
	 * 0x28 96
	 */

	return dac_read(DAC_REG_ID);
}



/***
 * @brief: resets the DAC, reads the ID and sets the output range to 0V to VREF
 */
void DAC_Init(void)
{
	// Set the chip select pin high for 100ms
	HAL_GPIO_WritePin(GPIOE, DAC_NCS_Pin, 1);
	HAL_Delay(100);

	dac_reset();

	// Read the DAC's ID register, which contains the family ID
	const uint16_t idReg = dac_read_id();

	// Check if the returned value matches the expected value, but also ensure that the version ID bits [1:0] are subject to change
	if(idReg == 0x2896 || (idReg & 0xFFFC) == (0x2896 & 0xFFFC))
	{
		// Correct value
	}
	else
	{
		// Incorrect value
	}

	// Set the configuration to 0x0000 to disable all alarms, CRC, Fast SDO, internal reference, enable all channels
	dac_write(DAC_REG_CONFIG, 0x0000);

	//	REF/2 channel-GAINx1 for 0 to 1/2VREF output voltage range.
	dac_write(DAC_REG_GAIN, 0x0100);

//	dac_broadcast(1098); //
//	dac_setDACchannel(6, 1098);

}



