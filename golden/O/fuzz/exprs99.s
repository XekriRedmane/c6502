SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2	EQU	$80
__zpabi_ckd__v2	EQU	$80
__zpabi_check__v3_0	EQU	$81
__zpabi_ckd__v3_0	EQU	$81
__zpabi_check__v3_1	EQU	$82
__zpabi_ckd__v3_1	EQU	$82
__zpabi_check__v3_2	EQU	$83
__zpabi_ckd__v3_2	EQU	$83
__zpabi_check__v3_3	EQU	$84
__zpabi_ckd__v3_3	EQU	$84
__zpabi_check__v4	EQU	$85
__zpabi_ckd__v4	EQU	$85
__zpabi_check__v5	EQU	$86
__zpabi_ckd__v5	EQU	$86
__local_main__2	EQU	$89
__local_main__3	EQU	$8A
__local_check__fail_1	EQU	$8B
__local_ckd__fail_1	EQU	$8B
__local_check__fail_0	EQU	$8C
__local_ckd__fail_0	EQU	$8C
__local_check__0	EQU	$8D
__local_ckd__0	EQU	$8D
__local_check__1	EQU	$8E
__local_ckd__v1	EQU	$8F
__local_check__3	EQU	$90
__local_ckd10__v1	EQU	$90
__local_ckd11__0	EQU	$90
__local_ckd9__0	EQU	$90
__local_ckd11__1	EQU	$91
__local_ckd8__v2	EQU	$91
__local_ckd9__1	EQU	$91
__local_check__5	EQU	$92
__local_ckd10__0	EQU	$92
__local_ckd11__2	EQU	$92
__local_ckd8__0	EQU	$92
__local_ckd9__2	EQU	$92
__local_check__6	EQU	$93
__local_ckd10__1	EQU	$93
__local_ckd8__1	EQU	$93
__local_ckd9__3	EQU	$93
__local_check__v1	EQU	$94
__local_ckd10__r	EQU	$94
__local_ckd11__4	EQU	$94
__local_ckd8__r	EQU	$94
__local_ckd9__4	EQU	$94
__local_check__v0_1	EQU	$95
__local_ckd11__5	EQU	$95
__local_ckd9__5	EQU	$95
__local_check__v0_0	EQU	$96
__local_ckd11__r	EQU	$96
__local_ckd9__6	EQU	$96
__local_ckd9__7	EQU	$97
__local_ckd9__8	EQU	$98
__local_ckd9__v4	EQU	$99
__local_ckd9__9	EQU	$9A
__local_ckd9__10	EQU	$9B
__local_ckd9__11	EQU	$9C
__local_ckd9__12	EQU	$9D
__local_ckd9__13	EQU	$9E
__local_ckd9__14	EQU	$9F
__local_ckd9__v2	EQU	$A2
__local_ckd9__r	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v1,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,, changes=__zpabi_check__v4
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1,__zpabi_ckd10__v2 locals=__local_ckd10__v1,__local_ckd10__v2,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v2,__zpabi_ckd8__v4 locals=__local_ckd8__v4,__local_ckd8__v2,__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v2,__zpabi_ckd9__v4 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__v4,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__v2,__local_ckd9__r indirect=false in_cycle=false param_regs=A,X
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
; item check@run1 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v2
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__0
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__1
   TXA
   SEC
   SBC   #$07
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$10
   STA   HARGS
   LDA   __local_ckd8__v2
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd8__0),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd8__0),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd8__0),Y
   INY
   STA   (__local_ckd8__0),Y
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$0F
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$F0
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

   STA   __local_ckd9__v2
   STX   __local_ckd9__v4
   ORA   #$00
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__8
   STA   __local_ckd9__7
   STA   __local_ckd9__14
   STA   __local_ckd9__13
   STA   __local_ckd9__12
   STA   __local_ckd9__11
   STA   __local_ckd9__10
   TXA
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__9
   TXA
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __local_ckd9__v2
   CLC
   ADC   __local_ckd9__v4
   STA   __local_ckd9__v4
   LDA   __local_ckd9__8
   ADC   __local_ckd9__6
   STA   __local_ckd9__8
   LDA   __local_ckd9__7
   ADC   __local_ckd9__5
   STA   __local_ckd9__7
   LDA   __local_ckd9__14
   ADC   __local_ckd9__4
   STA   __local_ckd9__6
   LDA   __local_ckd9__13
   ADC   __local_ckd9__3
   STA   __local_ckd9__5
   LDA   __local_ckd9__12
   ADC   __local_ckd9__2
   STA   __local_ckd9__4
   LDA   __local_ckd9__11
   ADC   __local_ckd9__1
   STA   __local_ckd9__3
   LDA   __local_ckd9__10
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   ROL
   LDX   __local_ckd9__v4
   STX   __local_ckd9__r
   SEC
   SBC   __local_ckd9__9
   STA   __local_ckd9__2
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$FF
   CMP   __local_ckd9__v4
   LDA   #$00
   SBC   __local_ckd9__8
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   TYA
   ORA   __local_ckd9__2
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@6:
   LDA   #$01
