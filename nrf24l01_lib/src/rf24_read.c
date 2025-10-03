#include <nrf24l01_lib/include/RF24.h>

void rf24_read(uInt8_t *str_buf, uInt8_t buf_limit) {
    int i=0;
    char c;
    while (i < buf_limit-1){
        SSP1BUF = 0xFF;
        while (!SSP1STATbits.BF);
        c = SSP1BUF;
        if (c == '\n' || c == '\r'){
            break;
        }
        str_buf[i++] = c;
    }
    str_buf[i]= '\0'; 
}
