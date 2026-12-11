/*
 * DIO_interface.h
 *
 * Created: 12/5/2026 4:42:13 PM
 *  Author: Fatima_Awad
 */ 


#ifndef DIO_INTERFACE_H_
#define DIO_INTERFACE_H_

/* Ports */
#define DIO_PORTA 0
#define DIO_PORTB 1
#define DIO_PORTC 2
#define DIO_PORTD 3

/* Pins */
#define DIO_PIN0 0
#define DIO_PIN1 1
#define DIO_PIN2 2
#define DIO_PIN3 3
#define DIO_PIN4 4
#define DIO_PIN5 5
#define DIO_PIN6 6
#define DIO_PIN7 7

/* Direction */
#define DIO_INPUT  0
#define DIO_OUTPUT 1

/* Value */
#define DIO_LOW  0
#define DIO_HIGH 1

void DIO_SetPinDirection(unsigned char port, unsigned char pin, unsigned char direction);
void DIO_SetPinValue(unsigned char port, unsigned char pin, unsigned char value);
unsigned char DIO_GetPinValue(unsigned char port, unsigned char pin);
void DIO_EnablePullUp(unsigned char port, unsigned char pin);
void DIO_DisablePullUp(unsigned char port, unsigned char pin);

#endif /* DIO_INTERFACE_H_ */