/*
 * EXTI_interface.h
 *
 * Created: 12/5/2026 4:48:09 PM
 *  Author: Fatima_Awad
 */ 


#ifndef EXTI_INTERFACE_H_
#define EXTI_INTERFACE_H_

/* Interrupt lines */
#define EXTI_INT0 0
#define EXTI_INT1 1
#define EXTI_INT2 2

/* Trigger modes (INT2 supports only FALLING_EDGE and RISING_EDGE) */
#define EXTI_LOW_LEVEL    0
#define EXTI_ANY_CHANGE   1
#define EXTI_FALLING_EDGE 2
#define EXTI_RISING_EDGE  3

void EXTI_SetTrigger(unsigned char line, unsigned char mode);
void EXTI_Enable(unsigned char line);
void EXTI_Disable(unsigned char line);

#endif /* EXTI_INTERFACE_H_ */