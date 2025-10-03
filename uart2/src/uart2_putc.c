#include <uart2/include/uart2.h>

void uart2_putc(uInt8_t payload)
{
    while(!TX2STAbits.TRMT);
    TX2REG = payload;
}
