#ifndef _RF24_H
#define _RF24_H

#include <common/include/common.h>
#include <spi_lib/include/spi.h>

/* API parameters */
#define RF24_BAUD_RATE         9600
#define RF24_CIRC_BUFF_SIZE    20   
extern uInt8_t ce;
extern uInt8_t csn;


typedef enum
{
    RF24_1MBPS = 0,
    RF24_2MBPS,
    RF24_250KBPS
} rf24_datarate_e;


typedef enum
{
    RF24_PA_MIN = 0,
    RF24_PA_LOW,
    RF24_PA_HIGH,
    RF24_PA_MAX,
    RF24_PA_ERROR
} rf24_pa_dbm_e;

typedef struct {
    uInt8_t bufferrf[RF24_CIRC_BUFF_SIZE]; /**< circular buffer */
    uInt8_t idx_readrf;       /**< writer index modulo the size of buffer */
    uInt8_t idx_writerf;      /**< reader index modulo the size of buffer */
    uInt8_t nb_eltrf;         /**< current number of elements inside the buffer */
} circ1_buffer_trf;


extern void delay_1msrf(void);

void rf24_init(uInt8_t ckp, uInt8_t cke);
void nrf_read_register_buf(uint8_t reg, uint8_t *buf, uint8_t len);

void nrf_write_register(uint8_t reg, uint8_t value);
void nrf_write_register_bytes(uint8_t reg, const uint8_t *data, uint8_t len);

void rf24_write(const uint8_t *data, uint8_t len);
void nrf_flush_tx(void);

uInt8_t nrf_read_register(uint8_t reg);


void rf24_read(uInt8_t *str_buf, uInt8_t buf_limit);


void radio_setPALevel(uint8_t level);
void radio_setDataRate(uint8_t rate);
void radio_stopListening(void);
void radio_setChannel(uint8_t channel);
void radio_openWritingPipe(const char *address);

#define rf24_tx_busy()


#define rf24_rx_ready()

#endif 


















