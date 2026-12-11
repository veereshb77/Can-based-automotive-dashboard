#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
//#include "uart.h"
#include "clcd.h"

uint16_t get_rpm()
{
   uint16_t adc_val = read_adc(CHANNEL4);
    return adc_val/0.1705;
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
}

void delay(unsigned short factor)
{
	unsigned short i, j;

	for (i = 0; i < factor; i++)
	{
		for (j = 500; j--; );
	}
}

unsigned char process_indicator()
{
    static unsigned char key = MK_SW2;
 

//    clcd_putch(key+'0',LINE1(1));
    unsigned char temp_key = read_switches(STATE_CHANGE);
    if (temp_key >= MK_SW1 && temp_key <= MK_SW4)
    {
        key = temp_key;
        
       
     }
//clcd_putch(key+'0',LINE1(0));
    return key;
}
