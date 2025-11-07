/*
File : main.c
Project Name :  GATE MONITORING SYSTEM V1.0
Board :Raayan Mini
Controller: STM32F401RBT6
Peripherals Used :I2C,UART,LCD,JQ6500 16P,SPEAKER
Team Members : 1.K.Praveen
               2.K.Satyasri
							 3.N.Rajasai
							 4.P.Tharun
							 5.G.Harish
							 6. Deepak

*/#include "../inc/STM32F401RBT6.h"
#include "../inc/LCD.h"
#include "../inc/SYSTICK_TIMER.h"
#include "../inc/i2c.h"
#include "../inc/bcd.h"
#include "../inc/SWITCH.h"
#include "uart2.h"
#include "../inc/sensor.h"
#include "task.h"
unsigned char data[100];
unsigned char str2[100];
unsigned char str3[100];
unsigned char str1[100];
int flag1,flag,ir,mg,time_out,check1,check2,total,cnt,ret=0;
int main()
{
	//PHASE 1:INITIALIZATION
	SYS_TIMER_INIT_IT();
	KM_LCD_Init();
	KM_I2C1_Init();
	KM_I2C1_Config();
	SW_CONFIG();
	USART2_INIT();
	SENSOR_CONFIG();
	WELCOME_MSG();
 // KM_I2C_Mem_Write(0X68,0X00,0X01,data,7);
	while(1)
	{
		Task1_ReadRTC_WriteLCD_1Sec();
		Task2_check_sensor();
		if(check1==1)
		{
		 Task3_volume_change();
		}
		if(check2==1)
		{
		  Task4_time_config();
		}

		if(flag1==1)
		{
		Task5_SWMS_Config();
		}
		
		
		
		if(cnt==1)
		{
		//task6_no_count();
		}

		// Enable interrupt for EXTI line 13 (sensor)
		EXTI_IMR   |= (0x1<<13);	
		// Enable interrupt for EXTI line 0 (SW1 switch)
		EXTI_IMR   |= (0x1);
		// Enable interrupt for EXTI line 8 (SW2 switch)
		EXTI_IMR   |= (0x1<<8);	
    // Enable interrupt for EXTI line 9 (SW3 switch)
    EXTI_IMR   |= (0x1<<9);	
   	// Enable interrupt for EXTI line 10 (SW4 switch)
		EXTI_IMR   |= (0x1<<10);
		
	}
}
void EXTI15_10_IRQHandler(void) // Interrupt handler for EXTI lines 15 to 10
{
    if (EXTI_PR & (0X1<<10)) // Check if the interrupt is from line 10
    {
        flag1 = 1; // Set flag1 to indicate the interrupt has occurred
        EXTI_IMR &= ~(0x1<<10); // Mask EXTI line 10 to disable further interrupts
        EXTI_PR |= (0X1<<10); // Clear the interrupt pending bit for EXTI line 10
    }
    if (EXTI_PR & (0X1<<13)) // Check if the interrupt is from line 13
    {
        mg = 1; // Set mg flag to indicate the interrupt has occurred
        EXTI_PR |= (0X1<<13); // Clear the interrupt pending bit for EXTI line 13
        EXTI_IMR &= ~(0x1<<13); // Mask EXTI line 13 to disable further interrupts
    }
}
	 void EXTI0_IRQHandler()
	 {
        ir=1;		 // Set the ir flag to indicate that the interrupt has occurred
		  EXTI_PR |= (0X1); // Clear the interrupt pending bit for EXTI line 0
		 time_out=0; // Reset the time_out counter
		 EXTI_IMR   &= ~(0x1); // Mask EXTI line 0 to disable further interrupts
	 } 


	void   EXTI9_5_IRQHandler (void)
	 {
	   /* set the flag to 1 to indicate that the interrupt has occurred */
	  
	   /* check if the interrupt is triggered by the falling edge of the SW1 switch */
	   if((EXTI_PR & (0X1<<8)))
	   {
		 /* set the check1 flag to 1 and reset the cnt variable */
		 check1=1;
		 cnt=1;
		 /* clear the interrupt flag */
		 EXTI_PR |= (0X1<<8);
	   }
	   /* check if the interrupt is triggered by the falling edge of the SW2 switch */
	   if((EXTI_PR & (0X1<<9)))
	   {
		 /* set the check2 flag to 1 */
		 check2=1;
		 /* clear the interrupt flag */
		 EXTI_PR |= (0X1<<9);
	   }
	 }
		 