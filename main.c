#include "../inc/STM32F401RBT6.h"
#include "../inc/LCD.h"
#include "../inc/SYSTICK_TIMER.h"
#include "../inc/i2c.h"
#include "../inc/bcd.h"
#include "../inc/SWITCH.h"
#include "uart2.h"

unsigned char data[100]={0x00,0x14,0x02,0x07,0x08,0x12,0x24};
unsigned char str2[100];
unsigned char str3[100];
int flag1;
int flag;
int check1,check2;
void Task1_ReadRTC_WriteLCD_1Sec(void)
{
		KM_I2C_Mem_Read(0X68,0X00,0X01,data,7);
	
		//time:seconds
		KM_LCD_Write_Cmd(0x80);
		KM_LCD_Write_data((data[2]>>4)+48);
		KM_LCD_Write_data((data[2] &0x0f)+48);
		KM_LCD_Write_Cmd(0x82);
		KM_LCD_Write_data(':');
		//MINUTES
		KM_LCD_Write_Cmd(0x83);
		KM_LCD_Write_data((data[1]>>4)+48);
		KM_LCD_Write_data((data[1] &0x0f)+48);
			KM_LCD_Write_Cmd(0x85);
		 KM_LCD_Write_data(':');
		//HOURS
		
		KM_LCD_Write_Cmd(0x86);
		KM_LCD_Write_data((data[0]>>4)+48);
		KM_LCD_Write_data((data[0] &0x0f)+48);
		//DATE
		KM_LCD_Write_Cmd(0xC0);
		KM_LCD_Write_data((data[4]>>4)+48);
		KM_LCD_Write_data((data[4] &0x0f)+48);
		KM_LCD_Write_Cmd(0xC2);
		KM_LCD_Write_data('/');
		
//		KM_LCD_Write_Cmd(0xC3);
//		KM_LCD_Write_data((data[4]>>4)+48);
//		KM_LCD_Write_data((data[4] &0x0f)+48);
//		KM_LCD_Write_Cmd(0xC5);
//		KM_LCD_Write_data('/');
		//MONTH
		KM_LCD_Write_Cmd(0xC3);
		KM_LCD_Write_data((data[5]>>4)+48);
		KM_LCD_Write_data((data[5] &0x0f)+48);
		KM_LCD_Write_Cmd(0xC5);
		KM_LCD_Write_data('/');
		 //YEAR
		 KM_LCD_Write_Cmd(0xC6);
		KM_LCD_Write_data((data[6]>>4)+48);
		KM_LCD_Write_data((data[6] &0x0f)+48);
		KM_LCD_Write_Cmd(0xCC);	
}
 void Task5_SWMS_Config(void)
 {
	 
	 int i=0;
	 if(flag1==1)
	 {
      EXTI_IMR   &= ~(0x1<<8);	 
		  EXTI_IMR   &= ~(0x1<<9);	 
		  
		 	KM_LCD_Write_Cmd(0x01);
    	KM_LCD_Write_Cmd(0x80);
    	KM_LCD_Write_Str1("SS");
			KM_LCD_Write_data(':');
			KM_LCD_Write_Cmd(0x83);
			KM_LCD_Write_Str1("MM");
			KM_LCD_Write_data(':');
			KM_LCD_Write_Cmd(0x86);
			KM_LCD_Write_Str1("HH");
			KM_LCD_Write_Cmd(0xc0);
		 for(i=0;i<7;i++)
		 {
			 switch(i)
			 {
				 case 0:{
					int j=0;
					 unsigned char str[100];
					 KM_LCD_Write_Cmd(0xc0);
					 KM_LCD_Write_Str1("00:");
				  while(1)
				  {
				    if(!(GPIOC_IDR & (0X1<<8)))
				    {  
								KM_mdelay(200);
                 j=j+1;
								if(j > 59)
								{
									j=0;
								}
								 itoa(j,str);
								 KM_LCD_Write_Cmd(0xc0);
								 KM_LCD_Write_Str(str);
								str2[0]=j;
						}
				    if(!(GPIOC_IDR & (0X1<<9)))
				    {
							KM_mdelay(200);
                 j=j-1;
								if(j==-1)
								{
									j=59;
								}
							itoa(j,str);
								 KM_LCD_Write_Cmd(0xc0);
								 KM_LCD_Write_Str(str);
								str2[0]=j;
						}
						if(!(GPIOC_IDR & (0X1<<10)))
						{
							KM_mdelay(200);
							break;
							
						}
			 		}
				 }
					break;
					case 1:
					{
						int j=0;
						unsigned char str[100];
						KM_LCD_Write_Cmd(0xc3);
						KM_LCD_Write_Str1("00:");
						while(1)
						{
							if(!(GPIOC_IDR & (0X1<<8)))
							{
								KM_mdelay(200);
								j=j+1;
								if(j>59)
								{
									j=0;
								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc3);
								KM_LCD_Write_Str(str);
								str2[1]=j;
							}
							if(!(GPIOC_IDR & (0X1<<9)))
							{
								KM_mdelay(200);
								j=j-1;
								if(j==-1)
								{
									j=59;
								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc3);
								KM_LCD_Write_Str(str);
								str2[1]=j;
							}
							if(!(GPIOC_IDR & (0X1<<10)))
							{
								KM_mdelay(200);
								break;
							}
						}
					}
					break;
					case 2:
					{
						int j=0;
						unsigned char str[100];
						KM_LCD_Write_Cmd(0xc6);
						KM_LCD_Write_Str1("00");
						while(1)
						{
							if(!(GPIOC_IDR & (0X1<<8)))
							{
								KM_mdelay(200);
								j=j+1;
								if(j>23)
								{
									j=0;
								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc6);
								KM_LCD_Write_Str(str);
								str2[2]=j;
							}
							if(!(GPIOC_IDR & (0X1<<9)))
							{
								KM_mdelay(200);
								j=j-1;
								if(j==-1)
								{
									j=23;
								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc6);
								KM_LCD_Write_Str(str);
								str2[2]=j;
							}
							if(!(GPIOC_IDR & (0X1<<10)))
							{
								KM_mdelay(200);
								break;
							}
						}
					}
					break;
					case 3:
					{
						int j=1;
						unsigned char str[100];
						KM_LCD_Write_Cmd(0x01);
						KM_LCD_Write_Cmd(0x80);	
						KM_LCD_Write_Str1("DD");		
						KM_LCD_Write_data(':');
						KM_LCD_Write_Cmd(0x83);
						KM_LCD_Write_Str1("MM");
						KM_LCD_Write_data(':');
						KM_LCD_Write_Cmd(0x86);
						KM_LCD_Write_Str1("YY");
					}
//						KM_LCD_Write_data(':');
//						KM_LCD_Write_Str1("YY");
//						KM_LCD_Write_Cmd(0xc0);
//					  KM_LCD_Write_Cmd(0xc0);
//					  KM_LCD_Write_Str1("01:");

//						while(1)
//						{
//							if(!(GPIOC_IDR & (0X1<<8)))
//							{
//								KM_mdelay(200);
//								j=j+1;
//								if(j>7)
//								{
//									j=1;
//								}
//								itoa(j,str);
//								KM_LCD_Write_Cmd(0xc0);
//								KM_LCD_Write_Str(str);
//								str2[3]=j;
//							}
//							if(!(GPIOC_IDR & (0X1<<9)))
//							{
//								KM_mdelay(200);
//								j=j-1;
//								if(j==0)
//								{
//									j=7;
//								}
//								itoa(j,str);
//								KM_LCD_Write_Cmd(0xc0);
//								KM_LCD_Write_Str(str);
//								str2[3]=j;
//							}
//							if(!(GPIOC_IDR & (0X1<<10)))
//							{
//								KM_mdelay(200);
//								break;
//							}

//						}

//					
//					break;

					case 4:
					{
						int j=1;
					 unsigned char str[100];
					  KM_LCD_Write_Cmd(0xc0);
					  KM_LCD_Write_Str1("01:");

						while(1)
						{
							if(!(GPIOC_IDR & (0X1<<8)))
							{
								KM_mdelay(200);
								j=j+1;
								if(j>31)
								{
									j=1;
								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc0);
								KM_LCD_Write_Str(str);
								str2[4]=j;
							}
							if(!(GPIOC_IDR & (0X1<<9)))
							{
								KM_mdelay(200);
								j=j-1;
								if(j==0)
								{
									j=31;

								}
								itoa(j,str);
								KM_LCD_Write_Cmd(0xc0);
								KM_LCD_Write_Str(str);
								str2[4]=j;
							}
							if(!(GPIOC_IDR & (0X1<<10)))
							{
								KM_mdelay(200);
									break;		
							}

					}
				
				}
				break;	
				case 5:
				{
					int j=1;
				 unsigned char str[100];
				  KM_LCD_Write_Cmd(0xc3);
				  KM_LCD_Write_Str1("01:");
					while(1)
					{
						if(!(GPIOC_IDR & (0X1<<8)))
						{
							KM_mdelay(200);
							j=j+1;
							if(j>12)
							{
								j=1;
							}
							itoa(j,str);
							KM_LCD_Write_Cmd(0xc3);
							KM_LCD_Write_Str(str);
							str2[5]=j;
						}
						if(!(GPIOC_IDR & (0X1<<9)))	
						{
							KM_mdelay(200);
							j=j-1;
							if(j==0)
							{
								j=12;
							}
							itoa(j,str);
							KM_LCD_Write_Cmd(0xc3);
							KM_LCD_Write_Str(str);
							str2[5]=j;
						}	
						if(!(GPIOC_IDR & (0X1<<10)))	
						{
							KM_mdelay(200);
							break;			
						}
						}	
				}
				break;	
				case 6:
				{
					int j=0;
				 unsigned char str[100];
				  KM_LCD_Write_Cmd(0xc6);
				  KM_LCD_Write_Str1("00");
					while(1)
					{
						if(!(GPIOC_IDR & (0X1<<8)))
						{
							KM_mdelay(200);
							j=j+1;
							if(j>99)
							{
								j=0;
							}
							itoa(j,str);
							KM_LCD_Write_Cmd(0xc6);
							KM_LCD_Write_Str(str);
							str2[6]=j;
						}
						if(!(GPIOC_IDR & (0X1<<9)))	
						{
							KM_mdelay(200);
							//j=j-1;
							if(j==0)
							{
								j=100;
							}
							j=j-1;
							
							itoa(j,str);
							KM_LCD_Write_Cmd(0xc6);
							KM_LCD_Write_Str(str);
							str2[6]=j;
						}	
						if(!(GPIOC_IDR & (0X1<<10)))	
						{
							KM_mdelay(200);
							break;			
						}
						}	
				}
				break;		

			}
		}
		 for(i=0;i<7;i++)
		{
   str3[i]=DECIMAL_BCD(str2[i]);
		}
		KM_I2C_Mem_Write(0X68,0X00,0X01,str3,7);
		  KM_LCD_Write_Cmd(0xC7);
		  KM_LCD_Write_Str1("       ");
			KM_LCD_Write_Cmd(0x88);
		KM_LCD_Write_Str1("  		");

		flag1=0;
		 EXTI_IMR   |= (0x1<<10);
		 
	 }	 
 }
