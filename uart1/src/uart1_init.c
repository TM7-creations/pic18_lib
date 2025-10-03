#include <uart1/include/uart1.h>

	
void uart1_init(uInt32_t bdrate)
{
    TRISC6 = 0;
    TRISC7 = 1;
    
    ANSELCbits.ANSELC7 = 0;
    
    RC6PPS = 0x09;
    RX1PPS = 0x17;

    TX1STAbits.TXEN	= 1;
    TX1STAbits.SYNC	= 0;
    TX1STAbits.BRGH	= 1;
    RC1STAbits.CREN = 1;
    BAUD1CONbits.BRG16 = 1;
    
    RC1STAbits.SPEN = 1;
    SP1BRGH = 0x06;
    SP1BRGL = 0x82;
    
    
}
