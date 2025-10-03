#include <uart2/include/uart2.h>

#define UART2_XON   0x11
#define UART2_XOFF  0x13


uInt8_t uart2_getc(uInt8_t *payload, uInt8_t echo)
{   
    if (PIR3bits.RC2IF){
        //while(!PIR3bits.RC1IF);
        *payload =  RC2REG;
        if (echo){
            uart2_putc(*payload);
        }
        return 1;
    }
    return 0;
    
}
                                         