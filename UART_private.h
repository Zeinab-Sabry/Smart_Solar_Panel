
#ifndef UART_PRIVATE_H
#define UART_PRIVATE_H

/* UART Baud Rate Calculation
 * Asynchronous Normal Mode: U2X = 0
 */
#define UART_UBRR_VALUE \
    ((F_CPU / (16UL * UART_BAUD_RATE)) - 1UL)

/* Circular Buffer Masks */
#define UART_RX_BUFFER_MASK (UART_RX_BUFFER_SIZE - 1)
#define UART_TX_BUFFER_MASK (UART_TX_BUFFER_SIZE - 1)

/* Buffer Validation */
#if (UART_RX_BUFFER_SIZE < 2) || \
    ((UART_RX_BUFFER_SIZE & (UART_RX_BUFFER_SIZE - 1)) != 0)
#error "RX Buffer size must be a power of 2 and at least 2"
#endif

#if (UART_TX_BUFFER_SIZE < 2) || \
    ((UART_TX_BUFFER_SIZE & (UART_TX_BUFFER_SIZE - 1)) != 0)
#error "TX Buffer size must be a power of 2 and at least 2"
#endif

#if (UART_RX_BUFFER_SIZE > 128) || (UART_TX_BUFFER_SIZE > 128)
#error "Buffer size must not exceed 128"
#endif

/* UBRR Validation */
#if (UART_BAUD_RATE == 0)
#error "UART Baud Rate cannot be zero"
#endif

#endif
