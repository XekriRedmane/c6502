SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v0	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__0	EQU	$86
__local_ckd__0	EQU	$86
__local_check__1	EQU	$87
__local_check__2	EQU	$88
__local_check__3	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd11__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd11__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd11__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd11__r	EQU	$8F
__local_ckd9__r	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__r,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run2 section=.text local=true zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v0 size=1 at=auto def=true init=$00 weight=6
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v3
   CLC
   SBC   #$FF
   LDA   v3+1
   SBC   #$7F
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   v3+1
   CMP   #$80
   BNE   .or_true@0
   LDA   v3
   BNE   .or_true@0
   TAX
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   v3
   CMP   #$06
   JSR   ckd9@run2
   SEC
   SBC   v0
   STA   __local_ckd9__4
   JSR   ckd9@run0
   STA   __local_ckd9__3
   JSR   ckd9@run0
   STA   __local_ckd9__2
   JSR   ckd9@run0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+3
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__4
   CMP   #$10
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run2:
   SUBROUTINE

   LDA   v3+1
   SBC   #$00
   LDA   #$0F
   ADC   #$00
   RTS

ckd9@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   #$FE
   SEC
   SBC   v0
   CMP   #$FE
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v3
   CMP   #$13
   JSR   ckd9@run2
   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_ckd11__4
   JSR   ckd9@run0
   STA   __local_ckd11__3
   JSR   ckd9@run0
   STA   __local_ckd11__2
   LDA   #$80
   SBC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@1
   LDA   #$01
.ckd_novf@1:
   LDX   __local_ckd11__3
   STX   __local_ckd11__r+1
   LDX   __local_ckd11__2
   STX   __local_ckd11__r+2
   LDX   __local_ckd11__1
   STX   __local_ckd11__r+3
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$7F
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__4
   CMP   #$F0
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@11
   LDA   __local_ckd__fail_1
   ORA   #$08
   STA   __local_ckd__fail_1
.if_end@11:
   LDX   __local_ckd__fail_1
   LDA   #$00
   RTS

check:
   SUBROUTINE

   LDA   v2
   ORA   v4
   STA   __local_check__1
   LDA   v2+1
   ORA   v4+1
   STA   __local_check__0
   LDA   v2+2
   ORA   v4+2
   STA   __local_check__fail_0
   JSR   check@run1
   BEQ   .and_false@12
   LDA   v5
   ORA   v5+1
   ORA   v5+2
   BEQ   .and_false@12
   LDA   #$01
.and_false@12:
.and_end@13:
   STA   __local_check__fail_1
   LDA   __local_check__1
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __local_check__fail_0
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   LDA   __local_check__fail_1
   STA   HARGS+4
   JSR   lsr32
   LDX   #$02
.check@reroll@0:
   LDA   HARGS+5,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDX   #$02
.check@reroll@1:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   LDA   #$00
   STA   HARGS+3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+14
   BNE   .jcmp_skip@2
   LDA   HARGS+13
   BNE   .jcmp_skip@2
   LDA   HARGS+12
   CMP   #$09
   BNE   .jcmp_skip@2
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.jcmp_skip@2:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   v2
   EOR   v5
   TAY
   LDA   v2+1
   EOR   v5+1
   TAX
   LDA   v2+2
   EOR   v5+2
   PHA
   TYA
   ORA   v4
   STA   __local_check__2
   TXA
   ORA   v4+1
   STA   __local_check__1
   PLA
   ORA   v4+2
   TAY
   LDA   __local_check__2
   CMP   #$11
   LDA   __local_check__1
   SBC   #$04
   TYA
   SBC   #$C2
   LDA   #$00
   SBC   #$28
   LDA   #$00
   SBC   #$91
   JSR   ckd9@run0
   BCC   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   JSR   check@run1
   BEQ   .lnot_true@3
   LDA   #$00
   BEQ   .lnot_end@4
.lnot_true@3:
   LDA   #$01
.lnot_end@4:
   STA   __local_check__3
   LDA   #$00
   CMP   v2+2
   BNE   .cmp_end@6
   CMP   v2+1
   BNE   .cmp_end@6
   LDA   v0
   CMP   v2
   BEQ   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   __local_check__0
   LDA   __local_check__3
   CMP   __local_check__0
   BCS   .if_end@18
   LDA   v2
   ORA   #$BB
   TAY
   LDA   v2+1
   ORA   #$DC
   STA   __local_check__1
   LDA   v2+2
   ORA   #$1E
   STA   __local_check__0
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@18:
   LDX   #$02
.check@reroll@2:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@2
   LDA   #$00
   STA   HARGS+3
   LDA   v0
   STA   __local_check__3
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+7
   AND   #$07
   STA   __local_check__0
   LDA   #$00
   CLC
   SBC   HARGS+5
   LDA   #$00
   SBC   HARGS+6
   LDA   #$00
   SBC   __local_check__0
   LDA   #$00
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__3
   STA   __local_check__1
   JSR   ckd9@run0
   ORA   __local_check__1
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@19:
   LDA   v1
   ORA   v1
   STA   __local_check__1
   LDA   v1+1
   ORA   v1+1
   BNE   .if_end@25
   LDA   __local_check__1
   CMP   #$02
   BNE   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   v4
   ORA   v4+1
   ORA   v4+2
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v1:
   DC.W  $FFFF

v2:
   DS.B  2
   DC.B  $04

v3:
   DC.W  $8000

v4:
   DC.B  $0F
   DS.B  2

v5:
   DC.B  $F2
   DC.B  $26
   DC.B  $18

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v0
   RTS
