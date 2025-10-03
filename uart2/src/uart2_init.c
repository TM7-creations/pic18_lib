#include <uart2/include/uart2.h>

	
void uart2_init(uInt32_t bdrate)
{
    TRISC1 = 0;
    TRISC0 = 1;
    
    ANSELCbits.ANSELC0 = 0;
    
    RC1PPS = 0x0B;
    RX2PPS = 0x10;

    TX2STAbits.TXEN	= 1;
    TX2STAbits.SYNC	= 0;
    TX2STAbits.BRGH	= 1;
    RC2STAbits.CREN = 1;
    BAUD2CONbits.BRG16 = 1;
    
    RC2STAbits.SPEN = 1;
    SP2BRGH = 0x06;
    SP2BRGL = 0x82;
    
    
}
