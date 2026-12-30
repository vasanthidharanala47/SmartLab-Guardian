#include"types.h"  // Includes user-defined data type definitions.

// RTC initialization function.
void RTC_Init(void);  

// Reads the current RTC time.
// Parameters: Pointers to store hours, minutes and seconds.
void GetRTCTimeInfo(s32 *,s32 *,s32 *);

// Displays the given time on the LCD.
// Parameters: Hours, minutes and seconds.
void DisplayRTCTime(u32,u32,u32);

// Reads the current RTC date.
// Parameters: Pointers to store day, month and year.
void GetRTCDateInfo(s32 *,s32 *,s32 *);

// Displays the given date on the LCD.
// Parameters: Day, month and year.
void DisplayRTCDate(u32,u32,u32);

// Sets the RTC time.
// Parameters: Hours, minutes and seconds.
void SetRTCTimeInfo(u32,u32,u32);

// Sets the RTC date.
// Parameters: Day, month and year.
void SetRTCDateInfo(u32,u32,u32);

// Reads the current day of the week.
// Parameter: Pointer to store the day value.
void GetRTCDay(s32 *);

// Displays the day of the week on the LCD.
// Parameter: Day value.
void DisplayRTCDay(u32);

// Sets the day of the week in the RTC.
// Parameter: Day value.
void SetRTCDay(u32);

// Handles the RTC editing operation and displays the editing interface.
void rtc_edit_display(void);

// Initializes and configures the interrupt system.
void InitInterrupt(void);

// Performs the operation based on the command received from the RC5 remote.
void RC5_CONTROL(u32);

// Checks and displays the status of the equipment LEDs.
void STATUS_CHECK(void);