
#include<LPC214x.h>                 // LPC214x microcontroller register definitions.
#include "delay.h"                   // Delay function declarations.
#include "lcd.h"                     // LCD function declarations.
#include "lcd_defines.h"             // LCD command definitions.
#include "project_var_macros.h"      // Project-specific variable and pin macros.
#include "types.h"                   // User-defined data type definitions.
#include "defines.h"                 // General project definitions.
#include "RTC.h"                     // RTC function declarations.
#include "RC5_defines.h"             // RC5 timing and receiver pin definitions.
#include "RC5.h"                     // RC5 function declarations.

// Variables used to store the previously accepted RC5 frame information.
u32 last_address = 0;          // Address of the last accepted frame
u32 last_command = 0;          // Command of the last accepted frame
u32 last_toggle  = 0;          // Toggle bit of the last accepted frame
u8 previous_key_valid = 0;    // Indicates whether a previous key has been stored.

/*================ EDGE / IDLE HELPERS ================*/
/* Wait until the line changes from 'lvl'. Returns 1 if the edge came within max_us, else 0 */
static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us)
{
    unsigned int t = 0;                 // Elapsed time in us, starts at 0

    while(t < max_us)                   // Keep checking until the time limit is reached
    {
        if(RC5_PIN != lvl)              // Has the pin level changed from the starting level?
            return 1;                   // Yes: edge found, report success
        delay_us(STEP_US);              // No: wait one polling step (20 us)
        t += STEP_US;                   // Add the step to the elapsed time
    }
    return 0;                           // Time ran out with no edge: report failure
}

/* Wait until the line has stayed HIGH for 4 ms (frame is over) */
static void WaitIdle(void)
{
    unsigned int t = 0;                 // Time the line has been continuously HIGH

    while(t < 4000)                     // Loop until HIGH has lasted 4000 us
    {
        if(RC5_PIN == 0)                // Is the line LOW (IR burst still present)?
            t = 0;                      // Yes: restart the idle timer
        else                            // Line is HIGH
            t += STEP_US;               // Add one step to the idle time
        delay_us(STEP_US);              // Wait one polling step before checking again
    }
}

/*================ RC5 RECEIVE ================*/

/* Call right after the first falling edge (middle of start bit S1) */
unsigned char RC5_Receive(unsigned int *address,   // Output: 5-bit address
                          unsigned int *command,   // Output: 6-bit command
                          unsigned int *toggle)    // Output: toggle bit
{
    unsigned int data = 1;              // Frame data, starts with the start bit S1 = 1
    unsigned int i, lvl;                // i = bit counter, lvl = pin level before an edge

    delay_us(RC5_T - RC5_Q);            // Move from mid S1 to 0.75T, inside the first half of the next bit

    for(i = 0; i < 13; i++)             // Receive the remaining 13 bits (S2, toggle, 5 address, 6 command)
    {
        lvl = RC5_PIN;                  // Remember the current pin level

        if(!WaitEdge(lvl, RC5_T))       // Wait for the mid-bit transition (resync point)
            return 0;                   // No edge within one bit time: bad frame, give up

        delay_us(RC5_Q);                // Wait a quarter bit after the edge, into the stable second half

        if(RC5_PIN == 0)                // Sample the pin: LOW means 1 (TSOP output is inverted)
            data = (data << 1) | 1;     // Shift data left and add a 1
        else                            // Pin is HIGH, so the bit is 0
            data = (data << 1);         // Shift data left and add a 0

        delay_us(RC5_H);                // Wait half a bit to reach 0.75T of the next bit
    }

    if(((data >> 12) & 1) != 1)         // Check the second start bit S2 (bit 12), must be 1
        return 0;                       // Invalid start bit: reject the frame

    *toggle  = (data >> 11) & 1;        // Extract the toggle bit (bit 11)
    *address = (data >> 6)  & 0x1F;     // Extract the 5 address bits (bits 10-6)
    *command =  data        & 0x3F;     // Extract the 6 command bits (bits 5-0)
    return 1;                           // Report that a valid frame was received
}

