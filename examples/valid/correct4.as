
mcro DUMPREGS
    prn r0
    prn r7
mcroend

.extern EXT_SUB

; ----- Data / Strings / Matrices -----
THISISAVERYVERYLONGLABELNAME30: .data   -16 , 0 , 15 , 1
TXT:   .string "Edge OK!"
M1:    .mat [2][2]    7 , -3 , 4 , 0
BUF:   .mat [2][2]    0 , 0 , 0 , 0

; ----- Code -----
START:      mov   #0 , r0
            mov   #1 , r7

            ; external and flow checks
            jsr   EXT_SUB
            bne   LOOP

            ; addressing-mode checks
            lea   TXT , r6
            mov   M1[r0][r7] , r3
            mov   r3 , BUF[r7][r0]
            add   r7 , r3
            cmp   r3 , r0

            ; consecutive reg-to-reg ops
            mov   r1 , r2
            add   r3 , r4
            sub   r5 , r6
            cmp   r7 , r0

            DUMPREGS

            ; forward jump to label defined later
            jmp   END

LOOP:       inc   r0
            dec   r7
            prn   #-5
            red   r6
            bne   START

END:        clr   r6
            prn   THISISAVERYVERYLONGLABELNAME30
            rts
            stop

; Optional entries (placed after definitions, no forward .entry)
.entry START