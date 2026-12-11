/*
 * LDR_program.c
 *
 * Implementation of the LDR HAL module. Takes raw readings from SENSORS,
 * checks them and converts them to a relative light level. No ADC access,
 * no interrupts, no state.
 */

#include <stdint.h>
#include <stddef.h>

#include "SENSORS_interface.h"
#include "LDR_interface.h"
#include "LDR_config.h"

/* ------------------- Compile-time checks of the config ------------------- */
#if (LDR_INVERTED != 0) && (LDR_INVERTED != 1)
    #error "LDR_INVERTED must be 0 or 1"
#endif

#if (LDR_RAW_MAX_VALID > 1023)
    #error "LDR_RAW_MAX_VALID must not exceed 1023 (10-bit ADC)"
#endif

#if (LDR_RAW_MIN_VALID >= LDR_RAW_MAX_VALID)
    #error "LDR_RAW_MIN_VALID must be lower than LDR_RAW_MAX_VALID"
#endif

/* Index = LDR id. Maps each LDR to its sensor id in SENSORS. */
static const uint8_t LDR_sensor[LDR_COUNT] = { SENSORS_LDR_1, SENSORS_LDR_2 };

/* ------------------------------- Public API ------------------------------- */

uint8_t LDR_GetRaw(uint8_t ldr, uint16_t *raw)
{
    uint8_t status;

    if ((ldr >= LDR_COUNT) || (raw == NULL))
    {
        return LDR_STATUS_INVALID;
    }

    status = SENSORS_GetRaw(LDR_sensor[ldr], raw);

    if (status == SENSORS_STATUS_NOT_READY)
    {
        return LDR_STATUS_NOT_READY;
    }
    if (status != SENSORS_STATUS_OK)
    {
        return LDR_STATUS_INVALID;
    }

    if ((*raw < LDR_RAW_MIN_VALID) || (*raw > LDR_RAW_MAX_VALID))
    {
        return LDR_STATUS_FAULT;
    }

    return LDR_STATUS_OK;
}

uint8_t LDR_GetLevel(uint8_t ldr, uint8_t *level)
{
    uint16_t raw;
    uint8_t  status;
    uint32_t percent;

    if (level == NULL)
    {
        return LDR_STATUS_INVALID;
    }

    status = LDR_GetRaw(ldr, &raw);
    if (status != LDR_STATUS_OK)
    {
        return status;
    }

    /* 32-bit maths: 1023 * 100 = 102300 does not fit in the 16-bit int of the AVR */
    percent = ((uint32_t)raw * 100) / 1023;

#if (LDR_INVERTED == 1)
    percent = 100 - percent;
#endif

    *level = (uint8_t)percent;
    return LDR_STATUS_OK;
}