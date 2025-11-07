#include "../inc/SYSTICK_TIMER.h"

// Write upper nibble of data to LCD
void write_high_nibble(unsigned char data)
{
    data = data >> 4;               // Shift upper nibble to lower nibble position
    GPIOB_ODR &= ~(0xF);            // Clear lower 4 bits (D0-D3)
    GPIOB_ODR |= data;              // Set new nibble
    GPIOB_ODR |= (1 << 8);          // Set EN = 1 (enable pulse)
    KM_Delay_IT(1);                 // Small delay for LCD to latch
    GPIOB_ODR &= ~(1 << 8);         // Set EN = 0
}

// Write lower nibble of data to LCD
void write_low_nibble(unsigned char data)
{
    GPIOB_ODR &= ~(0xF);            // Clear lower 4 bits
    GPIOB_ODR |= data;              // Set new nibble
    GPIOB_ODR |= (1 << 8);          // Enable pulse
    KM_Delay_IT(1);                 // Wait for LCD to latch
    GPIOB_ODR &= ~(1 << 8);         // Disable EN
}

// Send a command byte to LCD (RS = 0)
void KM_LCD_Write_Cmd(unsigned char data)
{
    GPIOB_ODR &= ~(1 << 4);         // RS = 0 (command mode)
    write_high_nibble(data);        // Send high nibble
    write_low_nibble(data);         // Send low nibble
}

// Initialize LCD in 4-bit mode
void KM_LCD_Init()
{
    RCC_AHB1ENR |= (1 << 1);        // Enable clock for GPIOB

    // Configure PB0–PB3, PB4 (RS), PB8 (EN), PB5 as output (MODER = 01)
    GPIOB_MODER &= 0x00000000;
    GPIOB_MODER |= (1 << 0);        // PB0
    GPIOB_MODER |= (1 << 2);        // PB1
    GPIOB_MODER |= (1 << 4);        // PB2
    GPIOB_MODER |= (1 << 6);        // PB3
    GPIOB_MODER |= (1 << 8);        // PB4 (RS)
    GPIOB_MODER |= (1 << 10);       // PB5 (extra if needed)
    GPIOB_MODER |= (1 << 16);       // PB8 (EN)

    KM_Delay_IT(20);                // Wait after power-up
    KM_LCD_Write_Cmd(0x33);         // Initialization sequence
    KM_Delay_IT(10);
    KM_LCD_Write_Cmd(0x32);         // Set to 4-bit mode
    KM_LCD_Write_Cmd(0x0C);         // Display ON, cursor OFF
    KM_LCD_Write_Cmd(0x01);         // Clear display
}

// Write a data byte to LCD (RS = 1)
void KM_LCD_Write_data(unsigned char data)
{
    GPIOB_ODR |= (1 << 4);          // RS = 1 (data mode)
    write_high_nibble(data);
    write_low_nibble(data);
}

// Write a null-terminated string to LCD
void KM_LCD_Write_Str(unsigned char str[])
{
    int i = 0;
    while (str[i])
    {
        KM_LCD_Write_data(str[i]);
        i++;
    }
}

// Same as KM_LCD_Write_Str but with `char` array input
void KM_LCD_Write_Str1(char str[])
{
    int i = 0;
    while (str[i])
    {
        KM_LCD_Write_data(str[i]);
        i++;
    }
}

// Convert integer to ASCII string (manual implementation)
void i_to_a(int data, char str[])
{
    int r, k, j, i = 0;
    int arr[15];                    // Temporary array to hold digits in reverse

    while (data)                    // Extract digits
    {
        r = data % 10;
        arr[i] = r;
        data = data / 10;
        i++;
    }

    i = i - 1;                      // Convert to string in correct order
    for (k = 0, j = i; j >= 0; j--, k++)
    {
        str[k] = arr[j] + '0';
    }
}

// Convert 0–99 integer to 2-digit ASCII string (e.g., 05, 42)
void itoa(int data, unsigned char str[])
{
    if (data == 0)
    {
        str[0] = '0';
        str[1] = '0';
        str[2] = 0;
    }
    else if (data < 10)
    {
        str[0] = '0';              // Add leading 0
        str[1] = data + 48;
        str[2] = 0;
    }
    else
    {
        str[0] = (data / 10) + 48;
        str[1] = (data % 10) + 48;
        str[2] = 0;
    }
}
