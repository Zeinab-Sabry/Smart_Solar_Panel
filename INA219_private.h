/*
 * INA219_private.h
 *
 * Created: 12/13/2026 9:16:26 PM
 *  Author: Fatima_Awad
 */ 


#ifndef INA219_PRIVATE_H_
#define INA219_PRIVATE_H_

/* I2C address when A0 = GND and A1 = GND */
#define INA219_ADDRESS        0x40

/* INA219 register numbers */
#define INA219_REG_CONFIG     0x00
#define INA219_REG_SHUNT      0x01
#define INA219_REG_BUS        0x02
#define INA219_REG_POWER      0x03
#define INA219_REG_CURRENT    0x04
#define INA219_REG_CALIB      0x05

/* Internal helper functions (used only inside this driver) */
void INA219_WriteRegister(unsigned char reg, unsigned int value);
unsigned int INA219_ReadRegister(unsigned char reg);

#endif /* INA219_PRIVATE_H_ */