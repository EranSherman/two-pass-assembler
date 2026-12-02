
mcro DUMP
    prn r2
    prn r6
mcroend

.extern EXT_IO

; ----- Data / Strings / Matrices -----
ARR:   .data  +10 , 0 , -3 , 42
MSG:   .string "Edge four ok"
MAT2:  .mat [2][4]  1,2,3,4, 5,6,7,8
BUF2:  .mat [2][4]  0,0,0,0, 0,0,0,0

; ----- Code -----
START:      lea   MSG, r6         ; lea: label -> register (legal)
            mov   #0, r0
            mov   #1, r1
            mov   #0, r2

            jsr   EXT_IO          ; extern call (expect .ext record)
            cmp   #5, r0          ; immediate vs register (legal)
            bne   LOOP

            ; matrix read (from MAT2) and write (to BUF2)
            mov   MAT2[r1][r0], r3
            add   r3, r2
            mov   r3, BUF2[r1][r0]

            ; print checks
            prn   r2
            prn   #0

            DUMP

            jmp   DONE            ; forward jump to label defined later

LOOP:       inc   r0
            dec   r1
            clr   r3
            red   r7              ; 'red' to register (safe)
            bne   START

DONE:       not   r7
            rts
ENDLBL:     stop

; entries placed after labels exist
.entry START
.entry ENDLBL