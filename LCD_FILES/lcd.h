
// lcd.h
// Header file for LCD interfacing functions

#include "types.h"  // Includes user-defined data types such as u8, u32, s32 and f32

// Function declaration to send an 8-bit byte to LCD
void WriteLCD(u8 byte);

// Function declaration to send a command instruction to LCD
void CmdLCD(u8 cmd);

// Function declaration to initialize the LCD
void InitLCD(void);

// Function declaration to display a single ASCII character on LCD
void CharLCD(u8 asciiVal);

// Function declaration to display a string on LCD
void StrLCD(s8 *);

// Function declaration to display an unsigned 32-bit integer on LCD
void U32LCD(u32);

// Function declaration to display a signed 32-bit integer on LCD
void S32LCD(s32);

// Function declaration to display a floating-point number on LCD
// nDP specifies the number of digits after the decimal point
void F32LCD(f32,u8 nDP);

// Function declaration to create custom characters in LCD CGRAM
// p points to the custom character pattern
// nBytes specifies the number of pattern bytes to write
void BuildCGRAM(const u8 *p,u8 nBytes);
