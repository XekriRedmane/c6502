SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v3	EQU	$80
__zpabi_ckd__v3	EQU	$80
__zpabi_check__v4	EQU	$81
__zpabi_ckd__v4	EQU	$81
__zpabi_check__v5	EQU	$82
__zpabi_ckd__v5	EQU	$82
__local_main__2	EQU	$85
__local_main__3	EQU	$86
__local_check__fail_1	EQU	$87
__local_ckd__fail_1	EQU	$87
__local_check__fail_0	EQU	$88
__local_check__0	EQU	$89
__local_ckd__0	EQU	$89
__local_check__1	EQU	$8A
__local_check__2	EQU	$8B
__local_ckd__v2	EQU	$8B
__local_check__3	EQU	$8C
__local_ckd__v1	EQU	$8C
__local_check__4	EQU	$8D
__local_ckd10__0	EQU	$8D
__local_ckd11__0	EQU	$8D
__local_ckd8__0	EQU	$8D
__local_check__5	EQU	$8E
__local_ckd10__v2	EQU	$8E
__local_ckd11__v4	EQU	$8E
__local_ckd8__v5	EQU	$8E
__local_check__v2	EQU	$8F
__local_ckd10__v1	EQU	$8F
__local_check__v1	EQU	$90
__local_check__v0	EQU	$91
__local_ckd11__v3	EQU	$91
__local_ckd8__v2	EQU	$91
__local_ckd10__r	EQU	$92
__local_ckd11__r	EQU	$92

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v2,__local_check__v1,__local_check__v0 indirect=false in_cycle=false param_regs=A,X,Y,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2,__local_ckd__v1 indirect=false in_cycle=false param_regs=A,X,Y,,,
; def ckd10 params=__zpabi_ckd10__v1,__zpabi_ckd10__v2 locals=__local_ckd10__0,__local_ckd10__v2,__local_ckd10__v1,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v3,__zpabi_ckd11__v4 locals=__local_ckd11__0,__local_ckd11__v4,__local_ckd11__1,__local_ckd11__2,__local_ckd11__v3,__local_ckd11__r indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v2,__zpabi_ckd8__v5 locals=__local_ckd8__0,__local_ckd8__v5,__local_ckd8__1,__local_ckd8__2,__local_ckd8__v2,__local_ckd8__r,__local_ckd8__4 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v3 locals=__local_ckd9__v3,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r indirect=false in_cycle=false param_regs=A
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
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v2
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__0
   TXA
   CLC
   ADC   __local_ckd8__v2
   STA   __local_ckd8__v5
   LDA   #$00
   ADC   __local_ckd8__0
   BMI   .or_true@0
   BNE   .or_true@0
   LDA   __local_ckd8__v5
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

   CLC
   ADC   #$FF
   BCS   .or_true@2
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v1
   STX   __local_ckd10__v2
   TXA
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd10__0
   LDA   __local_ckd10__v1
   SEC
   SBC   __local_ckd10__v2
   STA   __local_ckd10__v1
   LDA   #$00
   SBC   __local_ckd10__0
   STA   __local_ckd10__0
   LDA   __local_ckd10__v1
   STA   __local_ckd10__r
   LDA   __local_ckd10__0
   JSR   ckd10@run0
   STA   __local_ckd10__v2
   LDA   #$FF
   CMP   __local_ckd10__v1
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd10@run0
   ORA   __local_ckd10__v2
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   RTS

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v3
   STX   __local_ckd11__v4
   TXA
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd11__0
   LDA   __local_ckd11__v3
   SEC
   SBC   __local_ckd11__v4
   STA   __local_ckd11__v4
   LDA   #$00
   SBC   __local_ckd11__0
   STA   __local_ckd11__0
   LDA   __local_ckd11__v4
   STA   __local_ckd11__r
   LDA   #$7F
   CMP   __local_ckd11__v4
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .jcmp_novf@7
   EOR   #$80
