/* main_nodeA_TX.c */
#include "header.h"
#include"lcd_header.h"
#include"cgram.h"
#include<lpc21xx.h>
#define left_ind 1<<14
#define right_ind 1<<15
#define wiper 1<<16

void PROJECT_INIT(void);

main()
{
	int left_state = 0;
	int right_state = 0;
	int wiper_state = 0;
	
	int left_prev = 1;
	int right_prev = 1;
	int wiper_prev = 1;	

	CAN2_MSG m1,m2,m3;
	can2_init();
	PROJECT_INIT();

	/*sending data frame*/
	m1.id=0x00000100;
	m1.rtr=0;//data frame
	m1.dlc=4;
	m1.byteA=0x7466656C;
	m1.byteB=0;

	m2.id=0x00000200;
	m2.rtr=0;//data frame
	m2.dlc=5;
	m2.byteA=0x68676972;
	m2.byteB=0X74;

	m3.id=0x00000110;
	m3.rtr=0;//data frame
	m3.dlc=5;
	m3.byteA=0x65706977;
	m3.byteB=0X72;
	
	while(1)
	{
	    // LEFT INDICATOR
	    if((IOPIN0 & left_ind) == 0 && left_prev==1 )
	    {
	        left_state = !left_state;
	
			if(right_state==1)
			{
				right_state = 0;
			}
			
	    }
	
	    left_prev = (IOPIN0 & left_ind) ? 1 : 0;
	
	    if(left_state == 1)
	    {
	        can2_tx(m1);
			
			LCD_COMMAND(0XCA);
			LCD_STR("ON");
			LCD_DATA(' ');
			left_indicator();
			
			LCD_COMMAND(0X9F);
			LCD_STR("OFF");


	    } 
		else
		{
			LCD_COMMAND(0XCA);
			LCD_STR("OFF");	
		}
	
	    // RIGHT INDICATOR
	    if((IOPIN0 & right_ind) == 0 && right_prev== 1)
	    {
	        right_state = !right_state;
	
			if(left_state==1)
			{
				left_state = 0;
			}
	    }
	
	    right_prev = (IOPIN0 & right_ind) ? 1 : 0;
	
	    if(right_state == 1)
	    {
	        can2_tx(m2);
			
			LCD_COMMAND(0XCA);
			LCD_STR("OFF");
			
			LCD_COMMAND(0X9F);
			LCD_STR("ON");
			LCD_DATA(' ');
			right_indicator();
	    }
		else
		{
			LCD_COMMAND(0X9F);
			LCD_STR("OFF");
		}
	
	    // WIPER
	    if((IOPIN0 & wiper) == 0 && wiper_prev == 1)
	    {
	        wiper_state = !wiper_state;
	
	    }
	
	    wiper_prev = (IOPIN0 & wiper) ? 1 : 0;
	
	    if(wiper_state == 1)
	    {
	        can2_tx(m3);
			
			LCD_COMMAND(0XDB);
			LCD_STR("ON");
			LCD_DATA(' ');
			//wiper_cus();
	   }
	   else
	   {
	   		LCD_COMMAND(0XDB);
			LCD_STR("OFF ");
	   }

    	delay_ms(20);
	}

}

void PROJECT_INIT(void)
{
	unsigned char project_name[40]="TITLE : CAR DASH BOARD"; 	
	LCD_INIT();
	LCD_COMMAND(0X80);
	LCD_STR(project_name);
	delay_ms(5000);
	LCD_COMMAND(0X01);
	LCD_COMMAND(0X80);
	
	LCD_STR("CAR DASH BOARD");
	LCD_COMMAND(0XC0);
	LCD_STR("LEFT IND: ");
	
	LCD_COMMAND(0X94);
	LCD_STR("RIGHT IND: ");
	
	LCD_COMMAND(0XD4);
	LCD_STR("WIPER: ");	
}

