#include "uart_ee627.h"

void UART_setup(void) {
    SYSCTL_RCGCUART_R |= 0x01;  // Enable clock for UART0
    SYSCTL_RCGCGPIO_R |= 0x01;  // Enable clock for GPIOA

    while((SYSCTL_PRUART_R & 0x01) == 0) {}; // Wait for UART ready
    while((SYSCTL_PRGPIO_R & 0x01) == 0) {}; // Wait for GPIO ready

    UART0_CTL_R &= ~0x01;        // Disable UART for configuration
    UART0_IBRD_R = 104;          // Integer baud-rate divisor (9600 baud @16MHz)
    UART0_FBRD_R = 11;           // Fractional baud-rate divisor
    UART0_LCRH_R = 0x60;         // 8-bit, no parity, 1 stop bit
    UART0_CTL_R = 0x301;         // Enable UART, TX, and RX

    GPIO_PORTA_AFSEL_R |= 0x03;  // Enable alternate functions for PA0, PA1
    GPIO_PORTA_PCTL_R |= (1<<0) | (1<<4); // Set PA0, PA1 to UART
    GPIO_PORTA_DEN_R |= 0x03;    // Enable digital function on PA0, PA1
}

void UART_send(uint8_t data) {
    while((UART0_FR_R & 0x20) != 0); // Wait if TX FIFO is full
    UART0_DR_R = data;               // Transmit data
}
