
#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
//#include "uart.h"
#include"matrix_keypad.h"

unsigned char get_speed(unsigned short data)
{
    return data/10.23;
}

unsigned char get_gear_pos()
{
    return gear_transmission(read_switches(STATE_CHANGE));
}
