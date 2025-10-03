#include <nrf24l01_lib/include/RF24.h>

uint8_t nrf_read_register(uint8_t reg) {
    LATA &= ~(1 << csn);
    spi1_writec(0x00 | (reg & 0x1F));
    uint8_t value = spi1_readc();
    LATA |= (1 << csn) ;
    return value;
}
void nrf_read_register_buf(uint8_t reg, uint8_t *buf, uint8_t len) {
    LATA &= ~(1 << csn);
    spi1_writec(0x00 | (reg & 0x1F));  // Read command
    for (uint8_t i = 0; i < len; i++) {
        buf[i] = spi1_readc();
    }
    LATA |= (1 << csn);
}