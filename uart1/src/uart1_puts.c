#include <uart1/include/uart1.h>

void uart1_puts(const uInt8_t *str)
{
    while (*str){
        uart1_putc(*str);
        str++;
    }
}
