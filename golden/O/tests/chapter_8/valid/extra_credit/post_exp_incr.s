SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__i	EQU	$80
__local_main__product	EQU	$81

; @zp-link-meta-begin
; def main params= locals=__local_main__i,__local_main__product indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=3 weights=0:1,1:1,2:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$01
   STA   __local_main__product
   LDX   #$00
   LDA   #$00
   STA   __local_main__i
   LDY   #$00
   CLC
.main@rot@0:
   LDA   __local_main__product
   ADC   #$02
   STA   __local_main__product
   BCC   .carry_inc@0
   INX
.carry_inc@0:
   INC   __local_main__i
   BNE   .loop@0_start
   INY
.loop@0_start:
   LDA   __local_main__i
   CMP   #$0A
   TYA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   LDA   __local_main__product
   RTS
