/*
 * SENSORS_program.c
 *
 * Implementation of the SENSORS module (calls the MCAL ADC driver only).
 *
 * Flow of one scan:
 *   SENSORS_StartScan   -> starts the conversion of the first sensor and returns.
 *   ADC callback (ISR)  -> stores the result, starts the next sensor, and after
 *                          the last one calls the "scan done" callback.
 * There is no waiting on the ADC anywhere in this file (no polling).
 */

#include <stdint.h>
#include <stddef.h>

#include "ADC_interface.h"
#include "SENSORS_interface.h"
#include "SENSORS_config.h"

/* ------------------- Compile-time checks of the config ------------------- */
#if (SENSORS_LDR1_ADC_CHANNEL > 7) || (SENSORS_LDR2_ADC_CHANNEL > 7) || (SENSORS_LM35_ADC_CHANNEL > 7)
    #error "Sensor ADC channels must be 0..7"
#endif

#if (SENSORS_LDR1_ADC_CHANNEL == SENSORS_LDR2_ADC_CHANNEL) || \
    (SENSORS_LDR1_ADC_CHANNEL == SENSORS_LM35_ADC_CHANNEL) || \
    (SENSORS_LDR2_ADC_CHANNEL == SENSORS_LM35_ADC_CHANNEL)
    #error "Each sensor must use a different ADC channel"
#endif

/* ------------------------------ Internal data ----------------------------- */
typedef void (*SENSORS_Callback_t)(void);

/* Index = sensor id (SENSORS_LDR_1, SENSORS_LDR_2, SENSORS_LM35) */
static const uint8_t SENSORS_channel[SENSORS_COUNT] =
{
    SENSORS_LDR1_ADC_CHANNEL,
    SENSORS_LDR2_ADC_CHANNEL,
    SENSORS_LM35_ADC_CHANNEL
};

/* Written by the ADC callback (ISR context), read by main -> volatile.
 * Race protection: SENSORS_raw is written only while a scan is running, and
 * SENSORS_GetRaw refuses to read while SENSORS_scanActive is set. A scan is
 * started only from main, so reader and writer never use the same data
 * together, and no interrupts need to be disabled. */
static volatile uint16_t           SENSORS_raw[SENSORS_COUNT];
static volatile uint8_t            SENSORS_scanActive   = 0;  /* 1 while a scan is running            */
static volatile uint8_t            SENSORS_current      = 0;  /* index of the sensor being converted  */
static volatile uint8_t            SENSORS_dataValid    = 0;  /* 1 only after a full, successful scan */
static volatile SENSORS_Callback_t SENSORS_doneCallback = NULL;

/* ----------------------------- Private functions -------------------------- */

/*
 * Description: ADC conversion-complete callback (runs inside the ADC ISR).
 *              Stores the result of the sensor being converted, then either
 *              starts the next sensor or ends the scan and calls the
 *              "scan done" callback. Short: no calculation, no waiting.
 * Parameters:  result - ADC result of the finished conversion (0..1023).
 * Return:      none
 */
static void SENSORS_AdcCallback(uint16_t result)
{
    SENSORS_Callback_t doneCallback;

    SENSORS_raw[SENSORS_current] = result;
    SENSORS_current++;

    if (SENSORS_current < SENSORS_COUNT)
    {
        /* The ADC driver frees its "busy" state before calling us,
         * so the next conversion can be started from here. */
        if (ADC_StartConversion(SENSORS_channel[SENSORS_current]) == ADC_STARTED)
        {
            return;                         /* scan continues */
        }
        SENSORS_dataValid = 0;             /* next step could not start: scan failed */
    }
    else
    {
        SENSORS_dataValid = 1;             /* all sensors converted */
    }

    SENSORS_scanActive = 0;

    doneCallback = SENSORS_doneCallback;
    if (doneCallback != NULL)
    {
        doneCallback();
    }
}

/* ------------------------------- Public API ------------------------------- */

void SENSORS_Init(void)
{
    uint8_t i;

    for (i = 0; i < SENSORS_COUNT; i++)
    {
        SENSORS_raw[i] = 0;
    }

    SENSORS_scanActive = 0;
    SENSORS_current    = 0;
    SENSORS_dataValid  = 0;

    (void)ADC_SetCallback(SENSORS_AdcCallback);
}

uint8_t SENSORS_StartScan(void)
{
    if (SENSORS_scanActive != 0)
    {
        return SENSORS_NOT_STARTED;
    }

    SENSORS_scanActive = 1;
    SENSORS_current    = 0;
    SENSORS_dataValid  = 0;

    if (ADC_StartConversion(SENSORS_channel[0]) != ADC_STARTED)
    {
        SENSORS_scanActive = 0;            /* ADC busy: nothing started */
        return SENSORS_NOT_STARTED;
    }

    return SENSORS_STARTED;
}

uint8_t SENSORS_SetCallback(void (*callback)(void))
{
    if (callback == NULL)
    {
        return SENSORS_CALLBACK_NULL;
    }

    SENSORS_doneCallback = callback;
    return SENSORS_CALLBACK_SET;
}

uint8_t SENSORS_GetRaw(uint8_t sensor, uint16_t *raw)
{
    if ((sensor >= SENSORS_COUNT) || (raw == NULL))
    {
        return SENSORS_STATUS_INVALID;
    }

    if ((SENSORS_scanActive != 0) || (SENSORS_dataValid == 0))
    {
        return SENSORS_STATUS_NOT_READY;
    }

    *raw = SENSORS_raw[sensor];
    return SENSORS_STATUS_OK;
}
