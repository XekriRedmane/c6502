SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
@1.i	EQU	$26

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=4 weights=1:1,2:1,3:2
; zp @1.i size=2 at=auto def=true init=$00,$00 weight=24 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$00
   LDX   #$00
   BEQ   .loop@0_start
.main@rot@0:
   INY
   BNE   .inc_done@0
   INX
.inc_done@0:
   INC   @1.i
   BNE   .loop@0_start
   INC   @1.i+1
.loop@0_start:
   LDA   @1.i
   CMP   #$0A
   LDA   @1.i+1
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   TYA
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   @1.i
   STA   @1.i+1
   RTS
