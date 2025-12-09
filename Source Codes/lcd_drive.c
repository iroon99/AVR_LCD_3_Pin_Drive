#include <stdio.h>
#include <mega32.h>
#include <delay.h>
#include "lcd_drive.h" 

#define EN 8
#define RS 9
#define MODE_INIT 0x38
#define DISPLY_CURSOR_INIT 0x0C
#define CLEAR_COMMAND 0x01
#define CURSOR_RIGHT 0x14
#define CURSOR_1ST 0x80
#define CURSOR_2ND 0xC0

void shcp_clk(void)
{
    port |= (1 << sh_cp);
    port &= (0 << sh_cp); 
}

void stcp_clk(void)
{
    port |= (1 << st_cp);
    port &= (0 << st_cp);
}

// This function make 10 bit data (or command) from reversed input_char and RS Value 0
int make_data(unsigned char input_char, int rs_value, int en_value)
{
    // Control and output variable
    int i, data = 0; 
    
    // Extract and reverse bits
    for (i = 0; i < 8; i++)
        // We should reverse the input_char so we shift (7 - i) times to left
        data |= ((input_char >> i) & 1) << (7 - i); 
    
    // Add RS and EN Values
    data |= (rs_value << RS) | (en_value << EN);
    return data;
}

void send_shift(int input)
{
    // For loops control variable
    int i;
    
    // Bit value with index i
    int bit_value;
    
    // Send 10 bit command
    for (i = 0; i < 10; i++)
    {
        // Extract bit with the index of i    
        bit_value = (input >> i) & 1;
        
        // Set ds_value to zero           
        port &= ~(1 << ds);
        
        // Set ds_value to bit_value
        port |= (bit_value << ds);
        
        // Send bit value on shift_reg 
        shcp_clk();
    }
    
    // Send data to suitable place
    for (i = 0; i < 6; i++)
        shcp_clk(); 
      
    // Send to LCD 
    stcp_clk();
}

// This function sends command with reversed input char and mentioned EN and RS
void lcd_command(unsigned char input_command)
{
    // Make command with EN 1
    int command = make_data(input_command, 0, 1);
    
    // Send command to shift reg 
    send_shift(command);
    
    // Make command with EN 0
    command = make_data(input_command, 0, 0);
    
    // Send command to shift reg 
    send_shift(command);
}

void lcd_init(void)
{
    // Set the direction of output port
    ddr |= (1 << sh_cp) | (1 << ds) | (1 << st_cp); 
    
    // Set the initial output to zero 
    port &= ~((1 << sh_cp) | (1 << ds) | (1 << st_cp)); 
    
    // 2 lines, 5×8 matrix, 8-bit mode
    lcd_command(MODE_INIT);     
    
    // Display on, cursor off
    lcd_command(DISPLY_CURSOR_INIT);
}

void lcd_clear(void)
{
    // Clear the display screen
    lcd_command(CLEAR_COMMAND);   
}

void lcd_gotoxy(int x, int y)
{
    int i;
    if (y == 0)
    {
        lcd_command(CURSOR_1ST);
        for (i = 0; i < x; i++)
            lcd_command(CURSOR_RIGHT);
    }
    else if (y == 1)
    {
        lcd_command(CURSOR_2ND);
        for (i = 0; i < x; i++)
            lcd_command(CURSOR_RIGHT);
    }
}

void lcd_putchar(unsigned char input_char)
{
    // Make command with EN 1
    int data = make_data(input_char, 1, 1);
    
    // Send command to shift reg 
    send_shift(data);
    
    // Make command with EN 0
    data = make_data(input_char, 1, 0);
    
    // Send command to shift reg 
    send_shift(data);
}

void lcd_puts(unsigned char* str)
{
    // Loop Control Variable
    int i = 0;
    
    // Send chars to lcd with a loop on lcd_putchar()
    while (*(str + i) != '\0')
    {
        lcd_putchar(*(str + i));
        i ++;
    }
}
