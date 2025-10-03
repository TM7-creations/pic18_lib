#ifndef _SPI1_H
#define _SPI1_H

#include <common/include/common.h>

/* API parameters */
#define SPI1_BAUD_RATE         9600
#define SPI1_CIRC_BUFF_SIZE    20   
#define SPI1_ECHO              1
#define SPI1_ECHO_OFF          0


typedef struct {
    uInt8_t bufferspi[SPI1_CIRC_BUFF_SIZE]; /**< circular buffer */
    uInt8_t idx_readspi;       /**< writer index modulo the size of buffer */
    uInt8_t idx_writespi;      /**< reader index modulo the size of buffer */
    uInt8_t nb_eltspi;         /**< current number of elements inside the buffer */
} circ1_buffer_tspi;




void spi1_init(unsigned ckp, unsigned cke);


void spi1_writec(uInt8_t data);


void spi1_write(const uInt8_t *str);


uInt8_t spi1_readc(void);


void spi1_read(uInt8_t *str_buf, uInt8_t buf_limit);


#define spi1_tx_busy()

 
#define spi1_rx_ready()

#endif 


