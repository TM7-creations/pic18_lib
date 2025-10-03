
#include <lcd1602A_lib/include/lcd_lib.h>

#define LCD_RS LATBbits.LATB1
#define LCD_RW LATBbits.LATB2
#define LCD_E  LATBbits.LATB3

#define LCD_D4 LATAbits.LATA4
#define LCD_D5 LATAbits.LATA5
#define LCD_D6 LATAbits.LATA6
#define LCD_D7 LATAbits.LATA7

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

void lcd_init(void) {
    delay_x1ms(100);
    // Configure les ports A et B
    TRISAbits.TRISA4 = 0;
    TRISAbits.TRISA5 = 0;
    TRISAbits.TRISA6 = 0;
    TRISAbits.TRISA7 = 0;

    TRISBbits.TRISB1 = 0;
    TRISBbits.TRISB2 = 0;
    TRISBbits.TRISB3 = 0;

    delay_x1ms(50);  // Temps de d�marrage LCD

    lcd_send4(0x02); // passage en 4 bits

    lcd_send(0x28, 0); // mode 4 bits, 2 lignes, 5x8
    lcd_send(0x0C, 0); // affichage ON, curseur OFF
    //lcd_send_byte(0x06, 0); // incr�mente l'adresse
    lcd_send(0x01, 0); // clear display
    delay_x1ms(2);
}


void lcd_pulse_enable(void) {
    LCD_E = 1;
    delay_10us();
    LCD_E = 0;
    delay_x10us(10);  // Laisser le temps au LCD de traiter
}

void lcd_send4(uint8_t pack) {
    LCD_D4 = (pack >> 0) & 1;
    LCD_D5 = (pack >> 1) & 1;
    LCD_D6 = (pack >> 2) & 1;
    LCD_D7 = (pack >> 3) & 1;
    lcd_pulse_enable();
}

void lcd_send(uint8_t byte, uint8_t is_data) {
    LCD_RS = is_data;
    LCD_RW = 0;  // �criture
    lcd_send4(byte >> 4);     // partie haute
    lcd_send4(byte & 0x0F);   // partie basse

    delay_x1ms(2);
}


void lcd_create(uint8_t* buff, uint8_t address){
    address &= 0x07; // Only 3 bits valid (0?7)
    lcd_send(0x40 | (address << 3), 0); // Set CGRAM address

    for (uint8_t i = 0; i < 8; i++) {
        lcd_send(buff[i], 1); // Write each row of the character
        delay_x10us(23);
    }
}
void lcd_display(uint8_t address) {
    address &= 0x07;
    lcd_send(address, 1);
}

void lcd_putc(char c) {
    lcd_send(c, 1);
}

void lcd_puts(uint8_t* str) {
    while (*str){
        lcd_putc(*str);
        str++;
    }
}
