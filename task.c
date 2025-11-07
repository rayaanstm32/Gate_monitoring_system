#include "task.h"
#include "../inc/STM32F401RBT6.h"
#include "../inc/LCD.h"
#include "../inc/SYSTICK_TIMER.h"
#include "../inc/i2c.h"
#include "../inc/bcd.h"
#include "../inc/SWITCH.h"
#include "uart2.h"
#include "../inc/sensor.h"


extern int flag1,flag,ir,mg,time_out,check1,check2,total,cnt,ret;
extern unsigned char data[100]; 
extern unsigned char str2[100];
extern unsigned char str3[100];
extern unsigned char str1[10];
void WELCOME_MSG()
{
	 KM_LCD_Write_Cmd(0x01);
	 KM_LCD_Write_Str1("GATE MONITORING ");
	 KM_LCD_Write_Cmd(0xC0);
	 KM_LCD_Write_Str1("     V1.0");
	 KM_Delay_IT(1000);
	 KM_LCD_Write_Cmd(0x01);
//	 KM_LCD_Write_Cmd(0x87);
//	 KM_LCD_Write_Str1("     vol:");
//	 KM_LCD_Write_Cmd(0xC9);
//  	KM_I2C_Mem_Read(0X50, 0X00, 0X01, str1, 7);
//	 //KM_LCD_Write_Str(str1[6]);





}

