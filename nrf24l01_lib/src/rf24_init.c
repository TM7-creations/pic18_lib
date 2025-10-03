
#include <nrf24l01_lib/include/RF24.h>

uInt8_t ce = 4;
uInt8_t csn = 5;
static uint8_t tx_address[5];

void rf24_init(uInt8_t ce_pin, uInt8_t csn_pin)
{
    // Setup SPI
    spi1_init(0, 1); // CKP=0, CKE=1 (SPI mode 0)

    ce = ce_pin;
    csn = csn_pin;
    TRISA &= ~(1 << ce);
    TRISA &= ~(1 << csn);
    
    ANSELA &= ~(1 << ce);
    ANSELA &= ~(1 << csn);
    
    LATA &= ~(1 << ce);
    LATA |= (1 << csn) ;
    
    LATA |= (1 << ce) ;
    for (int kk=0; kk<20; kk++){
        delay_1msrf();
    }
    LATA &= ~(1 << ce);
    
    for (int kk=0; kk<5; kk++){
        delay_1msrf();
    }

    nrf_write_register(0x00, 0x0E); // CONFIG: Power up, CRC on, TX mode
    nrf_write_register(0x01, 0x3F); // EN_AA: Enable auto-ack on all pipes
    nrf_write_register(0x02, 0x03); // EN_RXADDR: Enable pipe 0
    nrf_write_register(0x03, 0x03); // SETUP_AW: 5-byte address
    nrf_write_register(0x04, 0x5F); // SETUP_RETR: 3 retries
    nrf_write_register(0x05, 100 & 0x7F);   // RF_CH: Channel 76
    nrf_write_register(0x06, 0x07); // RF_SETUP: 1 Mbps, 0 dBm
    nrf_write_register(0x11, 0x20);    // RX_PW_P0: expected payload size
}

void radio_setPALevel(uint8_t level) {
    uInt8_t setup = nrf_read_register(0x06) & 0xF9;
    uInt8_t ar = RF24_PA_MIN;
    switch (level) {
        case RF24_PA_MIN:  setup |= 0x00; break;
        case RF24_PA_LOW:  setup |= 0x02; break;
        case RF24_PA_HIGH: setup |= 0x04; break;
        case RF24_PA_MAX:  setup |= 0x06; break;
    }
    nrf_write_register(0x06, setup);
}

void radio_setDataRate(uint8_t rate) {
    uint8_t setup = nrf_read_register(0x06);
    setup &= ~(1 << 5 | 1 << 3);
    if (rate == RF24_250KBPS) setup |= (1 << 5);
    else if (rate == RF24_2MBPS) setup |= (1 << 3);
    nrf_write_register(0x06, setup);
}

void radio_openWritingPipe(const char *address) {
    for (int i = 0; i < 5; i++) tx_address[i] = address[i];
    nrf_write_register_bytes(0x10, tx_address, 5);
    nrf_write_register_bytes(0x0A, tx_address, 5);
}

void radio_stopListening(void) {
    LATA &= ~(1 << ce);
    uint8_t config = nrf_read_register(0x00);
    config &= ~(1 << 0); // Clear PRIM_RX
    nrf_write_register(0x00, config);
}

void radio_setChannel(uint8_t channel) {
    nrf_write_register(0x05, channel & 0x7F); // 0?125 valid    
}


void nrf_flush_tx(void) {
    LATA &= ~(1 << csn);
    spi1_writec(0xE1); // FLUSH_TX command
    LATA |= (1 << csn);
}