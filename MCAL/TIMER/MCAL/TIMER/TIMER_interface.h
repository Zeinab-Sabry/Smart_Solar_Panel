#ifndef TIMER_H_
#define TIMER_H_

#include <avr/io.h>
#include <avr/interrupt.h>

typedef unsigned char uint8;
typedef unsigned short uint16;

void Timer0_Init(void);

uint8 Timer0_Get_1SecFlag(void);
void Timer0_Clear_1SecFlag(void);

uint8 Timer0_Get_MuxFlag(void);
void Timer0_Clear_MuxFlag(void);

#endif /* TIMER_H_ */
