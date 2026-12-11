/**
 * TWI_config.h
 * User configuration of the TWI driver.
 * SCL = CPU_F / (16 + 2 * TWBR * Prescaler) 
 * TWBR is calculated at compile time. The build stops with an #error if the
 * chosen values are impossible (TWBR must be 10..255).
 */

#ifndef TWI_CONFIG_H_
#define TWI_CONFIG_H_

/**
 * CPU frequency in Hz. Must match the REAL clock (fuses), not just the crystal
 * on the board. ATmega32 ships with the internal 1 MHz oscillator by default.
 * Examples: 1000000UL, 8000000UL, 16000000UL
 */
#define TWI_CPU_FREQ_HZ    16000000UL

/**
 * Required SCL frequency in Hz.
 * With a 1 MHz CPU, 100 kHz is impossible (build error): use about 10000UL
 * and confirm the INA219 module accepts it.
 */
#define TWI_SCL_FREQ_HZ    100000UL

#endif /* TWI_CONFIG_H_ */