													/*Registers addreses to control the 4 LEDs*/
													
//The direction control bit in FIO0DIR register is effective only when the GPIO function is selected for a pin.												
#define PINSEL2 	*((volatile int *) 0x4002C008) //The PINSEL0 register controls the functions of the lower half of Port 0. 
#define PINSEL3 	*((volatile int *) 0x4002C00C) //  The PINSEL1 register controls the functions of the upper half of Port 0.
/*1. 
	This register will be used to set the direction of the 4-LEDs to output mode
	*/
#define FIO1DIR		*((volatile int *) 0x2009C020)

/*2.
	This register is used to produce a HIGH level output at the port pins configured as GPIO in an OUTPUT mode.
	Writing 1 produces a HIGH level at the corresponding port pins. 
	Writing 0 has no effect. If any pin is configured as an input or a secondary function, writing 1 to the corresponding bit in the FIOxSET has no effect.
*/
#define FIO1SET		*((volatile int *) 0x2009C038) 

/*3.
	This register is used to produce a LOW level output at port pins configured as GPIO in an OUTPUT mode.
	Writing 1 produces a LOW level at the corresponding port pin and clears the corresponding bit in the FIOxSET register.
	Writing 0 has no effect. If any pin is configured as an input or a secondary function, writing to FIOxCLR has no effect.
*/
#define FIO1CLR		*((volatile int *) 0x2009C03C)
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

													/*Registers addreses 2 Input pins*/


//The direction control bit in FIO0DIR register is effective only when the GPIO function is selected for a pin.
#define PINSEL0 	*((volatile int *) 0x4002C000) //The PINSEL0 register controls the functions of the lower half of Port 0. 
#define PINSEL1 	*((volatile int *) 0x4002C004) //  The PINSEL1 register controls the functions of the upper half of Port 0.
/*1. 
	This register will be used to set the direction of the 2-input pins to input mode
	*/
#define FIO0DIR		*((volatile int *) 0x2009C000) // for setting the pins to inputs direction


/*2.

Reading from FIOxPIN:
	This register provides the value of port pins that are configured to perform only digital functions.
	If a pin has an analog function as one of its options, the pin state cannot be read if the analog configuration is selected.
	The register reflects the logical state of the pin, whether it is configured as an input, an output, or an alternate digital function (e.g., UART or PWM).
	You can read the pin's state regardless of its direction (input or output). If configured as an input, it reads the voltage level on the pin.
	If configured as an output, it reads the state of the output driver. 
	Any configuration of that pin will allow its current logic state to be read from the corresponding FIOxPIN register.
	
Writing to FIOxPI: 
	Writing to the FIOxPIN register provides a convenient way to set the entire port's output value in a single operation, which can be faster than using separate set and clear registers

	When you write a value to FIOxPIN, the entire value is loaded into the port's output register. This is an all-or-nothing operation, affecting all pins on that port. This is a contrast to the FIOxSET and FIOxCLR registers, which allow for selective modification of individual bits.
	
	This can be a risky operation if you only intend to change a single pin. Because it overwrites the entire port output, it will also change the state of any other pins on the same port that you did not intend to modify.
*/

#define FIO0PIN		*((volatile int *) 0x2009C034) // for reading the inputs pins state
#define IO0IntEnF	*((volatile int *) 0x40028094) // GPIO port 0 Interrupt Enable for Falling edge
#define IO0IntClr	*((volatile int *) 0x4002808C)  //  Writing a 1 into a bit in this write-only register clears any interrupts for the corresponding port 0 pin.
#define IO0IntStatF	*((volatile int *) 0x40028088)
#define	PINMODE0 	*((volatile int *) 0x4002C040) // This register controls pull-up/pull-down resistor configuration for Port 0 pins 0 to 15.
#define	PINMODE1 	*((volatile int *) 0x4002C044) // This register controls pull-up/pull-down resistor configuration for Port 0 pins 16 to 31.


#define NVIC_ISER0   *((volatile int*)0xE000E100U) // The ISER0 register allows enabling the first 32 peripheral interrupts.


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



															/*Registers for the  Repetitive Interrupt Timer (RIT)*/ 

