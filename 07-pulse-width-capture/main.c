/* Measures the width of a pulse with one timer while another generates it.
 *
 * Timer 3 toggles p28 (P0.10 / MAT3.0) in hardware every 2 seconds. A jumper
 * feeds that signal into p30 (P0.4 / CAP2.0), where Timer 2 captures a timestamp
 * on each edge. The high time, in seconds, appears on a 7-segment display.
 *
 * The display is common-cathode, segments A-G on p5-p11, one 220 ohm resistor
 * per segment. */

// ------------------------------------------------------------------
// --- General Register Definitions ---
// ------------------------------------------------------------------
#define PCONP		(*(volatile unsigned int*)0x400FC0C4) // Power Control
#define PCLKSEL1 	(*(volatile unsigned int*)0x400FC1AC) // Peripheral Clock Select
#define PINSEL0 	(*(volatile unsigned int*)0x4002C000) // Pin Function Select 0
#define PINSEL1 	(*(volatile unsigned int*)0x4002C004) // Pin Function Select 1
#define FIO0DIR 	(*(volatile unsigned int*)0x2009C000) // GPIO Port 0 Direction
#define FIO0PIN 	(*(volatile unsigned int*)0x2009C014) // GPIO Port 0 Pin Value
#define FIO0SET 	(*(volatile unsigned int*)0x2009C018) // GPIO Port 0 Set
#define FIO0CLR 	(*(volatile unsigned int*)0x2009C01C) // GPIO Port 0 Clear

// ------------------------------------------------------------------
// --- Timer 2 (Capture) Registers ---
// ------------------------------------------------------------------
#define PCTIM2		(1U << 22) // Timer 2 Power
#define PCLK_TIMER2 (0b01U << 12) // PCLK_peripheral = CCLK (4 MHz)
#define T2TCR		(*(volatile unsigned int*)0x40090004) // Timer Control
#define T2PR		(*(volatile unsigned int*)0x4009000C) // Prescale
#define T2CTCR		(*(volatile unsigned int*)0x40090070) // Count Control
#define T2CCR		(*(volatile unsigned int*)0x40090028) // Capture Control
#define T2CR0		(*(volatile unsigned int*)0x4009002C) // Capture Register 0
#define T2IR		(*(volatile unsigned int*)0x40090000) // Interrupt Register

// ------------------------------------------------------------------
// --- Timer 3 (Pulse Generator) Registers ---
// ------------------------------------------------------------------
#define PCTIM3		(1U << 23) // Timer 3 Power
#define PCLK_TIMER3 (0b01U << 14) // PCLK_peripheral = CCLK (4 MHz)
#define T3TCR		(*(volatile unsigned int*)0x40094004) // Timer Control
#define T3PR		(*(volatile unsigned int*)0x4009400C) // Prescale
#define T3MR0		(*(volatile unsigned int*)0x40094018) // Match Register 0
#define T3MCR		(*(volatile unsigned int*)0x40094014) // Match Control
#define T3EMR		(*(volatile unsigned int*)0x4009403C) // External Match

// ------------------------------------------------------------------
// --- NVIC (Interrupt Controller) ---
// ------------------------------------------------------------------
#define ISER0 (*(volatile unsigned int*)0xE000E100)
#define ISE_TIMER2 (1U << 3) // Timer 2 Interrupt Enable

// ------------------------------------------------------------------
// --- 7-Segment Display Pin Definitions (using DIP numbers) ---
// ------------------------------------------------------------------
#define SEG_A (1U << 9)  // DIP5
#define SEG_B (1U << 8)  // DIP6
#define SEG_C (1U << 7)  // DIP7
#define SEG_D (1U << 6)  // DIP8
#define SEG_E (1U << 0)  // DIP9
#define SEG_F (1U << 1)  // DIP10
#define SEG_G (1U << 18) // DIP11
#define ALL_SEGMENTS (SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G)

// ------------------------------------------------------------------
// --- Global Variables ---
// ------------------------------------------------------------------
volatile unsigned int startTime = 0;
volatile unsigned int endTime = 0;
volatile int newPulseReady = 0; // Flag to tell main() new data is ready

// ------------------------------------------------------------------
// --- Pulse Generator (Timer 3) ---
// ------------------------------------------------------------------

/**
 * @brief Configures Timer 3 to generate a square wave on DIP28 (P0.10 / MAT3.0).
 * The pin toggles every 2 seconds to create a 2-second HIGH pulse.
 */
