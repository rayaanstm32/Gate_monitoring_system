void	KM_LCD_Init(void);
void KM_LCD_Write_Str(unsigned char str[]);
void KM_LCD_Write_Str1(char str[]);
void write_high_nibble( unsigned char data);
void write_low_nibble( unsigned char data);
void KM_LCD_Write_Cmd( unsigned char data);
void KM_LCD_Write_data( unsigned char data);
void i_to_a(int data ,char str[]);
void itoa(int data,unsigned char str[]);
 