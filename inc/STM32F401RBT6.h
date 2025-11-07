/*

FileName:
Description:Contains Board   
PHYSICAL ADDRESS OF REGISTER =BASE ADDRESS + OFFSET ADDRESS
*/
 
 
/*
-----------------------------------------------------------BASE ADDRESS--------------------------------------------------------------------*/
	 
 
//BASE ADDRESSES OF BUSES
#define AHB1_BASEADD 0x40020000
#define AHB2_BASEADD 0x50000000
#define APB1_BASEADD 0x40000000
#define APB2_BASEADD 0x40010000



//BASE ADDRESSES OF GPIOS
#define GPIOA_BASEADD 0x40020000
#define GPIOB_BASEADD 0x40020400
#define GPIOC_BASEADD 0x40020800
#define GPIOH_BASEADD 0x40021c00

//BASE ADDRESSES OF RCC
#define RCC_BASEADD 0x40023800

//SYSTICK TIMER






//ADC BASE ADDRESSES

#define ADC_BASEADD 0x40012000

//UART BASE ADDRESSES
#define USART2_BASEADD 0x40004400 
#define USART1_BASEADD 0x40011000 
#define USART6_BASEADD 0x40011400 


//I2C BASE ADDRESSES
#define I2C1_BASEADD 0x40005400
#define I2C2_BASEADD 0x40005800
#define I2C3_BASEADD 0x40005C00


//SPI BASE ADDRESSES
#define SPI1_BASEADD   0x40013000
#define SPI2_BASEADD   0x40003800
#define SPI3_BASEADD   0x40003C00 
#define SPI4_BASEADD   0x40013400 




/*------------------------------------------------------------PHYSICAL ADDRESS-------------------------------------------------------------*/


//RCC PHYSICAL ADDRESS
#define RCC_AHB1ENR *(int *)(RCC_BASEADD + 0x30)  //OFFSET IS 0X30
#define RCC_AHB2ENR *(int *)(RCC_BASEADD + 0x34)  //OFFSET IS 0X34
#define RCC_APB1ENR *(int *)(RCC_BASEADD + 0x40)  //OFFSET IS 0X40
#define RCC_APB2ENR *(int *)(RCC_BASEADD + 0x44)  //OFFSET IS 0X44
	
//GPIOA PHYSICAL ADDRESSES

#define GPIOA_MODER      *(int *)(GPIOA_BASEADD + 0x00)    //OFFSET IS 0X00	
#define GPIOA_OTYPER     *(int *)(GPIOA_BASEADD + 0x04     //OFFSET IS 0X04	
#define GPIOA_OSPEEDR    *(int *)(GPIOA_BASEADD + 0x08)	   //OFFSET IS 0X08	
#define GPIOA_PUPDR      *(int *)(GPIOA_BASEADD + 0x0c)    //OFFSET IS 0X0c	
#define GPIOA_IDR        *(int *)(GPIOA_BASEADD + 0x10)    //OFFSET IS 0X10	
#define GPIOA_ODR        *(int *)(GPIOA_BASEADD + 0x14)    //OFFSET IS 0X14	
#define GPIOA_BSSR       *(int *)(GPIOA_BASEADD + 0x18)    //OFFSET IS 0X18	
#define GPIOA_LCKR       *(int *)(GPIOA_BASEADD + 0x1c)	   //OFFSET IS 0X1c	
#define GPIOA_AFRL       *(int *)(GPIOA_BASEADD + 0x20)    //OFFSET IS 0X20	
#define GPIOA_AFRH       *(int *)(GPIOA_BASEADD + 0x24)    //OFFSET IS 0X24	


//GPIOB PHYSICAL ADDRESSES

