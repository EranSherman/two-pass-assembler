.extern EXT1
.entry  EXT1

DATA:  .data 1, 2, 3
TXT:   .string "ok"

START: mov  r2, #3      ; <-- destination is immediate: invalid
       not  #5          ; <-- immediate operand for 'not' is invalid
       jsr  EXT1        ; (would be fine, but assembly should fail earlier)
       stop