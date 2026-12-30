// kpm.h
// Header file for 4x4 Keypad interfacing

#include "types.h"  // Includes user-defined data types such as u8 and u32

// Function declaration to initialize the keypad
void InitKPM(void);

// Function declaration to scan all columns and check key press
u8   ColScan(void);

// Function declaration to identify the pressed key's row
u8   RowCheck(void);

// Function declaration to identify the pressed key's column
u8   ColCheck(void);

// Function declaration to scan the keypad and return the pressed key
u8   KeyScan(void);

// Function declaration to read a maximum of two digits from the keypad
u32  ReadNum(void);

// Function declaration to read a maximum of four digits
// num stores the entered number and lastKey stores the last pressed key
void ReadNum2(u32 *,u8 *);