void Task2_check_sensor()
{
    int i;
    // Command byte arrays for different greetings and operations
    unsigned char thankYouCmd[]      = {0x7E, 0x04, 0x03, 0x00, 0x06, 0xEF};
    unsigned char goodMorningCmd[]   = {0x7E, 0x04, 0x03, 0x00, 0x05, 0xEF};
    unsigned char goodAfternoonCmd[] = {0x7E, 0x04, 0x03, 0x00, 0x01, 0xEF};
    unsigned char goodEveningCmd[]   = {0x7E, 0x04, 0x03, 0x00, 0x02, 0xEF};
    unsigned char closeGateCmd[]     = {0x7E, 0x04, 0x03, 0x00, 0x07, 0xEF};
    // Reset IR sensor and timeout counter if timeout reaches 50
    if (time_out == 50)
    {
        ir = 0;
        time_out = 0;
    }
    time_out++;
    // Check if magnetic (mg) sensor is triggered
    if (mg == 1)
    {
			mg=0;

        // Check if IR sensor is also triggered
        if (ir == 1)
        {
             ir=0;
            // Display "Thank You" on LCD and send command
            KM_LCD_Write_Cmd(0x01);
            KM_LCD_Write_Str1("Thank You");
            KM_Delay_IT(1000);
            KM_LCD_Write_Cmd(0x01);
            for (i = 0; i < 6; i++)
            {
                USART2_OutChar(thankYouCmd[i]);
            }
        }
        else
        {
					   KM_I2C_Mem_Read(0x68, 0x00, 0x01, data, 7);

            // Read time range settings from EEPROM
            KM_I2C_Mem_Read(0x50, 0x00, 0x01, str1, 7);
            mg = 0;
            // Determine time period and display appropriate message
            if (data[2] >= str1[0] && data[2] <= str1[1])
            {
                // Display "Good Morning" and send command
                KM_LCD_Write_Cmd(0x01);
                KM_LCD_Write_Str1("good morning");
                KM_Delay_IT(1000);
                KM_LCD_Write_Cmd(0x01);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(goodMorningCmd[i]);
                }
                KM_Delay_IT(300);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(closeGateCmd[i]);
                }
                KM_Delay_IT(300);
                gate_close();
            }
            else if (data[2] >= str1[1] && data[2] < str1[3])
            {
                // Display "Good Afternoon" and send command
                KM_LCD_Write_Cmd(0x01);
                KM_LCD_Write_Str1("good afternoon");
                KM_Delay_IT(1000);
                KM_LCD_Write_Cmd(0x01);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(goodAfternoonCmd[i]);
                }
                KM_Delay_IT(300);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(closeGateCmd[i]);
                }
                KM_Delay_IT(300);
                gate_close();
            }
            else if (data[2] >= str1[3] && data[2] <= str1[5])
            {
                // Display "Good Evening" and send command
                KM_LCD_Write_Cmd(0x01);
                KM_LCD_Write_Str1("good evening");
                KM_Delay_IT(1000);
                KM_LCD_Write_Cmd(0x01);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(goodEveningCmd[i]);
                }
                KM_Delay_IT(300);
                for (i = 0; i < 6; i++)
                {
                    USART2_OutChar(closeGateCmd[i]);
                }
                KM_Delay_IT(300);
                gate_close();
            }
        }
    }
}				
void Task3_volume_change(void)
{
        if (check1 == 1)
        {
					unsigned char str[100];
            int j = 0, k = 0;
            check1 = 0;
	        // Disable external interrupts
           EXTI_IMR &= ~(0x1 << 8);
           EXTI_IMR &= ~(0x1 << 10);
           
            // Display volume configuration message
            KM_LCD_Write_Cmd(0x01);
            KM_LCD_Write_Str1("volume config:");
            KM_mdelay(200);
            KM_LCD_Write_Cmd(0x01);
            KM_LCD_Write_Str1("volume setup:");
            KM_LCD_Write_Cmd(0xc0);
            KM_LCD_Write_Str1("00");
            while (1)
            {
                // Increase volume
                if (!(GPIOC_IDR & (0X1 << 8)))
                {
                    KM_mdelay(200);
                    j = j + 1;
                    if (j > 29)
                    {
                        j = 0;
                    }
                    itoa(j, str);
                    KM_LCD_Write_Cmd(0xc0);
                    KM_LCD_Write_Str(str);
                    k = dectohex(j);
                    str1[6] = k;
                    KM_mdelay(200);
                }
                // Decrease volume
                if (!(GPIOC_IDR & (0X1 << 9)))
                {
                    KM_mdelay(200);
                    j = j - 1;
                    if (j == -1)
                    {
                        j = 29;
                    }
                    itoa(j, str);
                    KM_LCD_Write_Cmd(0xc0);
                    KM_LCD_Write_Str(str);
                    k = dectohex(j);
                    str1[6] = k;
                    KM_mdelay(200);
                }
                // Exit volume configuration
                if (!(GPIOC_IDR & (0X1 << 10)))
                {
									unsigned char strx[1];
                    KM_mdelay(200);
                    KM_LCD_Write_Cmd(0x01);
									  strx[0]=str1[6];
									ret = KM_I2C_Mem_Write(0X50, 0X06, 0X01, strx,0x01);
                    break;
                }
            }
        }
}
  void Task4_time_config(void)
	{
        if (check2 == 1)
        {
					unsigned char str[100];
            int i, j = 0;
            check2 = 0;
				   EXTI_IMR &= ~(0x1 << 9);
				   EXTI_IMR &= ~(0x1 << 10);
            // Display time configuration message
            KM_LCD_Write_Cmd(0x01);
            KM_LCD_Write_Cmd(0x80);
            KM_LCD_Write_Str1("time config:");
            KM_mdelay(500);
						KM_LCD_Write_Cmd(0xc0);
            KM_LCD_Write_Cmd(0x01);
            KM_LCD_Write_Cmd(0x80);
            KM_LCD_Write_Str1("morning time");
            KM_LCD_Write_Cmd(0xc0);
            for (i = 0; i < 6; i++)
            {
                switch (i)
                {
                case 0:
                {
                    int j = 0, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0xc0);
                    KM_LCD_Write_Str1("00:");
                    while (1)
                    {
                        // Increase morning hour
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 0;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[0] = k;
                        }
                        // Decrease morning hour
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == -1)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[0] = k;
                        }
                        // Exit morning hour configuration
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                case 1:
                {
                    int j = 0, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0xc3);
                    KM_LCD_Write_Str1("00");
                    while (1)
                    {
                        // Increase morning minute
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 0;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[1] = k;
                        }
                        // Decrease morning minute
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == -1)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[1] = k;
                        }
                        // Exit morning minute configuration
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                case 2:
                {
                    int j = 0, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0x80);
							KM_LCD_Write_Str1("Afternoon time");
                    KM_LCD_Write_Cmd(0xc0);
                    KM_LCD_Write_Str1("00:");
                    while (1)
                    {
                        // Increase afternoon hour
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 0;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[2] = k;
                        }
                        // Decrease afternoon hour
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == -1)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[2] = k;
                        }
                        // Exit afternoon hour configuration
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                case 3:
                {
                    int j = 0, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0xc3);
                    KM_LCD_Write_Str1("00");
                    while (1)
                    {
                        // Increase afternoon minute
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 0;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[3] = k;
                        }
                        // Decrease afternoon minute
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == -1)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[3] = k;
                        }
                        // Exit afternoon minute configuration
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_LCD_Write_Cmd(0x01);
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                case 4:
                {
                    int j = 0, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0x80);
                    KM_LCD_Write_Str1("Evening time");
                    KM_LCD_Write_Cmd(0xc0);
                    KM_LCD_Write_Str1("00:");
                    while (1)
                    {
                        // Increase evening hour
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 1;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[4] = k;
                        }
                        // Decrease evening hour
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == 0)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc0);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[4] = k;
                        }
                        // Exit evening hour configuration
						if(!(GPIOC_IDR & (0X1<<10)))
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                case 5:
                {
                    int j = 1, k = 0;
                    unsigned char str[100];
                    KM_LCD_Write_Cmd(0xc3);
                    KM_LCD_Write_Str1("00");
                    while (1)
                    {
                        // Increase evening minute
                        if (!(GPIOC_IDR & (0X1 << 8)))
                        {
                            KM_mdelay(200);
                            j = j + 1;
                            if (j > 23)
                            {
                                j = 1;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[5] = k;
                        }
                        // Decrease evening minute
                        if (!(GPIOC_IDR & (0X1 << 9)))
                        {
                            KM_mdelay(200);
                            j = j - 1;
                            if (j == 0)
                            {
                                j = 23;
                            }
                            itoa(j, str);
                            KM_LCD_Write_Cmd(0xc3);
                            KM_LCD_Write_Str(str);
                            k = dectohex(j);
                            str1[5] = k;
                        }
                        // Exit evening minute configuration
                        if (!(GPIOC_IDR & (0X1 << 10)))
                        {
                            KM_LCD_Write_Cmd(0x01);
                            KM_mdelay(200);
                            break;
                        }
                    }
                }
                break;
                }
            }
            // Write updated configuration to EEPROM
            ret = KM_I2C_Mem_Write(0X50, 0X00, 0X01, str1, 0x06);
        }
}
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
/**
 * @brief Sets the time and date using the SWMS module.
 *
 * This function displays the time and date on the LCD and allows the user to
 * set the time and date using the three push buttons. The time and date are
 * formatted as follows: "HH:MM:SS DD/MM/YYYY". The seconds are displayed in
 * binary format and the minutes and hours are displayed in decimal format. The
 * date is displayed in decimal format.
 */
