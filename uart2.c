#include "../inc/STM32F401RBT6.h"
#include "../inc/SYSTICK_TIMER.h"
#include "../inc/mystrstr.h"
#include "uart2.h"


char USART2_RX_BUFF[1000];
char str[100];
		



void USART2_INIT() 
{
    // Enable clock for GPIO Port A (bit 0 in RCC_AHB1ENR)
    RCC_AHB1ENR |= (0x1 << 0); 
    // Enable clock for USART2 (bit 17 in RCC_APB1ENR)
    RCC_APB1ENR |= (0x1 << 17); 
    // Set PA2 to Alternate Function mode (10) for USART2_TX
    GPIOA_MODER |= (0x2 << 4); 
    // Set PA3 to Alternate Function mode (10) for USART2_RX
    GPIOA_MODER |= (0x2 << 6); 
    // Set Alternate Function 7 (AF7) for PA2 (USART2_TX)
    GPIOA_AFRL  |= (0x7 << 8);  
    // Set Alternate Function 7 (AF7) for PA3 (USART2_RX)
    GPIOA_AFRL  |= (0x7 << 12); 
    // Set Baud rate register to 0x683 (Assumes 16 MHz clock for 9600 baud rate)
    USART2_BRR = 0x683;         
    // Enable USART2 (UE: bit 13)
    USART2_CR1 |= (0x1 << 13);  
    // Enable Receiver (RE: bit 2)
    USART2_CR1 |= (0x1 << 2);   
    // Enable Transmitter (TE: bit 3)
    USART2_CR1 |= (0x1 << 3);   

    // (Optional) Enable TXE (Transmit Data Register Empty) and RXNE (Read Data Register Not Empty) interrupts
    // USART2_CR1 |= (0x5 << 5);  

    // (Optional) Enable USART2 interrupt in NVIC (USART2 is IRQ#38, which maps to bit 6 in ISER1)
    // NVIC_ISER1 |= (0x1 << 6);  
}



void USART2_OutChar(unsigned char data)
{
	while(!(USART2_SR & (0X1<<7)))
     {
      ;
     }
		USART2_DR = data;
}

void USART2_Outstr( char str[])
{
	int i=0;
	while(str[i]!='\0')
	{
  	USART2_OutChar(str[i]);
	i++;
	}
}
	




char usart_inchar()
{ 
	int i=0;
while((!(USART2_SR&(0X01<<5)))&&(i<1000))
	{
		i++;
	}
	return(USART2_DR&0XFF);
	
}
	

