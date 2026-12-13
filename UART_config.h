
#ifndef UART_CONFIG_H_
#define UART_CONFIG_H_

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

/* UART Communication Configuration */
#define UART_BAUD_RATE        9600UL

/* UART Buffer Configuration */
#define UART_RX_BUFFER_SIZE   64
#define UART_TX_BUFFER_SIZE   64

#endif
