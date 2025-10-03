#include <bsplib.h>



uint8_t c1;
uint8_t c2;
void main(void) {
    uart2_init(9600);
    SSP1CON1bits.SSPEN = 0;
    TRISA &= 0x0F;
    TRISB &= 0xF1;
    ANSELA &= 0x0F;
    ANSELB &= 0xF1;
    delay_x1ms(150);
    lcd_init();
    LATBbits.LATB3 = 0;
    //lcd_puts("TA");
    
    uint8_t smiley[8] = {
    0b00000,
    0b01010,
    0b10101,
    0b10101,
    0b10001,
    0b01010,
    0b00100,
    0b00000
    };
    uint8_t boy[8] = {
    0b00000,
    0b00100,
    0b00100,
    0b11111,
    0b10101,
    0b00100,
    0b01110,
    0b01010
    };
    uint8_t k=0;
    uint8_t kk=0;
    uint8_t kkk=0;
    TRISBbits.TRISB4 = 1;
    ANSELBbits.ANSELB4 = 0;
    TRISCbits.TRISC5 = 1;
    ANSELCbits.ANSELC5 = 0;
    lcd_create(smiley, 0);
    delay_x1ms(50);
    lcd_create(boy, 1);
    delay_x1ms(50);
    lcd_send(0xCF, 0);  // Set cursor to beginning (address 0x00)
    delay_x1ms(10);
    lcd_display(0);
    while(1){
        uart2_putc(k);
        delay_x1ms(20);
        if (kk==0 && k==10){
            lcd_send(0x8A, 0);
            lcd_puts("YOU LOST");
            while (1);
        }
        uart2_putc(k);
        lcd_send(0x18, 0);
        delay_x1ms(1);
        if (kkk == 0){
            lcd_send(0xC4+k, 0);
            delay_x1ms(1);
            lcd_send(' ', 1);
            delay_x1ms(10);
            //uart2_puts("here1");
        }
        else{
            lcd_send(0x84+k, 0); 
            delay_x1ms(1);
            lcd_send(' ', 1);
            delay_x1ms(10);
            //uart2_puts("here2");
        }
        if (kk==1) {
            
            lcd_send(0x85+k, 0);
            delay_x1ms(10);
            kk = 0;
            kkk = 1;
            //uart2_puts("here3");
        }
        else {
            
            lcd_send(0xC5+k, 0);
            delay_x1ms(10);
            kkk = 0;
            //uart2_puts("here4");
            //uart2_putc(k);
        }
        lcd_display(1);
        delay_x1ms(10);
        if (PORTCbits.RC5 == 0) kk=1;
        k++;
        //uart2_putc(k);
        if (k==15) {
            if (kkk == 0){
                lcd_send(0xC4+k, 0);
                delay_x1ms(5);
                lcd_send(' ', 1);
                delay_x1ms(10);
            }
            else{
                lcd_send(0x84+k, 0); 
                delay_x1ms(5);
                lcd_send(' ', 1);
                delay_x1ms(10);
            }
            lcd_send(0x02, 0);
            delay_x1ms(10);
            k= 0;
        }
        //uart2_putc(k);
    }
}
