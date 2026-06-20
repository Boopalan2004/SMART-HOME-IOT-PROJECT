#include<lpc21xx.h>
#include"uart.h"
#include"lcd.h"

#define LED1 1<<14
#define LED2 1<<15
#define LED3 1<<16
#define LED4 1<<17

int main()
{
	unsigned char rxbyte;
	IODIR0=LED1 | LED2 | LED3 | LED4;
	IOSET0=LED1 | LED2 | LED3 | LED4;
	UART_CONFIG();
	LCD_INIT();

	LCD_COMMAND(0x80);
	LCD_STR("--V25CE5B1--");
	LCD_COMMAND(0xC0);
	LCD_STR("BOOPALAN");
	delay_ms(1500);
	LCD_COMMAND(0x01);

	LCD_COMMAND(0x80);
	LCD_STR(" SMART HOME ");
	LCD_COMMAND(0XC4);
	LCD_STR(" LINK DEVICE ");
	delay_ms(1500);
	LCD_COMMAND(0x01);
	LCD_COMMAND(0x80);
	LCD_STR("LIGHT 1 :");
    LCD_COMMAND(0xC0);
	LCD_STR("LIGHT 2 :");
	LCD_COMMAND(0x94);
	LCD_STR("LIGHT 3 :");
	LCD_COMMAND(0xD4);
	LCD_STR("LIGHT 4 :");

	while(1)
	{
		rxbyte=UART_RX();
		if(rxbyte=='L')
		{
			IOCLR0=LED1;
            LCD_COMMAND(0x8A);
			LCD_STR("ON  ");
			             
		}
		else if(rxbyte=='l')
		{
			 IOSET0=LED1;
			 LCD_COMMAND(0x8A);
			LCD_STR("OFF");
		}
        else if(rxbyte=='I')
		{
			 IOCLR0=LED2;
			 LCD_COMMAND(0xCA);
			LCD_STR("ON  ");
		}
        else if(rxbyte=='i')
		{
			 IOSET0=LED2;
			 LCD_COMMAND(0xCA);
			 LCD_STR("OFF");
		}
		else if(rxbyte=='G')
		{
			 IOCLR0=LED3;
			 LCD_COMMAND(0x9E);
			 LCD_STR("ON  ");
		}
        else if(rxbyte=='g')
		{
			 IOSET0=LED3;
			 LCD_COMMAND(0x9E);
			 LCD_STR("OFF");
		}
		else if(rxbyte=='H')
		{
			 IOCLR0=LED4;
			 LCD_COMMAND(0xDE);
			 LCD_STR("ON  ");
		}
        else if(rxbyte=='h')
		{
			 IOSET0=LED4;
			 LCD_COMMAND(0xDE);
			 LCD_STR("OFF");
		}
	}
	
}
