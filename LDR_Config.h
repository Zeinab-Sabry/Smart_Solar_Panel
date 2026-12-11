/*
 * LDR_config.h
 *
 * User configuration of the LDR HAL module.
 * (The ADC channels of the LDRs are set in SENSORS_config.h.)
 */

#ifndef LDR_CONFIG_H_
#define LDR_CONFIG_H_

/*
 * Wiring direction of the voltage divider (LDR + 10k):
 *   0 -> LDR between VCC and the ADC pin (10k to GND):
 *        more light = lower LDR resistance = HIGHER reading.
 *   1 -> LDR between the ADC pin and GND (10k to VCC):
 *        more light = LOWER reading.  (The level is flipped so 100 = brightest.)
 */
#define LDR_INVERTED        0

/*
 * Valid raw range (0..1023). A reading outside it is reported as LDR_STATUS_FAULT.
 *  - A very dark night gives a very low reading when the LDR is on the VCC side,
 *    so a MIN above 0 would raise false faults at night. Keep MIN = 0 (check off)
 *    unless your wiring makes 0 impossible in normal operation.
 *  - A shorted LDR (or an open 10k) pushes the reading to the top (1023), which
 *    normal light never reaches, so MAX = 1020 catches it.
 *  - If your wiring is the other way round (LDR_INVERTED = 1), a short gives about 0
 *    and darkness gives about 1023: change MIN/MAX accordingly.
 */
#define LDR_RAW_MIN_VALID   0
#define LDR_RAW_MAX_VALID   1020

#endif /* LDR_CONFIG_H_ */