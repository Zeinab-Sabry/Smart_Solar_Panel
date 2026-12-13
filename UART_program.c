
#include "UART_interface.h"
#include "UART_config.h"
#include "UART_private.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <stdint.h>

/*========================================
              BUFFER VARIABLES
========================================*/

static volatile uint8_t UART_RX_Buffer[UART_RX_BUFFER_SIZE];
static volatile uint8_t UART_TX_Buffer[UART_TX_BUFFER_SIZE];

static volatile uint8_t UART_RX_Head = 0;
static volatile uint8_t UART_RX_Tail = 0;

static volatile uint8_t UART_TX_Head = 0;
static volatile uint8_t UART_TX_Tail = 0;

static volatile uint8_t UART_RX_Overflow = 0;
static volatile uint8_t UART_RX_Error = 0;


/*========================================
              UART INITIALIZATION
========================================*/

void UART_Init(void)
{
    /* Disable USART */
    UCSRB = 0;

    /* Normal Speed Mode: U2X = 0 */
    UCSRA &= ~(1 << U2X);

    /* Set Baud Rate */
    UBRRH = (uint8_t)(UART_UBRR_VALUE >> 8);
    UBRRL = (uint8_t)UART_UBRR_VALUE;

    /* Asynchronous Mode - 8 Bits - No Parity - 1 Stop Bit */
    UCSRC = (1 << URSEL) |
            (1 << UCSZ1) |
            (1 << UCSZ0);

    /* Reset RX Buffer */
    UART_RX_Head = 0;
    UART_RX_Tail = 0;

    /* Reset TX Buffer */
    UART_TX_Head = 0;
    UART_TX_Tail = 0;

    /* Reset Error Flags */
    UART_RX_Overflow = 0;
    UART_RX_Error = 0;

    /* Enable RX, TX and RX Complete Interrupt */
    UCSRB = (1 << RXEN) |
            (1 << TXEN) |
            (1 << RXCIE);
}


/*========================================
              SEND BYTE
========================================*/

void UART_SendByte(uint8_t Copy_u8Data)
{
    uint8_t Local_u8NextHead;

    Local_u8NextHead =
        (UART_TX_Head + 1) & UART_TX_BUFFER_MASK;

    /*
     * Wait until TX Buffer has available space.
     * Must be called from main code with global
     * interrupts enabled. Never call from an ISR.
     */
    while (Local_u8NextHead == UART_TX_Tail)
    {
        /* Waiting for TX ISR */
    }

    UART_TX_Buffer[UART_TX_Head] = Copy_u8Data;

    UART_TX_Head = Local_u8NextHead;

    /* Enable Data Register Empty Interrupt */
    UCSRB |= (1 << UDRIE);
}


/*========================================
              SEND STRING
========================================*/

void UART_SendString(const char *Copy_pchString)
{
    uint8_t Local_u8Index = 0;

    if (Copy_pchString == 0)
    {
        return;
    }

    while (Copy_pchString[Local_u8Index] != '\0')
    {
        UART_SendByte(
            (uint8_t)Copy_pchString[Local_u8Index]
        );

        Local_u8Index++;
    }
}


/*========================================
              RECEIVE BYTE
========================================*/

uint8_t UART_ReceiveByte(uint8_t *Copy_pu8Data)
{
    if (Copy_pu8Data == 0)
    {
        return 0;
    }

    if (UART_RX_Head == UART_RX_Tail)
    {
        return 0;
    }

    *Copy_pu8Data = UART_RX_Buffer[UART_RX_Tail];

    UART_RX_Tail =
        (UART_RX_Tail + 1) & UART_RX_BUFFER_MASK;

    return 1;
}


/*========================================
              AVAILABLE DATA
========================================*/

uint8_t UART_Available(void)
{
    return (UART_RX_Head != UART_RX_Tail);
}


/*========================================
              RX OVERFLOW FLAG
========================================*/

uint8_t UART_GetRxOverflowFlag(void)
{
    uint8_t Local_u8Flag;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        Local_u8Flag = UART_RX_Overflow;
        UART_RX_Overflow = 0;
    }

    return Local_u8Flag;
}


/*========================================
              RX ERROR FLAG
========================================*/

uint8_t UART_GetRxErrorFlag(void)
{
    uint8_t Local_u8Flag;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        Local_u8Flag = UART_RX_Error;
        UART_RX_Error = 0;
    }

    return Local_u8Flag;
}


/*========================================
              RX INTERRUPT
========================================*/

ISR(USART_RXC_vect)
{
    uint8_t Local_u8Status;
    uint8_t Local_u8Data;
    uint8_t Local_u8NextHead;

    /* Read Status Register before Data Register */
    Local_u8Status = UCSRA;

    /* Read Received Data */
    Local_u8Data = UDR;

    /* Check Reception Errors */
    if (Local_u8Status & ((1 << FE) |
                          (1 << DOR) |
                          (1 << PE)))
    {
        UART_RX_Error = 1;
        return;
    }

    Local_u8NextHead =
        (UART_RX_Head + 1) & UART_RX_BUFFER_MASK;

    /* Check RX Buffer Overflow */
    if (Local_u8NextHead == UART_RX_Tail)
    {
        UART_RX_Overflow = 1;
        return;
    }

    /* Store Received Data */
    UART_RX_Buffer[UART_RX_Head] = Local_u8Data;

    UART_RX_Head = Local_u8NextHead;
}


/*========================================
              TX INTERRUPT
========================================*/

ISR(USART_UDRE_vect)
{
    /* Check if TX Buffer is Empty */
    if (UART_TX_Head == UART_TX_Tail)
    {
        /* Disable Data Register Empty Interrupt */
        UCSRB &= ~(1 << UDRIE);
    }
    else
    {
        /* Send Next Byte */
        UDR = UART_TX_Buffer[UART_TX_Tail];

        UART_TX_Tail =
            (UART_TX_Tail + 1) & UART_TX_BUFFER_MASK;
    }
}
