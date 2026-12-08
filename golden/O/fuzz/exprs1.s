SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v0	EQU	$26
v1	EQU	$27
v3	EQU	$29
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_1	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_0	EQU	$87
__local_check__0	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__2	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd11__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd11__r	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd10__r	EQU	$8F
__local_ckd8__r	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5 indirect=false in_cycle=false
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
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v2 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v0 size=1 at=auto def=true init=$91 weight=3
; zp v1 size=2 at=auto def=true init=$FF,$FF weight=6
; zp v3 size=1 at=auto def=true init=$FF weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__5
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__6
   LDA   v1+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$F8
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   LDA   v1
   STA   HARGS+4
   LDA   v1+1
   STA   HARGS+5
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd8__4
   LDA   HARGS+9
   STA   __local_ckd8__3
   LDA   HARGS+10
   STA   __local_ckd8__2
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__5),Y
   CMP   #$80
   LDA   __local_ckd8__3
   SBC   #$FF
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__0
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$7F
   CMP   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$08
   BNE   .or_true@0
   LDA   #$00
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

   LDY   #$00
   LDA   #$80
   CMP   #$80
   BNE   .or_true@2
   TYA
   BEQ   .tail@0
.or_true@2:
   LDA   #$01
.tail@0:
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   v1
   SEC
   SBC   v2
   STA   __local_ckd10__4
   LDA   v1+1
   SBC   v2+1
   STA   __local_ckd10__3
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__0
   LDA   __local_ckd10__4
   STA   __local_ckd10__r
   LDA   __local_ckd10__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$F9
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__5
   LDA   v4
   STA   HARGS
   LDA   v4+1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   v0
   STA   HARGS+4
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd11__2
   LDA   HARGS+10
   STA   __local_ckd11__1
   LDA   HARGS+11
   STA   __local_ckd11__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__4),Y
   CLC
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$11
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
   BNE   .ckd@ssa_block@1
   STA   __local_ckd__fail_0
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$00
   STA   __local_ckd__fail_0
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
   LDA   __local_ckd__fail_0
   RTS

check:
   SUBROUTINE

   LDA   v3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   TAY
   LDA   v0
   ORA   v3
   STA   __local_check__fail_1
   TYA
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__fail_1
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@7:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$FF
   CMP   v4
   LDA   #$7F
   SBC   v4+1
   LDA   #$00
   ROL
   AND   v3
   CMP   #$00
   BCS   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDA   #$FF
   CLC
   ADC   v5
   TAY
   LDA   #$00
   ADC   v5+1
   STA   __local_check__0
   LDA   #$00
   ADC   v5+2
   STA   __local_check__r_0
   LDA   #$00
   ADC   v5+3
   STA   __local_check__r_1
   TYA
   ORA   __local_check__0
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   BEQ   .check@jthread@0
   LDA   v1+1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   HARGS+2
   STA   HARGS+3
   LDA   v1
   STA   HARGS
   LDA   v1+1
   STA   HARGS+1
   LDA   #$08
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   BMI   .if_end@20
.check@jthread@0:
   LDA   v1
   ORA   v1+1
   BNE   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   v4
   CLC
   SBC   v4
   LDA   v4+1
   SBC   v4+1
   LDA   #$00
   ROL
   STA   __local_check__2
   LDA   v1+1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__r_0
   STA   __local_check__r_1
   LDA   __local_check__2
   AND   v1
   TAY
   LDA   #$00
   AND   v1+1
   STA   __local_check__0
   LDA   #$00
   AND   __local_check__r_0
   STA   __local_check__r_0
   LDA   #$00
   AND   __local_check__r_1
   STA   __local_check__r_1
   TYA
   ORA   __local_check__0
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@25:
   LDA   v1+1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__0
   STA   __local_check__r_1
   LDA   v0
   CMP   v2
   LDA   #$00
   SBC   v2+1
   LDA   #$00
   ROL
   TAY
   LDA   v5
   CMP   v1
   LDA   v5+1
   SBC   v1+1
   LDA   v5+2
   SBC   __local_check__0
   LDA   v5+3
   SBC   __local_check__r_1
   TYA
   ADC   #$00
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__r_0
   LDA   #$00
   SBC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@14
   LDA   __local_check__r_0
   CMP   #$FF
   BEQ   .if_end@26
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@26:
   LDA   v5
   ORA   v5+1
   ORA   v5+2
   ORA   v5+3
   BEQ   .if_end@27
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@27:
   LDA   v2+1
   BNE   .jcmp_skip@15
   LDA   v2
   CMP   #$06
   BEQ   .if_end@29
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
   LDA   v2+1
   BNE   .jcmp_skip@16
   LDA   v2
   CMP   #$06
   BEQ   .if_end@29
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@29:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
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

v2:
   DC.W  $0006

v4:
   DC.W  $9B81

v5:
   DS.B  4

__zp_init:
   SUBROUTINE

   LDA   #$91
   STA   v0
   LDA   #$FF
   STA   v1
   STA   v1+1
   STA   v3
   RTS
