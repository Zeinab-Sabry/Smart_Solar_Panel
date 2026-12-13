
/*
 * SENSORS_interface.h
 *
 * HAL module that owns the ADC scan of all analog sensors (LDR_1, LDR_2, LM35).
 *
 * Why it exists: the MCAL ADC driver keeps ONE callback only and has ONE converter
 * shared by all channels. This module is the single owner of that callback. It
 * converts the sensors one after the other and stores the raw readings. The LDR
 * and LM35 HAL modules only convert a raw reading to a useful value.
 *
 * Rules:
 *  - HAL only: calls the MCAL ADC driver, never touches registers, makes no decisions.
 *  - Interrupt-driven: SENSORS_StartScan returns at once; the next sensor is started
 *    from the ADC callback; when all are done the "scan done" callback is called.
 *  - The "scan done" callback runs inside the ISR: it must only raise a flag.
 *
 * Init order (done by the APP): ADC_Init -> SENSORS_Init -> enable global interrupts.
 */

#ifndef SENSORS_INTERFACE_H_
#define SENSORS_INTERFACE_H_

#include <stdint.h>

/* Sensor identifiers. Scan order = this order (LDR_1, then LDR_2, then LM35). */
#define SENSORS_LDR_1           0
#define SENSORS_LDR_2           1
#define SENSORS_LM35            2
#define SENSORS_COUNT           3

/* Return codes of SENSORS_StartScan */
#define SENSORS_NOT_STARTED     0   /* scan already running, or the ADC refused to start */
#define SENSORS_STARTED         1   /* scan started, completion comes through the callback */

/* Return codes of SENSORS_SetCallback */
#define SENSORS_CALLBACK_NULL   0   /* NULL pointer: callback not changed */
#define SENSORS_CALLBACK_SET    1   /* callback registered                */

/* Return codes of SENSORS_GetRaw */
#define SENSORS_STATUS_OK         0   /* reading is valid                                     */
#define SENSORS_STATUS_NOT_READY  1   /* scan running, never completed, or a scan step failed */
#define SENSORS_STATUS_INVALID    2   /* wrong sensor id or NULL pointer                      */

/*
 * Description: Prepares the SENSORS module: clears the stored readings and
 *              registers its function as the ADC conversion callback.
 *              ADC_Init must be called before this function. Global interrupts
 *              are enabled by the GIE driver, not here. No other module may
 *              register an ADC callback.
 * Parameters:  none
 * Return:      none
 */
void SENSORS_Init(void);

/*
 * Description: Starts one scan: converts LDR_1, LDR_2 and LM35 one after the
 *              other and returns immediately. Each next conversion is started
 *              from the ADC callback (no waiting). When the last one is done,
 *              the callback registered with SENSORS_SetCallback is called.
 * Parameters:  none
 * Return:      SENSORS_STARTED     - scan started.
 *              SENSORS_NOT_STARTED - a scan is already running, or the ADC
 *                                    could not start (ADC busy). Treat as "try
 *                                    again in the next cycle", without a waiting loop.
 */
uint8_t SENSORS_StartScan(void);

/*
 * Description: Registers the function called (from the ISR) when a scan ends.
 *              It must be very short: raise a flag only. After it, read the
 *              values with SENSORS_GetRaw (a failed scan returns
 *              SENSORS_STATUS_NOT_READY).
 * Parameters:  callback - pointer to a function void f(void).
 * Return:      SENSORS_CALLBACK_SET  - callback registered.
 *              SENSORS_CALLBACK_NULL - callback is NULL, previous one unchanged.
 */
uint8_t SENSORS_SetCallback(void (*callback)(void));

/*
 * Description: Gets the last raw ADC reading (0..1023) of one sensor. Call it
 *              only after the scan-done flag: the ISR writes the readings while
 *              a scan runs, so a call during a scan is refused instead of
 *              returning half-updated data.
 * Parameters:  sensor - SENSORS_LDR_1, SENSORS_LDR_2 or SENSORS_LM35.
 *              raw    - pointer to a variable that receives the reading.
 *                       It is written only for SENSORS_STATUS_OK.
 * Return:      SENSORS_STATUS_OK        - reading valid.
 *              SENSORS_STATUS_NOT_READY - scan running, never completed, or a step failed.
 *              SENSORS_STATUS_INVALID   - wrong sensor id or raw is NULL.
 */
uint8_t SENSORS_GetRaw(uint8_t sensor, uint16_t *raw);

#endif /* SENSORS_INTERFACE_H_ */