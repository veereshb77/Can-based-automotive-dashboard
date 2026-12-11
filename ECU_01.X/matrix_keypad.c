


#include <xc.h>
#include "matrix_keypad.h"


//*** by default analog channels will be in digital channel ***

void init_matrix_keypad(void)
{
	/* Config PORTB as digital */
//	ADCON1 = 0x07;

	/* Set Rows (RB7 - RB5) as Outputs and Columns (RB4 - RB1) as Inputs */
	 TRISB = (TRISB & 0x00) | 0x1E;

	/* Set PORTB input as pull up for columns */
	RBPU = 0;
    RB0 = 0;

//	MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;
}

unsigned char scan_key(void)
{
	ROW1 = LO;
	ROW2 = HI;
	ROW3 = HI;

	if (COL1 == LO)
	{
		return 1;
	}
	else if (COL2 == LO)
	{
		return 4;
	}
	else if (COL3 == LO)
	{
		return 7;
	}
	else if (COL4 == LO)
	{
		return 10;
	}

	ROW1 = HI;
	ROW2 = LO;
	ROW3 = HI;

	if (COL1 == LO)
	{
		return 2;
	}
	else if (COL2 == LO)
	{
		return 5;
	}
	else if (COL3 == LO)
	{
		return 8;
	}
	else if (COL4 == LO)
	{
		return 11;
	}

	ROW1 = HI;
	ROW2 = HI;
	ROW3 = LO;
	/* TODO: Why more than 2 times? */
	ROW3 = LO;

	if (COL1 == LO)
	{
		return 3;
	}
	else if (COL2 == LO)
	{
		return 6;
	}
	else if (COL3 == LO)
	{
		return 9;
	}
	else if (COL4 == LO)
	{
		return 12;
	}

	return 0xFF;
}

unsigned char read_switches(unsigned char detection_type)
{
	static unsigned char once = 1, key;

	if (detection_type == STATE_CHANGE)
	{
		key = scan_key();
		if(key != 0xFF && once  )
		{
			once = 0;
			return key;
		}
		else if(key == 0xFF)
		{
			once = 1;
		}
	}
	else if (detection_type == LEVEL_CHANGE)
	{
		return scan_key();
	}

	return 0xFF;
}

unsigned char gear_transmission(unsigned char key){
static unsigned char num = 0;   
static unsigned char accident_flag = 0;
    if(key == MK_SW1){
        if(accident_flag == 1){
            num = 0;
            accident_flag = 0;
            return num;
        }
        if(num<6){
            num++;
        }
    }
    else if(key == MK_SW2){
        
        if(accident_flag == 1){
            num = 0;
            accident_flag = 0;
            return num;
        }
        
        if(num > 0){
        num--;
        }
         
    }
    else if(key == MK_SW3){
        num = 7;
        accident_flag = 1;
    }
return num;
}
