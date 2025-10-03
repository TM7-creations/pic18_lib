#include<xc.h>
#include<uart1lib.h>

void UART1_ON(void) {

    RC6PPS = 0x09;        // RC6 = TX1
    RX1PPS = 0x17;        // RC7 = RX1
    TX1STAbits.BRGH = 1;  // High speed
    BAUD1CONbits.BRG16 = 1;
    SP1BRGL = 0x82;       // Baud rate 9600 pour Fosc = 64 MHz
    SP1BRGH = 0x06;

    TX1STAbits.TXEN = 1;  // Active la transmission
    RC1STAbits.CREN = 1;  // Active la reception

    TX1STAbits.SYNC = 0;  // Mode asynchrone
    RC1STAbits.SPEN = 1;  // Active l'UART
      
}

// Fonction putch() : utilisée par printf()
void printc(char c) {
    while (!TX1STAbits.TRMT); // Attendre que le buffer soit prêt
    TX1REG = c; // Envoyer le caractère
}

void prints(const char *s) {
    while (*s){
        printc(*s);
        s++;
    } 
}

void printi(int n) {
    char str[12];
    int i = 0;

    if (n<0){
        while (!TX1STAbits.TRMT);
        TX1REG = '-';
        n = -n;
    }

    do{
        str[i++] = (char)((n % 10) + '0');
        n /= 10;
    }while (n>0);

    for (int j=i-1; j>=0; j--){
        while (!TX1STAbits.TRMT); 
        TX1REG = str[j]; 
    }
    
}

char inputc(void) {
    while (!PIR3bits.RC1IF); // Attendre que le buffer soit prêt
    return RC1REG;
}

void inputs(char *s, uint8_t maxlen) {
    uint8_t i = 0;
    char c;
    while (i<(maxlen-1)){
        c = inputc();
        if (c == '\n' || c == '\r'){
            break;
        }
        s[i]=c;
        i++;
    } 
    s[i] = '\0';
}




