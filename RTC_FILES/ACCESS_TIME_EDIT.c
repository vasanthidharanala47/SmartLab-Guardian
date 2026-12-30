
#include <lpc214x.h>              // Includes LPC214x microcontroller register definitions.

//include LCD header files
#include "lcd.h"                  // LCD function declarations.
#include "lcd_defines.h"          // LCD command definitions.
#include "RTC_defines.h"          // RTC-related macros and definitions.
#include "types.h"                // User-defined data types.
#include "delay.h"                // Delay function declarations.
#include "kpm.h"                  // Keypad function declarations.
#include "ACCESS_EDIT.h"          // Access time editing function declarations.
#include "project_var_macros.h"   // Project-specific variable and pin macros.

//s8 week[][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};

/*
Initialize the Real-Time Clock (RTC)
This function disables the RTC, sets the prescaler values, 
and then enables the RTC.
*/

// Default equipment ON time: 09:00:00.
u32 ON_HOUR=9;    // Stores the ON time hour.
u32 ON_MIN=0;     // Stores the ON time minutes.
u32 ON_SEC=0;     // Stores the ON time seconds.

// Default equipment OFF time: 21:00:00.
u32 OFF_HOUR=21;  // Stores the OFF time hour.
u32 OFF_MIN=0;    // Stores the OFF time minutes.
u32 OFF_SEC=0;    // Stores the OFF time seconds.

// Displays the access time menu and allows the user to select ON time, OFF time or exit.
void ACCESS_EDIT_MENU(void)
{
    u8 key;  // Stores the key pressed by the user.

    ACCESS_MENU:  // Label used to return to the main access editing menu.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("1.ON-T  2.OFF-T");     // Displays ON time and OFF time options.
    CmdLCD(GOTO_LINE2_POS0);       // Moves the cursor to the second LCD line.
    StrLCD("3.EXIT MENU");         // Displays the exit option.

    while(1)                       // Continuously waits for keypad input.
    {
        key=KeyScan();             // Reads the pressed keypad key.
        delay_s(1);                // Adds a one-second delay.

        switch(key)                // Checks which key was pressed.
        {
            case '1':              // User selected ON time editing.
                    EDIT_ON_TIME();  // Opens the ON time editing menu.
                    goto ACCESS_MENU; // Returns to the access editing menu.

            case '2':              // User selected OFF time editing.
                    EDIT_OFF_TIME(); // Opens the OFF time editing menu.
                    goto ACCESS_MENU; // Returns to the access editing menu.

            case '3':              // User selected exit.
                    return;        // Returns to the calling function.

            default:               // Executes for any other key.
                    break;         // Exits the switch and continues the loop.
        }
    }
}

// Displays the ON time editing menu and allows the user to modify hour, minutes or seconds.
void EDIT_ON_TIME(void)
{
    u8 key;  // Stores the key pressed by the user.

    ON_MENU:  // Label used to return to the ON time editing menu.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("1.HOUR 2.MIN");        // Displays hour and minute editing options.
    CmdLCD(GOTO_LINE2_POS0);       // Moves the cursor to the second LCD line.
    StrLCD("3.SEC 4.EXIT");        // Displays seconds and exit options.

    while(1)                       // Continuously waits for keypad input.
    {
        key=KeyScan();             // Reads the pressed keypad key.
        delay_s(1);                // Adds a one-second delay.

        switch(key)                // Checks the selected option.
        {
            case '1':              // User selected hour editing.
                    SET_ON_TIME_HOUR(); // Calls the ON hour setting function.
                    goto ON_MENU;       // Returns to the ON time menu.

            case '2':              // User selected minutes editing.
                    SET_ON_TIME_MINUTES(); // Calls the ON minutes setting function.
                    goto ON_MENU;         // Returns to the ON time menu.

            case '3':              // User selected seconds editing.
                    SET_ON_TIME_SECONDS(); // Calls the ON seconds setting function.
                    goto ON_MENU;          // Returns to the ON time menu.

            case '4':              // User selected exit.
                    return;        // Returns to the access editing menu.

            default:               // Executes for any other key.
                    break;         // Exits the switch and continues the loop.
        }
    }
}

// Displays the OFF time editing menu and allows the user to modify hour, minutes or seconds.
void EDIT_OFF_TIME(void)
{
    u8 key;  // Stores the key pressed by the user.

    OFF_MENU:  // Label used to return to the OFF time editing menu.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("1.HOUR 2.MIN");        // Displays hour and minute editing options.
    CmdLCD(GOTO_LINE2_POS0);       // Moves the cursor to the second LCD line.
    StrLCD("3.SEC 4.EXIT");        // Displays seconds and exit options.

    while(1)                       // Continuously waits for keypad input.
    {
        key=KeyScan();             // Reads the pressed keypad key.
        delay_s(1);                // Adds a one-second delay.

        switch(key)                // Checks the selected option.
        {
            case '1':              // User selected hour editing.
                    SET_OFF_TIME_HOUR(); // Calls the OFF hour setting function.
                    goto OFF_MENU;       // Returns to the OFF time menu.

            case '2':              // User selected minutes editing.
                    SET_OFF_TIME_MINUTES(); // Calls the OFF minutes setting function.
                    goto OFF_MENU;          // Returns to the OFF time menu.

            case '3':              // User selected seconds editing.
                    SET_OFF_TIME_SECONDS(); // Calls the OFF seconds setting function.
                    goto OFF_MENU;          // Returns to the OFF time menu.

            case '4':              // User selected exit.
                    return;        // Returns to the access editing menu.

            default:               // Executes for any other key.
                    break;         // Exits the switch and continues the loop.
        }
    }
}

