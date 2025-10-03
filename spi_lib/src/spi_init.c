#include <spi_lib/include/spi.h>

	
void spi1_init(unsigned ckp, unsigned cke)
{
    TRISBbits.TRISB1 = 0;
    TRISBbits.TRISB2 = 1;
    TRISBbits.TRISB3 = 0;
    
    ANSELBbits.ANSELB1 = 0;
    ANSELBbits.ANSELB2 = 0;
    ANSELBbits.ANSELB3 = 0;
    
    SSP1CLKPPS = 0x09;
    SSP1DATPPS = 0x0A;
    RB1PPS = 0x0F;
    RB3PPS = 0x10;
    
    SSP1CON1bits.SSPEN = 0;

//////////////////////////
    SSP1STATbits.SMP = 1;
    SSP1STATbits.CKE = cke;

    SSP1CON1bits.CKP = ckp;
    SSP1CON1bits.SSPM = 0b0010;
    
    SSP1CON3bits.BOEN = 1;

    SSP1CON1bits.SSPEN = 1;
////////////////////////////    
   
}