 
// kpm.c
// Header files required for 4x4 Keypad interfacing
#include <LPC214x.h>       // LPC214x microcontroller register definitions
#include "types.h"         // User-defined data types such as u8 and u32
#include "defines.h"       // General project macros
#include "kpm_defines.h"   // Keypad row and column pin definitions
#include "lcd.h"           // LCD function declarations
#include "lcd_defines.h"   // LCD command and position definitions


/*
    Lookup table containing numerical values for keypad keys

u8 kpmLUT[4][4]=
{
    {0,1,2,3},
    {4,5,6,7},
    {8,9,10,11},
    {12,13,14,15}
};
*/


// 4x4 Keypad Lookup Table
// Stores the actual character corresponding to each keypad position
u8 kpmLUT[4][4]=
{
    {'7','8','9','/'},
    {'4','5','6','X'},
    {'1','2','3','-'},
    {'C','0','=','+'}
};


// Function to initialize the keypad
void InitKPM(void)
{
    // Ground all row lines by configuring them as outputs
    WRITENIBBLE(IODIR1,ROW0,15);

    // All column lines are configured as input and remain high
    // Default any input & high
}


// Function to check whether any key is pressed
u8 ColScan(void)
{
    u8 t;

    // Read all four column pins
    // If the read value is less than 15, at least one column is LOW
    // Return 0 if any key is pressed, otherwise return 1
    t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;

    return t;
}


// Function to identify the row in which the key is pressed
u8 RowCheck(void)
{
    u8 r;

    // Scan all four rows one by one
    for(r=0;r<4;r++)
    {
        // Ground one row at a time
        // Keep the remaining rows HIGH
        WRITENIBBLE(IOPIN1,ROW0,~(1<<r));

        // Check whether any key is pressed in the selected row
        if(!ColScan())
            break;
    }

    // Re-initialize all rows as ground
    WRITENIBBLE(IOPIN1,ROW0,0);

    // Return the detected row number
    return r;
}


// Function to identify the column in which the key is pressed
u8 ColCheck(void)
{
    u8 c;

    // Scan all four column pins one by one
    for(c=0;c<4;c++)
    {
        // Check whether the current column pin is LOW
        // LOW indicates that the pressed key belongs to this column
        if(READBIT(IOPIN1,COL0+c)==0)
            break;
    }

    // Return the detected column number
    return c;
}


// Function to scan the keypad and identify the pressed key
u8 KeyScan(void)
{
    u8 r,c,keyV;

    // Wait until any key is pressed
    // ColScan returns 1 when no key is pressed
    while(ColScan());

    // Identify the row in which the key was pressed
    r=RowCheck();

    // Identify the column in which the key was pressed
    c=ColCheck();

    // Extract the corresponding character from the lookup table
    keyV=kpmLUT[r][c];

    // Return the pressed key character
    return keyV;
}


// Function to read a maximum of two digits from the keypad
// Displays the entered number on the LCD
u32 ReadNum(void)
{
    u32 keyV,sum=0,count=0;

    while(1)
    {
        // Scan the keypad and get the pressed key
        keyV=KeyScan();

        // Check whether the pressed key is a digit (0-9)
        // Allow a maximum of two digits
        if((keyV>='0') && (keyV<='9') && count<2)
        {
            // Convert the character into a number and append it
            // Example: sum = 1, key = 2 --> sum = 12
            sum=(sum*10)+(keyV-'0');

            // Move LCD cursor to the beginning of the second line
            CmdLCD(GOTO_LINE2_POS0);

            // Increment the digit count
            count++;

            // Display the entered number on the LCD
            U32LCD(sum);

            // Wait until the pressed key is released
            while(ColScan()==0);
        }

        // Check whether the CLEAR key (C) is pressed
        else if(keyV=='C')
        {
            // Remove the last digit from the entered number
            sum=sum/10;

            // Decrease the digit count
            count--;

            // Move LCD cursor to the position of the removed digit
            CmdLCD(GOTO_LINE2_POS0+count);

            // Clear the last displayed character
            CharLCD(' ');

            // Wait until the key is released
            while(ColScan()==0);
        }

        // Check whether the ENTER key (=) is pressed
        else if(keyV=='=')
        {
            // Return the final entered number
            return sum;
        }
    }
}


// Function to read a maximum of four digits from the keypad
// Displays entered digits as '*' for password entry
void ReadNum2(u32 *num,u8 *lastKey)
{
    u32 count=0;

    // Initialize the number to zero
    *num=0;

    while(1)
    {
        // Scan the keypad and store the pressed key
        *lastKey=KeyScan();

        // Check whether the pressed key is a digit (0-9)
        // Allow a maximum of four digits
        if((*lastKey>='0') && (*lastKey<='9') && count<4)
        {
            // Convert the character into a number and append it
            *num=(*num * 10)+(*lastKey-'0');

            // Move LCD cursor to the current digit position
            // Increment count after using its current value
            CmdLCD(GOTO_LINE2_POS0+count++);

            // Display '*' instead of the actual digit
            // Used for hiding password digits
            CharLCD('*');

            // Wait until the pressed key is released
            while(ColScan()==0);
        }

        // Check whether the CLEAR key (C) is pressed
        else if(*lastKey=='C')
        {
            // Remove the last entered digit
            *num=*num/10;

            // Decrease the digit count
            count--;

            // Move LCD cursor to the removed digit position
            CmdLCD(GOTO_LINE2_POS0+count);

            // Clear the last displayed character
            CharLCD(' ');

            // Wait until the pressed key is released
            while(ColScan()==0);
        }

        // Check whether the ENTER key (=) is pressed
        else if(*lastKey=='=')
        {
            // Wait until the ENTER key is released
            while(ColScan()==0);

            // If count==4, the password contains four digits
            //if(count==4)

            // Exit the loop after ENTER is pressed
            break;
        }

        // If any other key is pressed
        else
        {
            // Wait until the pressed key is released
            while(ColScan()==0);
        }
    }
}
