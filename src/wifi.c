#include "../inc/STM32F401RBT6.h"
#include "../inc/SYSTICK_TIMER.h"
#include "../inc/mystrstr.h"
int r;
int wifi_ok_Response(void);
char USART6_RX_BUFF[1000];
char str[100];
extern int celsious;
		



void USART6_INIT()
{
RCC_AHB1ENR |= (0X1<<2);//enable clock for port A
RCC_APB2ENR |= (0X1<<5);//enable clock for usart6
GPIOC_MODER |= (0x2<<12);
GPIOC_MODER |= (0x2<<14);
//GPIOC_AFRL  |= (0X8<<24);
//GPIOC_AFRL  |= (0X8<<28);
GPIOC_AFRL |= 0X88000000;
USART6_BRR =(0X8B);	
USART6_CR1 |=(0X1<<13);  //ENABLE UE
USART6_CR1 |=(0X1<<2);   //RX ENABLE
USART6_CR1 |=(0X1<<3);   //TX ENABLE
}



void USART6_OutChar(unsigned char data)
{
	while(!(USART6_SR & (0X1<<7)))
     {
      ;
     }
		USART6_DR = data;
}

void USART6_Outstr( char str[])
{
	int i=0;
	while(str[i]!='\0')
	{
  	USART6_OutChar(str[i]);
	i++;
	}
}
	




char usart_inchar()
{ 
	int i=0;
while((!(USART6_SR&(0X01<<5)))&&(i<1000))
	{
		i++;
	}
	return(USART6_DR&0XFF);
	
}
	

int wifi_ok_Response1()
{
	int i=0;
	char sub[]="STATUS:5";
	char USART6_RX_BUFF[100];
	int j=0;
	while(i<100)
	{
	USART6_RX_BUFF[i]= usart_inchar();
	i++;
	}
	if (mystrstr(USART6_RX_BUFF,sub))
	{
		return 0;
	}
	else
	{
		return 1;
	}
}


void wifi_init()
	{
		
	USART6_Outstr("AT\r\n");
  KM_Delay_IT(2000);
	USART6_Outstr("AT+RST\r\n");
		KM_Delay_IT(5000);

  USART6_Outstr("AT+CWMODE=3\r\n");
		KM_Delay_IT(2000);

	USART6_Outstr("AT+CWJAP?\r\n");
KM_Delay_IT(2000);
 USART6_Outstr("AT+CWJAP=\"DRKO\",\"00000000\"\r\n");
		
KM_Delay_IT(10000);
 
	USART6_Outstr("AT+CIPMUX=0\r\n");
    KM_Delay_IT(2000);
    USART6_Outstr("AT+CIPMODE=0\r\n");
		KM_Delay_IT(2000);

	USART6_Outstr("AT+CIPSTATUS\r\n");
   KM_Delay_IT(2000);
}

//	
// void TCP_CONNECT(void)
// {
//	 char fetch[50];
//	 	USART6_Outstr("AT+CIPSTART=\"TCP\",\"142.93.218.33\",80\r\n");
//    KM_Delay_IT (2000);
//	  USART6_Outstr("AT+CIPSEND=43\r\n");
//	  KM_Delay_IT (2000);
//	  sprintf(fetch,"GET /page.php?temp=%d&hum=45&dev=18\r\n\r\n",celsious);
//	  USART6_Outstr(fetch);
//		
//		
// }