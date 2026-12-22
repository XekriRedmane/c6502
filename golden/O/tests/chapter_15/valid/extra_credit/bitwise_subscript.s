SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__arr_1	EQU	$82
__local_main__arr_0	EQU	$83

; @zp-link-meta-begin
; def main params= locals=__local_main__arr_10,__local_main__arr_11,__local_main__arr_1,__local_main__arr_0,__local_main__arr_9,__local_main__arr_8,__local_main__arr_7,__local_main__arr_6,__local_main__arr_5,__local_main__arr_4,__local_main__arr_3,__local_main__arr_2 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=2 weights=0:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$78
   STA   __local_main__arr_1
   LDA   #$00
   STA   __local_main__arr_0
   LDX   #$03
.shift_loop@3:
   ASL
   ROR   __local_main__arr_0
   ROR   __local_main__arr_1
   DEX
   BNE   .shift_loop@3
   LDA   __local_main__arr_1
   CMP   #$0F
   BEQ   .if_end@3
   LDA   #$04
   RTS
.if_end@3:
   TXA
   RTS
