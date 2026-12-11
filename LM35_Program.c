/*
 * LM35_program.c
 *
 * Implementation of the LM35 HAL module. Takes the raw reading from SENSORS,
 * converts it to a temperature and checks it. No ADC access, no interrupts,
 * no state.
 */

#include <stdint.h>
#include <stddef.h>

#include "SENSORS_interface.h"
#include "LM35_interface.h"
#include "LM35_config.h"

/* ------------------- Compile-time checks of the config ------------------- */
#if (LM35_ADC_VREF_MV == 0) || (LM35_ADC_STEPS == 0)
    #error "LM35_ADC_VREF_MV and LM35_ADC_STEPS must not be 0"
#endif

#if (LM35_TEMP_MIN_VALID_X10 >= LM35_TEMP_MAX_VALID_X10)
    #error "LM35_TEMP_MIN_VALID_X10 must be lower than LM35_TEMP_MAX_VALID_X10"
#endif

#if (LM35_TEMP_MAX_VALID_X10 > 32767)
    #error "LM35_TEMP_MAX_VALID_X10 must fit in int16_t"
#endif

/* ------------------------------- Public API ------------------------------- */

uint8_t LM35_GetRaw(uint16_t *raw)
{
    uint8_t status;

    if (raw == NULL)
    {
        return LM35_STATUS_INVALID;
    }

    status = SENSORS_GetRaw(SENSORS_LM35, raw);

    if (status == SENSORS_STATUS_NOT_READY)
    {
        return LM35_STATUS_NOT_READY;
    }
    if (status != SENSORS_STATUS_OK)
    {
        return LM35_STATUS_INVALID;
    }

    return LM35_STATUS_OK;
}

uint8_t LM35_GetTemperature(int16_t *tempX10)
{
    uint16_t raw;
    uint8_t  status;
    uint32_t millivolts;

    if (tempX10 == NULL)
    {
        return LM35_STATUS_INVALID;
    }

    status = LM35_GetRaw(&raw);
    if (status != LM35_STATUS_OK)
    {
        return status;
    }

    /* Voltage in mV = raw * Vref / steps  (rounded to nearest).
     * 32-bit maths: 1023 * 5000 does not fit in 16 bits.
     * The LM35 gives 10 mV per degree, so 1 mV = 0.1 C:
     * the voltage in mV is already the temperature in 0.1 C units. */
    millivolts = (((uint32_t)raw * LM35_ADC_VREF_MV) + (LM35_ADC_STEPS / 2)) / LM35_ADC_STEPS;

    *tempX10 = (int16_t)millivolts;

    if ((*tempX10 < LM35_TEMP_MIN_VALID_X10) || (*tempX10 > LM35_TEMP_MAX_VALID_X10))
    {
        return LM35_STATUS_FAULT;
    }

    return LM35_STATUS_OK;
}