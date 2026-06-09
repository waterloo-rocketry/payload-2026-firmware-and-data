#include "SPI.h" // GIVES ACCESS TO SPI_SENDCOMMAND(), PULL_DAC_CS_LOW(), PULL_DAC_CS_HIGH()
#include "SPI_DAC.h" // for function declarations
#include "stm32g4xx_hal.h" //imports STM32 definitions

//initialization function
void SPI_DAC_INIT(void)
{
    PULL_DAC_CS_HIGH(); //from datasheet: CS high = communication inactive (default), CS low = communication active (talking to DAC)
}


void SPI_DAC_WRITE(uint8_t command, uint16_t value) // 16-bit value DAC will receive to output voltage corresponding to this value
{
    //keep only lowest 4 bits
    command &= 0x0F;

    //keep only lowest 12 bits -- MCP4921 is a 12-bit dac anyway
    value &= 0x0FFF;

    //build full 16bit word
    // replaces command that was hardcoded
    uint16_t word = 
        ((uint16_t)command << 12) |
        value;

    //split into two bytes
    uint8_t upper_byte = (word >> 8) & 0xFF;
    uint8_t lower_byte = word & 0xFF;


    PULL_DAC_CS_LOW(); // communicating with DAC

    //sends first and second half of note
    SPI_SendCommand(upper_byte);
    SPI_SendCommand(lower_byte);

    PULL_DAC_CS_HIGH();
}