void setup_pulse_generator(void) {
    // 1. Power on Timer 3
    PCONP |= PCTIM3;

    // 2. Set PCLK for Timer 3 = CCLK (4 MHz)
    PCLKSEL1 |= PCLK_TIMER3;

    // 3. Set Prescaler to 0 (TC increments at PCLK speed)
    T3PR = 0;

    // 4. Configure DIP28 (P0.10) as MAT3.0 output pin
    PINSEL0 |= (0b11U << 20); // DIP28 → MAT3.0

    // 5. Set Match Register 0 for a 2-second period (2 s × 4 MHz = 8,000,000)
    T3MR0 = 8000000;

    // 6. Configure Match Control Register to reset on MR0
    T3MCR = (1U << 1); // MR0R = Reset on MR0

    // 7. Configure External Match Register to toggle output on match
    T3EMR = (0b11U << 4); // EMC0 = Toggle on MR0

    // 8. Reset and enable Timer 3
    T3TCR = (1U << 1); // Reset
    T3TCR = 0;         // Release reset
    T3TCR = (1U << 0); // Enable
}

// ------------------------------------------------------------------
// --- Pulse Capture (Timer 2) & Display ---
// ------------------------------------------------------------------

/**
 * @brief ISR for Timer 2. Triggered on both rising and falling edges
 * of the pulse received on DIP30 (P0.4 / CAP2.0).
 */
void TIMER2_IRQHandler(void) {
    // Check if interrupt was from Capture 0 (DIP30 / P0.4)
    if (T2IR & (1U << 4)) {

        // Check if the DIP30 pin is HIGH → Rising edge
        if (FIO0PIN & (1U << 4)) {
            startTime = T2CR0; // Record start time
            newPulseReady = 0;
        }
        else {
            endTime = T2CR0; // Record end time
            newPulseReady = 1; // Signal main() that measurement is ready
        }

        T2IR = (1U << 4); // Clear the capture interrupt flag
    }
}

/**
 * @brief Configures Timer 2 for capture input on DIP30 and sets up
 * DIP5–DIP11 for 7-segment output.
 */
void setup_capture_and_display(void) {
    // 1. Power on Timer 2
    PCONP |= PCTIM2;

    // 2. Set PCLK for Timer 2 = CCLK (4 MHz)
    PCLKSEL1 |= PCLK_TIMER2;

    // 3. Set Prescaler to 0 (TC increments at PCLK speed)
    T2PR = 0;

    // 4. Use Timer mode (not Counter mode)
    T2CTCR = 0x00;

    // 5. Configure 7-Segment pins (DIP5–DIP11) as outputs
    FIO0DIR |= ALL_SEGMENTS;

    // 6. Configure DIP30 (P0.4) as CAP2.0 input pin
    PINSEL0 |= (0b11U << 8); // DIP30 → CAP2.0

    // 7. Enable capture on rising + falling edges with interrupt
    T2CCR = (1U << 0) | (1U << 1) | (1U << 2);

    // 8. Enable Timer 2 interrupt in NVIC
    ISER0 |= ISE_TIMER2;

    // 9. Reset and enable Timer 2
    T2TCR = (1U << 1); // Reset
    T2TCR = 0;         // Release reset
    T2TCR = (1U << 0); // Enable
}

// ------------------------------------------------------------------
// --- Main Function ---
// ------------------------------------------------------------------

int main(void) {
    unsigned int diff = 0;
    unsigned int seconds = 0;

    // --- Configure all hardware ---
    setup_capture_and_display(); // Sets up Timer 2, DIP30 input, and 7-segment display
    setup_pulse_generator();     // Sets up Timer 3 for DIP28 output

    // --- Hardware Connections ---
    // 1. Connect DIP28 → DIP30 with a jumper wire.
    // 2. Connect the 7-Segment display to DIP5–DIP11 (segments A–G)
    //    through 220 Ω resistors to a common-cathode display. one resistor per segment

    while(1) {
        // Wait until the ISR indicates a new pulse measurement is ready
        if (newPulseReady == 1) {
            newPulseReady = 0; // Clear flag

            // Calculate pulse duration
            diff = endTime - startTime;

            // Convert from ticks to seconds (4 MHz clock)
            seconds = diff / 4000000;

            // Clear the 7-segment display
            FIO0CLR = ALL_SEGMENTS;

            // Display the measured seconds (expected = 2)
            switch (seconds) {
                case 1: FIO0SET = (SEG_B | SEG_C); break;
                case 2: FIO0SET = (SEG_A | SEG_B | SEG_G | SEG_E | SEG_D); break;
                case 3: FIO0SET = (SEG_A | SEG_B | SEG_G | SEG_C | SEG_D); break;
                case 4: FIO0SET = (SEG_F | SEG_G | SEG_B | SEG_C); break;
                case 5: FIO0SET = (SEG_A | SEG_F | SEG_G | SEG_C | SEG_D); break;
                case 6: FIO0SET = (SEG_A | SEG_F | SEG_E | SEG_D | SEG_C | SEG_G); break;
                case 7: FIO0SET = (SEG_A | SEG_B | SEG_C); break;
                case 8: FIO0SET = (SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G); break;
                case 9: FIO0SET = (SEG_A | SEG_F | SEG_G | SEG_B | SEG_C | SEG_D); break;
                default: FIO0SET = (SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F); // Display 0
            }
        }
    }
}
