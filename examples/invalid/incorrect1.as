
; --- Pre-assembler error: duplicate macro name ---
mcro MM
    prn #1
mcroend

mcro MM
    prn #2
mcroend

; --- Illegal label name: starts with a digit ---
1BAD:  .data 1,2

; --- Duplicate label definition ---
LAB:   .string "hi"
LAB:   .data 1

; --- Unknown instruction ---
       muv r1, r2

; --- Bad operand count (clr expects 1 operand) ---
       clr r1, r2

; --- Illegal addressing for lea (immediate as source) ---
       lea #5, r1

; --- Invalid register number ---
       mov r8, r0

; --- .entry references an unknown label ---
.entry NO_SUCH_LABEL

; --- Unterminated string literal ---
TXT:   .string "hello

       stop