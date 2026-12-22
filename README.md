# LPC1768 Bare-Metal Drivers and Examples

Eight small programs that drive the peripherals of an NXP LPC1768 (Arm Cortex-M3) directly through their registers: GPIO, interrupts, timers, PWM, ADC, DAC and SPI. There is no SDK, no RTOS and no C library, and each program takes about 1 KB of flash or less.

**Built with:** C, GNU Arm toolchain, GNU Make, mbed LPC1768 board

## Examples

| Example | What it does | Peripherals | Flash (bytes) |
|---|---|---|---:|
| [`01-blink`](01-blink) | Blinks an on-board LED | GPIO | 420 |
| [`02-button-led`](02-button-led) | Mirrors a digital input on an LED | GPIO input | 400 |
| [`03-led-chaser`](03-led-chaser) | Runs a light across four LEDs, with buttons to pause, reverse and speed up | GPIO interrupts, Repetitive Interrupt Timer, sleep mode | 1,000 |
| [`04-adc-dac-7seg`](04-adc-dac-7seg) | Shows a potentiometer level as a digit and repeats it as a voltage | ADC, DAC, 7-segment display | 1,024 |
| [`05-timer-match`](05-timer-match) | Toggles one LED from an interrupt and another purely in hardware | PLL (100 MHz), Timer 2 match output | 848 |
| [`06-pwm-fade`](06-pwm-fade) | Fades an LED up and down | PWM with latched duty updates | 604 |
| [`07-pulse-width-capture`](07-pulse-width-capture) | Generates a pulse with one timer, measures it with another and displays the result | Timer 3 match, Timer 2 capture | 948 |
| [`08-spi-accelerometer`](08-spi-accelerometer) | Reads X, Y and Z from an ADXL345 | SSP1 as SPI master | 1,120 |

Sizes include the vector table and startup code, built with GCC 13.2.

## Highlights

### A timer that measures another timer

![Timer 3 generates a 2-second pulse, Timer 2 timestamps both edges and the display shows 2](docs/pulse-capture.svg)

`07-pulse-width-capture` tests itself with one jumper wire. Timer 3 produces a 2-second pulse in hardware, Timer 2 saves a timestamp on each edge, and the display shows the measured time.

### More details

- **Interrupts and sleep.** In `03-led-chaser` the CPU sleeps with `WFI` between steps. Interrupts are masked while the flags are checked, so a button press that lands just before the sleep is not missed.
- **Hardware does the work.** In `05-timer-match` the timer toggles `P0.6` by itself through its match output, next to an interrupt-driven LED for comparison.
- **Sensor check.** `08-spi-accelerometer` reads the ADXL345 device ID first and lights LED1 if the sensor does not answer. A version of this driver feeds a live 3D view in [lpc1768-accelerometer-visualizer](https://github.com/abooodi123/lpc1768-accelerometer-visualizer).

## Wiring

Pins are given as mbed board pins.

| Example | Connections |
|---|---|
| `02-button-led` | Digital input on p5 |
| `03-led-chaser` | Buttons to GND on p5 (pause), p8 (reverse) and p11 (speed) |
| `04-adc-dac-7seg` | Potentiometer on p15; analog output on p18; common-cathode display: a=p6, b=p5, c=p9, d=p10, e=p11, f=p7, g=p8 |
| `05-timer-match` | External LED with a resistor on p8 |
| `06-pwm-fade` | LED with a resistor on p26 |
| `07-pulse-width-capture` | Jumper from p28 to p30; common-cathode display: segments a to g on p5 to p11 |
| `08-spi-accelerometer` | ADXL345: MOSI=p5, MISO=p6, SCK=p7, CS=p8 |

Use a series resistor (220 ohm) for each display segment.

## Repository layout

```
common/   Startup code, linker script, 100 MHz clock setup and shared build rules
01-…08-   One folder per example
```

The examples that do not call `clock_init_100mhz()` run at the 4 MHz clock the chip starts with.

## Build and flash

Requires `arm-none-eabi-gcc` and GNU Make (from a Unix-like shell such as Git Bash or MSYS2 on Windows).

```sh
make                     # build everything
make -C 03-led-chaser    # build one example
```

Copy the resulting `.bin` file to the board's USB drive and press reset.

## Limitations

- Button inputs are not debounced, so one press can occasionally register twice.
- `08-spi-accelerometer` keeps its readings in variables to be viewed in a debugger; it does not print them.