// Accepts and validates the hour value for the equipment ON time.
void SET_ON_TIME_HOUR(void)
{
    u32 value;  // Stores the hour entered by the user.

    ON_HOUR:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER HOUR:");        // Asks the user to enter the hour.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<24)                   // Checks whether the hour is between 0 and 23.
    {
        ON_HOUR=value;             // Stores the valid ON hour.
    }
    else                           // Executes when the entered hour is invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto ON_HOUR;              // Asks the user to enter the hour again.
    }
}

// Accepts and validates the minutes value for the equipment ON time.
void SET_ON_TIME_MINUTES(void)
{
    u32 value;  // Stores the minutes entered by the user.

    ON_MINUTE:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER MINUTES:");     // Asks the user to enter minutes.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<60)                   // Checks whether minutes are between 0 and 59.
    {
        ON_MIN=value;              // Stores the valid ON minutes.
    }
    else                           // Executes when the entered minutes are invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto ON_MINUTE;            // Asks the user to enter minutes again.
    }
}

// Accepts and validates the seconds value for the equipment ON time.
void SET_ON_TIME_SECONDS(void)
{
    u32 value;  // Stores the seconds entered by the user.

    ON_SECOND:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER SECONDS:");     // Asks the user to enter seconds.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<60)                   // Checks whether seconds are between 0 and 59.
    {
        ON_SEC=value;              // Stores the valid ON seconds.
    }
    else                           // Executes when the entered seconds are invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto ON_SECOND;            // Asks the user to enter seconds again.
    }
}

// Accepts and validates the hour value for the equipment OFF time.
void SET_OFF_TIME_HOUR(void)
{
    u32 value;  // Stores the hour entered by the user.

    OFF_HOUR:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER HOUR:");        // Asks the user to enter the hour.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<24)                   // Checks whether the hour is between 0 and 23.
    {
        OFF_HOUR=value;            // Stores the valid OFF hour.
    }
    else                           // Executes when the entered hour is invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto OFF_HOUR;             // Asks the user to enter the hour again.
    }
}

// Accepts and validates the minutes value for the equipment OFF time.
void SET_OFF_TIME_MINUTES(void)
{
    u32 value;  // Stores the minutes entered by the user.

    OFF_MINUTE:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER MINUTES:");     // Asks the user to enter minutes.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<60)                   // Checks whether minutes are between 0 and 59.
    {
        OFF_MIN=value;             // Stores the valid OFF minutes.
    }
    else                           // Executes when the entered minutes are invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto OFF_MINUTE;           // Asks the user to enter minutes again.
    }
}

// Accepts and validates the seconds value for the equipment OFF time.
void SET_OFF_TIME_SECONDS(void)
{
    u32 value;  // Stores the seconds entered by the user.

    OFF_SECOND:  // Label used to repeat the input process if the value is invalid.

    CmdLCD(CLEAR_LCD);             // Clears the LCD display.
    StrLCD("ENTER SECONDS:");     // Asks the user to enter seconds.
    value=ReadNum();               // Reads the numeric value from the keypad.

    if(value<60)                   // Checks whether seconds are between 0 and 59.
    {
        OFF_SEC=value;             // Stores the valid OFF seconds.
    }
    else                           // Executes when the entered seconds are invalid.
    {
        CmdLCD(CLEAR_LCD);         // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);   // Moves the cursor to the first line.
        StrLCD("INVALID ENTRY");   // Displays an error message.
        delay_s(1);                // Waits for one second.
        goto OFF_SECOND;           // Asks the user to enter seconds again.
    }
}

// Checks whether the current RTC time is inside the configured ON and OFF time range.
s32 ACCESS_TIME_CHECK(void)
{
     // First, check whether the current hour is between the configured ON and OFF hours.
     if(HOUR>=ON_HOUR && HOUR<=OFF_HOUR)
     {
         // If the current hour is the ON hour but minutes are earlier than ON minutes,
         // the configured access time has not started yet.
         if(HOUR==ON_HOUR && MIN<ON_MIN)
               return 0;

         // If the current hour and minutes match the ON time but seconds are earlier
         // than or equal to the configured ON seconds, access is not allowed.
         if(HOUR==ON_HOUR && MIN==ON_MIN && SEC<=ON_SEC)
               return 0;

         // If the current hour is the OFF hour and minutes have reached or passed
         // the configured OFF minutes, the access period has ended.
         if(HOUR==OFF_HOUR && MIN>=OFF_MIN)
               return 0;

         // If the current hour and minutes match the OFF time and seconds have
         // reached or passed the configured OFF seconds, the access period has ended.
         if(HOUR==OFF_HOUR && MIN==OFF_MIN && SEC>=OFF_SEC)
               return 0;

         // Current time is within the configured access time range.
         return 1;
     }

     // Current hour is outside the configured ON and OFF hour range.
     return 0;
}
