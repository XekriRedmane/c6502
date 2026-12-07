SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__result,__local_main__my_struct_0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; runtime hargs_size=32 hargs_need=17
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   BNE   .default@3
   LDA   #$01
   CMP   #$01
   BEQ   .case@1
   CMP   #$02
   BEQ   .case@2
   BNE   .default@3
.case@1:
   JSR   main@run0
   STA   HARGS+5
   LDA   #$34
   STA   HARGS+6
   LDA   #$40
   STA   HARGS+7
   TYA
   STA   HARGS+8
   JSR   main@run1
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
.case@2:
   JSR   main@run0
   STA   HARGS+5
   LDA   #$26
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
   LDA   #$28
   BNE   .xjump@0
.default@3:
   JSR   main@run0
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+8
   JSR   main@run1
   STY   HARGS+13
   STY   HARGS+14
   BEQ   .xjump@1

main@run1:
   SUBROUTINE

   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   RTS

main@run0:
   SUBROUTINE

   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   RTS
