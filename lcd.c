
// lcd.c
// Source file for LCD interfacing with LPC214x microcontroller

#include <LPC214x.h>       // LPC214x microcontroller register definitions
#include "lcd_defines.h"   // LCD pin definitions and command macros
#include "defines.h"       // General-purpose macros
#include "types.h"         // User-defined data types such as u8, u32, s32
#include "delay.h"         // Delay function declarations


// Function to send an 8-bit byte to the LCD
void WriteLCD(u8 byte)
{
    // Select write operation by making RW pin LOW
    IOCLR0=1<<LCD_RW;

    // Place the given byte on LCD data pins D0 to D7
    WRITEBYTE(IOPIN0,LCD_DATA,byte);

    // Generate a HIGH-to-LOW pulse on Enable pin
    // LCD reads/latches the data during the enable pulse
    IOSET0=1<<LCD_EN;

    // Provide a small delay for LCD enable pulse
    delay_us(1);

    // Make Enable pin LOW to complete the write operation
    IOCLR0=1<<LCD_EN;

    // Wait for LCD to complete the operation
    delay_ms(2);
}


// Function to send a command instruction to the LCD
void CmdLCD(u8 cmd)
{
    // Select command register by making RS pin LOW
    IOCLR0=1<<LCD_RS;

    // Send the command byte to LCD
    WriteLCD(cmd);
}


// Function to initialize the LCD
void InitLCD(void)
{
    // Configure LCD connection pins as GPIO output pins

    // Configure LCD data pins D0-D7 as output
    //WRITEBYTE(IODIR0,LCD_DATA,0xFF);

    // Configure RS pin as output
    //SETBIT(IODIR0,LCD_RS);

    // Configure RW pin as output
    //SETBIT(IODIR0,LCD_RW);

    // Configure Enable pin as output
    //SETBIT(IODIR0,LCD_EN);

    // Configure all LCD data and control pins as output
    IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
            (1<<LCD_RW)|(1<<LCD_EN);

    // Provide power-on delay for LCD initialization
    delay_ms(15);

    // Send LCD initialization command
    CmdLCD(0x30);

    // Wait for LCD to process the command
    delay_ms(4);

    // Provide additional initialization delay
    delay_us(100);

    // Send initialization command again
    CmdLCD(0x30);

    // Provide delay
    delay_us(100);

    // Send initialization command for the third time
    CmdLCD(0x30);

    // Configure LCD in 8-bit mode with 2 display lines
    CmdLCD(MODE_8BIT_2LINE);

    // Turn ON display and turn OFF cursor
    CmdLCD(DSP_ON_CUR_OFF);

    // Clear all characters from LCD display
    CmdLCD(CLEAR_LCD);

    // Set cursor movement direction to right after writing data
    CmdLCD(SHIFT_CUR_RIGHT);
}


// Function to display a single character on LCD
void CharLCD(u8 asciiVal)
{
    // Select data register by making RS pin HIGH
    IOSET0=1<<LCD_RS;

    // Send the character to LCD
    WriteLCD(asciiVal);
}


// Function to display a string on LCD
void StrLCD(s8 *s)
{
    // Continue until the null character '\0' is encountered
    while(*s)

        // Display each character and move to the next character
        CharLCD(*s++);
}


// Function to display an unsigned 32-bit integer on LCD
void U32LCD(u32 n)
{
    // i is used as array index
    // a[] stores individual digits in reverse order
    s32 i=0;    u8 a[10];

    // Check whether the number is zero
    if(n==0)
    {
        // Display zero directly
        CharLCD('0');
    }
    else
    {
        // Extract individual digits from the number
        while(n>0)
        {
            // Extract last digit and convert it into ASCII
            // ASCII value of '0' is 48
            a[i++]=(n%10)+48;

            // Remove the last digit
            n/=10;
        }

        // Display digits in reverse array order
        // This prints the number in the correct order
        for(--i;i>=0;i--)
        {
            // Display each digit on LCD
            CharLCD(a[i]);
        }
    }
}


// Function to display a signed 32-bit integer on LCD
void S32LCD(s32 n)
{
    // Check whether the number is negative
    if(n<0)
    {
        // Display negative sign
        CharLCD('-');

        // Convert negative number into positive
        n=-n;
    }

    // Display the number using unsigned integer display function
    U32LCD(n);
}


// Function to display a floating-point number on LCD
// nDP specifies the number of digits after the decimal point
void F32LCD(f32 fn,u8 nDP)
{
    u32 n,i;

    // Check whether the floating-point number is negative
    if(fn<0.0)
    {
        // Display negative sign
        CharLCD('-');

        // Convert negative value into positive
        fn=-fn;
    }

    // Extract the integer part of the floating-point number
    n=fn;

    // Display the integer part
    U32LCD(n);

    // Display the decimal point
    CharLCD('.');

    // Extract and display the required decimal digits
    for(i=0;i<nDP;i++)
    {
        // Remove integer part and multiply fractional part by 10
        // This shifts the next decimal digit to the integer position
        fn=(fn-n) * 10;

        // Extract the next decimal digit
        n=fn;

        // Convert the digit into ASCII and display it
        CharLCD(n+48);
    }
}


// Function to create custom characters in LCD CGRAM
void BuildCGRAM(u8 *p,u8 nBytes)
{
    u32 i;

    // Set LCD address to the beginning of CGRAM
    // CGRAM stores user-defined/custom characters
    CmdLCD(GOTO_CGRAM_START);

    // Select write operation by making RW pin LOW
    IOCLR0=1<<LCD_RW;

    // Select data register by making RS pin HIGH
    IOSET0=1<<LCD_RS;

    // Write custom character pattern bytes into CGRAM
    for(i=0;i<nBytes;i++)
    {
        // Write each pattern byte through LCD data register
        WriteLCD(p[i]);
    }

    // Return LCD address to DDRAM
    // DDRAM stores characters displayed on the LCD
    CmdLCD(GOTO_LINE1_POS0);
}
