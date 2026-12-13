SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__i	EQU	$9B

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13,__local_main__o_12,__local_main__o_11,__local_main__o_10,__local_main__o_8,__local_main__o_9,__local_main__o_7,__local_main__o_6,__local_main__o_5,__local_main__o_4,__local_main__o_3,__local_main__o_2,__local_main__o_1,__local_main__o_0,__local_main__i,__local_main__15,__local_main__16,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__21,__local_main__22 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; runtime hargs_size=32 hargs_need=17
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$61
   STA   __local_main__i
   LDA   #$00
   LDY   #$00
   SEC
   LDA   #$80
   SEC
   TYA
   LDA   #$63
   SEC
.if_end@0:
   TYA
   LDA   #$01
   SEC
   LDA   #$86
   SEC
   LDA   #$C4
   SEC
.if_end@2:
   LDA   #$02
   STA   HARGS
   TYA
   STA   HARGS+1
   STA   HARGS+2
   LDY   #$80
   STY   HARGS+3
   LDY   #$00
   JSR   main@run0
   LDA   #$1A
   STA   HARGS+8
   JSR   lsr64
   LDA   HARGS+13
   BNE   .jcmp_skip@4
   LDA   HARGS+12
   BNE   .jcmp_skip@4
   LDA   HARGS+11
   BNE   .jcmp_skip@4
   LDA   HARGS+10
   BNE   .jcmp_skip@4
   LDA   HARGS+9
   CMP   #$20
   BEQ   .if_end@3
.jcmp_skip@4:
   LDX   #$00
   LDA   #$04
   RTS
.if_end@3:
   LDA   #$0C
   STA   HARGS+8
   LDA   __local_main__i
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   JSR   main@run0
   JSR   asl64
   LDA   HARGS+16
   BNE   .jcmp_skip@5
   LDA   HARGS+15
   BNE   .jcmp_skip@5
   LDA   HARGS+14
   BNE   .jcmp_skip@5
   LDA   HARGS+13
   BNE   .jcmp_skip@5
   LDA   HARGS+12
   BNE   .jcmp_skip@5
   LDA   HARGS+11
   CMP   #$06
   BNE   .jcmp_skip@5
   LDA   HARGS+10
   CMP   #$10
   BNE   .jcmp_skip@5
   LDA   HARGS+9
   BEQ   .if_end@4
.jcmp_skip@5:
   LDX   #$00
   LDA   #$05
   RTS
.if_end@4:
   TAX
   RTS

main@run0:
   SUBROUTINE

   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   RTS