#define RICOMPVAL	*((volatile int*) 0x400B0000)	// Compare register. Holds the compare value which is compared to the counter. Reset Value  = 0xFFFFFFFF
#define RICTRL 		*((volatile int*) 0x400B0008)
#define RICOUNTER	*((volatile int*) 0x400B000C)   //32-bit up counter. Counts continuously. Can be loaded to any value in software.

#define RICTRL_INT      (1U << 0)   // Bit 0: Interrupt flag (W1C): This bit is set to 1 by hardware whenever the counter value equals the masked 
									//compare value specified by the contents of RICOMPVAL and RIMASK registers.
									//Writing a 1 to this bit will clear it to 0. Writing a 0 has no effect.
									
#define RICTRL_EN 	(1U << 3) // enable bit

#define RIT_DEFUALT_CLK_FREQ		(1000000) // assuming RIT-CLK frequency is CPU/4 = 4Mhz/4 = 1MHz
#define DEFULT_COMPARE_VALUE 		(RIT_DEFUALT_CLK_FREQ) // 1s default delay of the leds sequence
#define DECREMNT_DELAY_IN_CYCLES	(50000) // 200000 cycles == 200ms
#define MINIMUM_DELAY				(10000)// 100000 cycles == 100ms
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////  

														             /*Bits Masks*/

#define PIN5 	(1U << 9 ) //bit 9 resbonsibble for pin5 for off/on
#define PIN8 	(1U << 6 ) //bit 6 resbonsibble for pin8 for revese-enabling
#define PIN11	(1U << 18) //bit 18 resbonsibble for pin11 for SpeedUp
#define	LED1 	(1U << 18) //bit 18 resbonsibble for LED1
#define LED2	(1U << 20) //bit 20 resbonsibble for LED2
#define LED3	(1U << 21) //bit 21 resbonsibble for LED3
#define LED4	(1U << 23) //bit 23 resbonsibble for LED4
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//Power Control for Peripherals register
#define PCONP 	*((volatile unsigned int*)0x400FC0C4) //The PCONP register allows turning off selected peripheral functions for the purpose of saving power
#define PCRIT 	(1U << 16) //Repetitive Interrupt Timer power/clock control bit.
//Peripheral Clock Selection registers 0 and 1 
#define PCLKSEL1 	*((volatile unsigned int*)0x400FC1AC) // we used the PCLKSEL1 and not the 0 because the RIT is in the PCLKSEL1
#define RIT_MASK_4	(3U << 26)


static volatile int delay  = DEFULT_COMPARE_VALUE; // 1s default delay
static volatile int LEDs[] = {LED1, LED2, LED3, LED4};

static volatile int off_on_flag = 0;
static volatile int reverse_flag = 0;
static volatile int INT_logic_flag = 0;
static volatile int rit_done = 0;
// Flags set by ISR, consumed by main logic
static volatile int btn_onoff_pressed   = 0;
static volatile int btn_reverse_pressed = 0;
static volatile int btn_speed_pressed   = 0;


void project_init(void);
void RIT_IRQHandler(void);
void EINT3_IRQHandler(void);
void interrupt_logic(void);
void RIT_timer(void);
static inline void set_leds_sequence(void);

int main(void){
	project_init();
	
	while_loop:
		while(1){
			if (off_on_flag) 
				goto while_loop;    // restart loop immediately
			else if(reverse_flag){
				reverse_flag = 0;
				goto while_loop;
			}

				set_leds_sequence();
				
			}
}