void Task5_SWMS_Config(void)
 {
	 int i=0;
	 if(flag1==1)
	 {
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
		  KM_LCD_Write_Str1("    ");
			KM_LCD_Write_Cmd(0x88);
		  KM_LCD_Write_Str1("  ");

		flag1=0;
		 EXTI_IMR   |= (0x1<<10);
		 
	 }	 
 }
void task6_no_count()
{
    int count;
    char str5[100];

    // Check if both mg and ir flags are set
    if (mg == 1 && ir == 1)
    {
        count++; // Increment count
        total = total + count; // Add count to total
        count = 0; // Reset count
    }
    // Check if both ir and mg flags are set (note: same condition as above)
    else if (ir == 1 && mg == 1)
    {
        count--; // Decrement count
        total = total - count; // Subtract count from total
        count = 0; // Reset count
    }

    // Convert total to string and display on LCD
    i_to_a(total, str5);
    KM_LCD_Write_Cmd(0x01);
    KM_LCD_Write_Str1(str5);
    KM_mdelay(2000);
    KM_LCD_Write_Cmd(0x01);
}
/**
   * @brief Closes the gate and displays a message on the LCD.
   *
   * This function waits until the gate is closed and then displays a message
   * on the LCD thanking the user for closing the gate.
   */
  void gate_close()
{
    int i;
    /**
     * @brief The array of bytes to send to the gate controller to close the gate.
     */
    unsigned char pc[] = {0x7E, 0x04, 0x03, 0x00, 0x03, 0xEF};
    /**
     * @brief The array of bytes to send to the gate controller to thank the user.
     */
    unsigned char tc[] = {0x7E, 0x04, 0x03, 0x00, 0x04, 0xEF};

    /**
     * @brief Wait until the gate is closed.
     *
     * This loop waits until the gate is closed by waiting for the GPIOC pin 13
     * to be low. It then sends the message to the gate controller to close the
     * gate and displays a message on the LCD.
     */
    while ((GPIOC_IDR & (0X1 << 13)) != 0)
    {
        for (i = 0; i < 6; i++)
        {
            USART2_OutChar(pc[i]);
        }
        KM_Delay_IT(2000);
        KM_LCD_Write_Cmd(0x01);
        KM_LCD_Write_Str1("please close the gate");
        KM_Delay_IT(1000);

        /**
         * @brief Check if the gate is still open.
         *
         * If the gate is still open, then send the close gate command again.
         */
        while (GPIOC_IDR & (0X1 << 13))
        {
            for (i = 0; i < 6; i++)
            {
                USART2_OutChar(pc[i]);
            }
            KM_Delay_IT(4000);
        }
    }

    /**
     * @brief Thank the user for closing the gate.
     *
     * This code sends a message to the gate controller to thank the user for
     * closing the gate and displays a message on the LCD.
     */
    KM_LCD_Write_Cmd(0x01);
    KM_LCD_Write_Str1("thanks for close");
    USART2_OutChar(0x7E);
    for (i = 0; i < 6; i++)
    {
        USART2_OutChar(tc[i]);
    }
    KM_Delay_IT(600);
    KM_LCD_Write_Cmd(0x01);
}
	

/**
 * @brief Converts a decimal number to a hexadecimal number.
 *
 * This function takes a decimal number as input and returns its equivalent
 * hexadecimal number. It does this by taking the modulus of the input by 10
 * to get the last digit of the number, and then multiplying the result by 16
 * to get the first digit of the hexadecimal number. The two digits are then
 * added together to get the final hexadecimal number.
 *
 * @param[in] x The decimal number to be converted.
 * @return The equivalent hexadecimal number.
 */

int dectohex(int x)
{
	int y=0;
	y=x%10;
	x=(x/10)*16;
	
	return(x+y);
}


		

/**
 * @brief Configure the volume of the speaker.
 *
 * This function reads the volume configuration data from the EEPROM and sends it
 * to the speaker via USART2.
 */
void vol_config()
{
	/* Read the volume configuration data from the EEPROM */
	KM_I2C_Mem_Read(0X50, 0X00, 0X01, str1, 7);

   
	/* Send the volume configuration data to the speaker */
	USART2_OutChar(0x7E);
	USART2_OutChar(0x03);
	USART2_OutChar(0x06);
	USART2_OutChar(str1[6]);
	USART2_OutChar(0xEF);
	
	
}


		
