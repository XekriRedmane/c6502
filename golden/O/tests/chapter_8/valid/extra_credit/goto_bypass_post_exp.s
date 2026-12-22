SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__i_1	EQU	$80
__local_main__i_0	EQU	$81

; @zp-link-meta-begin
; def main params= locals=__local_main__i_1,__local_main__i_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=4 weights=0:1,1:1,2:1,3:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$00
   LDX   #$00
   LDA   #$00
   STA   __local_main__i_0
   STA   __local_main__i_1
.main@lbl:
   INY
   BNE   .inc_done@0
   INX
.inc_done@0:
   INC   __local_main__i_0
   BNE   .inc_done@1
   INC   __local_main__i_1
.inc_done@1:
   LDA   #$0A
   CMP   __local_main__i_0
   LDA   #$00
   SBC   __local_main__i_1
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .main@lbl
   TYA
   RTS