void project_init(void){
	PINSEL0  	&= ~(PIN5 | PIN8);  // Clear bits for P0.X → select GPIO function (00 is for the GPIO function) of lower-half
	PINSEL1  	&= ~(PIN11);  // Clear bits for P0.X → select GPIO function (00 is for the GPIO function) of upper-half
	PINSEL3  	&= ~(LED1 | LED2 | LED3 | LED4);  // Clear bits for P1.X → select GPIO function (00 is for the GPIO function) of upper-half
	FIO0DIR  	&= ~(PIN5 | PIN8 | PIN11); // set input pins in the MCU to input Mode
	FIO1DIR  	|=  (LED1 | LED2 | LED3  | LED4 );  // bit-wise Oring to set All LEDs pins in the MCU to Output Mode
	PINMODE0 	&= ~(PIN5 | PIN8);  // Enable pull-up on P0.x of lower-half
	PINMODE1  	&= ~(PIN11);  // Enable pull-up on P0.x of upper-half
	IO0IntEnF	|= (PIN5 | PIN8 | PIN11); //enable falling-edge itterupt on P0.x pins
	NVIC_ISER0	|= (1 << 21); // Enable IRQ 21 (EINT3) resbonsibble for both GPIO enabled intterupts and External interrupts
	NVIC_ISER0 	|= (1 << 29) ; // Enable IRQ 29 (ISE_RIT) resbonsibble for Repetitive Interrupt Timer Interrupt Enable
	PCONP 	   	|= PCRIT;		//Enable the peripheral Repetitive Interrupt Timer power/clock control bit
	PCLKSEL1 	&= ~RIT_MASK_4 ; //  Peripheral clock selection for Repetitive Interrupt Timer.00 → peripheral clock = CCLK/4
}

void RIT_IRQHandler(void) {
    RICTRL |= RICTRL_INT;   // Clear interrupt flag (W1C)
    RICTRL &= ~RICTRL_EN;   // Stop the timer
    rit_done = 1;           // Tell main code the timer has finished
}

void EINT3_IRQHandler(void) {
    // Button for ON/OFF
    if (IO0IntStatF & PIN5) {
        IO0IntClr = PIN5;               // clear interrupt flag
        btn_onoff_pressed = 1;          // mark button pressed
		off_on_flag ^= 1;   // always request restart of LED loop

    }

    // Button for REVERSE
    if (IO0IntStatF & PIN8) {
        IO0IntClr = PIN8;               
        btn_reverse_pressed = 1;
		reverse_flag = 1;
    }

    // Button for SPEED
    if (IO0IntStatF & PIN11) {
        IO0IntClr = PIN11;              
        btn_speed_pressed = 1;
    }
	INT_logic_flag = 1;

}


void interrupt_logic(void) {
    // ON/OFF pressed
    if (btn_onoff_pressed) {
        btn_onoff_pressed = 0;     // clear flag
    }

    // REVERSE pressed
    if (btn_reverse_pressed) {
        // reverse LED sequence
        int tmp;
        for (int i = 3; i >= 0; i--) {
            for (int j = 0; j < i; j++) {
                tmp       = LEDs[j];
                LEDs[j]   = LEDs[j+1];
                LEDs[j+1] = tmp;
            }
        }
        btn_reverse_pressed = 0; // clear flag
    }

    // SPEED pressed
    if (btn_speed_pressed){
        delay -= DECREMNT_DELAY_IN_CYCLES;
		if (delay <= MINIMUM_DELAY) 
			delay = DEFULT_COMPARE_VALUE;  // wrap back to default
        btn_speed_pressed = 0; // clear flag
    }
}

	
    
static inline void cpu_sleep(void) {
    __asm volatile ("wfi");
}

void RIT_timer(void) {
    rit_done = 0;           // Reset flag before starting
	
	RICOMPVAL = delay;
    RICOUNTER = 0;          // Reset counter
    RICTRL |= RICTRL_INT;   // Clear any stale flag
    RICTRL |= RICTRL_EN;    // Enable timer (starts counting)

    while (1) {
        // If GPIO ISR requested restart → abort immediately
        if (INT_logic_flag) {
            RICTRL &= ~RICTRL_EN;   // stop timer 
            RICTRL |= RICTRL_INT;  // clear interrupt flag (write 1)   
            return;
        }

        // If timer finished → normal exit
        if (rit_done) {
            rit_done = 0;   // reset for next use
            return;
        }

       cpu_sleep();   // instead of __WFI(); // wait for interrupt:  sleep until next interrupt
	}

}



static inline void set_leds_sequence(void){
	for(int i = 0; i < 4; ++i){
		if(INT_logic_flag){
			INT_logic_flag = 0;
			interrupt_logic();	// apply the button effect
			return;				// abort the sequence immediately
		}
		FIO1SET |= LEDs[i];
		RIT_timer(); // also while we are in delay we want to put the proccessor to sleep. ir wakes up in 2 scenarioes: if times ends or GPIO interrupt
		FIO1CLR |= LEDs[i];
	}
}
