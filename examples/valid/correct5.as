
mcro DUMP
    prn r0
    prn r7
mcroend

.extern EXT_ROUT

; ----- Data / Strings / Matrices -----
DATA1: .data  +5 , 0 , -1 , 327
TXT1:  .string "Edge case two"
M2:    .mat [1][3]  9 , -2 , 0

; ----- Code -----
BEGIN:      lea   TXT1, r5
            mov   #0, r0
            mov   #7, r7

            ; extern used twice (should create two .ext records)
            jsr   EXT_ROUT
            bne   LOOP
            jsr   EXT_ROUT

            ; addressing-mode mix
            mov   M2[r0][r0], r3
            mov   r3, M2[r0][r0]
            add   r7, r0
            cmp   DATA1, r0

            ; macro + reg-to-reg (extra-word packing)
            DUMP
            mov   r1, r1

            jmp   AFTER

LOOP:       not   r7
            clr   r3
            red   r6
            bne   BEGIN

AFTER:      inc   r0
            dec   r7
X:          prn   DATA1
            jmp   HALT

HALT:       stop

; entries (after definitions)
.entry BEGIN
.entry HALT