int BCD_DECIMAL(unsigned int bcd)
{
	return (((bcd >> 4) *10) + (bcd &0x0f));
	
}
int DECIMAL_BCD(unsigned int decimal)
{
	return ((decimal/10<<4) |(decimal %10));	
}
