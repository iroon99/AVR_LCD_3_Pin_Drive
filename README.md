# AVR-LCD-3-Pin-Drive
- This Repository Contains Source Codes to Drive LM016 16*2 LCD With 3 Pin of an AVR 8 Bit Micro Controller.

## Introduction
- In lots of our electronic projects we have to show something to the user. Projects are meaningless without inputs and outputs and LCDs are our gate to the out world and our tongue to talk with users.
- LM016 and its family are the most used LCDs in the electronic medium level projects.
- But driving such LCD has a significant problem. It occupies 7 Pin of our MCU in the most econamic drive mode that is 4 bit mode.
- To solve this problem we used our usefull friends. 74HC595 ICs always help us to drive lots of out puts with only three pin of out MCU.
- We read the LM016 [datasheet](./Documents/Vishay_LM016.pdf) and some articles [\[1\]](https://technobyte.org/lcd-interfacing-8051-8-bit-4-bit-8255/) in the internet to drive this LCD with least pin of usefull ATMEGA32 MCU.
- To read more about LCD drive in diffrent mode see [\[1\]](https://technobyte.org/lcd-interfacing-8051-8-bit-4-bit-8255/).

## 8 Bit Mode With 3 Pins
- We learnt 8 bit mode drive of LCD from [\[1\]](https://technobyte.org/lcd-interfacing-8051-8-bit-4-bit-8255/).
- Now we use two 74HC595 shift register to drive with 8 bit method and only 3 pins of ATMEGA32 usefull MCU with below circuit.

<div style="text-align: center;">
  <img src="./Documents/circuit.png" alt="3 Pin Drive of LM016 with ATMEGA32 and 74HC595">
</div>
<p align="center">3 Pin Drive of LM016 with ATMEGA32 and 74HC595</p>

- This project source codes generated and written in Code Vision familiar IDE for AVR 8 bit MCUs.
- All sources located at [Source Codes](./Source%20Codes) directory.
- But if you want to use this code in other compilers the 3 main source file are [Main Code](./Source%20Codes/final.c), [Header File](./Source%20Codes/lcd_drive.h) and [Library Source Code](././Source%20Codes/lcd_drive.c).

## Library Usage
- Out ports and pins could be configured in [Header File](./Source%20Codes/lcd_drive.h) for example you to use PORTA and PIN 2, 3 and 4 to control LCD. You can configure it in [Header File](./Source%20Codes/lcd_drive.h)
- This library is compatible with 4 bit built-in alcd.h library functions name. So could be directly use and include instead of it. The library functions are:
```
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
```
- Also this library can be develop. New commands and function could be added to it. 

## References
- [1] https://technobyte.org/lcd-interfacing-8051-8-bit-4-bit-8255
