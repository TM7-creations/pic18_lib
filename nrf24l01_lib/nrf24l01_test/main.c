#include <bsplib.h>
#include<stdio.h>

#define t1  "PIPE1"       // On d�finit un "nom de tunnel" (5 caract�res), pour pouvoir communiquer d'un NRF24 � l'autre
#define t2  "PIPE2"
#define t3  "PIPE3"
#define t4  "PIPE4"
#define t5  "PIPE5"
#define t6  "PIPE6"

const uint8_t adresses[][6] = {t1, t2, t3, t4, t5, t6};

extern void delay_10usrf(void) __attribute__((naked, noinline, section(".text")));
extern void delay_1msrf(void) __attribute__((naked, noinline, section(".text")));

uint8_t msg[32];

void delay_x10us(unsigned int ms) {
    ms--;
    int i=15;
    __nop();
    while (i--){
    }
    while((ms--)>0) {
            delay_10usrf();  // Appelle 100 fois pour obtenir 1ms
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
            delay_1msrf();  // Appelle 100 fois pour obtenir 1ms
    }
}

void uart_print_hex(uint8_t value) {
    const char hex_chars[] = "0123456789ABCDEF";
    char hex_str[5]; // "0x" + 2 hex digits + null terminator

    hex_str[0] = '0';
    hex_str[1] = 'x';
    hex_str[2] = hex_chars[(value >> 4) & 0x0F];
    hex_str[3] = hex_chars[value & 0x0F];
    hex_str[4] = '\0';
    uart2_puts(hex_str);
}

void nrf_debug_registers(void) {
    
    uart2_puts("CONFIG      = ");
    uart_print_hex(nrf_read_register(0x00));
    uart2_puts("\n");
    uart2_puts("EN_AA      = ");
    uart_print_hex(nrf_read_register(0x01));
    uart2_puts("\n");
    uart2_puts("EN_RXADDR      = ");
    uart_print_hex(nrf_read_register(0x02));
    uart2_puts("\n");
    uart2_puts("SETUP_AW      = ");
    uart_print_hex(nrf_read_register(0x03));
    uart2_puts("\n");
    uart2_puts("SETUP_RETR      = ");
    uart_print_hex(nrf_read_register(0x04));
    uart2_puts("\n");
    uart2_puts("RF_CH      = ");
    uart_print_hex(nrf_read_register(0x05));
    uart2_puts("\n");
    uart2_puts("RF_SETUP      = ");
    uart_print_hex(nrf_read_register(0x06));
    uart2_puts("\n");
    uart2_puts("STATUS      = ");
    uart_print_hex(nrf_read_register(0x07));
    uart2_puts("\n");
    uart2_puts("OBSERVE_TX      = ");
    uart_print_hex(nrf_read_register(0x08));
    uart2_puts("\n");
    uart2_puts("RX_ADDR_P0  = ");
    uint8_t buf[6];
    nrf_read_register_buf(0x0A, buf, 5);
    buf[5] = '\0';
    uart2_puts(buf);
    uart2_puts("\n");

    uart2_puts("TX_ADDR     = ");
    nrf_read_register_buf(0x10, buf, 5);
    buf[5] = '\0';
    uart2_puts(buf);
    uart2_puts("\n");

    uart2_puts("RX_PW_P0      = ");
    uart_print_hex(nrf_read_register(0x11));
    uart2_puts("\n");
    uart2_puts("///////////////////////////////");
    uart2_puts("\n");
}


void main(void) {
    uart2_init(9600);
    rf24_init(4, 5);
    uart_print_hex(nrf_read_register(0x06));
    radio_setPALevel(RF24_PA_LOW);
    uart_print_hex(nrf_read_register(0x06));
    radio_setDataRate(RF24_250KBPS);
    uart_print_hex(nrf_read_register(0x06));
    radio_openWritingPipe(adresses[0]);

    nrf_flush_tx();
    radio_stopListening();
      
    memcpy(msg, "taha is with me", 32);
    //uart2_puts("staaaaaaaaaaart");
    nrf_flush_tx();
    //nrf_debug_registers();
    uint8_t but;
    TRISBbits.TRISB4 = 1;
    ANSELBbits.ANSELB4 = 0;
    delay_x1ms(500);
    while(1){
        if (PORTBbits.RB4 == 1) but = 1;
        else{
            if (but == 1){
                rf24_write(msg, sizeof(msg));
                //nrf_debug_registers();
                delay_x1ms(100);
                nrf_flush_tx();
                uint8_t status = nrf_read_register(0x07);
                nrf_write_register(0x07, status | (1 << 5));
                but = 0;
            }
        }
        delay_x1ms(10);
    }
}
