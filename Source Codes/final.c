#include <mega32.h>
#include <delay.h>
#include <stdio.h>
#include "lcd_drive.h"

unsigned char str[16] = "Hello";
int num = 0;

void main(void)
{
    //Init
    lcd_init();
    
    while (1)
    {
        sprintf(str,"Number=%d",num);  
        lcd_gotoxy(0, 0);
        lcd_puts(str);
        delay_ms(500);
        num ++;
    }            
}