#include <lpc214x.h>
#include "lcd.h"
#include <stdio.h>  // Required for sprintf

#define PUMP_PIN    (1 << 23) // P1.23 for motor
#define BUTTON_PIN  (1 << 22) // P1.22 for soil button

// Delay
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 600; j++);
}

// ADC Read
unsigned int read_adc(unsigned int channel) {
    AD0CR = 0x00200600 | (1 << channel);  // CLKDIV and channel select
    AD0CR |= (1 << 24);                   // Start conversion
    while (!(AD0GDR & (1U << 31)));       // Wait until DONE
    return (AD0GDR >> 6) & 0x3FF;         // 10-bit result
}

// UART Init
void uart0_init(void) {
    PINSEL0 |= 0x00000005;   // P0.0 = TXD0, P0.1 = RXD0
    U0LCR = 0x83;            // 8-bit data, enable DLAB
    U0DLM = 1;               // 9600 baud @ 60MHz PCLK
    U0DLL = 134;
    U0LCR = 0x03;            // Disable DLAB
}
// UART Send char
void uart0_tx_char(char c) {
    while (!(U0LSR & 0x20));    // Wait until THR is empty
    U0THR = c;
}

// UART Send string
void uart0_tx_string(const char *str) {
    while (*str) {
        uart0_tx_char(*str++);
    }
}
void pll_init() {
    PLL0CON = 0x01;          // Enable PLL
    PLL0CFG = 0x24;          // M=5, P=2 --> 12MHz * (M+1) = 60MHz
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    while (!(PLL0STAT & (1 << 10))); // Wait for PLL lock

    PLL0CON = 0x03;          // Connect PLL as system clock
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    VPBDIV = 0x01;           // Set PCLK = CCLK = 60MHz
}

int main(void) {
	  unsigned int temp_raw, humi_raw, soil_raw;
    int temperature, humidity;
    char buffer[64];
	  pll_init();        // Step 1: Set PLL to 60 MHz
    uart0_init();      // Step 2: Then initialize UART (now at proper speed)
    

    // ADC pins
    PINSEL1 |= (1 << 18) | (1 << 20); // AD0.1 (P0.28) and AD0.0 (P0.27)

    IODIR1 |= PUMP_PIN;        // Motor = output
    IODIR1 &= ~BUTTON_PIN;     // Button = input

    lcd_init();
    uart0_init();

    lcd_cmd(0x80);
    lcd_puts("Irrigation System");
    delay_ms(1000);
    lcd_cmd(0x01); // Clear

    while (1) {
        temp_raw = read_adc(1);  // LM35  P0.28  AD1
        humi_raw = read_adc(0);  // POT   P0.27  AD0

        temperature = (temp_raw * 3.3 / 10.24); //  C
        humidity = (humi_raw * 100) / 1023;     // %

        // Read soil button on P1.22
        if ((IOPIN1 & BUTTON_PIN) == 0) {
            soil_raw = 0;  // Dry
        } else {
            soil_raw = 700;  // Wet
        }

        lcd_cmd(0x80);
        sprintf(buffer, "Temp : %2d C", temperature);
        lcd_puts(buffer);

        lcd_cmd(0xC0);
        sprintf(buffer, "Humi : %2d%%", humidity);
        lcd_puts(buffer);

        // UART transmission
        sprintf(buffer, "\r\nTemp: %d C, Humi: %d%%, Soil: %s\r\n", 
                temperature, humidity, (soil_raw < 400) ? "Dry" : "Wet");
        uart0_tx_string(buffer);

        if (soil_raw < 400) {
            IOSET1 = PUMP_PIN;  // Motor ON
        } else {
            IOCLR1 = PUMP_PIN;  // Motor OFF
        }

        delay_ms(1000);
    }
}
