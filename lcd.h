#include<lpc21xx.h>

#define  LCD_D  0xf<<4
#define  RS     1<<8
#define  E      1<<9

void delay_ms(unsigned int ms)

{
	unsigned int i;
	for( ;ms>0;ms--)
	for(i=12000;i>0;i--);
}

void LCD_INIT(void);
void LCD_COMMAND(unsigned char );
void LCD_DATA(unsigned char );
void LCD_STR(unsigned char*);

void LCD_INIT(void)
{
	IODIR0|=LCD_D|RS|E;
	LCD_COMMAND(0x01);
	LCD_COMMAND(0x02);
	LCD_COMMAND(0x0c);
	LCD_COMMAND(0x28);
}

void LCD_COMMAND(unsigned char cmd)
{
	IOCLR0=LCD_D;
	IOSET0=(cmd&0xf0)<<0;
	IOCLR0=RS;
	IOSET0=E; 
	delay_ms(2);
	IOCLR0=E;
	
	IOCLR0=LCD_D;
	IOSET0=(cmd&0x0f)<<4;
	IOCLR0=RS;
	IOSET0=E; 
	delay_ms(2);
	IOCLR0=E;
}

void LCD_DATA(unsigned char dat)
{
	IOCLR0=LCD_D;
	IOSET0=(dat&0xf0)<<0;
	IOSET0=RS;
	IOSET0=E; 
	delay_ms(2);
	IOCLR0=E;

	IOCLR0=LCD_D;
	IOSET0=(dat&0x0f)<<4;
	IOSET0=RS;
	IOSET0=E; 
	delay_ms(2);
	IOCLR0=E;
}

void LCD_STR(unsigned char*s)
{
	while(*s)
	{
		LCD_DATA(*s++);
	}
}
