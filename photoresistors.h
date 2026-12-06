#ifndef PHOTORESISTORS_H
#define PHOTORESISTORS_H

#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 16000000UL

// Pin Assignments:
// TL = RB0, TR = RB1, BL = RB2, BR = RB3

#define DEADZONE_X 0L
#define DEADZONE_Y 0L

void photoresistor_init(void);
uint16_t photoresistor_read(uint8_t channel);
void horizontal_control(int16_t errorX);
void vertical_control(int16_t errorY);

#endif
