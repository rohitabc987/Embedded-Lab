#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

int main(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;      // Enable clock for Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B; // Unlock Port F
    GPIO_PORTF_CR_R   = 0x1F;       // Commit all pins
    GPIO_PORTF_DEN_R  = 0x1F;       // Enable digital function
    GPIO_PORTF_DIR_R  = 0x0E;       // PF1-3 output, PF0 & PF4 input
    GPIO_PORTF_PUR_R  = 0x11;       // Enable pull-up on PF0, PF4

    while(1) {
        if((GPIO_PORTF_DATA_R & 0x01) == 0x00) // SW2 pressed
            GPIO_PORTF_DATA_R = 0x04;          // Blue Led on
        else
            GPIO_PORTF_DATA_R = 0x00;          // LED OFF
    }
}
