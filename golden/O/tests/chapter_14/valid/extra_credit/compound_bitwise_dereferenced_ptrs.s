SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__ui,__local_main__13,__local_main__14,__local_main__15,__local_main__l,__local_main__17,__local_main__18,__local_main__19,__local_main__20,__local_main__21,__local_main__22,__local_main__23 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item ul section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   ul
   AND   #$18
   STA   ul
   LDA   ul+1
   AND   #$FC
   STA   ul+1
   LDA   ul+7
   BNE   .jcmp_skip@0
   LDA   ul+6
   BNE   .jcmp_skip@0
   LDA   ul+5
   BNE   .jcmp_skip@0
   LDA   ul+4
   BNE   .jcmp_skip@0
   LDA   ul+3
   CMP   #$FB
   BNE   .jcmp_skip@0
   LDA   ul+2
   CMP   #$FA
   BNE   .jcmp_skip@0
   LDA   ul+1
   CMP   #$F8
   BNE   .jcmp_skip@0
   LDA   ul
   CMP   #$18
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDA   #$FF
   STA   ul+1
   LDA   #$00
   LDA   #$FB
   SEC
   LDA   #$FA
   SEC
   LDA   #$FF
   SEC
   LDA   #$18
   SEC
.vthread@0:
   LDX   #$00
   LDA   #$03
   RTS

ul:
   DC.L  $FBFAF9F8
   DC.L  $00000000
