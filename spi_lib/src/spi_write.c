#include <spi_lib/include/spi.h>

void spi1_write(const uInt8_t *str) {
    while (*str){
        spi1_writec(*str);
        str++;
    }
}
