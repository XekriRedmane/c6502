SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__result,__local_main__my_struct_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=1 weights=0:2
; runtime hargs_size=32 hargs_need=17
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+8
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   STA   HARGS+13
   LDA   #$34
   STA   HARGS+6
   LDA   #$3E
   STA   HARGS+14
   LDA   #$40
   STA   HARGS+7
   STA   HARGS+15
   JSR   dadd
   LDX   #$07
.main@reroll@0:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .main@reroll@0
   JSR   d2i
   LDA   HARGS+8
   LDX   HARGS+9
   RTS
