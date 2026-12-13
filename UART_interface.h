
#ifndef UART_INTERFACE_H
#define UART_INTERFACE_H

#include <stdint.h>

/* Initialization */
void UART_Init(void);

/* Transmission */
void UART_SendByte(uint8_t Copy_u8Data);
void UART_SendString(const char *Copy_pchString);

/* Reception */
uint8_t UART_ReceiveByte(uint8_t *Copy_pu8Data);
uint8_t UART_Available(void);

/* Error Handling */
uint8_t UART_GetRxOverflowFlag(void);
uint8_t UART_GetRxErrorFlag(void);

#endif
