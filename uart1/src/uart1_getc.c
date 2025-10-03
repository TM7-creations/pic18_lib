#include <uart1/include/uart1.h>

#define UART1_XON   0x11
#define UART1_XOFF  0x13


uInt8_t uart1_getc(uInt8_t *payload, uInt8_t echo)
{   
    if (PIR3bits.RC1IF){
        //while(!PIR3bits.RC1IF);
        *payload =  RC1REG;
        if (echo){
            uart1_putc(*payload);
        }
        return 1;
    }
    return 0;
    
}
                                         