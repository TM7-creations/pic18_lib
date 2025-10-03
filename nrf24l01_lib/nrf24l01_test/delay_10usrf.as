LIST P=18F27K40      ; Define the processor
//COUNT equ 0x20  ;

GLOBAL _delay_10usrf  ; Make function accessible from C
COUNT equ 0x20  ;
PSECT text,local,class=CODE  ;
//PSECT code
_delay_10usrf:
        MOVLW 4       ; Charger 53 dans WREG (ajusté pour 10µs)
        MOVWF COUNT       ; Stocker la valeur dans COUNT
delay_looprf:
    DECFSZ COUNT, F   ; Décrémente COUNT, saute si zéro (1 cycle si COUNT != 0, 2 si COUNT == 0)
    GOTO delay_looprf   ; Retourne à delay_loop si COUNT != 0 (2 cycles)
    RETURN  ;
    
    END