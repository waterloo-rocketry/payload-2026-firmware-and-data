#include "SPI.h" // GIVES ACCESS TO SPI_SENDCOMMAND(), PULL_DAC_CS_LOW(), PULL_DAC_CS_HIGH()
#include "SPI_DAC.h" // for function declarations
#include "stm32g4xx_hal.h" //imports STM32 definitions

//initialization function
void SPI_DAC_INIT(void)
{
    PULL_DAC_CS_HIGH(); //from datasheet: CS high = communication inactive (default), CS low = communication active (talking to DAC)
}


void SPI_DAC_SET_VALUE(uint16_t value) // 16-bit value DAC will receive to output voltage corresponding to this value
{
    uint16_t command; //blank command set up to store # (unsignedinteger16bits)

    // Limit to 12 bits
    value &= 0x0FFF; 

    // Build command word
    command = //build 16-bit note --> [4 instruction bits][12 data bits]
        // four configuration bits (instructions bits) from datasheet 0111____________
        (0 << 15) |   // write command
        (1 << 14) |   // buffered
        (1 << 13) |   // gain = 1x
        (1 << 12) |   // active mode
        value; //fill remaining 12 spaces with data bits

    // dac wants 16, but function (SPI_SendCommand) sends 8 at a time --> split 16 into 8
    uint8_t upper_byte = (command >> 8) & 0xFF; //take first 8 bits
    uint8_t lower_byte = command & 0xFF; //take second 8bits
    

    PULL_DAC_CS_LOW(); // communicating with DAC

    //sends first and second half of note
    SPI_SendCommand(upper_byte);
    SPI_SendCommand(lower_byte);

    PULL_DAC_CS_HIGH();
}