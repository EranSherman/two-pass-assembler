; Should FAIL:
; 1) Matrix index must be registers (uses immediate inside []): M[r0][#1]
; 2) 'jsr' with immediate operand: jsr #5
; 3) 'cmp' given only one operand (missing second operand)

.extern EXTZ

DATA1: .data 1, 2, 3
M:     .mat [2][2] 4, 5, 6, 7
TXT:   .string "bad case"

START: mov  #0, r0
       mov  M[r0][#1], r2   ; ERROR: matrix index must be r0..r7
       jsr  #5              ; ERROR: jsr expects a label/memory, not immediate
       cmp  #1              ; ERROR: cmp requires two operands
       stop