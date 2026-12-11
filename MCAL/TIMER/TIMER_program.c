#include "TIMER.h"

volatile uint16 g_ms_counter = 0;
volatile uint8 g_1sec_flag = 0;
volatile uint8 g_mux_flag = 0;

void Timer0_Init(void) {
    TCCR0 = (1 << WGM01);
    OCR0 = 249;
    TIMSK = (1 << OCIE0);
    TCCR0 |= (1 << CS01) | (1 << CS00);
}

ISR(TIMER0_COMP_vect) {
    g_ms_counter++;
    
    if (g_ms_counter % 100 == 0) {
        g_mux_flag = 1;
    }
    
    if (g_ms_counter >= 1000) {
        g_1sec_flag = 1;
        g_ms_counter = 0;
    }
}

uint8 Timer0_Get_1SecFlag(void) {
    return g_1sec_flag;
}

void Timer0_Clear_1SecFlag(void) {
    g_1sec_flag = 0;
}

uint8 Timer0_Get_MuxFlag(void) {
    return g_mux_flag;
}

void Timer0_Clear_MuxFlag(void) {
    g_mux_flag = 0;
}