.jcmp_novf@7:
   BMI   .or_true@6
   LDA   __local_ckd11__r
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STX   __local_ckd__v1
   STY   __local_ckd__v2
   LDX   __zpabi_ckd__v5
   TYA
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __zpabi_ckd__v3
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v2
   LDA   __local_ckd__v1
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v4
   LDA   __zpabi_ckd__v3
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

   STA   __local_check__v0
   STX   __local_check__v1
   STY   __local_check__v2
   TYA
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__5
   TXA
   EOR   __local_check__v2
   STA   HARGS
   TXA
   CLC
   ADC   __zpabi_check__v3
   STA   HARGS+2
   LDA   #$00
   ADC   #$00
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   ORA   HARGS+5
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5
   JSR   ckd10@run0
   STA   __local_check__1
   LDA   __zpabi_check__v4
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__4
   LDA   __local_check__v2
   AND   __zpabi_check__v4
   STA   __local_check__0
   LDA   __local_check__5
   AND   __local_check__4
   STA   __local_check__2
   LDA   __local_check__1
   SEC
   SBC   __local_check__0
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__2
   STA   __local_check__1
   SEC
   LDA   #$00
   SBC   __local_check__v2
   TAX
   BEQ   .shift_done@13
.shift_loop@12:
   LDA   __local_check__1
   ASL
   ROR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@12
.shift_done@13:
   LDA   __local_check__1
   BNE   .jcmp_skip@14
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@18
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@18:
   LDA   __local_check__v2
   ORA   #$07
   STA   HARGS
   LDA   __local_check__5
   STA   HARGS+1
   LDA   __zpabi_check__v5
   CMP   __local_check__v1
   LDA   #$00
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__v1
   STA   HARGS+4
   LDA   #$00
   SBC   #$00
   STA   HARGS+5
   LDA   #$00
   SBC   #$00
   STA   HARGS+6
   LDA   #$00
   SBC   #$00
   STA   HARGS+7
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@15
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@15
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@15
   LDA   HARGS+8
   CMP   #$F9
   BEQ   .if_end@19
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@19:
   LDA   __local_check__v2
   ORA   __local_check__5
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   LDA   __zpabi_check__v4
   SEC
   SBC   #$FF
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   JSR   ckd10@run0
   TAY
   LDA   #$FF
   SEC
   SBC   __local_check__v2
   STA   __local_check__1
   LDA   #$FF
   SBC   __local_check__5
   STA   __local_check__0
   TYA
   EOR   __local_check__1
   STA   __local_check__1
   LDA   #$00
   EOR   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@17
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@23
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@23:
   LDA   __local_check__v0
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@21
   CMP   __local_check__1
   BNE   .cmp_end@21
   CMP   __local_check__2
   BNE   .cmp_end@21
   LDA   #$80
   CMP   __local_check__v0
   BEQ   .cmp_true@20
   LDA   #$00
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   STA   __local_check__3
   LDA   __local_check__v2
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   TAY
   TAX
   PHA
   LDA   __local_check__v2
   CMP   __local_check__3
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   JSR   ckd10@run0
   EOR   #$01
   ORA   __zpabi_check__v3
   CMP   #$01
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   __zpabi_check__v4
   ORA   __zpabi_check__v5
   STA   __local_check__0
   LDA   __local_check__4
   STA   __local_check__1
   LDX   __local_check__v1
   BEQ   .shift_done@27
.shift_loop@26:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@26
.shift_done@27:
   LDA   #$01
   CMP   __local_check__0
   LDA   #$00
   SBC   __local_check__1
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   JSR   ckd10@run0
   CMP   #$01
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v3
   STA   __zpabi_check__v4
   LDA   #$FF
   STA   __zpabi_check__v5
   LDX   #$00
   LDY   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v3
   STA   __zpabi_ckd__v4
   LDA   #$FF
   STA   __zpabi_ckd__v5
   LDX   #$00
   LDY   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
