#include "../inc/SYSTICK_TIMER.h"
int count;

int ct;

/********************************************************************************
*                    SYSTICK_INIT()                                   
* Description : Here all initialization of systick timer is done      
* Arguments   : none                                                  
* Return Type : none                                                  
* Notes :  STK_CTRL value is 7 for interrupt mode / 5 for Polling 
*          STK_VAL  value is anything to clear the current value in register
*          STK_LOAD value is 16000 for 1msec                             
*********************************************************************************/


void SYS_TIMER_INIT ()
{
	STK_CTRL |=(0X00000005);
	STK_VAL  |=(0X123);
	
	
}


void SYS_TIMER_INIT_IT()
{
	STK_CTRL |=(0X7);
	STK_VAL  |=(0X123);
	STK_LOAD = 16000;
}





/**************************************************************************
*           KM_MDELAY_IT(int ) , KM_MDELAY(int )                   
* Description : Functions to generate MILLI Seconds Delay 
*               It will take int input and loads value into STK_LOAD                                              
* Arguments   : int                                                   
* Return Type : none                                                  
* Notes :  STK_LOAD value is 16000 for 1msec                                                       
****************************************************************************/	
	void KM_Delay_ms(int n)
	{
	    int temp_count=0;
    temp_count = n + count;
     while(temp_count  >= count);
//			STK_LOAD = n*16000;
//			  while(!(STK_CTRL & (0x1 << 16)));
			
		}
	
	
	
		void KM_mdelay(int n)
	{
    int temp_count=0;
    temp_count = n + count;
    while(temp_count  >= count);
			
	}

		void KM_Delay_IT(int n)
{
    int temp_count=0;
    temp_count = n + count;
    while(temp_count  >= count);
}


/**************************************************************************
*           KM_uDELAY_IT(int ) , KM_uDELAY_IT(int )                   
* Description : Function to generate MICRO Seconds Delay 
*               It will take int input and loads value into STK_LOAD                                              
* Arguments   : int                                                   
* Return Type : none                                                  
* Notes : STK_LOAD value is 16 for 1usec                             
****************************************************************************/

 void KM_udelay(int n)
{
    int temp_count = 0;
    STK_VAL = 0x123;
    STK_LOAD = 16 * n;
    
    temp_count = n + count;
    while(temp_count  > count);
    while(!(STK_CTRL & (0x1 << 16)));
}


	



void KM_udelay_IT(int x)
{
    int temp_count = 0;
//    STK_VAL = 0x123;
//    STK_LOAD = 16 * n;
    temp_count = x + count;
    while(temp_count  >= count);
}
	 
	 void SysTick_Handler(void)
	 {
		 
 //  	 if(count%2000==0)
//			 flag=1;
		  count++;
		 ct++;
	 }