#include <uart1/include/uart1.h>

void uart1_putc(uInt8_t payload)
{
    while(!TX1STAbits.TRMT);
    TX1REG = payload;
}
