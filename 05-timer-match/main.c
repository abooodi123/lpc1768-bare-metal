/* Uses Timer 2 in match mode at 100 MHz to toggle two outputs every 3 seconds:
 * LED1 from the match interrupt, and P0.6 (p8) directly in hardware. */

#include "clock.h"

/*Power + CLK + NVIC*/
#define PCLKSEL1 	(*(volatile unsigned int*)0x400FC1AC)//Peripheral Clock Selection register 0
#define PCLK_TIMER2  (0b11U << 12) //Peripheral clock selection for TIMER2.

#define PCONP		(*(volatile unsigned int*)0x400FC0C4)//Power Control for Peripherals register
#define PCTIM2		(0b1U << 22) //Timer/Counter 0 power/clock control bit.

#define ISER0		(*(volatile unsigned int*)0xE000E100)// Interrupt Set-Enable Register 0 register
#define ISE_TIMER2		(0b1U << 3) // Timer 2 Interrupt Enable.

/*Timer-related configurations*/

#define IR2	(*(volatile unsigned int*)0x40090000) //Interrupt Register: Writing a logic one to the corresponding IR bit will reset the interrupt.
#define MR0_Interrupt (0b1U << 0) // Interrupt flag for match channel 0:  If an interrupt is generated then the corresponding bit in the IR will be high.

#define T2CR   (*(volatile unsigned int*)0x40090004) //Timer Control Register.
#define Counter_Enable (0b1U << 0)// When one, the Timer Counter and Prescale Counter are enabled for counting.
#define Counter_Reset  (0b1U << 1)// When one, the Timer Counter and the Prescale Counter are synchronously reset on the next positive edge of PCLK.

#define CTCR2 (*(volatile unsigned int*)0x40090070)// The Count Control Register (CTCR) controls how the timer increments — by internal clock (Timer mode) or external signal edges (Countermode).
#define Timer_Mode (0b11U << 0)//the TC is incremented when the Prescale Counter matches the Prescale Register. The Prescale Counter is incremented on every rising PCLK edge.

#define T2PR (*(volatile unsigned int*)0x4009000C)//Prescale register: The 32-bit Prescale register specifies the maximum value for the Prescale Counter.

#define T2MR0 (*(volatile unsigned int*)0x40090018)//The Match register values are continuously compared to the Timer Counter value. When the two values are equal, actions can be triggered automatically.

#define T2MCR (*(volatile unsigned int*)0x40090014)//The Match Control Register is used to control what operation is performed when one of Match Registers matches the Timer Counter.
#define MR0I (0b1U << 0) // Interrupt on MR0: an interrupt is generated when MR0 matches the value in the TC.
#define MR0R (0b1U << 1) //Reset on MR0: the TC will be reset if MR0 matches it.

/*onboard-LED configuration*/

#define FIO1DIR   (*(volatile unsigned int*) 0x2009C020)
#define FIO1SET   (*(volatile unsigned int*)0x2009C038)
#define FIO1CLR   (*(volatile unsigned int*)0x2009C03C)
#define LED1     (1U << 18) // P1.18 is connected to LED1 on the LPC1768 mbed board.

/*External pin toggled with the timer*/
#define EMR2 (*(volatile unsigned int*)0x4009003C)//The External Match Register provides both control and status of the external match pins.
#define EM0 (0b1U << 0)// External Match 0. When a match occurs between the TC and MR0, this bit can either toggle, go low, go high, or do nothing, depending on bits 5:4 of this register.
#define EMC0 (0b11U << 4)// Toggle the corresponding External Match bit/output.

#define PINSEL0 (*(volatile unsigned int*) 0x4002C000)
#define MAT2_0 (0b11U << 12) //choose MAT function

#define PINMODE0 (*(volatile unsigned int*) 0x4002C040)
#define P0_6Mode (0b10U << 12)// Pin has neither pull-up nor pull-down resistor enabled

void setup_timer2(void) {
    PCONP |= PCTIM2;             // 1 Power on Timer 2
    PCLKSEL1 &= ~ PCLK_TIMER2;     // 2 PCLK for Timer 2 = CCLK/4

    T2MCR = 0;                   // 3 Clear first (avoid stale bits)
    T2MCR |= MR0I | MR0R;        // Enable interrupt + reset on match

    CTCR2 &= ~(Timer_Mode);      // 4 Timer mode (increment by internal clock)
    T2CR  |= Counter_Reset;      // 5 Reset counter
    T2CR  &= ~(Counter_Reset);   // 6 Release reset

    ISER0 |= ISE_TIMER2;         // 7 NVIC interrupt enable
    FIO1DIR |= LED1;             // LED as output
}

// Timer2 runs at CCLK/4 = 25 MHz, so 75,000,000 ticks = 3 s between toggles.
void set_toggle_period(void){
	T2PR  = 0;
	T2MR0 = 75000000 - 1;
}

volatile unsigned int LED_state = 0; // 1 on, 0 off
void TIMER2_IRQHandler(void){
	if (LED_state) { FIO1CLR = LED1; LED_state = 0; }
	else { FIO1SET = LED1; LED_state = 1;
	}

	IR2 = MR0_Interrupt; // clear interrupt
}

// Lets the hardware toggle P0.6 (MAT2.0) on every match, with no CPU involvement.
void toggle_external_led(void){
	PINSEL0	|= MAT2_0;
	PINMODE0|= P0_6Mode;
	EMR2 	|= EMC0;
}

int main(void){
	clock_init_100mhz();
	setup_timer2();
	toggle_external_led();
	set_toggle_period();
	T2CR |= Counter_Enable;

	while(1) {

		// Both outputs run from Timer 2
	}
}
