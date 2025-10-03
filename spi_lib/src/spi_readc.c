#include <spi_lib/include/spi.h>

uint8_t spi1_readc(void) {
    SSP1BUF = 0xFF; // Send dummy data to initiate clock
    while(!SSP1STATbits.BF); // Wait until received
    return SSP1BUF; // Return received data
}
