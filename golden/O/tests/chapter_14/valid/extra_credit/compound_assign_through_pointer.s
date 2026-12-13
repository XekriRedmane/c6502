SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__6	EQU	$86
__local_main__7	EQU	$87
__local_main__x	EQU	$88

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__x,__local_main__9 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #<__local_main__x
   STA   __local_main__6
   LDA   #>__local_main__x
   STA   __local_main__7
   LDA   #$0F
   LDY   #$00
   SEC
.vthread@0:
   TYA
   STA   __local_main__x+1
   LDA   #$03
   SEC
.if_end@1:
   TYA
   LDA   #$03
   SEC
.if_end@2:
   LDA   #$12
   STA   __local_main__x
   TYA
   LDA   #$12
   SEC
.vthread@1:
   STA   HARGS
   TYA
   STA   HARGS+1
   LDY   #$09
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_main__6),Y
   LDA   HARGS+5
   INY
   STA   (__local_main__6),Y
   LDA   __local_main__x+1
   BNE   .jcmp_skip@4
   LDA   __local_main__x
   CMP   #$02
   BEQ   .if_end@4
.jcmp_skip@4:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@4:
   DEY
   LDA   (__local_main__6),Y
   STA   HARGS
   INY
   LDA   (__local_main__6),Y
   STA   HARGS+1
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   LDY   #$00
   STA   (__local_main__6),Y
   LDA   HARGS+7
   INY
   STA   (__local_main__6),Y
   LDA   __local_main__x+1
   BNE   .jcmp_skip@5
   LDA   __local_main__x
   CMP   #$02
   BEQ   .if_end@5
.jcmp_skip@5:
   LDX   #$00
   LDA   #$06
   RTS
.if_end@5:
   LDX   #$00
   TXA
   RTS
