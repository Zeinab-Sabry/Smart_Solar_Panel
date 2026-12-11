/*
 * LM35_config.h
 *
 * User configuration of the LM35 HAL module.
 * (The ADC channel of the LM35 is set in SENSORS_config.h.)
 */

#ifndef LM35_CONFIG_H_
#define LM35_CONFIG_H_

/*
 * ADC reference voltage in millivolts. Must match the ADC driver's reference.
 * The ADC driver uses AVCC = 5 V.
 */
#define LM35_ADC_VREF_MV        5000

/*
 * Number of ADC steps. The 10-bit ADC divides by 1024 (not 1023), as the datasheet says.
 */
#define LM35_ADC_STEPS          1024

/*
 * Believable temperature range, in tenths of a degree (0.1 C units).
 * A reading outside it is reported as LM35_STATUS_FAULT.
 *  - MAX: the LM35DZ is rated up to 100 C, so 110 C (1100) means a wiring problem
 *    (shorted to 5 V, or a floating pin reading high).
 *  - MIN: with a single 5 V supply the LM35 cannot read below 0 C, so a reading of 0
 *    is also what a short to GND gives. Keep 0 to disable the check, or raise it
 *    (e.g. 20 = 2.0 C) if such a low temperature is impossible at your site.
 */
#define LM35_TEMP_MIN_VALID_X10     0
#define LM35_TEMP_MAX_VALID_X10     1100

#endif /* LM35_CONFIG_H_ */