#define GPIOB_MODER      *(int *)(GPIOB_BASEADD + 0x00)    //OFFSET IS 0X00	
#define GPIOB_OTYPER     *(int *)(GPIOB_BASEADD + 0x04)     //OFFSET IS 0X04	
#define GPIOB_OSPEEDR    *(int *)(GPIOB_BASEADD + 0x08)	   //OFFSET IS 0X08	
#define GPIOB_PUPDR      *(int *)(GPIOB_BASEADD + 0x0c)    //OFFSET IS 0X0c	
#define GPIOB_IDR        *(int *)(GPIOB_BASEADD + 0x10)    //OFFSET IS 0X10	
#define GPIOB_ODR        *(int *)(GPIOB_BASEADD + 0x14)    //OFFSET IS 0X14	
#define GPIOB_BSSR       *(int *)(GPIOB_BASEADD + 0x18)    //OFFSET IS 0X18	
#define GPIOB_LCKR       *(int *)(GPIOB_BASEADD + 0x1c)	   //OFFSET IS 0X1c	
#define GPIOB_AFRL       *(int *)(GPIOB_BASEADD + 0x20)    //OFFSET IS 0X20	
#define GPIOB_AFRH       *(int *)(GPIOB_BASEADD + 0x24)    //OFFSET IS 0X24	



//GPIOC PHYSICAL ADDRESSES

#define GPIOC_MODER      *(int *)(GPIOC_BASEADD + 0x00)    //OFFSET IS 0X00	
#define GPIOC_OTYPER     *(int *)(GPIOC_BASEADD + 0x04     //OFFSET IS 0X04	
#define GPIOC_OSPEEDR    *(int *)(GPIOC_BASEADD + 0x08)	   //OFFSET IS 0X08	
#define GPIOC_PUPDR      *(int *)(GPIOC_BASEADD + 0x0c)    //OFFSET IS 0X0c	
#define GPIOC_IDR        *(int *)(GPIOC_BASEADD + 0x10)    //OFFSET IS 0X10	
#define GPIOC_ODR        *(int *)(GPIOC_BASEADD + 0x14)    //OFFSET IS 0X14	
#define GPIOC_BSSR       *(int *)(GPIOC_BASEADD + 0x18)    //OFFSET IS 0X18	
#define GPIOC_LCKR       *(int *)(GPIOC_BASEADD + 0x1c)	   //OFFSET IS 0X1c	
#define GPIOC_AFRL       *(int *)(GPIOC_BASEADD + 0x20)    //OFFSET IS 0X20	
#define GPIOC_AFRH       *(int *)(GPIOC_BASEADD + 0x24)    //OFFSET IS 0X24	
//SYSCONFIG
#define SYSCFG_EXTICR3   *(int *)(0x40013800 + 0x10)    //OFFSET IS 0X10
#define SYSCFG_EXTICR1   *(int *)(0x40013800 + 0x08)    //OFFSET IS 0X10
#define SYSCFG_EXTICR2   *(int *)(0x40013800 + 0x0c)    //OFFSET IS 0X10
#define SYSCFG_EXTICR4   *(int *)(0x40013800 + 0x14)    //OFFSET IS 0X10
#define EXTI_FTSR        *(int *)(0x40013C00 + 0x0c)    //OFFSET IS 0X0C
#define EXTI_RTSR        *(int *)(0x40013C00 + 0x08)    //OFFSET IS 0X0C

