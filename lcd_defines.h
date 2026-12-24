//lcd_defines.h

// HD44780 LCD Controller Commands

#define CLEAR_LCD            0x01  // Clears the entire LCD display and sets cursor to the home position.

#define RET_CUR_HOME         0x02  // Returns the cursor to the first position without clearing display data.

#define SHIFT_CUR_RIGHT      0x06  // Moves the cursor one position to the right after writing a character.

#define SHIFT_CUR_LEFT       0x07  // Moves the cursor one position to the left after writing a character.

#define DSP_OFF              0x08  // Turns OFF the LCD display.

#define DSP_ON_CUR_OFF       0x0c  // Turns ON the display and turns OFF the cursor.

#define DSP_ON_CUR_ON        0x0E  // Turns ON the display and shows the cursor.

#define DSP_ON_CUR_BLINK     0x0F  // Turns ON the display and makes the cursor blink.

#define SHIFT_DISP_LEFT      0x10  // Shifts the entire display one position to the left.

#define SHIFT_DISP_RIGHT     0x14  // Shifts the entire display one position to the right.

#define MODE_8BIT_1LINE      0x30  // Configures the LCD to use 8-bit data mode with one display line.

#define MODE_4BIT_1LINE      0x20  // Configures the LCD to use 4-bit data mode with one display line.

#define MODE_8BIT_2LINE      0x38  // Configures the LCD to use 8-bit data mode with two display lines.

#define MODE_4BIT_2LINE      0x28  // Configures the LCD to use 4-bit data mode with two display lines.

#define GOTO_LINE1_POS0      0x80  // Sets the cursor to the first position of line 1.

#define GOTO_LINE2_POS0      0xC0  // Sets the cursor to the first position of line 2.

#define GOTO_LINE3_POS0      0x94  // Sets the cursor to the first position of line 3.

#define GOTO_LINE4_POS0      0xD4  // Sets the cursor to the first position of line 4.

#define GOTO_CGRAM_START     0x40  // Sets the LCD address to the starting location of CGRAM.

// LCD Connection Pins

#define LCD_DATA 8  // LCD data pins D0-D7 are connected to LPC214x pins P0.8-P0.15.

#define LCD_RS   16 // Register Select pin is connected to P0.16.
                    // RS = 0: Command register.
                    // RS = 1: Data register.

#define LCD_RW   17 // Read/Write pin is connected to P0.17.
                    // RW = 0: Write operation.
                    // RW = 1: Read operation.

#define LCD_EN   18 // Enable pin is connected to P0.18.
                    // A pulse on this pin enables the LCD to read the command or data.