.cmp_end@5:
   AND   __local_ckd9__1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$FE
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDY   #<__local_ckd10__r
   STY   __local_ckd10__0
   LDY   #>__local_ckd10__r
   STY   __local_ckd10__1
   CMP   #$12
   LDA   #$0A
   ADC   #$00
   STA   __local_ckd10__v1
   TXA
   SEC
   SBC   #$09
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   HARGS
   LDA   __local_ckd10__v1
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd10__0),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd10__0),Y
   LDA   __local_ckd10__r
   ORA   __local_ckd10__r+1
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   HARGS
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__5
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS+4
   LDY   #$FF
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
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
   CMP   #$80
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__1
   SBC   #$FF
   LDA   __local_ckd11__0
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$FD
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v1
   LDX   __zpabi_ckd__v4
   LDA   __zpabi_ckd__v2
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
   LDX   __zpabi_ckd__v4
   LDA   __zpabi_ckd__v2
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v2
   LDA   __local_ckd__v1
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v1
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v1
   TYA
   BNE   .or_true@12
   TXA
   ORA   __local_check__v0_0
   BEQ   .or_end@13
.or_true@12:
   LDA   #$01
.or_end@13:
   STA   __local_check__fail_0
   LDA   __zpabi_check__v4
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__3
   LDA   __local_check__fail_0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __zpabi_check__v4
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   HARGS+4
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@16
.jcmp_skip@12:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@16:
   STA   __local_check__fail_1
   LDA   __local_check__v1
   BEQ   .and_false@17
   LDA   #$01
.and_false@17:
.and_end@18:
   CMP   __zpabi_check__v3_0
   LDA   #$00
   JSR   check@run0
   LDA   #$00
   ROL
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __local_check__v0_0
   STA   HARGS+2
   LDA   __local_check__v0_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   ORA   HARGS+7
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@19:
   LDA   #$00
   CMP   __zpabi_check__v3_0
   JSR   check@run0
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__0
   LDA   __zpabi_check__v2
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__6
   LDA   __local_check__0
   CLC
   ADC   __zpabi_check__v2
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__6
   STA   __local_check__0
   LDA   __local_check__v1
   SEC
   SBC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   BNE   .jcmp_skip@16
   LDA   __local_check__1
   CMP   #$03
   BEQ   .if_end@20
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v5
   CMP   #$01
   BEQ   .vthread@1
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5
   CMP   #$FF
   BEQ   .cmp_true@17
.vthread@1:
   LDA   #$00
   BEQ   .cmp_end@18
.cmp_true@17:
   LDA   #$01
.cmp_end@18:
   CLC
   SBC   __local_check__v1
   LDA   #$00
   ROL
   ORA   __zpabi_check__v2
   STA   __local_check__1
   LDA   __local_check__6
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@22
.jcmp_skip@19:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   JSR   check@run1
   BEQ   .and_false@23
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .and_false@23
   LDA   #$01
.and_false@23:
.and_end@24:
   STA   __local_check__5
   LDX   __zpabi_check__v5
   BEQ   .shift_done@21
.shift_loop@20:
   LDA   __local_check__3
   ASL
   ROR   __local_check__3
   ROR   __zpabi_check__v4
   DEX
   BNE   .shift_loop@20
.shift_done@21:
   LDA   #$F8
   ORA   __zpabi_check__v4
   STA   __local_check__1
   LDA   #$FF
   ORA   __local_check__3
   STA   __local_check__0
   LDA   __local_check__5
   CLC
   ADC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   LDA   __local_check__v0_0
   CMP   __zpabi_check__v2
   LDA   __local_check__v0_1
   SBC   __local_check__6
   LDA   #$00
   ROL
   STA   __zpabi_check__v4
   SEC
   LDA   #$00
   SBC   __local_check__v1
   STA   __local_check__1
   LDA   #$00
   SBC   #$00
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@23
   LDA   __zpabi_check__v4
   CMP   __local_check__1
   BEQ   .cmp_true@22
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   CMP   __local_check__v0_0
   LDA   #$00
   SBC   __local_check__v0_1
   BCC   .if_end@26
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@26:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .and_false@27
   JSR   check@run1
   BEQ   .and_false@27
   LDA   #$01
.and_false@27:
.and_end@28:
   STA   __local_check__0
   LDA   __zpabi_check__v2
   STA   HARGS
   LDA   __local_check__6
   STA   HARGS+1
   LDA   __local_check__0
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .jcmp_skip@25
   LDA   HARGS+4
   CMP   #$FF
   BEQ   .if_end@29
.jcmp_skip@25:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@29:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   ORA   __zpabi_check__v3_2
   ORA   __zpabi_check__v3_3
   RTS

check@run0:
   SUBROUTINE

   SBC   __zpabi_check__v3_1
   LDA   #$00
   SBC   __zpabi_check__v3_2
   LDA   #$00
   SBC   __zpabi_check__v3_3
   RTS

main:
   SUBROUTINE

   LDA   #$FF
   STA   __zpabi_check__v2
   STA   __zpabi_check__v4
   LDA   #$00
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   LDA   #$01
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5
   LDX   #$00
   LDY   #$03
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$FF
   STA   __zpabi_ckd__v2
   STA   __zpabi_ckd__v4
   LDA   #$00
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5
   LDX   #$00
   LDY   #$03
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
