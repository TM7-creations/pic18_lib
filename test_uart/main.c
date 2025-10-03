#include <bsplib.h>


void main(void)
{
    uInt8_t payload;
    
    /* system init*/
    uart1_init(UART1_BAUD_RATE);
    uart2_init(UART2_BAUD_RATE);
   
    /* bridge uart1 to uart2 */ 
    uart1_puts("\r\nWelcome to UART1\n\r");
    uart2_puts("\r\nWelcome to UART2\n\r");
    char buff[12];
    while (1) {
         /*
        if(uart1_getc(&payload, UART1_ECHO)){
          
            if (payload == '\r') {
                uart1_putc('\n');
                uart2_putc('\n');
                uart2_putc(payload);
            } else {
                uart2_putc(payload);
            } 
            while(PIR3bits.RC1IF) RC1REG;
          
        } else if(uart2_getc(&payload, UART2_ECHO)){

            if (payload == '\r') {
                uart2_putc('\n');                
                uart1_putc('\n');
                uart1_putc(payload);
            } else {
                uart1_putc(payload);
            }              
            while(PIR3bits.RC2IF) RC2REG;
        } 
         */
       
        uart1_gets(buff, sizeof(buff), 0);
        uart2_puts(buff);
    }       
}
