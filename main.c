#include "tm4c123gh6pm.h"

#define RED  0x02
#define BLUE 0x04
#define SW1  0x10

void SysTick_Init(void);
void SysTick_DelayMs(int delay);

int main(void) {
    int counter = 0;

    SYSCTL_RCGCGPIO_R |= 0x20;            // Enable clock for Port F
    GPIO_PORTF_DIR_R |= (RED | BLUE);     // PF1, PF2 output
    GPIO_PORTF_DIR_R &= ~SW1;             // PF4 input
    GPIO_PORTF_DEN_R |= (RED | BLUE | SW1);
    GPIO_PORTF_PUR_R |= SW1;              // Enable pull-up

    SysTick_Init();

    while(1) {
        // Poll switch S1 for BLUE LED control
        if((GPIO_PORTF_DATA_R & SW1) == 0)
            GPIO_PORTF_DATA_R |= BLUE;    // S1 pressed => Blue ON
        else
            GPIO_PORTF_DATA_R &= ~BLUE;   // S1 released => Blue OFF

        // Use counter to manage RED LED toggle every 1s
        SysTick_DelayMs(100);             // 100 ms steps
        counter++;
        if(counter >= 10) {               // 100 ms * 10 = 1 second
            GPIO_PORTF_DATA_R ^= RED;     // Toggle RED
            counter = 0;
        }
    }
}

void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;
    NVIC_ST_RELOAD_R = 16000 - 1;         // 1 ms at 16 MHz
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R = 0x05;                // Enable SysTick with polling
}

void SysTick_DelayMs(int delay) {
    int i;
    for(i = 0; i < delay; i++) {
        while((NVIC_ST_CTRL_R & 0x10000) == 0) {}
    }
}
