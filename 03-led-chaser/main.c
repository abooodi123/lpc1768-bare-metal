/* LED chaser on the four on-board LEDs, controlled by three buttons.
 *
 *   p5  (P0.9)  pause / resume
 *   p8  (P0.6)  reverse direction
 *   p11 (P0.18) speed up, wrapping back to the slowest speed
 *
 * Buttons raise falling-edge GPIO interrupts. The step delay comes from the
 * Repetitive Interrupt Timer (RIT), and the CPU sleeps while it waits. */

/* GPIO */
#define FIO0DIR     *((volatile unsigned int *) 0x2009C000)  // Port 0 direction
#define FIO1DIR     *((volatile unsigned int *) 0x2009C020)  // Port 1 direction
#define FIO1SET     *((volatile unsigned int *) 0x2009C038)  // Port 1: write 1 to drive high
#define FIO1CLR     *((volatile unsigned int *) 0x2009C03C)  // Port 1: write 1 to drive low

/* GPIO interrupts, port 0 (share the EINT3 vector) */
#define IO0IntStatF *((volatile unsigned int *) 0x40028088)  // Falling-edge status
#define IO0IntClr   *((volatile unsigned int *) 0x4002808C)  // Write 1 to clear
#define IO0IntEnF   *((volatile unsigned int *) 0x40028094)  // Falling-edge enable

#define NVIC_ISER0  *((volatile unsigned int *) 0xE000E100)

/* Repetitive Interrupt Timer */
#define RICOMPVAL   *((volatile unsigned int *) 0x400B0000)  // Compare value
#define RICTRL      *((volatile unsigned int *) 0x400B0008)
#define RICOUNTER   *((volatile unsigned int *) 0x400B000C)  // 32-bit up counter
#define RICTRL_INT  (1U << 0)   // Interrupt flag, write 1 to clear
#define RICTRL_EN   (1U << 3)   // Timer enable

/* Power and clock */
#define PCONP       *((volatile unsigned int *) 0x400FC0C4)
#define PCRIT       (1U << 16)
#define PCLKSEL1    *((volatile unsigned int *) 0x400FC1AC)
#define RIT_MASK_4  (3U << 26)  // 00 = CCLK/4

/* Delays in RIT ticks: 4 MHz reset clock / 4 = 1 MHz, so 1 tick = 1 us */
#define DEFAULT_DELAY    (1000000)  // 1 s per LED
#define DELAY_DECREMENT  (50000)    // 50 ms faster per press
#define MINIMUM_DELAY    (10000)    // 10 ms

/* Pin masks */
#define PIN5    (1U << 9 )
#define PIN8    (1U << 6 )
#define PIN11   (1U << 18)
#define LED1    (1U << 18)
#define LED2    (1U << 20)
#define LED3    (1U << 21)
#define LED4    (1U << 23)

static volatile int delay  = DEFAULT_DELAY;
static volatile unsigned int LEDs[] = {LED1, LED2, LED3, LED4};

/* Set by the interrupt handlers, consumed by the main loop */
static volatile int paused = 0;
static volatile int INT_logic_flag = 0;
static volatile int rit_done = 0;
static volatile int btn_reverse_pressed = 0;
static volatile int btn_speed_pressed   = 0;

void project_init(void){
	/* After reset these pins are already GPIO with pull-ups enabled, so
	 * PINSEL and PINMODE keep their default values. */
	FIO0DIR  	&= ~(PIN5 | PIN8 | PIN11);
	FIO1DIR  	|=  (LED1 | LED2 | LED3 | LED4);
	IO0IntEnF	|= (PIN5 | PIN8 | PIN11);

	PCONP 	   	|= PCRIT;
	PCLKSEL1 	&= ~RIT_MASK_4;
	RICTRL       = RICTRL_INT;            // RIT is enabled after reset: stop it, clear its flag

	NVIC_ISER0	 = (1U << 21) | (1U << 29);   // IRQ 21: EINT3 (GPIO), IRQ 29: RIT
}

void RIT_IRQHandler(void) {
    RICTRL = RICTRL_INT;    // Clear the flag and stop the timer
    rit_done = 1;
}

void EINT3_IRQHandler(void) {
    if (IO0IntStatF & PIN5) {
        IO0IntClr = PIN5;
        paused ^= 1;
    }
    if (IO0IntStatF & PIN8) {
        IO0IntClr = PIN8;
        btn_reverse_pressed = 1;
    }
    if (IO0IntStatF & PIN11) {
        IO0IntClr = PIN11;
        btn_speed_pressed = 1;
    }
    INT_logic_flag = 1;
}

/* Applies the effect of the reverse and speed buttons. */
void interrupt_logic(void) {
    if (btn_reverse_pressed) {
        btn_reverse_pressed = 0;
        for (int i = 0; i < 2; i++) {
            unsigned int tmp = LEDs[i];
            LEDs[i]     = LEDs[3 - i];
            LEDs[3 - i] = tmp;
        }
    }

    if (btn_speed_pressed) {
        btn_speed_pressed = 0;
        delay -= DELAY_DECREMENT;
        if (delay <= MINIMUM_DELAY)
            delay = DEFAULT_DELAY;
    }
}

/* Waits for one step, or returns early if a button was pressed. */
void RIT_timer(void) {
    rit_done = 0;
    RICOMPVAL = delay;
    RICOUNTER = 0;
    RICTRL = RICTRL_INT | RICTRL_EN;

    /* Interrupts are masked between checking the flags and sleeping, so one that
     * arrives in between is not missed: WFI still wakes on a pending interrupt. */
    __asm volatile ("cpsid i");
    while (!INT_logic_flag && !rit_done) {
        __asm volatile ("wfi");
        __asm volatile ("cpsie i\n isb\n cpsid i");   // let the handler run
    }
    __asm volatile ("cpsie i");

    RICTRL = RICTRL_INT;    // Stop the timer
}

static void run_led_sequence(void){
	for(int i = 0; i < 4; ++i){
		if(INT_logic_flag){
			INT_logic_flag = 0;
			interrupt_logic();
			return;                 // restart with the new settings
		}
		unsigned int led = LEDs[i];
		FIO1SET = led;
		RIT_timer();
		FIO1CLR = led;
	}
}

int main(void){
	project_init();

	while(1){
		if (!paused)
			run_led_sequence();
	}
}
