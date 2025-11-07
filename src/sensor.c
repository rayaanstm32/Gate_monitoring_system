#include "../inc/STM32F401RBT6.h"
#include "../inc/sensor.h"

void SENSOR_CONFIG(void)
{
  RCC_AHB1ENR |= (0x1<<2);	// Enable clock signal for GPIOC (Port C)
  RCC_APB2ENR |= (0X1<<14);//enable clk for syscnfg
	RCC_AHB1ENR |= (0X03<<0);//ENABLE CLK FOR PORT  A B
// Function to configure the switch (button) on GPIOC Pin 13
//  GPIOB_MODER |=(0X01<<26);//TO CONFIG RED LED AS OUTPUT
//  GPIOB_MODER |=(0X01<<28);//TO CONFIG green LED AS OUTPUT
//	GPIOC_PUPDR &= (0x00<<2); // Clear bits for Pin  (PC1) to configure its pull-up/pull-down resistor
    GPIOA_PUPDR |= (0x01<<0); // load 01 in  20-21 to config (PC10) to have a pull-up resistor
	  GPIOC_PUPDR |= (0x01<<26); // load 01 in  20-21 to config (PC10) to have a pull-up resistor
	  
	  
    SYSCFG_EXTICR1|= (0x00);// load 0010 in   to GPIOA (PA0)
    EXTI_FTSR  |= (0x01);// Enable falling edge trigger for EXTI Line 13
    EXTI_IMR   |= (0x01);// Unmask EXTI Line 13 (enable interrupt for EXTI Line 13)
    NVIC_ISER0 |= (0x01<<6); // Enable IRQ for EXTI Line 1 in NVIC (interrupt controller)
    
//  GPIOC_PUPDR |= (0x01<<26); // load 01 in  20-21 to config (PC10) to have a pull-up resistor
	  
    SYSCFG_EXTICR4|= (0x01<<5);// load 0010 in   to GPIOC (PC13)
    EXTI_RTSR  |= (0x01<<13);// Enable rising edge trigger for EXTI Line 13
    EXTI_IMR   |= (0x01<<13);// Unmask EXTI Line 13 (enable interrupt for EXTI Line 13)
    NVIC_ISER1 |= (0x01<<8); // Enable IRQ for EXTI Line 1 in NVIC (interrupt controller)
}