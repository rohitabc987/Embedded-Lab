#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

#define STCTRL    (*((volatile unsigned long *)0xE000E010))
#define STRELOAD  (*((volatile unsigned long *)0xE000E014))
#define STCURRENT (*((volatile unsigned long *)0xE000E018))

void SysTick_Wait(uint32_t delay) {
    STRELOAD = delay - 1;      // number of counts
    STCURRENT = 0;             // clear current
    STCTRL |= 0x01;            // enable timer

    while((STCTRL & (1<<16)) == 0) {
        // wait until COUNT flag is set
    }

    STCTRL &= ~0x01;           // disable timer
}

int main(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;      // Enable clock for Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B; // Unlock Port F
    GPIO_PORTF_CR_R   = 0x1F;       // Commit all pins
    GPIO_PORTF_DEN_R  = 0x1F;       // Enable digital function
    GPIO_PORTF_DIR_R  = 0x0E;       // PF1-3 output, PF0 & PF4 input
    GPIO_PORTF_PUR_R  = 0x11;       // Enable pull-up on PF0, PF4

    // SysTick configuration: use system clock
    STCTRL = 0x04;

    while(1) {
        GPIO_PORTF_DATA_R |= 0x02;   // Red LED ON
        SysTick_Wait(8000000);      // 0.5 sec delay (16MHz clock)

        GPIO_PORTF_DATA_R &= ~0x02;  // Red LED OFF
        SysTick_Wait(8000000);      // 0.5 sec delay
    }
}

