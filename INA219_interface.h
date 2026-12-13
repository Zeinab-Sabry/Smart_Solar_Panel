/*
 * INA219_interface.h
 *
 * Created: 12/13/2026 9:16:09 PM
 *  Author: Fatima_Awad
 */ 


#ifndef INA219_INTERFACE_H_
#define INA219_INTERFACE_H_

void INA219_Init(void);                          /* start TWI and write calibration */
unsigned char INA219_IsConnected(void);          /* 1 = INA219 answered, 0 = no answer */
unsigned int  INA219_GetBusVoltage_mV(void);     /* bus voltage in mV */
signed int    INA219_GetShuntVoltage_10uV(void); /* shunt voltage in 10uV units */
signed int    INA219_GetCurrent_mA(void);        /* current in mA */
unsigned long INA219_GetPower_mW(void);          /* power in mW */

#endif /* INA219_INTERFACE_H_ */