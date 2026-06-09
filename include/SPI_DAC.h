#ifndef SPI_DAC_H
#define SPI_DAC_H

#include <stdint.h>
//typedef enum {
    

//} DAC_REG_ADDR;

void SPI_DAC_INIT(void);
void SPI_DAC_WRITE(uint8_t command,  uint16_t value);


#endif