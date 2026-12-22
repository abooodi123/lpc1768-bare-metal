#include "clock.h"

/* ========================================================================== */
/* REGISTER DEFINITIONS                             */
/* ========================================================================== */

// --- System Control and Status (SCS) ---
// Address: 0x400FC1A0
// Purpose: Enables the external crystal.
// We use this to turn on the precise 12MHz Main Oscillator.
#define SCS        (*(volatile unsigned long *)0x400FC1A0)

// --- Clock Source Select (CLKSRCSEL) ---
// Address: 0x400FC10C
// Purpose: Selects the PLL input.
// 00 = Internal RC (4MHz), 01 = Main Osc (12MHz), 10 = RTC.
#define CLKSRCSEL  (*(volatile unsigned long *)0x400FC10C)

// --- PLL0 Control (PLL0CON) ---
// Address: 0x400FC080
// Purpose: Enables and connects the PLL.
// Bit 0 (PLLE) = Enable, Bit 1 (PLLC) = Connect.
// Changes here DO NOT happen until a Feed sequence is sent.
#define PLL0CON    (*(volatile unsigned long *)0x400FC080)

// --- PLL0 Configuration (PLL0CFG) ---
// Address: 0x400FC084
// Purpose: Multiplier M and divider N.
// Sets the speed. Formula: F_cco = (2 * M * Fin) / N.
// Changes here DO NOT happen until a Feed sequence is sent.
#define PLL0CFG    (*(volatile unsigned long *)0x400FC084)

// --- PLL0 Status (PLL0STAT) ---
// Address: 0x400FC088
// Purpose: PLL status (read-only).
// Used to check if the PLL is locked (Stable) via Bit 26 (PLOCK0).
#define PLL0STAT   (*(volatile unsigned long *)0x400FC088)

// --- PLL0 Feed (PLL0FEED) ---
// Address: 0x400FC08C
// Purpose: Commits PLL changes.
// You must write 0xAA then 0x55 here to finalize any changes to PLL0CON/CFG.
#define PLL0FEED   (*(volatile unsigned long *)0x400FC08C)

// --- CPU Clock Configuration (CCLKCFG) ---
// Address: 0x400FC104
// Purpose: Divides the PLL output for the CPU.
// Divides the fast PLL output (e.g., 300MHz) down to CPU speed (100MHz).
#define CCLKCFG    (*(volatile unsigned long *)0x400FC104)

// --- Flash Accelerator Configuration (FLASHCFG) ---
// Address: 0x400FC000
// Purpose: Flash access time.
// At 100MHz, the CPU is too fast for the Flash memory. We must set
// wait states (delays) here to prevent reading corrupted data (crashes).
#define FLASHCFG   (*(volatile unsigned long *)0x400FC000)

/* ========================================================================== */
/* HELPER FUNCTIONS                                 */
/* ========================================================================== */

/*
 * Function: pll0_feed
 * -------------------
 * Signals the hardware to accept changes made to PLL0CON or PLL0CFG.
 * The sequence 0xAA followed by 0x55 acts as a safety key.
 * If this sequence is interrupted, the changes are rejected.
 */
void pll0_feed(void) {
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;
}

/* ========================================================================== */
/* MAIN CLOCK INIT                                  */
/* ========================================================================== */

/*
 * Function: clock_init_100mhz
 * ---------------------------
 * Configures the LPC1768 to run at 100 MHz using the external 12 MHz crystal.
 * Includes Flash wait state configuration to prevent HardFaults.
 */
void clock_init_100mhz(void) {
    
    // --- STEP 1: Turn on the External Crystal ---
    // The chip starts on a 4MHz internal RC oscillator. We need the crystal.
    SCS |= (1 << 5);                // Bit 5 (OSCEN) = 1 (Enable Main Oscillator)
    while (!(SCS & (1 << 6)));      // Wait for Bit 6 (OSCSTAT) to become 1 (Ready)

    // --- STEP 2: Switch to the Crystal ---
    // Tell the system to use the Main Oscillator for the PLL.
    CLKSRCSEL = 0x01;               // 0x01 = Select Main Oscillator

    // --- STEP 3: Configure the PLL ---
    // Input: 12 MHz
    // Goal:  300 MHz Internal PLL Clock (F_cco)
    // Math:  F_cco = (2 * M * Fin) / N
    //        300   = (2 * 25 * 12) / 2
    // We need M=25, N=2.
    
    PLL0CON = 0x00;                 // Disconnect PLL first (Safety precaution)
    pll0_feed();                    // Apply disconnect
    
    // Set Multiplier (M) and Divider (N). 
    // Hardware requires writing (Value - 1).
    // M = 25 -> Write 24. N = 2 -> Write 1.
    PLL0CFG = ((2 - 1) << 16) | (25 - 1); 
    pll0_feed();                    // Apply config

    // --- STEP 4: Enable the PLL ---
    // Turn on the PLL, but don't connect it to the CPU yet.
    // It needs time to spin up and stabilize.
    PLL0CON = 0x01;                 // PLLE = 1 (Enable), PLLC = 0 (Disconnect)
    pll0_feed();                    // Apply enable

    // --- STEP 5: Set CPU Divider ---
    // The PLL is producing 300 MHz. The CPU max is 100 MHz.
    // We need to divide by 3.
    // Register value is (Divisor - 1), so we write 2.
    CCLKCFG = 2;                    // CCLK = F_cco / 3 = 100 MHz

    // --- STEP 5.5: Flash wait states ---
    // Before we hit 100 MHz, we must tell Flash memory to be slower.
    // Without this, the CPU reads garbage data and crashes immediately.
    // We set bits 15:12 to 0x4 (Binary 0100).
    // This tells the CPU: "Wait 5 cycles for every Flash read".
    FLASHCFG = (FLASHCFG & ~0xF000) | 0x4000; 

    // --- STEP 6: Wait for Lock ---
    // Wait for the PLL to confirm it is stable at 300 MHz.
    while (!(PLL0STAT & (1 << 26))); // Wait for PLOCK0 bit to be 1

    // --- STEP 7: Connect the PLL ---
    // The PLL is stable, Flash is configured. It is safe to switch.
    PLL0CON = 0x03;                 // PLLE = 1 (Enable) + PLLC = 1 (Connect)
    pll0_feed();                    // Apply connection
    
    // System is now running at 100 MHz!
}