void vol_dn(int n)
{
	int i;
	for(i=0;i<n;i++)
	{
		    USART2_OutChar(0x7E);
				USART2_OutChar(0x02);
				USART2_OutChar(0x05);
				USART2_OutChar(0xEF);
	}
}
		

void vol_up(int n)
{
	int i;
	for(i=0;i<n;i++)
	{
		    USART2_OutChar(0x7E);
				USART2_OutChar(0x02);
				USART2_OutChar(0x04);
				USART2_OutChar(0xEF);
	}
}

		


 
/*************  ? Codeium Command ?  *************/
/**
 * @brief The main function of the program. It initializes all the peripherals
 * and executes the tasks in an infinite loop.
 *
 * The main function initializes the system timer, LCD display, ADC, USART, WiFi,
 * I2C and the switch. It then enters an infinite loop where it calls the
 * following tasks every second:
 * - Task1_ReadRTC_WriteLCD_1Sec(): reads the time from the RTC and displays it
 *   on the LCD.
 * - Task2_ReadLM35_WriteLCD_5Sec(): reads the temperature from the LM35 sensor
 *   and displays it on the LCD.
 * - Task3_WiFi_Tx(): sends the temperature data to the server via WiFi.
 * - Task4_Check_InternetStatus(): checks the internet connection status.
 * - Task5_SWMS_Config(): configures the SWMS settings such as hours, minutes, day,
 *   date, month, year and alarm time.
 */
