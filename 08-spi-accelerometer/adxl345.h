#ifndef ADXL345_H
#define ADXL345_H

#include <stdint.h>

/* Low-byte register of each axis */
#define ADXL_DATAX0 (0x32)
#define ADXL_DATAY0 (0x34)
#define ADXL_DATAZ0 (0x36)

void setup_spi(void);          /* SSP1 as SPI master, mode 3, 2 MHz */
void adxl_init(void);          /* checks the device ID; on failure lights LED1 and halts */
void adxl_write(uint8_t reg_addr, uint8_t data);
uint8_t adxl_read(uint8_t reg_addr);
int16_t adxl_read_axis(uint8_t low_reg);

#endif /* ADXL345_H */