// Performs an action based on the command received from the RC5 remote.
void RC5_CONTROL(u32 command)
{
     // Check which command was received and execute the corresponding operation.
     switch(command)
     {
         case 1:  // Turn ON Equipment LED 1.
                  IOSET0=1<<LED_EQUIPMENT1;  // Set the LED 1 output pin HIGH.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  CmdLCD(GOTO_LINE1_POS0);   // Move cursor to the first position of line 1.
                  StrLCD("REMOTE CONTROL");  // Display the remote control heading.
                  CmdLCD(GOTO_LINE2_POS0);   // Move cursor to the first position of line 2.
                  StrLCD("LED1:ON");          // Display LED 1 ON status.
                  delay_s(2);                // Keep the message displayed for 2 seconds.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  break;                     // Exit the switch statement.

         case 2:  // Turn ON Equipment LED 2.
                  IOSET0=1<<LED_EQUIPMENT2;  // Set the LED 2 output pin HIGH.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  CmdLCD(GOTO_LINE1_POS0);   // Move cursor to line 1.
                  StrLCD("REMOTE CONTROL");  // Display the remote control heading.
                  CmdLCD(GOTO_LINE2_POS0);   // Move cursor to line 2.
                  StrLCD("LED2:ON");          // Display LED 2 ON status.
                  delay_s(2);                // Keep the message displayed for 2 seconds.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  break;                     // Exit the switch statement.

         case 3:  // Turn OFF Equipment LED 1.
                  IOCLR0=1<<LED_EQUIPMENT1;  // Clear the LED 1 output pin.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  CmdLCD(GOTO_LINE1_POS0);   // Move cursor to line 1.
                  StrLCD("REMOTE CONTROL");  // Display the remote control heading.
                  CmdLCD(GOTO_LINE2_POS0);   // Move cursor to line 2.
                  StrLCD("LED1:OFF");         // Display LED 1 OFF status.
                  delay_s(2);                // Keep the message displayed for 2 seconds.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  break;                     // Exit the switch statement.

         case 4:  // Turn OFF Equipment LED 2.
                  IOCLR0=1<<LED_EQUIPMENT2;  // Clear the LED 2 output pin.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  CmdLCD(GOTO_LINE1_POS0);   // Move cursor to line 1.
                  StrLCD("REMOTE CONTROL");  // Display the remote control heading.
                  CmdLCD(GOTO_LINE2_POS0);   // Move cursor to line 2.
                  StrLCD("LED2:OFF");         // Display LED 2 OFF status.
                  delay_s(2);                // Keep the message displayed for 2 seconds.
                  CmdLCD(CLEAR_LCD);         // Clear the LCD display.
                  break;                     // Exit the switch statement.

         case 5:  // Display the current status of both equipment LEDs.
                  STATUS_CHECK();            // Call the function that checks LED status.
                  break;                     // Exit the switch statement.

         default: // Executes when the received command does not match cases 1 to 5.
                  break;                     // Exit without performing any operation.
     }
}

// Checks the received RC5 frame and avoids accepting the same frame repeatedly.
s32 RC5_KEY(u32 *address,u32 *command, u32 *toggle)
{
    // Check whether the TSOP receiver output is LOW, indicating an incoming IR signal.
    if(RC5_PIN==0)
    {
        // Decode the received RC5 frame and store its address, command and toggle values.
        if(RC5_Receive(address,command,toggle))
        {
            if(!(previous_key_valid &&          // Was there a previous key AND...
                 *address == last_address &&     // ...same address AND...
                 *command == last_command &&     // ...same command AND...
                 *toggle  == last_toggle))       // ...same toggle? If so it is a repeat, so skip it
            {
                last_address =*address;         // Save this address for the next comparison
                last_command =*command;        // Save this command for the next comparison
                last_toggle  =*toggle;          // Save this toggle bit for the next comparison
                previous_key_valid = 1;         // Mark that a stored key now exists
            }
        }

        // Wait until the receiver signal becomes idle before checking another frame.
        WaitIdle();

        return 1;  // Indicates that the receiver detected and processed a signal.
    }

    return 0;      // No incoming IR signal was detected.
}

// Reads the output states of both equipment LEDs and displays their status on the LCD.
void STATUS_CHECK(void)
{
       CmdLCD(CLEAR_LCD);             // Clear the LCD display.
       CmdLCD(GOTO_LINE1_POS0);       // Move the cursor to the first position of line 1.

       // Check whether Equipment LED 1 output pin is HIGH or LOW.
       if(READBIT(IOPIN0,LED_EQUIPMENT1)==1)
                 StrLCD("LED1 STATUS:ON");   // Display ON if LED 1 pin is HIGH.
       else
                 StrLCD("LED1 STATUS:OFF");  // Display OFF if LED 1 pin is LOW.

       // Check whether Equipment LED 2 output pin is HIGH or LOW.
       if(READBIT(IOPIN0,LED_EQUIPMENT2)==1)
                 StrLCD("LED2 STATUS:ON");   // Display ON if LED 2 pin is HIGH.
       else
                 StrLCD("LED2 STATUS:OFF");  // Display OFF if LED 2 pin is LOW.

       return;                       // Return to the calling function.
}

