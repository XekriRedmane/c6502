SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__d,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__i,__local_main__19,__local_main__ul,__local_main__21,__local_main__22,__local_main__23,__local_main__24,__local_main__25,__local_main__26,__local_main__27,__local_main__28,__local_main__29 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; branches main count=15 weights=10:2
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$14
   STA   HARGS+6
   LDA   #$00
   JSR   main@run1
   STA   HARGS+4
   STA   HARGS+5
   JSR   main@run0
   STA   HARGS+13
   LDA   #$6D
   STA   HARGS+14
   LDA   #$40
   STA   HARGS+7
   STA   HARGS+15
   JSR   dmul
   LDA   HARGS+23
   CMP   #$40
   BNE   .jcmp_skip@0
   LDA   HARGS+22
   CMP   #$B3
   BNE   .jcmp_skip@0
   LDA   HARGS+21
   CMP   #$88
   BNE   .jcmp_skip@0
   LDA   HARGS+20
   BNE   .jcmp_skip@0
   LDA   HARGS+19
   BNE   .jcmp_skip@0
   LDA   HARGS+18
   BNE   .jcmp_skip@0
   LDA   HARGS+17
   BNE   .jcmp_skip@0
   LDA   HARGS+16
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDA   #$FF
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+1
   STA   HARGS+5
   LDA   #$CE
   STA   HARGS
   LDA   #$9C
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+13
   BNE   .jcmp_skip@3
   LDA   HARGS+12
   CMP   #$32
   BEQ   .if_end@1
.jcmp_skip@3:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   LDA   #$00
   JSR   main@run0
   JSR   main@run1
   LDA   #$88
   STA   HARGS+13
   LDA   #$B3
   STA   HARGS+14
   LDA   #$E0
   STA   HARGS+4
   LDA   #$FF
   STA   HARGS+5
   LDA   #$EF
   STA   HARGS+6
   LDA   #$40
   STA   HARGS+15
   STA   HARGS+7
   JSR   ddiv
   LDX   #$07
.main@reroll@0:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .main@reroll@0
   JSR   d2ul
   LDA   HARGS+11
   BNE   .jcmp_skip@4
   LDA   HARGS+10
   BNE   .jcmp_skip@4
   LDA   HARGS+9
   BNE   .jcmp_skip@4
   LDA   HARGS+8
   CMP   #$0D
   BEQ   .if_end@4
.jcmp_skip@4:
   LDX   #$00
   LDA   #$03
   RTS
.if_end@4:
   LDX   #$00
   TXA
   RTS

main@run1:
   SUBROUTINE

   STA   HARGS
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   RTS

main@run0:
   SUBROUTINE

   STA   HARGS+8
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   RTS
