
mcro DUMP
    prn r2
    prn r7
mcroend

.extern EXT_A
.extern EXT_B

; ----- Data / Strings / Matrices -----
DATA0: .data  +0 , -7 , 1024 , -1
MSG:   .string "Edge three ok"
MAT3:  .mat [3][3]  1,2,3, 4,5,6, 7,8,9
BUF3:  .mat [3][3]  0,0,0, 0,0,0, 0,0,0

; ----- Code -----
START:      lea   MSG, r5
            mov   #0, r2
            mov   #1, r7

            ; two extern calls (should create two .ext records)
            jsr   EXT_A
            bne   LOOP
            jsr   EXT_B

            ; matrix read/write with same index register
            mov   MAT3[r2][r2], r3
            mov   r3, BUF3[r2][r2]

            ; mix of ops and addressing
            add   r7, r2
            cmp   DATA0, r2

            DUMP

            jmp   FORWARD

LOOP:       inc   r2
            prn   #0
            red   r4
            mov   BUF3[r2][r2], r1
            sub   r1, r7
            bne   START

FORWARD:    mov   #2, r6
            mov   r6, MAT3[r2][r2]
            prn   DATA0
            rts
ENDLBL:     stop

; entries placed after labels exist
.entry START
.entry ENDLBL
.entry DATA0