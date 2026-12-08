SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v4	EQU	$27
v5	EQU	$28
v0	EQU	$29
v2	EQU	$2B
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__2	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__4	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd11__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd10__r	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd9__r	EQU	$8E
__local_ckd11__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd11__r	EQU	$92
__local_ckd8__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r,__local_ckd9__7 indirect=false in_cycle=false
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
; item v3 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$FF weight=7
; zp v4 size=1 at=auto def=true init=$FF weight=5
; zp v5 size=1 at=auto def=true init=$00 weight=5
; zp v0 size=2 at=auto def=true init=$76,$E4 weight=7
; zp v2 size=2 at=auto def=true init=$05,$00 weight=6
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v5
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   v3
   CLC
   ADC   v5
   STA   __local_ckd8__7
   LDA   v3+1
   ADC   __local_ckd8__2
   STA   __local_ckd8__6
   LDA   #$00
   ADC   __local_ckd8__1
   STA   __local_ckd8__5
   LDA   #$00
   ADC   __local_ckd8__0
   STA   __local_ckd8__4
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   LDX   __local_ckd8__6
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__5
   STX   __local_ckd8__r+2
   LDX   __local_ckd8__4
   STX   __local_ckd8__r+3
   STA   __local_ckd8__r+7
   LDA   __local_ckd8__4
   BMI   .or_true@0
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__7
   CMP   #$FF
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

   LDA   v4
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd9__2
   LDA   v5
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd9__0
   LDA   v4
   SEC
   SBC   v5
   STA   __local_ckd9__1
   LDA   __local_ckd9__2
   SBC   __local_ckd9__0
   STA   __local_ckd9__r+1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v5
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_ckd10__0
   LDA   #$11
   SEC
   SBC   v5
   STA   __local_ckd10__3
   LDA   #$36
   SBC   __local_ckd10__0
   TAY
   LDA   #$00
   SBC   #$00
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   TYA
   STA   __local_ckd10__r+1
   CMP   #$80
   TXA
   SBC   #$FF
   PLA
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$36
   BNE   .or_true@4
   LDA   __local_ckd10__3
   CMP   #$11
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v2
   CLC
   ADC   v3
   STA   __local_ckd11__7
   LDA   #$00
   ADC   v3+1
   STA   __local_ckd11__6
   LDA   #$00
   ADC   v3+2
   STA   __local_ckd11__5
   LDA   #$00
   ADC   v3+3
   STA   __local_ckd11__4
   LDA   #$00
   ADC   #$00
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__0
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__5
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__4
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__7
   CLC
   SBC   #$FF
   LDA   __local_ckd11__6
   SBC   #$FF
   LDA   __local_ckd11__5
   SBC   #$FF
   LDA   __local_ckd11__4
   SBC   #$7F
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$04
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

   LDA   v4
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__fail_1
   LDA   v2
   ORA   v4
   STA   __local_check__r
   LDA   v2+1
   ORA   __local_check__fail_1
   TAY
   LDA   v2
   LSR
   LDA   #$00
   ROR
   STA   __local_check__fail_1
   TYA
   CMP   __local_check__fail_1
   BNE   .vthread@0
   LDA   __local_check__r
   BEQ   .check@ssa_block@1
.vthread@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v0
   STA   HARGS+2
   LDA   #$07
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   v0+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   #$01
   AND   v3
   EOR   HARGS+4
   CMP   #$01
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_check__r
   LDA   #$FF
   SEC
   SBC   v1
   STA   __local_check__2
   LDA   #$FF
   SBC   __local_check__r
   STA   __local_check__1
   LDA   v1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__r
   LDA   __local_check__1
   CMP   __local_check__r
   BNE   .thread@0
   LDA   __local_check__2
   CMP   v1
   BEQ   .cmp_true@19
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   __local_check__2
   LDA   v1
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__0
   LDA   v0+1
   CMP   v0+1
   BNE   .thread@1
   LDA   v0
   CMP   v0
   BEQ   .cmp_true@24
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@25
.cmp_true@24:
   LDA   #$01
