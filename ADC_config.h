/*
 * ADC_config.h
 *
 * Created: 11/30/2026 11:55:59 PM
 *  Author: DELL
 */ 


#ifndef ADC_CONFIG_H
#define ADC_CONFIG_H

/*
 Options:-
     1-ADC_ENABLE
     2-ADC_DISABLE
 */
#define ADC_STATE            ADC_ENABLE

/*
 Options:-
     1-ADC_ENABLE
     2-ADC_DISABLE
 */
#define ADC_INTERRUPT_STATE  ADC_ENABLE

/*
 Options:-
     1-ADC_REF_AREF       (external voltage on AREF pin)
     2-ADC_REF_AVCC       (AVCC = 5V supply, capacitor on AREF)
     3-ADC_REF_INTERNAL   (internal 2.56V, capacitor on AREF)
 */
#define ADC_REFERENCE        ADC_REF_AVCC

/*
 Options:-
     1-ADC_ADJUST_RIGHT   (result 0..1023 in ADCL + ADCH)
     2-ADC_ADJUST_LEFT
 */
#define ADC_ADJUSTMENT       ADC_ADJUST_RIGHT

/*
 Options:-
     1-ADC_PRESCALER_2
     2-ADC_PRESCALER_4
     3-ADC_PRESCALER_8
     4-ADC_PRESCALER_16
     5-ADC_PRESCALER_32
     6-ADC_PRESCALER_64
     7-ADC_PRESCALER_128

 ADC clock = F_CPU / prescaler, must be between 50 kHz and 200 kHz.
 Example: 16 MHz / 128 = 125 kHz 
 */
#define ADC_PRESCALER        ADC_PRESCALER_128



#endif /* ADC_CONFIG_H_ */