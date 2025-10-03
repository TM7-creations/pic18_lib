
#include <bsplib.h>
#include<stdio.h>

extern void delay_10us(void) __attribute__((naked, noinline, section(".text")));
extern void delay_1ms(void) __attribute__((naked, noinline, section(".text")));

void delay_x10us(unsigned int ms) {
    ms--;
    int i=15;
    __nop();
    while (i--){
    }
    while((ms--)>0) {
            delay_10us();  // Appelle 100 fois pour obtenir 1ms
    }
}

void delay_x1ms(unsigned int ms) {
    ms--;
    int i=15;
    __nop();
    __nop();
    __nop();
    while (i--){
    }
    delay_x10us(99);
    while((ms--)>0) {
            delay_1ms();  // Appelle 100 fois pour obtenir 1ms
    }
}

void main(void) {
    spi1_init(0, 1);
    TRISAbits.TRISA3 = 0;
    TRISAbits.TRISA4 = 0;
    delay_x1ms(1);
    LATAbits.LATA3 = 1;
    LATAbits.LATA4 = 1;

    while (1) {
        LATAbits.LATA3 = 0;
        spi1_write("john is with his family are you getting it");
        spi1_writec('\n');
        delay_x1ms(1);
        LATAbits.LATA4 = !LATAbits.LATA4;
        uint8_t reply = spi1_readc();
        LATAbits.LATA3 = 1;
        delay_x1ms(1000);
        
    }
}
