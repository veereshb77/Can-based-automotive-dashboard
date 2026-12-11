
/* 
 * File:   main.c
 * Author: veere
 *
 * Created on September 22, 2026, 7:39 PM
 */

#include"can.h"
#include "clcd.h"
#include "ecu_03.h"
#include"timer.h"
#include "msg_id.h"



void delay(unsigned short factor)
{
	unsigned short i, j;

	for (i = 0; i < factor; i++)
	{
		for (j = 500; j--; );
	}
}

void init_config(void){
    
    PEIE = 1;

    init_can();
    
    init_clcd();

    init_timer0();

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
    
    GIE = 1;
}
void main(){
    
    unsigned char rec_data[8]={0};
    unsigned char len = 0;
    unsigned int msg_id = 0;
    ind_status = 0;
    init_config();
    while(1){
        
        
        can_receive(&msg_id,rec_data,&len); 
        delay(100);
    
//        if(RXB0FUL){
        
            switch(msg_id){
            
                case SPEED_MSG_ID:            
                    clcd_print_speed(rec_data);
                    break;
          
                case GEAR_MSG_ID:      
                    clcd_print_gear(rec_data);
                    break;
                case RPM_MSG_ID:
                    clcd_print_RPM(rec_data);            
                    break;
            
                case INDICATOR_MSG_ID:  
//                    clcd_putch('i',LINE2(5));
                    ind_status = rec_data[0];  
                    
                    break;        
//            }
    
        }
        clcd_print_ind();
        
    }
    
}
