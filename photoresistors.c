#include <xc.h>
#include <stdint.h>
#include "servos.h"
#include "photoresistors.h"
#include "PIC18F46K22-Config.h"
#include "LCD.h"

#define _XTAL_FREQ 16000000UL

void photoresistor_init() {
    ANSELB |= 0x0F;
    TRISB  |= 0x0F;

    ADCON0 = 0x00;
    ADCON1 = 0x00;
    ADCON2 = 0b10101110;
    
}

uint16_t photoresistor_read(uint8_t channel) {
    ADCON0bits.CHS = channel;
    ADCON0bits.GO = 1;

    while (ADCON0bits.GO);

    return ((uint16_t)ADRESH << 8) | ADRESL;
}

void horizontal_control(int16_t errorX) {
    if (errorX < DEADZONE_X - 1) {
        servo_set_azimuth_speed(15);
    }
    else if (errorX > DEADZONE_X + 1) {
        servo_set_azimuth_speed(-20);
    }
    else {
       
        servo_set_azimuth_speed(0);
       
    }
}

void vertical_control(int16_t errorY) {
    static uint8_t angle = 90;

    if (errorY > DEADZONE_Y + 1) {
        if (angle < 90) {
            angle += 3;
        }
    }
    else if (errorY < DEADZONE_Y - 1) {
        if (angle > 0) {
            angle -= 3;
        }
    }
    servo_set_elevation_angle(angle);
}
