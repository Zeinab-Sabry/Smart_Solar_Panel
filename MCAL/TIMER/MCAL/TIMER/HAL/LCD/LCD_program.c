#include "LCD.h"

#define RS_PIN  0
#define EN_PIN  1
#define DATA_PORT PORTB
#define CTRL_PORT PORTB

void LCD_Init(void) {
	DDRB |= (1 << RS_PIN) | (1 << EN_PIN) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7);
	
	_delay_ms(20);
	
	LCD_SendCommand(0x33);
	LCD_SendCommand(0x32);
	LCD_SendCommand(0x28);
	LCD_SendCommand(0x0C);
	LCD_SendCommand(0x06);
	LCD_SendCommand(0x01);
	_delay_ms(2);
}

void LCD_SendCommand(uint8 cmd) {
	CTRL_PORT &= ~(1 << RS_PIN);
	
	DATA_PORT = (DATA_PORT & 0x0F) | (cmd & 0xF0);
	CTRL_PORT |= (1 << EN_PIN);
	_delay_ms(2);
	CTRL_PORT &= ~(1 << EN_PIN);
	
	DATA_PORT = (DATA_PORT & 0x0F) | (cmd << 4);
	CTRL_PORT |= (1 << EN_PIN);
	_delay_ms(2);
	CTRL_PORT &= ~(1 << EN_PIN);
}

void LCD_SendData(uint8 data) {
	CTRL_PORT |= (1 << RS_PIN);
	
	DATA_PORT = (DATA_PORT & 0x0F) | (data & 0xF0);
	CTRL_PORT |= (1 << EN_PIN);
	_delay_ms(2);
	CTRL_PORT &= ~(1 << EN_PIN);
	
	DATA_PORT = (DATA_PORT & 0x0F) | (data << 4);
	CTRL_PORT |= (1 << EN_PIN);
	_delay_ms(2);
	CTRL_PORT &= ~(1 << EN_PIN);
}

void LCD_DisplayString(char* str) {
	while (*str != '\0') {
		LCD_SendData(*str);
		str++;
	}
}

void LCD_GoToPosition(uint8 row, uint8 col) {
	uint8 address;
	if (row == 1) {
		address = 0x80 + col;
		} else {
		address = 0xC0 + col;
	}
	LCD_SendCommand(address);
}

void LCD_Clear(void) {
	LCD_SendCommand(0x01);
	_delay_ms(2);
}
