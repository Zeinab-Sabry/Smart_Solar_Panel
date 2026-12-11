/*
 * ACD_interface.h
 *
 * Created: 11/28/2026 7:25:15 PM
 *  Author: DELL
 */ 
#ifndef ADC_H
#define ADC_H
#include <stdint.h>


// ADC channels (PA0 ---> PA7) 
#define ADC0    0      // PA0
#define ADC1    1      // PA1
#define ADC2    2      // PA2
#define ADC3    3      // PA3
#define ADC4    4      // PA4
#define ADC5    5      // PA5
#define ADC6    6      // PA6
#define ADC7    7      // PA7

// StartConversion Codes
#define ADC_STARTED         1
#define ADC_NOT_STARTED     0

#define ADC_MAX_VALUE    1023      // Max Value for ADC (10 bits)

#define ADC_CALLBACK_SET    1
#define ADC_CALLBACK_NULL   0

void     ADC_Init(void);
uint8_t  ADC_StartConversion(uint8_t channel);
uint16_t ADC_GetResult(void);
uint8_t  ADC_SetCallback(void (*callback)(uint16_t));

#endif  /*ADC_INTERFACE_H */