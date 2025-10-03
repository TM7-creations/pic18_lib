#include <nrf24l01_lib/include/RF24.h>

void rf24_write(const uint8_t *data, uint8_t len) {
    const uint8_t* current = data;
    uint8_t blank_len = 0;
    // Define your payload size (static, e.g., 32)
    const uint8_t payload_size = 32;
    if (len > payload_size) {
        len = payload_size;
    } else {
        blank_len = payload_size - len;
    }
       
    //LATA |= (1 << ce) ;
    while (nrf_read_register(0x17) & (1 << 5));
    //LATA &= ~(1 << ce);
    LATA &= ~(1 << csn);
    spi1_writec(0xA0); // W_TX_PAYLOAD
    
    len--;
    while (len--) {
        spi1_writec(*current++);
    }
    // Send blank padding if needed
    while (blank_len--) {
        spi1_writec(0x00);
    }
    spi1_writec(0x00);
    
    LATA |= (1 << csn) ;
    LATA |= (1 << ce) ;
    for (int kk=0; kk<15; kk++){
        delay_1msrf();
    }
    LATA &= ~(1 << ce);
}
