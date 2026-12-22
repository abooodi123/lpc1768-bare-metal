/* Copies the state of a digital input (p5 / P0.9) to LED1. */

// Fast GPIO Port 1 Direction register (32-bit).
// Each bit corresponds to one pin of Port 1.
// 0 = Input, 1 = Output.
#define FIO1DIR   (*(volatile unsigned int*) 0x2009C020)

// Fast GPIO Port 1 Set register (write-only, 32-bit).
// Writing a 1 to a bit drives the corresponding pin HIGH.
#define FIO1SET   (*(volatile unsigned int*)0x2009C038)

// Fast GPIO Port 1 Clear register (write-only, 32-bit).
// Writing a 1 to a bit drives the corresponding pin LOW.
#define FIO1CLR   (*(volatile unsigned int*)0x2009C03C)

#define FIO0DIR (*(volatile unsigned int*) 0x2009C000)  // this register for setting the direction
#define FIO0PIN (*(volatile unsigned int*) 0x2009C014) // this register is for the input reading

// ---------------- Pin mask definitions ----------------

// P1.18 is connected to LED1 on the LPC1768 mbed board.
// The LED is active-high: writing 1 turns it on.
#define P1_18     (1U << 18)
#define PIN0_9    (1U << 9)   // mbed pin p5: button input

// ---------------- Main program ----------------
int main(void) {
    // Configure P1.18 (LED1) as an output pin
	FIO1DIR |= P1_18; // LED1 pin
	FIO0DIR &= ~(PIN0_9);
    while (1) {

		if (FIO0PIN  & PIN0_9)
			// Input high: LED1 on
			FIO1SET = P1_18;

		else
			FIO1CLR = P1_18;
	}
}
