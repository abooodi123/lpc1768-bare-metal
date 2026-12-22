/* Reads a potentiometer (p15), shows its level as a digit 0-9 on a 7-segment
 * display, and outputs a matching voltage on the DAC (p18). */

/* ========= Power and Clock Control Registers ========= */

// Peripheral Clock Selection Register 0
#define PCLKSEL0   *((volatile unsigned int*)0x400FC1A8)
// Each peripheral’s clock speed is selected here (from the main CPU clock).

// Power Control for Peripherals Register
#define PCONP      *((volatile unsigned int*)0x400FC0C4)
// Controls power to peripherals. Set a bit = peripheral ON, clear = OFF.

// ADC clock selection mask (sets ADC clock = CCLK)
#define PCLK_ADC   (0b01U << 24)

// Power/clock enable bit for ADC (PCONP[12])
#define PCADC      (1U << 12)

/* ========= GPIO Registers and Bit Masks ========= */

#define FIO0DIR    *((volatile unsigned int*)0x2009C000)  // Port0 direction register (0=input, 1=output)
#define PINMODE1   *((volatile unsigned int*)0x4002C044)  // Pin mode register for P0.16–P0.31

// Pin mode configuration (00=pull-up, 01=repeater, 10=none, 11=pull-down)
#define ADCPINMODE (0b10U << 14)  // P0.23 (AD0.0) → no pull-up/down
#define DACPINMODE (0b10U << 20)  // P0.26 (DAC)   → no pull-up/down

#define FIO0SET    *((volatile unsigned int*)0x2009C018)  // Write 1 → set pin(s) high
#define FIO0CLR    *((volatile unsigned int*)0x2009C01C)  // Write 1 → clear pin(s) low

// Pin mapping (for 7-segment display on Port0)
#define P5     (1U << 9)
#define P6     (1U << 8)
#define P7     (1U << 7)
#define P8     (1U << 6)
#define P9     (1U << 0)
#define P10    (1U << 1)
#define P11    (1U << 18)
#define P12    (1U << 17)
#define ALL_SEGMENTS (P5 | P6 | P7 | P8 | P9 | P10 | P11 | P12)

/* ========= Pin Function Select Registers ========= */

#define PINSEL1    *((volatile unsigned int*)0x4002C004)
// Configures alternate functions for pins P0.16–P0.31

#define ADC_FUNCTION  (0b01U << 14)  // Select P0.23 as AD0.0 (ADC input)  DIP15
#define DAC_FUNCTION  (0b10U << 20)  // Select P0.26 as DAC output

/* ========= ADC and DAC Registers ========= */

#define AD0CR    *((volatile unsigned int*)0x40034000)  // ADC control register
#define DACR     *((volatile unsigned int*)0x4008C000)  // DAC control register

#define ADC_CHANNEL0 (1U << 0)   // Enable ADC channel 0
#define ADCENABL     (1U << 21)  // ADC enable bit
#define START_CONVERSION (1U << 24)  // Writing 1 starts a new conversion immediately

#define AD0DR0   *((volatile unsigned int*)0x40034010)  // ADC0.0 result register
#define RES_READY (1U << 31)   // Done flag: set when conversion complete
#define RESULT   (0xFFF << 4)  // Bits [15:4] contain the 12-bit conversion result

//{b = P5 , a = P6 ,  f = P7 , g = P8 , c = P9 ,  d = P10 , e = P11 , dp = P12 }
void display0(void){
	FIO0SET = (P6 | P5 | P9 | P10 | P11 | P7); //Display "0" (segments a, b, c, d, e, f on)
}

void display1(void){
	FIO0SET = (P5 | P9); // Display "1" (segments b, c on)
}

void display2(void){
	FIO0SET = (P6 | P5 | P10 | P11 | P8); // Display "2" (segments a, b, d, e, g on)
}

void display3(void){
	FIO0SET = (P6 | P5 | P8 | P9 | P10); // Display "3" (segments a, b, g, c, d on)
}

void display4(void){
	FIO0SET = (P7 | P8 | P5 | P9); // Display "4" (segments f, g, b, c on)
}

void display5(void){
	FIO0SET = (P6 | P7 | P8 | P9 | P10); // Display "5" (segments a, f, g, c, d on)
}

void display6(void){
	FIO0SET = (P6 | P7 | P8 | P11 | P9 | P10); // Display "6" (segments a, f, g, e, c, d on)
}

void display7(void){
	FIO0SET = (P6 | P5 | P9); // Display "7" (segments a, b, c on)
}

void display8(void){
	FIO0SET = (P6 | P5 | P9 | P10 | P11 | P7 | P8); // Display "8" (segments a, b, c, d, e, f, g on)
}

void display9(void){
	FIO0SET = (P6 | P5 | P9 | P10 | P7 | P8); // Display "9" (segments a, b, c, d, f, g on)
}

void setup_program(void){
	PCLKSEL0 	|= PCLK_ADC;
	PCONP		|= PCADC;
	FIO0DIR 	|= ALL_SEGMENTS;
	PINSEL1 	|= (ADC_FUNCTION | DAC_FUNCTION);
	AD0CR		|= (ADC_CHANNEL0 | ADCENABL | START_CONVERSION);
	PINMODE1	|= (ADCPINMODE | DACPINMODE);
	DACR 		|= (1 << 16);   // set BIAS = 1
}

int getADCResult(void){
	return (AD0DR0 & RESULT) >> 4 ; //extract result
}
int getLevel(void){
	volatile unsigned int ADC_result =  getADCResult();
	volatile unsigned int level = (ADC_result * 9) / 4095;  // scale 0–4095 into 0–9
	return  level;
}

int main(void){
    setup_program();
    volatile int prevLevel = -1; // store last digit
	volatile int level;
	volatile unsigned int DAC_res;

    while(1){
        if((AD0DR0 & RES_READY)){
            level = getLevel();
            if (level != prevLevel) {
                // Clear old digit
                FIO0CLR = ALL_SEGMENTS;
				DAC_res = getADCResult() >> 2;
				DACR 	= (DACR & ~(0b1111111111<< 6)) | (DAC_res << 6);

                // Show new digit
                switch(level){
                    case 0: display0(); break;
                    case 1: display1(); break;
                    case 2: display2(); break;
                    case 3: display3(); break;
                    case 4: display4(); break;
                    case 5: display5(); break;
                    case 6: display6(); break;
                    case 7: display7(); break;
                    case 8: display8(); break;
                    case 9: display9(); break;
                    default: display0(); break;
                }

                prevLevel = level; // update
            }

            AD0CR |= START_CONVERSION; // start next conversion
        }
    }
}
