/* Blinks LED1 (P1.18) with a software delay.
 * GPIO is powered by default after reset on the LPC1768, so no clock setup is
 * needed before using it. */

// ---------------- GPIO register definitions ----------------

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

// ---------------- Pin mask definitions ----------------

// P1.18 is connected to LED1 on the LPC1768 mbed board.
// The LED is active-high: writing 1 turns it on.
#define P1_18     (1U << 18)

// ---------------- Utility: simple delay ----------------
static void delay(volatile unsigned int count) {
    while (count--) {
        __asm__("nop"); // prevent compiler optimization
    }
}

// ---------------- Main program ----------------
int main(void) {
    // Configure P1.18 (LED1) as an output pin
    FIO1DIR |= P1_18;

    while (1) {
        // LED1 on
        FIO1SET = P1_18;
        delay(100000);

        // LED1 off
        FIO1CLR = P1_18;
        delay(100000);
    }
}
