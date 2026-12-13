/*
 * INA219_config.h
 *
 * Created: 12/13/2026 9:16:50 PM
 *  Author: Fatima_Awad
 */ 


#ifndef INA219_CONFIG_H_
#define INA219_CONFIG_H_

/* Settings for a 0.1 ohm shunt resistor (the usual INA219 module):
   Current_LSB = 0.1 mA
   Calibration = 0.04096 / (Current_LSB * R_shunt)
               = 0.04096 / (0.0001 * 0.1) = 4096
   Power_LSB   = 20 * Current_LSB = 2 mW */
#define INA219_CALIBRATION_VALUE  4096
#define INA219_CURRENT_DIVIDER    10   /* raw current / 10 = mA */
#define INA219_POWER_MULTIPLIER   2    /* raw power * 2  = mW */

#endif /* INA219_CONFIG_H_ */