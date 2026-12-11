/*
 * LM35_interface.h
 *
 * HAL module for the LM35 temperature sensor (10 mV per degree Celsius).
 *
 * It does NOT touch the ADC: the SENSORS module owns the ADC scan and stores the
 * raw readings. This module only takes the raw reading from SENSORS, converts it
 * to a temperature and checks that it is believable.
 *
 * Rules:
 *  - HAL only: calls SENSORS (HAL), never touches registers, makes no decisions.
 *  - No floating point: the temperature is an integer in tenths of a degree
 *    (e.g. 253 = 25.3 C).
 *  - Call the getters only after the SENSORS scan-done flag.
 *
 * No Init function is needed: this module has no state.
 */

#ifndef LM35_INTERFACE_H_
#define LM35_INTERFACE_H_

#include <stdint.h>

/* Return codes of LM35_GetRaw / LM35_GetTemperature */
#define LM35_STATUS_OK          0   /* value is valid                                          */
#define LM35_STATUS_FAULT       1   /* temperature outside the believable range (sensor problem) */
#define LM35_STATUS_NOT_READY   2   /* SENSORS scan running, never completed, or a step failed   */
#define LM35_STATUS_INVALID     3   /* NULL pointer                                             */

/*
 * Description: Gets the last raw ADC reading of the LM35 (taken from SENSORS).
 *              No range check is done on the raw value.
 * Parameters:  raw - pointer to a variable that receives the reading (0..1023).
 *                    It is written only for LM35_STATUS_OK.
 * Return:      LM35_STATUS_OK        - reading valid.
 *              LM35_STATUS_NOT_READY - scan running, never completed, or a step failed.
 *              LM35_STATUS_INVALID   - raw is NULL.
 */
uint8_t LM35_GetRaw(uint16_t *raw);

/*
 * Description: Gets the temperature in tenths of a degree Celsius
 *              (e.g. 253 = 25.3 C), computed from the raw reading with the
 *              reference voltage and ADC resolution set in LM35_config.h, and
 *              checks it against the valid range set there.
 * Parameters:  tempX10 - pointer to a variable that receives the temperature
 *                        in 0.1 C units. It is written for LM35_STATUS_OK and
 *                        LM35_STATUS_FAULT.
 * Return:      LM35_STATUS_OK        - temperature valid.
 *              LM35_STATUS_FAULT     - temperature outside the believable range.
 *              LM35_STATUS_NOT_READY - scan running, never completed, or a step failed.
 *              LM35_STATUS_INVALID   - tempX10 is NULL.
 */
uint8_t LM35_GetTemperature(int16_t *tempX10);

#endif /* LM35_INTERFACE_H_ */