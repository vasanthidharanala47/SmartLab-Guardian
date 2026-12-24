
#include "lpc214x.h"             // Includes LPC214x microcontroller register definitions
#include "types.h"               // Includes user-defined data types such as u32
#include "project_var_macros.h"  // Includes project-specific macros and pin definitions
#include "lcd.h"                 // Includes LCD function declarations
#include "lcd_defines.h"         // Includes LCD command and pin definitions
#include "delay.h"                // Includes delay function declarations

// Pin function configuration for External Interrupt 0 (P0.1)
#define EINT0_PIN_FUNC 0x0000000C

// Pin function configuration for External Interrupt 1 (P0.3)
#define EINT1_PIN_FUNC 0x000000C0

// VIC interrupt channel number for EINT0
#define EINT0_VIC_CHNO 14

// VIC interrupt channel number for EINT1
#define EINT1_VIC_CHNO 15

//#define BUZZER 5

// Interrupt Service Routine declarations for EINT0 and EINT1
void enit0_isr(void)__irq;
void enit1_isr(void)__irq;

// Flag to indicate that External Interrupt 1 has occurred
volatile u32 eint1_flag=0;

// Flag to indicate that an emergency interrupt has occurred
volatile u32 emergency_flag=0;

// Configure LED pins as output
//IODIR0|=(1<<LED_EQUIPMENT1);
//IODIR0|=(1<<LED_EQUIPMENT2);


// Function to initialize external interrupts and VIC
void InitInterrupt(void)
{
    // Enable EINT0 and EINT1 interrupt channels in VIC
    VICIntEnable=((1<<EINT0_VIC_CHNO)|(1<<EINT1_VIC_CHNO));

    // Configure VIC vector slot 0 for EINT0 with priority 0
    // Bit 5 enables the vectored interrupt slot
    VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;

    // Load the address of EINT0 ISR into VIC vector address register 0
    VICVectAddr0=(unsigned)enit0_isr;

    // Configure VIC vector slot 1 for EINT1 with priority 1
    VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;

    // Load the address of EINT1 ISR into VIC vector address register 1
    VICVectAddr1=(unsigned)enit1_isr;

    // Clear all pending external interrupt flags
    //EXTINT=0;

    // Configure EINT0 and EINT1 as edge-triggered interrupts
    EXTMODE|=1<<1|1<<0;

    // Configure EINT0 and EINT1 for rising-edge triggering
    //EXTPOLAR|=1<<1|1<<0;

    // Clear the function selection bits for P0.1 and P0.3
    // These pins are used for EINT0 and EINT1 respectively
    PINSEL0&=~((3<<(1*2))|(3<<(3*2)));

    // Select the external interrupt functions for P0.1 and P0.3
    PINSEL0|=EINT0_PIN_FUNC|EINT1_PIN_FUNC;
}


// External Interrupt 0 Interrupt Service Routine
void enit0_isr(void)__irq
{
         // Set emergency flag when EINT0 occurs
         emergency_flag=1;

         // Clear the EINT0 interrupt flag in the external interrupt peripheral
         EXTINT=1<<0;

         // Signal the end of interrupt processing to VIC
         VICVectAddr=0;
}


// External Interrupt 1 Interrupt Service Routine
void enit1_isr(void)__irq
{
    // Set EINT1 flag when EINT1 occurs
    eint1_flag=1;

    // Clear the EINT1 interrupt flag in the external interrupt peripheral
    EXTINT=1<<1;

    // Signal the end of interrupt processing to VIC
    VICVectAddr=0;
}