#define EXTI_IMR         *(int *)(0x40013C00 + 0x00)    //OFFSET IS 0X00
#define NVIC_ISER1       *(int *)(0xE000E000 + 0x104)    //OFFSET IS 0X00
#define EXTI_PR          *(int *)(0x40013C00 + 0x14)    //OFFSET IS 0X00
#define NVIC_ISER0       *(int *)(0xE000E100)    //OFFSET IS 0X00
//SYSTICK_TIMER PHYSICAL ADDRESS
#define STK_CTRL  *(int *) (0XE000E010)
#define STK_LOAD  *(int *) (0XE000E014)
#define STK_VAL   *(int *) (0XE000E018)
#define STK_CALIB *(int *) (0XE000E010)
//ADC PHYSICAL ADDRESS
#define ADC_SR    *(int *) (ADC_BASEADD + 0X00)
#define ADC_CR1   *(int *) (ADC_BASEADD + 0X04)
#define ADC_CR2   *(int *) (ADC_BASEADD + 0X08)
#define ADC_SQR1  *(int *) (ADC_BASEADD + 0X2C)
#define ADC_SQR2  *(int *) (ADC_BASEADD + 0X30)
#define ADC_SQR3  *(int *) (ADC_BASEADD + 0X34)
#define ADC_DR    *(int *) (ADC_BASEADD + 0X4C)
//USART PHYSICAL ADDRESS
#define USART2_SR   *(int *) (USART2_BASEADD)
#define USART2_DR   *(int *) (USART2_BASEADD + 0X04)
#define USART2_BRR  *(int *) (USART2_BASEADD + 0X08)
#define USART2_CR1  *(int *) (USART2_BASEADD + 0X0C)
#define USART2_CR2  *(int *) (USART2_BASEADD + 0X10)
#define USART2_CR3  *(int *) (USART2_BASEADD + 0X14)
	
#define USART6_SR   *(int *) (USART6_BASEADD)
#define USART6_DR   *(int *) (USART6_BASEADD + 0X04)
#define USART6_BRR  *(int *) (USART6_BASEADD + 0X08)
#define USART6_CR1  *(int *) (USART6_BASEADD + 0X0C)
#define USART6_CR2  *(int *) (USART6_BASEADD + 0X10)
#define USART6_CR3  *(int *) (USART6_BASEADD + 0X14)
//SPI PHYSICAL ADDRESS
#define SPI1_CR1     *(int *) (SPI1_BASEADD + 0X00)
#define SPI1_CR2     *(int *) (SPI1_BASEADD + 0X04)
#define SPI1_SR      *(int *) (SPI1_BASEADD + 0X08)
#define SPI1_DR      *(int *) (SPI1_BASEADD + 0X0C)
#define SPI1_CRCPR   *(int *) (SPI1_BASEADD + 0X10)	
#define SPI1_RXCRCR  *(int *) (SPI1_BASEADD + 0X14)
#define SPI1_TXCRCR  *(int *) (SPI1_BASEADD + 0X18)
#define SPI1_I2SCFGR *(int *) (SPI1_BASEADD + 0X1C)
#define SPI1_I2SPR   *(int *) (SPI1_BASEADD + 0X20)
	
#define SPI2_CR1     *(int *) (SPI2_BASEADD + 0X00)
#define SPI2_CR2     *(int *) (SPI2_BASEADD + 0X04)
#define SPI2_SR      *(int *) (SPI2_BASEADD + 0X08)
#define SPI2_DR      *(int *) (SPI2_BASEADD + 0X0C)
#define SPI2_CRCPR   *(int *) (SPI2_BASEADD + 0X10)	
#define SPI2_RXCRCR  *(int *) (SPI2_BASEADD + 0X14)
#define SPI2_TXCRCR  *(int *) (SPI2_BASEADD + 0X18)
#define SPI2_I2SCFGR *(int *) (SPI2_BASEADD + 0X1C)
#define SPI2_I2SPR   *(int *) (SPI2_BASEADD + 0X20)
	

#define SPI3_CR1     *(int *) (SPI3_BASEADD + 0X00)
#define SPI3_CR2     *(int *) (SPI3_BASEADD + 0X04)
#define SPI3_SR      *(int *) (SPI3_BASEADD + 0X08)
#define SPI3_DR      *(int *) (SPI3_BASEADD + 0X0C)
#define SPI3_CRCPR   *(int *) (SPI3_BASEADD + 0X10)	
#define SPI3_RXCRCR  *(int *) (SPI3_BASEADD + 0X14)
#define SPI3_TXCRCR  *(int *) (SPI3_BASEADD + 0X18)
#define SPI3_I2SCFGR *(int *) (SPI3_BASEADD + 0X1C)
#define SPI3_I2SPR   *(int *) (SPI3_BASEADD + 0X20)
	

