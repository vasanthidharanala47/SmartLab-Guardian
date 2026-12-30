
#include<lpc214x.h>
#include "lcd.h"
#include "defines.h"
#include "types.h"
#include "delay.h"
#include "RTC.h"
#include "lcd_defines.h"
#include "lcd.h"
#include "project_var_macros.h"
#include "kpm.h"
#include "RTC_TIME_EDIT.h"
#include "ACCESS_EDIT.h"
#include "RC5_defines.h"
#include "RC5.h"

// Global variables used for storing RTC time and date information
s32 hour,min,sec,date,month,year,day;

// Variables used to store received RC5 remote-control data
u32 address, command, toggle; 

// Enumeration representing the days of the week
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};

int main()
{
        // Local variables used for password, display control and access control
        u32 pwd=0,time_flag=0,access=1;
        u8 lastKey;

        // Configure P0.20 as GPIO instead of its alternate peripheral function
        PINSEL1 &= ~(3 << 8);               // Clear bits 9:8 in PINSEL1

        // Configure TSOP receiver pin as input
        IO0DIR  &= ~(1 << TSOP_PIN);

        // Configure equipment control LED pins as outputs
        IODIR0|=((1<<LED_EQUIPMENT1)|(1<<LED_EQUIPMENT2));

        // Configure buzzer pin as output
        IODIR0|=(1<<BUZZER);

        // Initialize the LCD and configure its pins
        InitLCD();// Initialise the LCD (pins as outputs, then the start-up command sequence)

        // Initialize the 4x4 keypad
        InitKPM(); // Initialize the KPM

        // Initialize the Real-Time Clock
        RTC_Init();//Initialize RTC 

        // Initialize external interrupt configuration
        InitInterrupt();

        // Wait for system initialization to complete
        delay_s(2);

        // Initially switch OFF both equipment LEDs
        IOCLR0=1<<LED_EQUIPMENT1;
        IOCLR0=1<<LED_EQUIPMENT2;

        // Set the initial RTC time: 14 hours, 10 minutes and 0 seconds
        SetRTCTimeInfo(14,10,0);

        // Set the initial RTC date: 22 November 2026
        SetRTCDateInfo(22,11,2026);

        // Set the initial day of the week as Sunday
        SetRTCDay(SUN);

        // Display the welcome message on the LCD
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("WELCOME TO LAB");
        delay_s(2);

        // Check whether the emergency condition is inactive
        if(!emergency_flag)
        {
            // Password entry section
            PWD:
            CmdLCD(CLEAR_LCD);
            CmdLCD(GOTO_LINE1_POS0);
            StrLCD("->PWD 4Digits");
            delay_s(2);

            // Read the password entered through the keypad
            CmdLCD(GOTO_LINE2_POS0);
            ReadNum2(&pwd,&lastKey);

            // Check whether the entered password matches the predefined password
            if(pwd==9999)
            {
                CmdLCD(CLEAR_LCD);
                StrLCD("PWD MATCH");
                delay_s(2);
            }
            else 
            {
                // Display an error message if the password is incorrect
                CmdLCD(CLEAR_LCD);
                StrLCD("PWD FAIL");
                delay_s(2);

                // Ask the user to enter the password again
                goto PWD;
            }
        }

        // Main program loop runs continuously
        while(1)
        { 
            // Check whether the current RTC time is within the permitted access time
            if(ACCESS_TIME_CHECK())
            {
                // Wait for an RC5 remote-control command
                while( RC5_KEY(&address,&command,&toggle)==0)
                {
                    // Display RTC information when time_flag is zero
                    if(time_flag==0)
                    {
                        // Display the current time on the LCD
                        DisplayRTCTime(HOUR,MIN,SEC);

                        // Get and display the current date info on LCD
                        //GetRTCDateInfo(&date,&month,&year);

                        // Display the current date
                        DisplayRTCDate(DOM,MONTH,YEAR);

                        // Get and display the current day info on LCD
                        //GetRTCDay(&day);

                        // Display the current day of the week
                        DisplayRTCDay(DOW);
                    }

                    // Check whether the emergency interrupt flag is set
                    if(emergency_flag)
                    {
                        // Clear the emergency flag
                        emergency_flag=0;

                        // Switch OFF both equipment LEDs
                        IOCLR0=1<<LED_EQUIPMENT1;
                        IOCLR0=1<<LED_EQUIPMENT2;

                        // Switch ON the buzzer
                        IOSET0=1<<BUZZER;

                        // Display the emergency warning message
                        CmdLCD(CLEAR_LCD);
                        StrLCD("EMERGENCY!!..");
                        delay_s(2);

                        // Switch OFF the buzzer after the warning
                        IOCLR0=1<<BUZZER;

                        // Clear the LCD display
                        CmdLCD(CLEAR_LCD);
                    }

                    // Check whether the external interrupt 1 flag is set
                    if(eint1_flag)
                    {
                        // Open the RTC editing menu
                        rtc_edit_display();

                        // Clear the LCD after exiting the menu
                        CmdLCD(CLEAR_LCD);

                        // Clear the external interrupt flag
                        eint1_flag=0;
                    }

                    // Set the time flag to indicate that the initial display is complete
                    time_flag=1;

                    // Process the received RC5 remote-control command
                    if(time_flag)
                    {
                        RC5_CONTROL(command);
                    }
                }
            }
            else
            {
                // Check whether the access-denied message has already been displayed
                if(access==1)
                {
                    // Update the access flag to prevent repeated messages
                    access=0;

                    // Display the access-denied message
                    CmdLCD(GOTO_LINE1_POS0);
                    StrLCD("ACCESS DENIED");
                    delay_s(1);

                    // Clear the LCD
                    CmdLCD(CLEAR_LCD);
                }

                // Display the current RTC time
                DisplayRTCTime(HOUR,MIN,SEC);

                // Get and display the current date info on LCD
                //GetRTCDateInfo(&date,&month,&year);

                // Display the current date
                DisplayRTCDate(DOM,MONTH,YEAR);

                // Get and display the current day info on LCD
                //GetRTCDay(&day);

                // Display the current day of the week
                DisplayRTCDay(DOW);
            }
        }
}
