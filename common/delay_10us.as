

#include <pic18f27k40.inc>

; linker memory static allocation directives for data
PSECT bss_delay,class=BANK0,space=1
; static privates declarations
delay_cnt1:  ds 1   ; 1 byte static memory allocation
bsr_tmp:     ds  1

; linker memory static allocation directives for code
PSECT text, class=CODE, reloc=2, space=0

global _delay_10us

_delay_10us:
    ; TODO		     			
    return
END