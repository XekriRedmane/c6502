SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$00
   LDX   #$00
.loop@0_continue:
   TYA
   SEC
   SBC   #$05
   TXA
   SBC   #$00
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .loop@0_break
   TYA
   CLC
   ADC   #$02
   TAY
   BCC   .loop@0_continue
   INX
   JMP   .loop@0_continue
.loop@0_break:
   TYA
   RTS
