#ifndef LCD_H_
#define LCD_H_

#include <avr/io.h>
#include <util/delay.h>

typedef unsigned char uint8;

void LCD_Init(void);
void LCD_SendCommand(uint8 cmd);
void LCD_SendData(uint8 data);
void LCD_DisplayString(char* str);
void LCD_GoToPosition(uint8 row, uint8 col);
void LCD_Clear(void);

#endif /* LCD_H_ */
