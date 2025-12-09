#ifndef _LCD_DRIVE_H
#define _LCD_DRIVE_H

#define ddr DDRC
#define port PORTC
#define sh_cp 0
#define ds 1
#define st_cp 2

#pragma used+

void lcd_init(void);
// GPIO Configuration

void lcd_clear(void);
// Clear LCD

void lcd_gotoxy(int x, int y);
// Go to the mentioned location

void lcd_putchar(unsigned char input_char);
// Put input_char on the LCD

void lcd_puts(unsigned char *str);
// Put a fixed or variable string on LCD

#pragma used-

#endif