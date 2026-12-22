/* Fades an LED on p26 (P2.0) up and down with hardware PWM. */

#define PCONP       (*(volatile unsigned long *)0x400FC0C4)
#define PINSEL4     (*(volatile unsigned long *)0x4002C010)
#define PINMODE4    (*(volatile unsigned long *)0x4002C050)

#define PWM1TCR     (*(volatile unsigned long *)0x40018004)
#define PWM1PR      (*(volatile unsigned long *)0x4001800C)
#define PWM1MCR     (*(volatile unsigned long *)0x40018014)
#define PWM1MR0     (*(volatile unsigned long *)0x40018018)
#define PWM1MR1     (*(volatile unsigned long *)0x4001801C)
#define PWM1LER     (*(volatile unsigned long *)0x40018050)
#define PWM1PCR     (*(volatile unsigned long *)0x4001804C)

void delay_ms(unsigned int ms) {
    for (volatile unsigned int i = 0; i < (ms * 1000); i++);
}

int main(void) {
    // Power PWM1
    PCONP |= (1 << 6);

    // P2.0 -> PWM1.1 function
    PINSEL4 &= ~(0b11 << 0); // mbed pin p26
    PINSEL4 |=  (0b01 << 0); // mbed pin p26
    PINMODE4 &= ~(0b11 << 0);
    PINMODE4 |=  (0b10 << 0);  // neither pull-up nor pull-down

    // PCLK is 4 MHz / 4 = 1 MHz; dividing by 4 gives a 250 kHz PWM clock
    PWM1PR = 4 - 1;

    PWM1MR0 = 2000;     // Period = 2000 ticks → 125 Hz PWM frequency
    PWM1MR1 = 0;      // initialize the duty-cycle to 0%, then ramp it up and down in the while loop
    PWM1LER = (1 << 0); // Latch MR0 from its shadow register into the active register

    PWM1MCR = (1 << 1);     // Enable Reset on MR0 if it matches TC (time counter)

    // Enable PWM1.1 output
    PWM1PCR = (1 << 9);
    // Enable counter + PWM mode
    PWM1TCR = (1 << 0) | (1 << 3);

    // Every new duty value must be latched through LER before it takes effect
    volatile unsigned int period = PWM1MR0;
    while (1) {
        for (unsigned int duty = 0; duty <= period; duty += 20) {
            PWM1MR1 = duty;       // write to shadow register
            PWM1LER = (1 << 1);   // latch MR1 into active register
            delay_ms(2);
        }

        // Ramp down
        for (unsigned int duty = period; duty > 0; duty -= 20) {
            PWM1MR1 = duty;
            PWM1LER = (1 << 1);
            delay_ms(2);
        }
    }
}
