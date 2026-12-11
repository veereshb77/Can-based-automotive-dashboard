
#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include"main.h"

void delay(unsigned short factor)
{
	unsigned short i, j;

	for (i = 0; i < factor; i++)
	{
		for (j = 500; j--; );
	}
}

void init_config(void)
{
    init_can();
	/* Initialize Matrix Keypad */
	init_matrix_keypad();

	/* Initialize CLCD module */
	init_clcd();

	/* Initialize CAN module */

    init_adc();

	/* Set buzzer as output */
    CLEAR_DISP_SCREEN;
    clcd_print("GEAR-GN", LINE1(4));
    clcd_print("SPD-000",LINE2(0));
    clcd_print("RPM-0000",LINE2(8));
    clcd_print("<--",LINE1(0));
    clcd_print("-->",LINE1(13));
    delay(500);
    clcd_print("   ",LINE1(0));
    clcd_print("   ",LINE1(13));
    delay(500);
    clcd_print("<--",LINE1(0));
    clcd_print("-->",LINE1(13));
    delay(500);
    clcd_print("   ",LINE1(0));
    clcd_print("   ",LINE1(13));
    
    
    
    
}

void main()
{
    init_config();
     const unsigned char *const GEAR[] = {"GN","G1","G2","G3","G4","G5","GR","_c"};
    unsigned int msg_id, len;
    unsigned char data[8] = {0};
    unsigned char tran_data[8] = {0};
    unsigned char cur_speed = 0,prev_speed = 0;
    unsigned char prev_gear_pos = 0,cur_gear_pos = 0;
    while(1)
    {
        cur_gear_pos = get_gear_pos();
        
        if(cur_gear_pos!=prev_gear_pos){
//            clcd_putch(cur_gear_pos+'0',LINE1(0));
            prev_gear_pos = cur_gear_pos;
            can_transmit(GEAR_MSG_ID, &cur_gear_pos, 1);
        }
        delay(500);
        cur_speed = get_speed(read_adc(CHANNEL4));
        if(cur_speed!=prev_speed){
            prev_speed = cur_speed;
            can_transmit(SPEED_MSG_ID,&cur_speed,1);
        }
        
        
#if 0 // enable this if using loop_back mode...
        can_receive(&msg_id, data, &len);
        delay(100);
        
        if(msg_id == GEAR_MSG_ID){
         clcd_print((const unsigned char*)GEAR[data[0]], LINE1(9));
         delay(100);
        }
        else if(msg_id == SPEED_MSG_ID){ 
//        can_receive(&msg_id,data,&len);
         delay(100);
         speed_print(data[0]);
         delay(100);
        }
#endif
        
//        else{
//            clcd_print("NONE",LINE1(0));
//        }
//        clcd_putch(gear_pos+'0',LINE1(9));
    }
}

