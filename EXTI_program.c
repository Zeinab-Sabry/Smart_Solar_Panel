/*
 * EXTI_program.c
 *
 * Created: 12/5/2026 4:49:41 PM
 *  Author: Fatima_Awad
 */ 

#include "EXTI_interface.h"
#include "EXTI_private.h"
#include "EXTI_config.h"

/* Choose how the interrupt is triggered */
void EXTI_SetTrigger(unsigned char line, unsigned char mode)
{
	if (line >= EXTI_NUMBER_OF_LINES || mode > EXTI_RISING_EDGE)
	{
		return; /* wrong input: do nothing */
	}

	if (line == EXTI_INT0)
	{
		MCUCR &= ~((1 << ISC01) | (1 << ISC00)); /* clear the 2 bits first */
		MCUCR |= (mode << ISC00);                /* put mode in ISC01:ISC00 */
	}
	else if (line == EXTI_INT1)
	{
		MCUCR &= ~((1 << ISC11) | (1 << ISC10)); /* clear the 2 bits first */
		MCUCR |= (mode << ISC10);                /* put mode in ISC11:ISC10 */
	}
	else /* INT2 */
	{
		if (mode == EXTI_FALLING_EDGE)
		{
			MCUCSR &= ~(1 << ISC2);  /* ISC2 = 0: falling edge */
		}
		else if (mode == EXTI_RISING_EDGE)
		{
			MCUCSR |= (1 << ISC2);   /* ISC2 = 1: rising edge */
		}
		/* other modes are not supported by INT2: ignore */
	}
}

/* Turn ON one external interrupt */
void EXTI_Enable(unsigned char line)
{
	if (line == EXTI_INT0)
	{
		GIFR = (1 << INTF0);  /* clear old flag (write 1 clears it) */
		GICR |= (1 << INT0);  /* enable INT0 */
	}
	else if (line == EXTI_INT1)
	{
		GIFR = (1 << INTF1);
		GICR |= (1 << INT1);
	}
	else if (line == EXTI_INT2)
	{
		GIFR = (1 << INTF2);
		GICR |= (1 << INT2);
	}
}

/* Turn OFF one external interrupt */
void EXTI_Disable(unsigned char line)
{
	if (line == EXTI_INT0)
	{
		GICR &= ~(1 << INT0);
	}
	else if (line == EXTI_INT1)
	{
		GICR &= ~(1 << INT1);
	}
	else if (line == EXTI_INT2)
	{
		GICR &= ~(1 << INT2);
	}
}