/*
 * ADC_private.h
 *
 * Created: 11/29/2026 9:13:44 PM
 *  Author: DELL
 */ 


#ifndef ADC_PRIVATE_H_
#define ADC_PRIVATE_H_


// Registers (memory addresses)
#define ADC_ADMUX     (*(volatile  uint8_t *)0x27)   // Multiplexer selection 
#define ADC_ADCSRA    (*(volatile uint8_t *)0x26)   // Control and status A  
#define ADC_ADCH      (*(volatile uint8_t *)0x25)   // Result high byte      
#define ADC_ADCL      (*(volatile uint8_t *)0x24)   // Result low byte       

// ADMUX bits 
#define ADMUX_REFS1   7
#define ADMUX_REFS0   6
#define ADMUX_ADLAR   5
#define ADMUX_MUX0    0                         // MUX4:0 = channel      

// ADCSRA bits 
#define ADCSRA_ADEN   7
#define ADCSRA_ADSC   6
#define ADCSRA_ADIF   4
#define ADCSRA_ADIE   3
#define ADCSRA_ADPS2  2
#define ADCSRA_ADPS1  1
#define ADCSRA_ADPS0  0

// Masks 
#define ADC_CHANNEL_MASK   0xE0                 // keeps REFS1:0 and ADLAR, clears MUX bits 

// Reference selection values (REFS1:REFS0) 
#define ADC_REF_AREF       0
#define ADC_REF_AVCC       1
#define ADC_REF_INTERNAL   3                    // internal 2.56V 

// Result adjustment values (ADLAR) 
#define ADC_ADJUST_RIGHT   0
#define ADC_ADJUST_LEFT    1

// Prescaler values (ADPS2:0) 
#define ADC_PRESCALER_2    1
#define ADC_PRESCALER_4    2
#define ADC_PRESCALER_8    3
#define ADC_PRESCALER_16   4
#define ADC_PRESCALER_32   5
#define ADC_PRESCALER_64   6
#define ADC_PRESCALER_128  7

// Internal busy state 
#define ADC_BUSY           1
#define ADC_NOT_BUSY       0

#define ADC_ENABLE    1
#define ADC_DISABLE   0

#endif /* ADC_private_H_ */