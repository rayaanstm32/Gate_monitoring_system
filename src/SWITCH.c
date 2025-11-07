#include  "../inc/SWITCH.h"
#include "../inc/STM32F401RBT6.h"
 

// Function to initialize the RED LED by enabling the required clocks
void SW_CONFIG(void)
{
  RCC_AHB1ENR |= (0x1<<2);	// Enable clock signal for GPIOC (Port C)
  RCC_APB2ENR    |= (0X1<<14);//enable clk for syscnfg
    



// Function to configure the switch (button) on GPIOC Pin 13

  //  GPIOC_PUPDR &= (0x0000<<16); // Clear bits for Pin  (PC8)& (PC9) to configure its pull-up/pull-down resistors
    GPIOC_PUPDR |= (0x05<<16); // load 0101 in  19-19=8-17-16 to config (PC8)& (PC9) to have a pull-up resistor
	  //GPIOC_PUPDR &= (0x00<<20); // Clear bits for Pin  (PC8)& (PC9) to configure its pull-up/pull-down resistors
    GPIOC_PUPDR |= (0x01<<20); // load 0101 in  19-19=8-17-16 to config (PC8)& (PC9) to have a pull-up resistor
  //  SYSCFG_EXTICR3 |= (0x00000200);    // Map EXTI Line 13 to GPIOC (PC13)
    SYSCFG_EXTICR3 |= (0x1<<1);    // Map EXTI Line 13 to GPIOC (PC13)
	  SYSCFG_EXTICR3 |= (0x01<<5);    // Map EXTI Line 13 to GPIOC (PC13)
	  SYSCFG_EXTICR3 |= (0x01<<9);    // Map EXTI Line 13 to GPIOC (PC13)
    EXTI_FTSR  |= (0x1<<10);        // Enable falling edge trigger for EXTI Line 13
    EXTI_IMR   |= (0x1<<10);        // Unmask EXTI Line 13 (enable interrupt for EXTI Line 13)
    NVIC_ISER1 |= (0x01<<8);         // Enable IRQ for EXTI Line 10 in NVIC (interrupt controller)
    EXTI_FTSR  |= (0x3<<8);        // Enable falling edge trigger for EXTI Line 13
    EXTI_IMR   |= (0x3<<8);        // Unmask EXTI Line 13 (enable interrupt for EXTI Line 13)
    NVIC_ISER0 |= (0x01<<23);        // Enable IRQ for EXTI Line 8 & 9 in NVIC (interrupt controller)

}


