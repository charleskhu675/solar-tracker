#include "uart.h"
#include "PIC18F46K22-Config.h"
#include <stdint.h>
#include <stdio.h>

// Pin Assignments:
// TX = RC6, RX = RC7

void UART_Init(void) {
    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;

    ANSELCbits.ANSC6 = 0;
    ANSELCbits.ANSC7 = 0;

    TXSTA1bits.SYNC = 0;
    TXSTA1bits.BRGH = 1;
    BAUDCON1bits.BRG16 = 1;

    SPBRGH1 = 0;
    SPBRG1 = 103;

    RCSTA1bits.SPEN = 1;
    TXSTA1bits.TXEN = 1;

}

void UART_Write(char data) {
    while (!PIR1bits.TX1IF);
    TXREG1 = data;
}

void UART_Text(const char *text) {
    while (*text) {
        UART_Write(*text++);
    }
}

void UART_PrintLDR_XY(uint16_t TL, uint16_t TR, int16_t errorX, uint16_t BL, uint16_t BR, int16_t errorY) {
    char buffer[50];

    sprintf(buffer, "TL:%u TR:%u ErrorX:%d BL:%u BR:%u ErrorY:%d\r\n",
            TL, TR, errorX, BL, BR, errorY);

    UART_Text(buffer);
}
