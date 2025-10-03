    GLOBAL _delay_1msrf  
    COUNT1 equ 0x20      ; Reserve 1 byte for COUNT1
    COUNT2 equ 0x30      ; Reserve 1 byte for COUNT2

    PSECT text,local,class=CODE  

_delay_1msrf:
    MOVLW 0x73      ; Load HIGH byte (53 in decimal)
    MOVWF COUNT2    ; Store in COUNT2


delay_loop2rf:
    MOVLW 0x2D      ; Load LOW byte (5329 in decimal is 0x14D1)
    MOVWF COUNT1    ; Store in COUNT1
    
delay_loop1rf:
    DECFSZ COUNT1, F  ; Decrement low byte
    GOTO delay_loop1rf  ; If not zero, repeat

    DECFSZ COUNT2, F  ; Decrement high byte
    GOTO delay_loop2rf  ; If not zero, repeat

    RETURN;

    
    END