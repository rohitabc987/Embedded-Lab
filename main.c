#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"


// Macros for registers (addresses from datasheet)
#define SYSCTL_RCGCGPIO_R   (*((volatile unsigned long *)0x400FE608))
#define GPIO_PORTF_DATA_R   (*((volatile unsigned long *)0x400253FC))
#define GPIO_PORTF_DIR_R    (*((volatile unsigned long *)0x40025400))
#define GPIO_PORTF_DEN_R    (*((volatile unsigned long *)0x4002551C))
#define GPIO_PORTF_PUR_R    (*((volatile unsigned long *)0x40025510))
#define GPIO_PORTF_LOCK_R   (*((volatile unsigned long *)0x40025520))
#define GPIO_PORTF_CR_R     (*((volatile unsigned long *)0x40025524))

// LED and Switch masks
#define RED_LED   0x02  // PF1
#define BLUE_LED  0x04  // PF2
#define GREEN_LED 0x08  // PF3
#define SW1       0x10  // PF4
#define SW2       0x01  // PF0

#define UNLOCK_KEY 0x4C4F434B

int main(void) {
    // 1. Enable clock
    SYSCTL_RCGCGPIO_R |= 0x20;

    // 2. Unlock Port F
    GPIO_PORTF_LOCK_R = UNLOCK_KEY;
    GPIO_PORTF_CR_R = 0x1F;

    // 3. Set directions (PF1-3 = output, PF0 & PF4 = input)
    GPIO_PORTF_DIR_R |= (RED_LED | BLUE_LED | GREEN_LED);
    GPIO_PORTF_DIR_R &= ~(SW1 | SW2);

    // 4. Enable digital
    GPIO_PORTF_DEN_R |= (RED_LED | BLUE_LED | GREEN_LED | SW1 | SW2);

    // 5. Enable pull-up for switches
    GPIO_PORTF_PUR_R |= (SW1 | SW2);

    while(1) {
        if((GPIO_PORTF_DATA_R & SW2) == 0) {
            // SW2 pressed → Turn ON Red LED (RMW method)
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E) | RED_LED;
        } else {
            // SW2 not pressed → Turn OFF LEDs (RMW method)
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E);
        }
    }
}

