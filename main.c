#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED     (1U << 1)
#define BLUE_LED    (1U << 2)
#define GREEN_LED   (1U << 3)

#define SW1         (1U << 4)   // PF4
#define SW2         (1U << 0)   // PF0
#define BTN_MASK    (SW1 | SW2)

#define SYST_CSR    (*((volatile uint32_t *)0xE000E010))
#define SYST_RVR    (*((volatile uint32_t *)0xE000E014))
#define SYST_CVR    (*((volatile uint32_t *)0xE000E018))

#define SYST_ENABLE   (1U << 0)
#define SYST_CLK_SRC  (1U << 2)
#define SYST_INT_EN   (1U << 1)

int main(void)
{
    /* --- Enable GPIOF clock and unlock PF0 --- */
    SYSCTL_RCGC2_R |= 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;

    /* --- Configure LED pins as output, switches as input --- */
    GPIO_PORTF_DIR_R = 0x0E;       // PF1–PF3 outputs
    GPIO_PORTF_DEN_R = 0x1F;       // Digital enable PF0–PF4
    GPIO_PORTF_PUR_R = BTN_MASK;   // Pull-ups on SW1 & SW2
    GPIO_PORTF_DATA_R = 0x00;

    /* --- Edge-triggered interrupt for both switches --- */
    GPIO_PORTF_IM_R &= ~BTN_MASK;   // Mask
    GPIO_PORTF_IS_R &= ~BTN_MASK;   // Edge
    GPIO_PORTF_IBE_R &= ~BTN_MASK;  // Single edge
    GPIO_PORTF_IEV_R &= ~BTN_MASK;  // Falling edge
    GPIO_PORTF_ICR_R = BTN_MASK;    // Clear any latched flags
    GPIO_PORTF_IM_R |= BTN_MASK;    // Unmask

    NVIC_EN0_R |= (1U << 30);       // Enable IRQ for GPIOF
    NVIC_PRI7_R = 0xFF0FFFFF;       // Priority

    /* --- SysTick: 1s interval at 16 MHz --- */
    SYST_RVR = 16000000;
    SYST_CVR = 0;
    SYST_CSR = SYST_ENABLE | SYST_CLK_SRC | SYST_INT_EN;

    while (1)
    {
        /* main loop intentionally empty; all work is done by interrupts */
    }
}

/* called every 1 second */
void systick_handler(void)
{
    GPIO_PORTF_DATA_R ^= GREEN_LED;
}

/* called on button press */
void portf_handler(void)
{
    if (GPIO_PORTF_MIS_R & SW2)
    {
        GPIO_PORTF_DATA_R ^= BLUE_LED;
        GPIO_PORTF_ICR_R = SW2;
    }

    if (GPIO_PORTF_MIS_R & SW1)
    {
        GPIO_PORTF_DATA_R ^= RED_LED;
        GPIO_PORTF_ICR_R = SW1;
    }
}

