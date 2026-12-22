/* Reads acceleration from an ADXL345 over SPI.
 * The latest values are kept in x_axis, y_axis and z_axis, which can be watched
 * in a debugger. */

#include "adxl345.h"
#include "clock.h"

volatile int16_t x_axis, y_axis, z_axis;

int main(void) {
    clock_init_100mhz();
    setup_spi();
    adxl_init();

    while (1) {
        x_axis = adxl_read_axis(ADXL_DATAX0);
        y_axis = adxl_read_axis(ADXL_DATAY0);
        z_axis = adxl_read_axis(ADXL_DATAZ0);

        for (volatile int i = 0; i < 100000; i++);   // simple delay between readings
    }
}
