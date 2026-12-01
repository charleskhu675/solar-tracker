/*
 * File:   main.c
 * Author: 
 *
 * Created on October 13, 2026, 2:33 PM
 */


#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include "servos.h"
#include "PIC18F46K22-Config.h"
#include "LCD.h"


#define DEADZONE 200
#define AZ_SPEED 25
#define SOLAR_PANEL_ADC_CHANNEL 11
#define ADC_COUNTS 1023
#define ADC_VREF_VOLTS 5.0

#define SOLAR_ADC_MIN 790U
#define SOLAR_ADC_MAX 1023U

void photoresistor_init(void);
uint16_t photoresistor_read(uint8_t channel);
void horizontal_control(int16_t errorX);
void vertical_control(int16_t errorY);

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

void ADC_init(void) {
    // 1. Configure RB4 (AN11) as an analog input
    TRISBbits.TRISB4 = 1;     // Set RB4 as input
    ANSELBbits.ANSB4 = 1;     // Enable analog mode on RB4

    // 2. Configure voltage references (VDD and VSS)
    ADCON1bits.PVCFG = 0b00;  // VREF+ = AVDD
    ADCON1bits.NVCFG = 0b00;  // VREF- = AVSS

    // 3. Configure result format, acquisition time, and conversion clock
    ADCON2bits.ADFM = 1;      // Right-justified 10-bit result
    ADCON2bits.ACQT = 0b010;  // Acquisition time = 4 TAD
    ADCON2bits.ADCS = 0b101;  // Conversion clock = FOSC/16 (for 16 MHz FOSC)

    // 4. Select channel AN11 (RB4) and turn on the ADC
    ADCON0bits.CHS = SOLAR_PANEL_ADC_CHANNEL & 0x1F;
    ADCON0bits.ADON = 1;      // Enable ADC module
}

void display_solar_values(uint8_t adc_channel)
{
    uint16_t adc_reading = photoresistor_read(adc_channel);

    if (adc_reading > ADC_COUNTS) {
        adc_reading = ADC_COUNTS;
    }

    // Clamp to calibrated min/max range, then map linearly to 0.00V - 5.00V and 0 - 100%
    uint16_t clamped = adc_reading;
    if (clamped < SOLAR_ADC_MIN) {
        clamped = SOLAR_ADC_MIN;
    }
    if (clamped > SOLAR_ADC_MAX) {
        clamped = SOLAR_ADC_MAX;
    }

    uint16_t span = (SOLAR_ADC_MAX > SOLAR_ADC_MIN) ? (SOLAR_ADC_MAX - SOLAR_ADC_MIN) : 1U;
    float norm = (float)(clamped - SOLAR_ADC_MIN) / (float)span;

    float voltage = norm * ADC_VREF_VOLTS;
    uint8_t sun_percent = (uint8_t)(norm * 100.0f);

    // First row: voltage
    LCD_cursor_set(1, 1);
    LCD_write_string("Voltage: ");
    LCD_write_float(voltage, 0, 2);
    LCD_write_string("V       ");

    // Second row: sunlight percentage
    LCD_cursor_set(2, 1);
    LCD_write_string("Sunlight: ");
    LCD_write_variable(sun_percent, 0);
    LCD_write_string("%      ");
}

void main(void)
{
    // Initial servo 
    servo_set_azimuth_speed(0);
    servo_set_elevation_angle(45);
  
    // Initialize
    LCD_init();
    photoresistor_init();
    servo_init();
    UART_Init();
    ADC_init();
    
    uint16_t TL, TR, BL, BR;
    int16_t errorX, errorY;
    
    while (1)
    {
        
        TL = photoresistor_read(1);
        TR = photoresistor_read(2);
        BL = photoresistor_read(3);
        BR = photoresistor_read(4);

        errorX = ((int16_t)TL + BL - TR - BR) / 2;
        errorY = ((int16_t)TL + TR - BL - BR) / 2;
        
        UART_PrintLDR_XY(TL, TR, errorX, BL, BR, errorY);
        
        horizontal_control(errorX);
        vertical_control(errorY);
        __delay_ms(500);
        
        display_solar_values(SOLAR_PANEL_ADC_CHANNEL);
        
        __delay_ms(20);
        
    }
}

