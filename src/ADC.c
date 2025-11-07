
#include "../inc/adc.h"
#include "../inc/SYSTICK_TIMER.h"

int celsious; 
void ADC_INIT()
{
	RCC_AHB1ENR |= (0X1<<2);
	GPIOC_MODER |=(0XF);
	RCC_APB2ENR |= (0X1<<8);
  NVIC_ISER0 |= (0x1<<18);


	ADC_SQR3 |= (0Xffffffe0);
	ADC_SQR3 |= (0X0000000A);//ENABLE CHANNEL 10 FOR TEMP & CHANNEL 11 FOR POTENT
	
	ADC_CR1  |=(0X1<<8);    //ENABLE SCAN MODE
	ADC_CR2  |=(0X1<<10);   //ENABLE EOCS (End of conversion selection)
	ADC_CR1  |= 0x01<<5;     //eocie
	ADC_SQR1 |=(0X1<<20);   //ENABLE LENGTH FOR 2 CONVERSIONS (0001)
	ADC_CR2  |= (0X01<<0);  //ADC ON
}
void ADC_Read(void)
{
	ADC_CR2 |= (0X1<<30);	
}

	void ADC_IRQHandler(void)
	{
		celsious = ADC_DR;
		celsious=(celsious*330)/4096;
	}