#ifndef UART_H
#define UART_H

#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 16000000UL

// Pin Assignments:
// TX = RC6, RX = RC7

void UART_Init(void);
void UART_Write(char data);
void UART_Text(const char *text);
void UART_PrintLDR_XY(uint16_t TL, uint16_t TR, int16_t errorX, 
                      uint16_t BL, uint16_t BR, int16_t errorY); 

#endif
