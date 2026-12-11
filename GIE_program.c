/*
 * GIE_program.c
 *
 * Created: 12/5/2026 4:52:03 PM
 *  Author: Fatima_Awad
 */ 

#include "GIE_interface.h"
#include "GIE_private.h"
#include "GIE_config.h"

/* Set the I-bit: same job as sei() */
void GIE_Enable(void)
{
	SREG |= (1 << GIE_I_BIT);
}

/* Clear the I-bit: same job as cli() */
void GIE_Disable(void)
{
	SREG &= ~(1 << GIE_I_BIT);
}