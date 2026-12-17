SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__x,__local_main__9 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
.vthread@2:
   LDY   #$12
   ORA   #$00
.if_end@3:
   STY   HARGS
   STA   HARGS+1
   LDY   #$09
   JSR   main@run0
   LDA   HARGS+5
   BNE   .jcmp_skip@4
   LDA   HARGS+4
   CMP   #$02
   BEQ   .if_end@4
.jcmp_skip@4:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@4:
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$03
   JSR   main@run0
   LDA   HARGS+7
   BNE   .jcmp_skip@5
   LDA   HARGS+6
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

main@run0:
   SUBROUTINE

   STY   HARGS+2
   STA   HARGS+3
   JMP   sdivmod16
