SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item x section=.data local=false zero=false
; branches main count=1 weights=0:2
; runtime hargs_size=32 hargs_need=17
; @zp-link-meta-end

main:
   SUBROUTINE

   LDX   #$06
.main@reroll@0:
   LDA   x,X
   STA   HARGS+8,X
   DEX
   BPL   .main@reroll@0
   LDA   x+7
   EOR   #$80
   STA   HARGS+15
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   LDA   #$80
   STA   HARGS+7
   JSR   dlt
   LDA   HARGS+16
   LDX   #$00
   RTS

x:
   DC.L  $00000000
   DC.L  $40140000
