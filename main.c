#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED     (1U << 1)   // PF1
#define BLUE_LED    (1U << 2)   // PF2
#define SW2         (1U << 0)   // PF0

#define SYST_CSR    (*((volatile uint32_t *)0xE000E010))
#define SYST_RVR    (*((volatile uint32_t *)0xE000E014))
#define SYST_CVR    (*((volatile uint32_t *)0xE000E018))

#define SYST_ENABLE   (1U << 0)
#define SYST_TICKINT  (1U << 1)
#define SYST_CLKSRC   (1U << 2)

int main(void)
{
    /* --- Enable clock for Port F --- */
    SYSCTL_RCGC2_R |= 0x20;
    (void)SYSCTL_RCGC2_R;   // dummy read to allow clock to stabilize

    /* --- Unlock PF0 --- */
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;

    /* --- Configure PF1, PF2 as outputs; PF0 as input --- */
    GPIO_PORTF_DIR_R = RED_LED | BLUE_LED; // PF1, PF2 outputs
    GPIO_PORTF_DEN_R = RED_LED | BLUE_LED | SW2;
    GPIO_PORTF_PUR_R = SW2;  // Pull-up for SW2
    GPIO_PORTF_DATA_R = 0x00;

    /* --- Configure interrupt on PF0 (SW2) --- */
    GPIO_PORTF_IS_R  &= ~SW2;   // edge-sensitive
    GPIO_PORTF_IBE_R &= ~SW2;   // single edge
    GPIO_PORTF_IEV_R &= ~SW2;   // falling edge
    GPIO_PORTF_ICR_R  = SW2;    // clear any prior flag
    GPIO_PORTF_IM_R  |= SW2;    // unmask

    NVIC_EN0_R |= (1U << 30);   // enable interrupt for Port F

    /* --- SysTick: 1s interval at 16 MHz --- */
    SYST_RVR = 16000000 - 1;     // reload for 1 second
    SYST_CVR = 0;                // clear current
    SYST_CSR = SYST_ENABLE | SYST_CLKSRC | SYST_TICKINT;

    while (1)
    {
        // main loop does nothing, work done in ISRs
    }
}

/* --- SysTick interrupt handler --- */
void SysTick_Handler(void)
{
    GPIO_PORTF_DATA_R ^= RED_LED;   // toggle RED every 1s
}

/* --- GPIO Port F interrupt handler --- */
void GPIOF_Handler(void)
{
    if (GPIO_PORTF_MIS_R & SW2)
    {
        GPIO_PORTF_DATA_R ^= BLUE_LED; // toggle BLUE when SW2 pressed
        GPIO_PORTF_ICR_R = SW2;        // clear interrupt
    }
}

