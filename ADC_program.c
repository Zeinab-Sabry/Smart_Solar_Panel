/*
 * ADC_Program.c
 * Implementation of the ADC driver (MCAL) - ATmega32
 */

#include <stdint.h>
#include <avr/interrupt.h>          /* ISR(), SREG, cli() */
#include "ADC_private.h"
#include "ADC_config.h"
#include "ADC_interface.h"


/* ---------------- Compile-time checks of ADC_Config.h ---------------- */

#if (ADC_STATE != ADC_ENABLE) && (ADC_STATE != ADC_DISABLE)
#error "ADC_STATE must be ADC_ENABLE or ADC_DISABLE"
#endif

#if (ADC_INTERRUPT_STATE != ADC_ENABLE)
#error "ADC_INTERRUPT_STATE must be ADC_ENABLE (the driver is interrupt-driven)"
#endif

#if (ADC_REFERENCE != ADC_REF_AREF) && (ADC_REFERENCE != ADC_REF_AVCC) && (ADC_REFERENCE != ADC_REF_INTERNAL)
#error "ADC_REFERENCE must be ADC_REF_AREF, ADC_REF_AVCC or ADC_REF_INTERNAL"
#endif

#if (ADC_ADJUSTMENT != ADC_ADJUST_RIGHT) && (ADC_ADJUSTMENT != ADC_ADJUST_LEFT)
#error "ADC_ADJUSTMENT must be ADC_ADJUST_RIGHT or ADC_ADJUST_LEFT"
#endif

#if (ADC_PRESCALER < ADC_PRESCALER_2) || (ADC_PRESCALER > ADC_PRESCALER_128)
#error "ADC_PRESCALER must be one of ADC_PRESCALER_2 .. ADC_PRESCALER_128"
#endif


/* ---------------- Internal variables ---------------- */

/* Last conversion result (written by the ISR) */
static volatile uint16_t ADC_u16Result = 0;

/* ADC state: busy while a conversion is running (written by the ISR) */
static volatile uint8_t ADC_u8State = ADC_NOT_BUSY;

/* HAL function called when a conversion is complete */
static void (*ADC_pfCallback)(uint16_t) = 0;


/* ---------------- Public functions ---------------- */

void ADC_Init(void)
{
#if (ADC_STATE == ADC_ENABLE)
    /* Reference 
	 result adjustment
	  channel 0 */
    ADC_ADMUX = (ADC_REFERENCE << ADMUX_REFS0) | (ADC_ADJUSTMENT << ADMUX_ADLAR);

    /* Prescaler 
	 interrupt enable 
     clear old flag (write 1 to ADIF) 
	 enable ADC */
    ADC_ADCSRA = (ADC_PRESCALER << ADCSRA_ADPS0)
               | (ADC_INTERRUPT_STATE << ADCSRA_ADIE)
               | (1 << ADCSRA_ADIF)
               | (1 << ADCSRA_ADEN);
#endif
}


uint8_t ADC_StartConversion(uint8_t channel)
{
    uint8_t state = ADC_NOT_STARTED;

#if (ADC_STATE == ADC_ENABLE)
    if ((channel <= ADC7) && (ADC_u8State == ADC_NOT_BUSY))
    {
        ADC_u8State = ADC_BUSY;

        /* Keep REFS1:0 and ADLAR, change only the channel bits */
        ADC_ADMUX = (ADC_ADMUX & ADC_CHANNEL_MASK) | channel;

        /* Start conversion, return immediately (result comes by interrupt) */
        ADC_ADCSRA |= (1 << ADCSRA_ADSC);

        state = ADC_STARTED;
    }
#endif

    return state;
}


uint16_t ADC_GetResult(void)
{
    uint16_t result;
    uint8_t  sreg = SREG;       /* save interrupt state */

    cli();                      /* 16-bit read must not be interrupted by the ISR */
    result = ADC_u16Result;
    SREG = sreg;                /* restore (does not force interrupts on) */

    return result;
}


uint8_t ADC_SetCallback(void (*callback)(uint16_t))
{
    uint8_t state = ADC_CALLBACK_NULL;

    if (callback != 0)
    {
        ADC_pfCallback = callback;
        state = ADC_CALLBACK_SET;
    }

    return state;
}


/* ---------------- ISR ---------------- */

/* ADC conversion-complete ISR: short, only stores the result and notifies the HAL */
ISR(ADC_vect)
{
    uint8_t low  = ADC_ADCL;    /* ADCL must be read first */
    uint8_t high = ADC_ADCH;

    ADC_u16Result = ((uint16_t)high << 8) | low;

    /* Free the ADC before the callback, so the callback can start the next channel */
    ADC_u8State = ADC_NOT_BUSY;

    if (ADC_pfCallback != 0)
    {
        ADC_pfCallback(ADC_u16Result);
    }
}