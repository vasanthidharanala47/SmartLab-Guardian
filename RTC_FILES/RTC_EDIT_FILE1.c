
#include <lpc214x.h>              // Includes LPC214x microcontroller register definitions.

//include LCD header files
#include "lcd.h"                  // LCD function declarations.
#include "lcd_defines.h"          // LCD command definitions.
#include "RTC_defines.h"          // RTC-related macros and definitions.
#include "types.h"                // User-defined data type definitions.
#include "delay.h"                // Delay function declarations.
#include "kpm.h"                  // Keypad function declarations.
#include "RTC_TIME_EDIT.h"        // RTC time and date editing function declarations.
#include "project_var_macros.h"   // Project-specific variable and pin macros.

//s8 week[][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};

/*
Initialize the Real-Time Clock (RTC)
This function disables the RTC, sets the prescaler values, 
and then enables the RTC.
*/

// Main RTC editing menu.
// Allows the user to select time editing, date editing, access settings or exit.
void  rtc_edit_display(void)
{
    u8 key;                       // Stores the key pressed by the user.

    InitLCD();                    // Initializes the LCD.
    StrLCD("RTC EDIT MENU");      // Displays the RTC editing menu heading.
    delay_s(1);                   // Waits for one second.

    RTC_MENU:                     // Label used to return to the main RTC menu.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    CmdLCD(GOTO_LINE1_POS0);      // Moves the cursor to the first position of line 1.
    StrLCD("1.TIME 2.DATE");      // Displays time and date editing options.
    CmdLCD(GOTO_LINE2_POS0);      // Moves the cursor to the first position of line 2.
    StrLCD("3.ACCESS 4.EXIT");    // Displays access settings and exit options.

    while(1)                      // Continuously waits for keypad input.
    {
        key=KeyScan();            // Reads the pressed keypad key.
        delay_s(1);               // Adds a one-second delay.

        switch(key)               // Checks which menu option was selected.
        {
            case '1':             // User selected time editing.
                   TIME_EDIT_MENU(); // Opens the time editing menu.
                   goto RTC_MENU;    // Returns to the main RTC menu.

            case '2':             // User selected date editing.
                   DATE_EDIT_MENU(); // Opens the date editing menu.
                   goto RTC_MENU;    // Returns to the main RTC menu.

            case '3':             // User selected access time editing.
                   ACCESS_EDIT_MENU(); // Opens the access editing menu.
                   goto RTC_MENU;      // Returns to the main RTC menu.

            case '4':             // User selected exit.
                   goto RTC_EXIT; // Jumps to the RTC exit section.

            default:              // Executes when another key is pressed.
                break;            // Exits the switch and continues the loop.
        }
    }

    RTC_EXIT:                     // Label for exiting the RTC editing menu.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("EXITING MENU");       // Displays the exit message.
    return;                       // Returns to the calling function.
}

// Displays the time editing menu.
// Allows the user to edit hours, minutes and seconds.
void TIME_EDIT_MENU(void)
{
    u8 key;                       // Stores the key pressed by the user.

    TIME_MENU:                    // Label used to return to the time editing menu.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("1.HOUR 2.MIN");       // Displays hour and minute editing options.
    CmdLCD(GOTO_LINE2_POS0);      // Moves the cursor to the second LCD line.
    StrLCD("3.SEC 4.EXIT");       // Displays seconds and exit options.

    while(1)                      // Continuously waits for keypad input.
    {
        key=KeyScan();            // Reads the pressed keypad key.
        delay_s(1);               // Adds a one-second delay.

        switch(key)               // Checks the selected option.
        {
            case '1':             // User selected hour editing.
                    EDIT_HOUR(); // Calls the hour editing function.
                    goto TIME_MENU; // Returns to the time editing menu.

            case '2':             // User selected minutes editing.
                    EDIT_MINUTES(); // Calls the minutes editing function.
                    goto TIME_MENU; // Returns to the time editing menu.

            case '3':             // User selected seconds editing.
                    EDIT_SECONDS(); // Calls the seconds editing function.
                    goto TIME_MENU; // Returns to the time editing menu.

            case '4':             // User selected exit.
                    return;       // Returns to the main RTC menu.

            default:              // Executes for any other key.
                    break;        // Continues the menu loop.
        }
    }
}

