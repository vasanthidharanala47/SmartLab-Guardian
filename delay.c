
#include "types.h"

// Function to generate delay in microseconds
void delay_us(u32 dlyUS)
{
    // Multiply delay by 12 to get the required loop iterations
    dlyUS *= 12;

    // Keep decrementing until dlyUS becomes zero
    while(dlyUS--);

    // Each loop iteration takes approximately 5 clock cycles
    // 12 iterations per microsecond
    // 12 * 5 = 60 clock cycles
}


// Function to generate delay in milliseconds
void delay_ms(u32 dlyMS)
{
    // Multiply delay by 12000 to get the required loop iterations
    dlyMS *= 12000;

    // Keep decrementing until dlyMS becomes zero
    while(dlyMS--);

    // Each loop iteration takes approximately 5 clock cycles
    // 12000 * 5 = 60000 clock cycles per millisecond
}


// Function to generate delay in seconds
void delay_s(u32 dlyS)
{
    // Multiply delay by 12000000 to get the required loop iterations
    dlyS *= 12000000;

    // Keep decrementing until dlyS becomes zero
    while(dlyS--);

    // Each loop iteration takes approximately 5 clock cycles
    // 12000000 * 5 = 60000000 clock cycles per second
}

