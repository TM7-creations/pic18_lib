#include <uart2/include/uart2.h>

uInt8_t uart2_gets(uInt8_t *str_buf, uInt8_t buf_limit, uInt8_t echo)
{
    int i=0;
    char c;
    while (i < buf_limit-1){
        while (!PIR3bits.RC2IF);
        c = RC2REG;
        if (c == '\n' || c == '\r'){
            break;
        }
        str_buf[i++] = c;
    }
    str_buf[i]= '\0';
    
    if (echo){
        uart2_puts(str_buf);
    }
}
