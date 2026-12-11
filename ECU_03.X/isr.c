
#include"can.h"
#include"clcd.h"
#include"msg_id.h"
#include<xc.h>

void __interrupt() isr(){
    extern unsigned char led_state;
    static unsigned short count;
     
	if (TMR0IF)
	{
		TMR0 = TMR0 + 8;

		if (count++ == 10000)
		{
			count = 0;
			led_state = ~led_state;
		}
		TMR0IF = 0;
	}
}
