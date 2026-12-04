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
#include "uart.h"
#include "photoresistors.h"
#include "PIC18F46K22-Config.h"
#include "LCD.h"

#define SOLAR_PANEL_ADC_CHANNEL 11
#define ADC_COUNTS 1023
#define ADC_VREF_VOLTS 5.0

#define SOLAR_ADC_MIN 790U
#define SOLAR_ADC_MAX 1023U

void ADC_init(void) {
    TRISBbits.TRISB4 = 1;
    ANSELBbits.ANSB4 = 1;

    ADCON1bits.PVCFG = 0b00;  // VREF+ = AVDD
    ADCON1bits.NVCFG = 0b00;  // VREF- = AVSS

    ADCON2bits.ADFM = 1;      // Right-justified 10-bit result
    ADCON2bits.ACQT = 0b010;  // Acquisition time = 4 TAD
    ADCON2bits.ADCS = 0b101;  // Conversion clock = FOSC/16 (for 16 MHz FOSC)

    ADCON0bits.CHS = SOLAR_PANEL_ADC_CHANNEL & 0x1F;
    ADCON0bits.ADON = 1;      
}

void display_solar_values(uint8_t adc_channel)
{
    uint16_t adc_reading = photoresistor_read(adc_channel);

    if (adc_reading > ADC_COUNTS) {
        adc_reading = ADC_COUNTS;
    }

    // clamp to calibrated min/max range, then map to 0.00V - 5.00V and 0 - 100%
    uint16_t clamped = adc_reading;
    if (clamped < SOLAR_ADC_MIN) {
        clamped = SOLAR_ADC_MIN;
    }
    if (clamped > SOLAR_ADC_MAX) {
        clamped = SOLAR_ADC_MAX;
    }

    uint16_t span = (SOLAR_ADC_MAX > SOLAR_ADC_MIN) ? (SOLAR_ADC_MAX - SOLAR_ADC_MIN) : 1;
    float norm = (float)(clamped - SOLAR_ADC_MIN) / (float)span;

    float voltage = norm * ADC_VREF_VOLTS;
    uint8_t sun_percent = (uint8_t)(norm * 100);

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

