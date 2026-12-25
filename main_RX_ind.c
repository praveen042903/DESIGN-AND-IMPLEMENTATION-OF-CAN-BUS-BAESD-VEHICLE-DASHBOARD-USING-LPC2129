/* main_nodeB_RX.c */
#include "header.h"
#include <LPC21xx.H>
#define LED 0xff<<4
main()
{	
	unsigned int l_id=0x100;
	unsigned int r_id=0x200;

	unsigned char i=0;
	CAN2_MSG m1;
	IODIR0 = LED;
	can2_init(); 
	IOSET0 = LED;
	while(1)
	{	
			
		can2_rx(&m1);
  
		if(m1.id==l_id)
		{
			for(i=4;i<=11;i++)
			{
				IOCLR0 = 1<<i;
				delay_ms(200);
				IOSET0 = 1<<i;
			}
		}

		if(m1.id==r_id)
		{
			for(i=11;i>=4;i--)
			{
				IOCLR0 = 1<<i;
				delay_ms(200);
				IOSET0 = 1<<i;
			}
		}
	}

}

