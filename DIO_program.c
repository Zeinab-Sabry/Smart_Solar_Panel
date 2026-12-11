/*
 * DIO_program.c
 *
 * Created: 12/5/2026 4:47:03 PM
 *  Author: Fatima_Awad
 */ 

#include "DIO_interface.h"
#include "DIO_private.h"
#include "DIO_config.h"

/* Set a pin as input or output */
void DIO_SetPinDirection(unsigned char port, unsigned char pin, unsigned char direction)
{
	if (port >= DIO_NUMBER_OF_PORTS || pin >= DIO_NUMBER_OF_PINS)
	{
		return; /* wrong port or pin: do nothing */
	}

	if (direction == DIO_OUTPUT)
	{
		switch (port)
		{
			case DIO_PORTA: DDRA |= (1 << pin); break; /* set bit = output */
			case DIO_PORTB: DDRB |= (1 << pin); break;
			case DIO_PORTC: DDRC |= (1 << pin); break;
			case DIO_PORTD: DDRD |= (1 << pin); break;
		}
	}
	else
	{
		switch (port)
		{
			case DIO_PORTA: DDRA &= ~(1 << pin); break; /* clear bit = input */
			case DIO_PORTB: DDRB &= ~(1 << pin); break;
			case DIO_PORTC: DDRC &= ~(1 << pin); break;
			case DIO_PORTD: DDRD &= ~(1 << pin); break;
		}
	}
}

/* Set an output pin HIGH or LOW */
void DIO_SetPinValue(unsigned char port, unsigned char pin, unsigned char value)
{
	if (port >= DIO_NUMBER_OF_PORTS || pin >= DIO_NUMBER_OF_PINS)
	{
		return;
	}

	if (value == DIO_HIGH)
	{
		switch (port)
		{
			case DIO_PORTA: PORTA |= (1 << pin); break;
			case DIO_PORTB: PORTB |= (1 << pin); break;
			case DIO_PORTC: PORTC |= (1 << pin); break;
			case DIO_PORTD: PORTD |= (1 << pin); break;
		}
	}
	else
	{
		switch (port)
		{
			case DIO_PORTA: PORTA &= ~(1 << pin); break;
			case DIO_PORTB: PORTB &= ~(1 << pin); break;
			case DIO_PORTC: PORTC &= ~(1 << pin); break;
			case DIO_PORTD: PORTD &= ~(1 << pin); break;
		}
	}
}

/* Read a pin: returns 1 (HIGH) or 0 (LOW) */
unsigned char DIO_GetPinValue(unsigned char port, unsigned char pin)
{
	unsigned char result = 0;

	if (port >= DIO_NUMBER_OF_PORTS || pin >= DIO_NUMBER_OF_PINS)
	{
		return 0;
	}

	switch (port)
	{
		case DIO_PORTA: result = (PINA >> pin) & 1; break; /* shift bit to position 0, keep it */
		case DIO_PORTB: result = (PINB >> pin) & 1; break;
		case DIO_PORTC: result = (PINC >> pin) & 1; break;
		case DIO_PORTD: result = (PIND >> pin) & 1; break;
	}

	return result;
}

/* Turn ON the internal pull-up: pin must be input, PORT bit = 1 */
void DIO_EnablePullUp(unsigned char port, unsigned char pin)
{
	DIO_SetPinDirection(port, pin, DIO_INPUT);
	DIO_SetPinValue(port, pin, DIO_HIGH);
}

/* Turn OFF the internal pull-up: PORT bit = 0 */
void DIO_DisablePullUp(unsigned char port, unsigned char pin)
{
	DIO_SetPinValue(port, pin, DIO_LOW);
}