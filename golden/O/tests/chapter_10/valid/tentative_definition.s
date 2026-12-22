SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
foo	EQU	$26

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=2 weights=0:1,1:2
; zp foo size=2 at=auto def=true init=$00,$00 weight=17
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDX   #$00
.loop@0_start:
   INC   foo
   BNE   .inc_done@0
   INC   foo+1
.inc_done@0:
   INX
   CPX   #$05
   BNE   .loop@0_start
   LDX   foo+1
   LDA   foo
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   foo
   STA   foo+1
   RTS