.cmp_end@25:
   STA   __local_check__r
   LDA   v1
   CMP   __local_check__r
   LDA   __local_check__0
   SBC   #$00
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__r
   LDA   __local_check__2
   CMP   __local_check__r
   BCC   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v1
   CMP   #$FF
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v0
   CLC
   ADC   #$FF
   STA   __local_check__2
   LDA   v0+1
   ADC   #$FF
   STA   __local_check__1
   LDA   v2
   STA   __local_check__r
   LDA   v2+1
   STA   __local_check__0
   LDX   v2
   BEQ   .shift_done@29
.shift_loop@28:
   ASL   __local_check__r
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@28
.shift_done@29:
   LDA   __local_check__r
   CLC
   SBC   __local_check__2
   LDA   __local_check__0
   SBC   __local_check__1
   BCC   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v0
   STA   HARGS
   LDA   v0+1
   STA   HARGS+1
   LDA   v2
   STA   HARGS+2
   LDA   v2+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+7
   CMP   v0+1
   BNE   .thread@2
   LDA   HARGS+6
   CMP   v0
   BEQ   .cmp_true@30
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   EOR   v0
   STA   __local_check__0
   LDA   #$00
   EOR   v0+1
   CMP   #$E4
   BNE   .jcmp_skip@33
   LDA   __local_check__0
   CMP   #$76
   BEQ   .if_end@19
.jcmp_skip@33:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   v4
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   __local_check__1
   LDA   v1
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_check__r
   SEC
   LDA   #$00
   SBC   v1
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__r
   STA   __local_check__r
   LDA   v4
   CMP   __local_check__0
   LDA   __local_check__1
   SBC   __local_check__r
   BVC   .cmp_novf@38
   EOR   #$80
.cmp_novf@38:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   HARGS+1
   LDA   v4
   STA   HARGS
   LDA   #$DC
   STA   HARGS+2
   LDA   #$74
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v3
   CLC
   SBC   HARGS+6
   LDA   v3+1
   SBC   HARGS+7
   LDA   v3+2
   SBC   __local_check__0
   LDA   v3+3
   SBC   __local_check__r
   LDA   #$00
   ROL
   CMP   __local_check__3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v1
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_check__1
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   TAY
   TAX
   LDA   v1
   CMP   v3
   LDA   __local_check__1
   SBC   v3+1
   TYA
   SBC   v3+2
   TXA
   SBC   v3+3
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   v1
   SEC
   SBC   v5
   BVC   .cmp_novf@47
   EOR   #$80
.cmp_novf@47:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__3
   LDA   v4
   BMI   .sx_neg@48
   LDA   #$00
   BEQ   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   STA   __local_check__r
   LDA   #$00
   AND   v4
   STA   __local_check__1
   LDA   #$80
   AND   __local_check__r
   STA   __local_check__r
   LDA   #$00
   CMP   v3+3
   BNE   .cmp_true@52
   CMP   v3+2
   BNE   .cmp_true@52
   CMP   v3+1
   BNE   .cmp_true@52
   LDA   __local_check__4
   LDX   #$00
   CMP   v3
   BEQ   .cmp_end@53
.cmp_true@52:
   LDX   #$01
.cmp_end@53:
   STX   __local_check__0
   LDA   #$00
   CMP   __local_check__r
   BNE   .cmp_end@56
   LDA   __local_check__3
   CMP   __local_check__1
   BEQ   .cmp_true@55
   LDA   #$00
   BEQ   .cmp_end@56
.cmp_true@55:
   LDA   #$01
.cmp_end@56:
   ORA   __local_check__0
   CMP   #$01
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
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

v3:
   DC.L  $FFFFFFFF

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v2+1
   STA   v5
   LDA   #$76
   STA   v0
   LDA   #$E4
   STA   v0+1
   LDA   #$FF
   STA   v1
   STA   v4
   LDA   #$05
   STA   v2
   RTS
