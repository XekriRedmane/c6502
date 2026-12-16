SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__z_7,__local_main__z_6,__local_main__z_5,__local_main__z_4,__local_main__z_3,__local_main__z_2,__local_main__z_1,__local_main__z_0,__local_main__y_3,__local_main__y_2,__local_main__y_1,__local_main__y_0,__local_main__x,__local_main__w indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item zero section=.bss local=true zero=true
; runtime hargs_size=32 hargs_need=25
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   zero
   ORA   zero+1
   ORA   zero+2
   ORA   zero+3
   ORA   zero+4
   ORA   zero+5
   ORA   zero+6
   ORA   zero+7
   BEQ   .if_end@4
   LDA   #$03
   JSR   main@run0
   LDA   HARGS+24
   PHA
   LDA   #$0A
   JSR   main@run0
   PLA
   CMP   #$03
   BEQ   .if_end@1
   LDX   #$01
.xjump@0:
   STX   HARGS+16
   LDA   #$00
   STA   HARGS+17
   LDY   #$00
.xjump@1:
   STY   HARGS+18
   STY   HARGS+19
   STY   HARGS+20
   STY   HARGS+21
   STY   HARGS+22
   STA   HARGS+23
   RTS
.if_end@1:
   LDA   HARGS+16
   LDX   #$02
   CMP   #$0A
   BNE   .xjump@0
.jcmp_skip@0:
   LDX   #$03
   BNE   .xjump@0
.if_end@4:
   STA   HARGS+16
   LDY   #$00
   STY   HARGS+17
   BEQ   .xjump@1

main@run0:
   SUBROUTINE

   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+8
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JMP   sdivmod64

zero:
   DS.B  8
