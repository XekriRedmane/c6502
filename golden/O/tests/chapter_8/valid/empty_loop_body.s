SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=2 weights=0:1,1:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$64
   LDX   #$00
.loop@0_start:
   TYA
   SEC
   SBC   #$05
   TAY
   BCS   .carry_inc@0
   DEX
.carry_inc@0:
   CMP   #$32
   TXA
   EOR   #$80
   SBC   #$80
   BCS   .loop@0_start
   TYA
   RTS
