/* 
 * File:   ecu1_sensor.h
 * Author: veere
 *
 * Created on 5 October, 2026, 10:12 AM
 */


#ifndef ECU1_SENSOR_H
#define	ECU1_SENSOR_H

#include <stdint.h>
//#include "digital_keypad.h"
#include <xc.h>

#define MAX_GEAR 6
#define SPEED_ADC_CHANNEL 0x04
#define GEAR_UP             SWITCH1
#define GEAR_DOWN           SWITCH2
#define COLLISION           SWITCH3

unsigned char get_speed(unsigned short data);
unsigned char get_gear_pos();

#endif	/* ECU1_SENSOR_H */

