#include <spi_lib/include/spi.h>

void spi1_writec(uInt8_t data) {
    SSP1BUF = data; // Load data into buffer
    while(!SSP1STATbits.BF); // Wait until transmission is complete
}