int main()
{
	//PHASE 1:INITIALIZATION
	SYS_TIMER_INIT_IT();
	KM_LCD_Init();
	KM_I2C1_Init();
	KM_I2C1_Config();
	SW_CONFIG();
	USART2_INIT();
 // KM_I2C_Mem_Write(0X68,0X00,0X01,data,7);
   vol_up(15);

	while(1)
	{
		Task1_ReadRTC_WriteLCD_1Sec();
		
		if(flag==1)
		{
			if(check1==1)
			{
				if(data[2]<0x12)
				{
				//	int i;
				//unsigned char gm[]={0x7E,0x04,0x03,0x00,0x01,0xEF};
		  	KM_LCD_Write_Cmd(0x01);				
				KM_LCD_Write_Str1("good morning");
				KM_Delay_IT(1000);
				KM_LCD_Write_Cmd(0x01);
				check1 =0;
				USART2_OutChar(0x7E);
				USART2_OutChar(0x04);
				USART2_OutChar(0x03);
				USART2_OutChar(0x00);
				USART2_OutChar(0x01);
				USART2_OutChar(0xEF);
				}
				else if((data[2]>=0x12 )&&(data[2]<0x16))
				{
					int i;
				// unsigned char gf[]={0x7E,0x04,0x03,0x00,0x02,0xEF};
		  	KM_LCD_Write_Cmd(0x01);
		  KM_LCD_Write_Str1("good afternoon");
				KM_Delay_IT(1000);
			  KM_LCD_Write_Cmd(0x01);
				check1 =0;
				USART2_OutChar(0x7E);
				USART2_OutChar(0x04);
				USART2_OutChar(0x03);
				USART2_OutChar(0x00);
				USART2_OutChar(0x02);
				USART2_OutChar(0xEF);
//				 for(i=0;i<6;i++)
//				 {
//					 USART2_OutChar(gf[i]);
//				 }
				
				}
				else if(data[2]>=0x16)
				{
					int i;
				// unsigned char ge[]={0x7E,0x04,0x03,0x00,0x01,0xEF};
		  	KM_LCD_Write_Cmd(0x01);			
			  KM_LCD_Write_Str1("good evening");
				KM_Delay_IT(1000);
			//	KM_LCD_Write_Cmd(0x01);
				check1 =0;
				 USART2_OutChar(0x7E);
				USART2_OutChar(0x04);
				USART2_OutChar(0x03);
				USART2_OutChar(0x00);
				USART2_OutChar(0x03);
				USART2_OutChar(0xEF);
//				 for(i=0;i<6;i++)
//				 {
//					 USART2_OutChar(ge[i]);
//				 }
				}
			
				
			}
			else if(check2==1)
			{  
				
			  KM_LCD_Write_Cmd(0x01);				
				KM_LCD_Write_Str1("Thanks namaste");
				KM_Delay_IT(1000);
				check2 = 0;
				KM_LCD_Write_Cmd(0x01);
				USART2_OutChar(0x7E);
				USART2_OutChar(0x04);
				USART2_OutChar(0x03);
				USART2_OutChar(0x00);
				USART2_OutChar(0x04);
				USART2_OutChar(0xEF);
			}
			flag = 0;
		}
		 Task5_SWMS_Config();
	}
}
/*
 * @brief Handles the EXTI15_10 interrupt, which is generated by the falling
 * edge of the SW1 switch.
 *
 * When the interrupt occurs, it sets the flag1 to 1 and clears the interrupt
 * flag.
 */
void EXTI15_10_IRQHandler(void)
	 {
		 if (EXTI_PR & (0X1<<10))
		 {
        flag1=1;	
      EXTI_IMR   &= ~(0x1<<10);	 
		  EXTI_PR |= (0X1<<10);
		 }
		 
	 }
	 
	 void   EXTI9_5_IRQHandler (void)
	 {
	   flag=1;
		 if((EXTI_PR & (0X1<<8)))
		 {
			 check1=1;
			 EXTI_PR |= (0X1<<8);
		 }
		 if((EXTI_PR & (0X1<<9)))
		 {
			 check2=1;
			 EXTI_PR |= (0X1<<9);
		 }
	 }		 
	 
	 
	