// Displays the date editing menu.
// Allows the user to edit day, month and year.
void DATE_EDIT_MENU(void)
{
    u8 key;                       // Stores the key pressed by the user.

    DATE_MENU:                    // Label used to return to the date editing menu.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("1.DAY 2.MONTH");      // Displays day and month editing options.
    CmdLCD(GOTO_LINE2_POS0);      // Moves the cursor to the second LCD line.
    StrLCD("3.YEAR 4.EXIT");      // Displays year and exit options.

    while(1)                      // Continuously waits for keypad input.
    {
        key=KeyScan();            // Reads the pressed keypad key.
        delay_s(1);               // Adds a one-second delay.

        switch(key)               // Checks the selected option.
        {
            case '1':             // User selected day editing.
                    EDIT_DATE(); // Calls the date editing function.
                    goto DATE_MENU; // Returns to the date editing menu.

            case '2':             // User selected month editing.
                    EDIT_MONTH(); // Calls the month editing function.
                    goto DATE_MENU; // Returns to the date editing menu.

            case '3':             // User selected year editing.
                    EDIT_YEAR(); // Calls the year editing function.
                    goto DATE_MENU; // Returns to the date editing menu.

            case '4':             // User selected exit.
                    return;       // Returns to the main RTC menu.

            default:              // Executes for any other key.
                    break;        // Continues the menu loop.
        }
    }
}

// Reads and validates the hour entered by the user.
void EDIT_HOUR(void)
{
    u32 value;                    // Stores the hour entered through the keypad.

    RETRY:                        // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER HOURS:");       // Asks the user to enter hours.
    value=ReadNum();              // Reads the numeric value from the keypad.

    if(value<24)                  // Checks whether the entered hour is between 0 and 23.
    {
        HOUR=value;               // Stores the valid hour in the RTC hour variable.
    }
    else                          // Executes when the entered hour is invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto RETRY;               // Asks the user to enter the hour again.
    }
}

// Reads and validates the minutes entered by the user.
void EDIT_MINUTES(void)
{
    u32 value;                    // Stores the minutes entered through the keypad.

    AGAIN:                        // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER MINUTES:");     // Asks the user to enter minutes.
    value=ReadNum();              // Reads the numeric value from the keypad.

    if(value<60)                  // Checks whether minutes are between 0 and 59.
    {
        MIN=value;                // Stores the valid minutes in the RTC minutes variable.
    }
    else                          // Executes when the entered minutes are invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto AGAIN;               // Asks the user to enter minutes again.
    }
}

// Reads and validates the seconds entered by the user.
void EDIT_SECONDS(void)
{
    u32 value;                    // Stores the seconds entered through the keypad.

    ONCE:                         // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER SECONDS:");     // Asks the user to enter seconds.
    value=ReadNum();              // Reads the numeric value from the keypad.

    if(value<60)                  // Checks whether seconds are between 0 and 59.
    {
        SEC=value;                // Stores the valid seconds in the RTC seconds variable.
    }
    else                          // Executes when the entered seconds are invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto ONCE;                // Asks the user to enter seconds again.
    }
}

// Reads and validates the day of the month entered by the user.
void EDIT_DATE(void)
{
    u32 value;                    // Stores the date entered through the keypad.

    DATE:                         // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER DATE:");        // Asks the user to enter the date.
    value=ReadNum();              // Reads the numeric value from the keypad.

    if(value>=1 && value<=31)     // Checks whether the date is between 1 and 31.
    {
        DOM=value;                // Stores the valid date in the RTC day-of-month variable.
    }
    else                          // Executes when the entered date is invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto DATE;                // Asks the user to enter the date again.
    }
}

// Reads and validates the month entered by the user.
void EDIT_MONTH(void)
{
    u32 value;                    // Stores the month entered through the keypad.

    MONTHS:                       // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER MONTH:");       // Asks the user to enter the month.
    value=ReadNum();              // Reads the numeric value from the keypad.

    if(value>=1 && value<=12)     // Checks whether the month is between 1 and 12.
    {
        MONTH=value;              // Stores the valid month in the RTC month variable.
    }
    else                          // Executes when the entered month is invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto MONTHS;              // Asks the user to enter the month again.
    }
}

// Reads and validates the year entered by the user.
void EDIT_YEAR(void)
{
    u32 value;                    // Stores the year entered through the keypad.
    u8 lastkey;                   // Stores the last keypad key detected by ReadNum2().

    YEARS:                        // Label used to repeat input if the value is invalid.

    CmdLCD(CLEAR_LCD);            // Clears the LCD display.
    StrLCD("ENTER YEAR:");        // Asks the user to enter the year.
    ReadNum2(&value,&lastkey);    // Reads the year and stores the last pressed key.

    if(value>=2026 && value<=2099) // Checks whether the year is between 2026 and 2099.
    {
        YEAR=value;               // Stores the valid year in the RTC year variable.
    }
    else                          // Executes when the entered year is invalid.
    {
        CmdLCD(CLEAR_LCD);        // Clears the LCD display.
        CmdLCD(GOTO_LINE1_POS0);  // Moves the cursor to the first LCD line.
        StrLCD("INVALID ENTRY");  // Displays an error message.
        delay_s(1);               // Waits for one second.
        goto YEARS;               // Asks the user to enter the year again.
    }
}

