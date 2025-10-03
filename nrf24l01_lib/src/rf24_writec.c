#include <nrf24l01_lib/include/RF24.h>

void nrf_write_register(uint8_t reg, uint8_t value) {
    LATA &= ~(1 << csn);
    spi1_writec(0x20 | reg); // 0x20 = write command
    spi1_writec(value);
    LATA |= (1 << csn) ;
}

void nrf_write_register_bytes(uint8_t reg, const uint8_t *data, uint8_t len) {
    LATA &= ~(1 << csn);
    spi1_writec(0x20 | reg);
    for (uint8_t i = 0; i < len; i++) spi1_writec(data[i]);
    LATA |= (1 << csn) ;
}