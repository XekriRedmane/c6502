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

   LDY   #$00
   LDX   #$00
   CLC
.main@rot@0:
   TYA
   ADC   #$02
   TAY
   BCC   .loop@0_continue
   INX
.loop@0_continue:
   CPY   #$05
   TXA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   TYA
   RTS
