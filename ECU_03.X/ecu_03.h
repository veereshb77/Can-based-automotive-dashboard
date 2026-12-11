/* 
 * File:   ecu_03.h
 * Author: veere
 *
 * Created on September 27, 2026, 10:37 AM
 */

#ifndef ECU_03_H
#define	ECU_03_H

#include <stdint.h>
#include <xc.h>
#include "clcd.h"

// typedef enum{
//     e_LED_OFF,
//     e_LED_ON 
// }STATE;

//#define RIGHT_IND_ON() (PORTB = PORTB | 0xC0)
//#define RIGHT_IND_OFF() (PORTB = PORTB & ~0xC0)
//#define LEFT_IND_ON() (PORTB = PORTB | 0x03)
//#define LEFT_IND_OFF() (PORTB = PORTB & ~0x03)

typedef enum {
    e_ind_left=1,
    e_ind_off,
    e_ind_right,
    e_ind_hazard
    
} IndicatorStatus;

extern volatile IndicatorStatus prev_ind_status, cur_ind_status;
extern volatile unsigned char led_state;
extern unsigned char ind_status;


void delay(unsigned short factor);

//print the data in the clcd
void clcd_print_speed(unsigned char * speed);
void clcd_print_gear(unsigned char * gear);
void clcd_print_RPM(unsigned char * rpm);
void clcd_print_ind(void);



#endif	/* ECU_03_H */