#define SPI4_CR1     *(int *) (SPI4_BASEADD + 0X00)
#define SPI4_CR2     *(int *) (SPI4_BASEADD + 0X04)
#define SPI4_SR      *(int *) (SPI4_BASEADD + 0X08)
#define SPI4_DR      *(int *) (SPI4_BASEADD + 0X0C)
#define SPI4_CRCPR   *(int *) (SPI4_BASEADD + 0X10)	
#define SPI4_RXCRCR  *(int *) (SPI4_BASEADD + 0X14)
#define SPI4_TXCRCR  *(int *) (SPI4_BASEADD + 0X18)
#define SPI4_I2SCFGR *(int *) (SPI4_BASEADD + 0X1C)
#define SPI4_I2SPR   *(int *) (SPI4_BASEADD + 0X20)
	
//I2C1 PHYSICAL ADDRESS
#define I2C1_CR1     *(int *) (I2C1_BASEADD + 0X00) 
#define I2C1_CR2     *(int *) (I2C1_BASEADD + 0X04) 
#define I2C1_OAR1    *(int *) (I2C1_BASEADD + 0X08) 
#define I2C1_OAR2    *(int *) (I2C1_BASEADD + 0X0C) 
#define I2C1_DR      *(int *) (I2C1_BASEADD + 0X10) 
#define I2C1_SR1     *(int *) (I2C1_BASEADD + 0X14)
#define I2C1_SR2     *(int *) (I2C1_BASEADD + 0X18) 
#define I2C1_CCR     *(int *) (I2C1_BASEADD + 0X1C) 
#define I2C1_TRISE   *(int *) (I2C1_BASEADD + 0X20) 
#define I2C1_FLTR    *(int *) (I2C1_BASEADD + 0X24)



//I2C2 PHYSICAL ADDRESS
#define I2C2_CR1     *(int *) (I2C2_BASEADD + 0X00) 
#define I2C2_CR2     *(int *) (I2C2_BASEADD + 0X04) 
#define I2C2_OAR1    *(int *) (I2C2_BASEADD + 0X08) 
#define I2C2_OAR2    *(int *) (I2C2_BASEADD + 0X0C) 
#define I2C2_DR      *(int *) (I2C2_BASEADD + 0X10)     
#define I2C2_SR1     *(int *) (I2C2_BASEADD + 0X14) 
#define I2C2_SR2     *(int *) (I2C2_BASEADD + 0X18)
#define I2C2_CCR     *(int *) (I2C2_BASEADD + 0X1C) 
#define I2C2_TRISE   *(int *) (I2C2_BASEADD + 0X20)
#define I2C2_FLTR    *(int *) (I2C2_BASEADD + 0X24)  


//I2C3 PHYSICAL ADDRESS
#define I2C3_CR1     *(int *) (I2C3_BASEADD + 0X00) 
#define I2C3_CR2     *(int *) (I2C3_BASEADD + 0X04) 
#define I2C3_OAR1    *(int *) (I2C3_BASEADD + 0X08) 
#define I2C3_OAR2    *(int *) (I2C3_BASEADD + 0X0C) 
#define I2C3_DR      *(int *) (I2C3_BASEADD + 0X10) 
#define I2C3_SR1     *(int *) (I2C3_BASEADD + 0X14) 
#define I2C3_SR2     *(int *) (I2C3_BASEADD + 0X18)
#define I2C3_CCR     *(int *) (I2C3_BASEADD + 0X1C) 
#define I2C3_TRISE   *(int *) (I2C3_BASEADD + 0X20) 
#define I2C3_FLTR    *(int *) (I2C3_BASEADD + 0X24)



	