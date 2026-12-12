SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__result,__local_main__my_struct_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=17
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   LDA   #$01
   SEC
.case@1:
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STA   HARGS+5
   LDA   #$34
   STA   HARGS+6
   LDA   #$40
   STA   HARGS+7
   TYA
   STA   HARGS+8
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STA   HARGS+13
   LDA   #$3E
.xjump@0:
   STA   HARGS+14
   LDA   #$40
.xjump@1:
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
