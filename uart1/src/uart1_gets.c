#include <uart1/include/uart1.h>

uInt8_t uart1_gets(uInt8_t *str_buf, uInt8_t buf_limit, uInt8_t echo)
{
    int i=0;
    char c;
    while (i < buf_limit-1){
        while (!PIR3bits.RC1IF);
        c = RC1REG;
        if (c == '\n' || c == '\r'){
            break;
        }
        str_buf[i++] = c;
    }
    str_buf[i]= '\0';
    
    if (echo){
        uart1_puts(str_buf);
    }
}
