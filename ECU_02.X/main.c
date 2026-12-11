

#include "adc.h"
#include "can.h"
#include "ecu2_sensor.h"
#include "msg_id.h"
#include "main.h"
#include "matrix_keypad.h"
#include "clcd.h"

void init_config(void) {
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
    clcd_print("SPD-000", LINE2(0));
    clcd_print("RPM-0000", LINE2(8));
    clcd_print("<--", LINE1(0));
    clcd_print("-->", LINE1(13));
    delay(500);
    clcd_print("   ", LINE1(0));
    clcd_print("   ", LINE1(13));
    delay(500);
    clcd_print("<--", LINE1(0));
    clcd_print("-->", LINE1(13));
    delay(500);
    clcd_print("   ", LINE1(0));
    clcd_print("   ", LINE1(13));




}

void main() {
    init_config();
    unsigned int msg_id, len = 0;
    unsigned char data[8] = {0};
    unsigned char transmit_data[8] = {0};
    unsigned int cur_rpm = 0,prev_rpm = 0,rec_rpm = 0;
    unsigned char cur_ind = 1,prev_ind = 1;
    unsigned int temp_data = 0;
    
    
    
    while (1) {
        
                cur_rpm = get_rpm();
                
                if(cur_rpm!=prev_rpm){ //RPM_transmission...
                    prev_rpm = cur_rpm;
           
                    for(int i = 0;i<2;i++){
                        transmit_data[i] = cur_rpm>>(8*i);
                    }
           
                    can_transmit(RPM_MSG_ID,transmit_data, 2);
            
                }
                delay(200);
//                clcd_putch(+'0',LINE1(9)); // indicator...
                cur_ind = process_indicator();
                if(cur_ind!=prev_ind){
                
                    prev_ind = cur_ind;
                
                    transmit_data[0] = cur_ind;
                    clcd_putch(transmit_data[0]+'0',LINE1(0));
                
                    can_transmit(INDICATOR_MSG_ID,transmit_data,1);
            
                }
               
 
        

//         temp_print(RXB0FUL); //for debugging
//        delay(1000);

#if 0 //enable it during loop_back mode...
                
        can_receive(&msg_id, data, &len);
        delay(100);
        
        
        if(msg_id == RPM_MSG_ID){
            temp_data = (((temp_data&00)|data[1])<<8) ;
            temp_data = temp_data | data[0];
            print_RPM(temp_data);
        }
        else if(msg_id == INDICATOR_MSG_ID){
            clcd_putch(data[0]+'0',LINE1(0));
        }
#endif

    }
}

 
