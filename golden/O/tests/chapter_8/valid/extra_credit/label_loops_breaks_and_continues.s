SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__i	EQU	$80
__local_main__sum	EQU	$81

; @zp-link-meta-begin
; def main params= locals=__local_main__i,__local_main__sum indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=3 weights=0:1,1:1,2:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$02
   STA   __local_main__sum
   LDX   #$00
   LDA   #$00
   STA   __local_main__i
   LDY   #$00
.main@rot@0:
   INC   __local_main__sum
   BNE   .inc_done@0
   INX
.inc_done@0:
   INC   __local_main__i
   BNE   .loop@2_start
   INY
.loop@2_start:
   LDA   __local_main__i
   CMP   #$0A
   TYA
   EOR   #$80
   SBC   #$80
   BCC   .main@rot@0
   LDA   __local_main__sum
   RTS
