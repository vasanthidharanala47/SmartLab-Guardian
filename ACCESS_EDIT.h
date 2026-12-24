#include"types.h"  // Includes user-defined data type definitions.

// Opens the editing function for setting the equipment ON time.
void EDIT_ON_TIME(void);

// Opens the editing function for setting the equipment OFF time.
void EDIT_OFF_TIME(void);

// Displays and handles the access time editing menu.
void ACCESS_EDIT_MENU(void);

// Sets the seconds value of the equipment ON time.
void SET_ON_TIME_SECONDS(void);

// Sets the minutes value of the equipment ON time.
void SET_ON_TIME_MINUTES(void);

// Sets the hours value of the equipment ON time.
void SET_ON_TIME_HOUR(void);

// Sets the seconds value of the equipment OFF time.
void SET_OFF_TIME_SECONDS(void);

// Sets the minutes value of the equipment OFF time.
void SET_OFF_TIME_MINUTES(void);

// Sets the hours value of the equipment OFF time.
void SET_OFF_TIME_HOUR(void);

// Checks whether the current RTC time is within the configured access time.
// Returns a signed 32-bit result indicating the access time status.
s32 ACCESS_TIME_CHECK(void);