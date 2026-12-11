/*
 * LDR_interface.h
 *
 * HAL module for the two LDR light sensors.
 *
 * It does NOT touch the ADC: the SENSORS module owns the ADC scan and stores the
 * raw readings. This module only takes a raw reading from SENSORS, checks it,
 * and converts it to a relative light level (0..100 %).
 *
 * Rules:
 *  - HAL only: calls SENSORS (HAL), never touches registers, makes no decisions
 *    (thresholds / panel states belong to the APP).
 *  - The level is a RELATIVE light level, not calibrated lux.
 *  - Call the getters only after the SENSORS scan-done flag.
 *
 * No Init function is needed: this module has no state.
 */

#ifndef LDR_INTERFACE_H_
#define LDR_INTERFACE_H_

#include <stdint.h>

/* LDR identifiers (use with LDR_GetRaw / LDR_GetLevel) */
#define LDR_1                 0
#define LDR_2                 1
#define LDR_COUNT             2

/* Return codes of LDR_GetRaw / LDR_GetLevel */
#define LDR_STATUS_OK         0   /* value is valid                                         */
#define LDR_STATUS_FAULT      1   /* reading outside the valid range (shorted/disconnected)  */
#define LDR_STATUS_NOT_READY  2   /* SENSORS scan running, never completed, or a step failed */
#define LDR_STATUS_INVALID    3   /* wrong LDR id or NULL pointer                            */

/*
 * Description: Gets the last raw ADC reading of one LDR (taken from SENSORS)
 *              and checks it against the valid range set in LDR_config.h.
 * Parameters:  ldr - LDR_1 or LDR_2.
 *              raw - pointer to a variable that receives the reading (0..1023).
 *                    It is written for LDR_STATUS_OK and LDR_STATUS_FAULT.
 * Return:      LDR_STATUS_OK        - reading valid.
 *              LDR_STATUS_FAULT     - reading outside the valid range.
 *              LDR_STATUS_NOT_READY - scan running, never completed, or a step failed.
 *              LDR_STATUS_INVALID   - wrong ldr id or raw is NULL.
 */
uint8_t LDR_GetRaw(uint8_t ldr, uint16_t *raw);

/*
 * Description: Gets the relative light level of one LDR as a percentage
 *              (0 = darkest, 100 = brightest), using the wiring direction set
 *              in LDR_config.h.
 * Parameters:  ldr   - LDR_1 or LDR_2.
 *              level - pointer to a variable that receives the level (0..100).
 *                      It is written only for LDR_STATUS_OK.
 * Return:      LDR_STATUS_OK        - level valid.
 *              LDR_STATUS_FAULT     - reading outside the valid range (sensor problem).
 *              LDR_STATUS_NOT_READY - scan running, never completed, or a step failed.
 *              LDR_STATUS_INVALID   - wrong ldr id or level is NULL.
 */
uint8_t LDR_GetLevel(uint8_t ldr, uint8_t *level);

#endif /* LDR_INTERFACE_H_ */