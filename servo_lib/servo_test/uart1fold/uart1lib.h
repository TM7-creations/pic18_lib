#ifndef LIB_TEST_H
#define LIB_TEST_H

#define UART1_OFF RC1STAbits.SPEN = 0

void UART1_ON();
void printc(char c);  // Function declaration
void prints(const char *s);
void printi(int n);
char inputc(void);
void inputs(char *s, uint8_t maxlen);

#endif