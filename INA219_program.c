/*
 * INA219_program.c
 *
 * Created: 12/13/2026 9:17:11 PM
 *  Author: Fatima_Awad
 */ 

#include "INA219_interface.h"
#include "INA219_private.h"
#include "INA219_config.h"
#include "TWI_interface.h"

/* Write a 16-bit value into one INA219 register */
void INA219_WriteRegister(unsigned char reg, unsigned int value)
{
	TWI_SendStart();
	TWI_SendAddressWrite(INA219_ADDRESS);
	TWI_WriteByte(reg);              /* which register */
	TWI_WriteByte(value >> 8);       /* high byte first */
	TWI_WriteByte(value & 0xFF);     /* then low byte */
	TWI_SendStop();
}

/* Read a 16-bit value from one INA219 register */
unsigned int INA219_ReadRegister(unsigned char reg)
{
	unsigned char high;
	unsigned char low;

	/* Step 1: tell the INA219 which register we want */
	TWI_SendStart();
	TWI_SendAddressWrite(INA219_ADDRESS);
	TWI_WriteByte(reg);

	/* Step 2: repeated START, then switch to read mode */
	TWI_SendStart();
	TWI_SendAddressRead(INA219_ADDRESS);

	/* Step 3: read 2 bytes (high first) */
	high = TWI_ReadByteAck();
	low  = TWI_ReadByteNack();
	TWI_SendStop();

	return ((unsigned int)high << 8) | low;
}

/* Start TWI and give the INA219 its calibration value */
void INA219_Init(void)
{
	TWI_Init();
	INA219_WriteRegister(INA219_REG_CALIB, INA219_CALIBRATION_VALUE);
}

/* Check if the INA219 answers on the bus */
unsigned char INA219_IsConnected(void)
{
	unsigned char answer;

	TWI_SendStart();
	answer = TWI_SendAddressWrite(INA219_ADDRESS);  /* 1 if the INA219 sent ACK */
	TWI_SendStop();

	return answer;
}

/* Bus voltage: bits 15..3 hold the value, each step = 4 mV */
unsigned int INA219_GetBusVoltage_mV(void)
{
	unsigned int raw;

	raw = INA219_ReadRegister(INA219_REG_BUS);
	raw = raw >> 3;          /* throw away the 3 status bits */
	return raw * 4;
}

/* Shunt voltage: signed number, each step = 10 uV */
signed int INA219_GetShuntVoltage_10uV(void)
{
	return (signed int)INA219_ReadRegister(INA219_REG_SHUNT);
}

/* Current: signed number (needs calibration), converted to mA */
signed int INA219_GetCurrent_mA(void)
{
	signed int raw;

	raw = (signed int)INA219_ReadRegister(INA219_REG_CURRENT);
	return raw / INA219_CURRENT_DIVIDER;
}

/* Power: unsigned number (needs calibration), converted to mW */
unsigned long INA219_GetPower_mW(void)
{
	unsigned int raw;

	raw = INA219_ReadRegister(INA219_REG_POWER);
	return (unsigned long)raw * INA219_POWER_MULTIPLIER;
}