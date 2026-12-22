SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_f__i	EQU	$80

; @zp-link-meta-begin
; def callee params= locals= indirect=false in_cycle=false
; def f params= locals=__local_f__i indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; call f -> callee
; call main -> f
; item callee section=.text local=false zero=false
; item f section=.text local=false zero=false
; item main section=.text local=false zero=false
; item x section=.bss local=false zero=true
; branches f count=1 weights=0:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

callee:
   SUBROUTINE

   INC   x
   BNE   .inc_done@0
   INC   x+1
.inc_done@0:
   LDX   #$00
   TXA
   RTS

f:
   SUBROUTINE

   LDA   #$00
   STA   __local_f__i
.loop@0_start:
   JSR   callee
   INC   __local_f__i
   LDA   __local_f__i
   CMP   #$0A
   BNE   .loop@0_start
   LDX   #$00
   TXA
   RTS

main:
   SUBROUTINE

   JSR   f
   LDX   x+1
   LDA   x
   RTS

x:
   DS.B  2
