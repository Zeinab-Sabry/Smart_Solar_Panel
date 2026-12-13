/* SENSORS_config.h
 *
 * User configuration of the SENSORS module: the ADC channel of each sensor.
 * Channels 0..7 = PA0..PA7. The scan order is fixed: LDR_1, LDR_2, LM35.
 */

#ifndef SENSORS_CONFIG_H_
#define SENSORS_CONFIG_H_

#define SENSORS_LDR1_ADC_CHANNEL    0   /* LDR 1 on PA0 */
#define SENSORS_LDR2_ADC_CHANNEL    1   /* LDR 2 on PA1 */
#define SENSORS_LM35_ADC_CHANNEL    2   /* LM35 on PA2  */

#endif /* SENSORS_CONFIG_H_ */