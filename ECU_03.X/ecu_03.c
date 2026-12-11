
#include"ecu_03.h"

volatile unsigned char led_state;
unsigned char ind_status;
void clcd_print_speed(unsigned char * rec_data)
{   
unsigned char data = rec_data[0];
    for(int i = 0;i<3;i++){
    clcd_putch(((data%10)+'0'),LINE2(6-i));
    data/=10;
    }
}

void clcd_print_gear(unsigned char * data)
{
    static char * GEAR[] = {"GN","G1","G2","G3","G4","G5","GR","_c"};
    clcd_print(GEAR[data[0]],LINE1(9));
}

void clcd_print_RPM(unsigned char * rec_data)
{
    unsigned int data = 0;
    for(int i = 1;i>=0;i--){
        data = ((data | rec_data[i])<<(i*8));
    }
    for(int i = 0;i<4;i++){
    clcd_putch(((data%10)+'0'),LINE2(15-i));
    data/=10;
    }
}

void clcd_print_ind()
{
extern volatile unsigned char led_state;
//extern unsigned char ind_status;
//clcd_putch(led_state+'0',LINE1(0));
//clcd_putch(ind_status+'0',LINE1(1));
    static char * indicator[] = {"<--","   ","-->"};
//    clcd_putch(ind_status+'0',LINE2(4));
    if(led_state!=0){
        switch(ind_status){
            case e_ind_left:
            clcd_print(indicator[1],LINE1(13));
            clcd_print(indicator[0],LINE1(0));
            break;
            case e_ind_off:
            clcd_print(indicator[1],LINE1(0));
            clcd_print(indicator[1],LINE1(13));
            break;
            case e_ind_right:
            clcd_print(indicator[1],LINE1(0));
            clcd_print(indicator[2],LINE1(13));
            break;
            case e_ind_hazard:
            clcd_print(indicator[0],LINE1(0));
            clcd_print(indicator[2],LINE1(13));
            break;
        }
    }
    else{
            clcd_print(indicator[1],LINE1(0));
            clcd_print(indicator[1],LINE1(13));
    }
}
