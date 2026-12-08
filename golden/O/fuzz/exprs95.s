SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v0_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v0_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v0_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v0_3	EQU	$83
__zpabi_check__v0_4	EQU	$84
__zpabi_ckd__v0_4	EQU	$84
__zpabi_check__v0_5	EQU	$85
__zpabi_ckd__v0_5	EQU	$85
__zpabi_check__v0_6	EQU	$86
__zpabi_ckd__v0_6	EQU	$86
__zpabi_check__v1_0	EQU	$87
__zpabi_ckd__v1_0	EQU	$87
__zpabi_check__v1_1	EQU	$88
__zpabi_ckd__v1_1	EQU	$88
__zpabi_check__v1_2	EQU	$89
__zpabi_ckd__v1_2	EQU	$89
__zpabi_check__v1_3	EQU	$8A
__zpabi_ckd__v1_3	EQU	$8A
__zpabi_check__v1_4	EQU	$8B
__zpabi_ckd__v1_4	EQU	$8B
__zpabi_check__v1_5	EQU	$8C
__zpabi_ckd__v1_5	EQU	$8C
__zpabi_check__v1_6	EQU	$8D
__zpabi_ckd__v1_6	EQU	$8D
__zpabi_check__v2_0	EQU	$8E
__zpabi_ckd__v2_0	EQU	$8E
__zpabi_check__v2_1	EQU	$8F
__zpabi_ckd__v2_1	EQU	$8F
__zpabi_check__v4	EQU	$90
__zpabi_ckd__v4	EQU	$90
__zpabi_check__v5_0	EQU	$91
__zpabi_ckd__v5_0	EQU	$91
__zpabi_check__v5_1	EQU	$92
__zpabi_ckd__v5_1	EQU	$92
__local_main__2	EQU	$95
__local_main__3	EQU	$96
__local_check__fail_1	EQU	$97
__local_ckd__fail_1	EQU	$97
__local_check__fail_0	EQU	$98
__local_ckd__fail_0	EQU	$98
__local_check__0	EQU	$99
__local_ckd__0	EQU	$99
__local_check__1	EQU	$9A
__local_check__2	EQU	$9B
__local_ckd10__v5_1	EQU	$9B
__local_ckd9__v5_0	EQU	$9B
__local_check__3	EQU	$9C
__local_ckd10__0	EQU	$9C
__local_ckd11__v4	EQU	$9C
__local_ckd9__0	EQU	$9C
__local_check__4	EQU	$9D
__local_ckd10__1	EQU	$9D
__local_ckd11__1	EQU	$9D
__local_ckd9__1	EQU	$9D
__local_check__5	EQU	$9E
__local_ckd10__2	EQU	$9E
__local_ckd10__3	EQU	$9F
__local_ckd8__r	EQU	$9F
__local_check__v3	EQU	$A0
__local_ckd10__4	EQU	$A0
__local_ckd9__v5_1	EQU	$A0
__local_ckd10__r	EQU	$A1
__local_ckd9__r	EQU	$A1

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v0_4,__zpabi_check__v0_5,__zpabi_check__v0_6,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v1_4,__zpabi_check__v1_5,__zpabi_check__v1_6,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v3 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,Y,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v0_4,__zpabi_ckd__v0_5,__zpabi_ckd__v0_6,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v1_4,__zpabi_ckd__v1_5,__zpabi_ckd__v1_6,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 locals=__local_ckd10__v5_1,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v4 locals=__local_ckd11__0,__local_ckd11__v4,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v3,__zpabi_ckd8__v4 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 locals=__local_ckd9__v5_0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__v5_1,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A,X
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
; runtime hargs_size=32 hargs_need=23
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   TXA
   SEC
   SBC   #$06
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$05
   TAY
   CMP   #$F2
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ROL
   TAX
   TYA
   CLC
   ADC   #$0E
   STA   __local_ckd8__r
   TXA
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$13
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

   SEC
   SBC   #$01
   STA   __local_ckd9__1
   TXA
   SBC   #$00
   STA   __local_ckd9__v5_1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__0
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__v5_0
   LDA   __local_ckd9__1
   STA   __local_ckd9__r
   LDA   __local_ckd9__v5_1
   STA   __local_ckd9__r+1
   LDA   #$FF
   CMP   __local_ckd9__1
   LDA   #$7F
   SBC   __local_ckd9__v5_1
   LDA   #$00
   SBC   __local_ckd9__0
   LDA   #$00
   SBC   __local_ckd9__v5_0
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$A1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$10
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   HARGS+4
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__3
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__4
   LDA   #$78
   STA   HARGS
   LDA   #$A0
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+6
   STA   HARGS+7
   STX   HARGS+5
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd10__2
   LDA   HARGS+9
   STA   __local_ckd10__1
   LDA   HARGS+10
   STA   __local_ckd10__0
   LDA   HARGS+11
   STA   __local_ckd10__v5_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__3),Y
   LDA   __local_ckd10__1
   INY
   STA   (__local_ckd10__3),Y
   LDA   __local_ckd10__2
   CLC
   SBC   #$FF
   LDA   __local_ckd10__1
   SBC   #$7F
   LDA   __local_ckd10__0
   SBC   #$00
   LDA   __local_ckd10__v5_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$1F
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$F8
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v4
   ORA   #$00
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd11__1
   LDA   __local_ckd11__v4
   SEC
   SBC   #$02
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$08
   CLC
   ADC   __local_ckd11__v4
   STA   __local_ckd11__v4
   LDA   #$00
   ADC   __local_ckd11__1
   BMI   .or_true@6
   LDA   __local_ckd11__v4
   CMP   #$09
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd__v4
   TYA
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
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v4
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

   STY   __local_check__v3
   LDA   __zpabi_check__v4
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   TAX
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v2_0
   TXA
   SBC   __zpabi_check__v2_1
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   TAX
   LDA   __zpabi_check__v2_0
   STA   __local_check__fail_1
   LDA   __zpabi_check__v2_1
   STA   __local_check__fail_0
   CPX   #$00
   BEQ   .shift_done@9
.shift_loop@8:
   LDA   __local_check__fail_0
   ASL
   ROR   __local_check__fail_0
   ROR   __local_check__fail_1
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   __local_check__fail_0
   BMI   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   CPY   #$04
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v0_0
   ORA   __zpabi_check__v0_1
   ORA   __zpabi_check__v0_2
   ORA   __zpabi_check__v0_3
   ORA   __zpabi_check__v0_4
   ORA   __zpabi_check__v0_5
   ORA   __zpabi_check__v0_6
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v4
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v0_0
   STA   HARGS
   LDA   __zpabi_check__v0_1
   STA   HARGS+1
   LDA   __zpabi_check__v0_2
   STA   HARGS+2
   LDA   __zpabi_check__v0_3
   STA   HARGS+3
   LDA   __zpabi_check__v0_4
   STA   HARGS+4
   LDA   __zpabi_check__v0_5
   STA   HARGS+5
   LDA   __zpabi_check__v0_6
   STA   HARGS+6
   LDA   #$00
   STA   HARGS+7
   LDY   #$FD
   STY   HARGS+8
   LDY   #$00
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   __zpabi_check__v5_0
   AND   HARGS+16
   TAY
   LDA   __zpabi_check__v5_1
   AND   HARGS+17
   STA   __local_check__5
   LDA   #$00
   AND   HARGS+18
   STA   __local_check__4
   LDA   #$00
   AND   HARGS+19
   STA   __local_check__3
   LDA   #$00
   AND   HARGS+20
   STA   __local_check__2
   LDA   #$00
   AND   HARGS+21
   STA   __local_check__1
   LDA   #$00
   AND   HARGS+22
   STA   __local_check__0
   TYA
   ORA   __local_check__5
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   BEQ   .and_false@17
   LDA   __local_check__v3
   BEQ   .and_false@17
   LDX   #$01
   BNE   .and_end@18
.and_false@17:
   TAX
.and_end@18:
   LDA   __zpabi_check__v5_0
   STA   __local_check__2
   LDA   __zpabi_check__v5_1
   STA   __local_check__3
   CPX   #$00
   BEQ   .shift_done@11
.shift_loop@10:
   ASL   __local_check__2
   ROL   __local_check__3
   DEX
   BNE   .shift_loop@10
.shift_done@11:
   LDA   __zpabi_check__v0_0
   ORA   __local_check__2
   STA   __local_check__1
   LDA   __zpabi_check__v0_1
   ORA   __local_check__3
   CMP   #$42
   BNE   .jcmp_skip@12
   LDA   __local_check__1
   CMP   #$22
   BEQ   .if_end@19
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v0_0
   ORA   __zpabi_check__v0_0
   TAY
   LDA   __zpabi_check__v0_1
   ORA   __zpabi_check__v0_1
   STA   __local_check__5
   LDA   __zpabi_check__v0_2
   ORA   __zpabi_check__v0_2
   STA   __local_check__4
   LDA   __zpabi_check__v0_3
   ORA   __zpabi_check__v0_3
   STA   __local_check__3
   LDA   __zpabi_check__v0_4
   ORA   __zpabi_check__v0_4
   STA   __local_check__2
   LDA   __zpabi_check__v0_5
   ORA   __zpabi_check__v0_5
   STA   __local_check__1
   LDA   __zpabi_check__v0_6
   ORA   __zpabi_check__v0_6
   STA   __local_check__0
   TYA
   ORA   __local_check__5
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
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

   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v0_4
   STA   __zpabi_check__v0_5
   STA   __zpabi_check__v0_6
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v1_4
   STA   __zpabi_check__v1_5
   STA   __zpabi_check__v1_6
   STA   __zpabi_check__v2_1
   LDA   #$0D
   STA   __zpabi_check__v1_0
   LDA   #$0E
   STA   __zpabi_check__v2_0
   LDA   #$01
   STA   __zpabi_check__v4
   LDA   #$11
   STA   __zpabi_check__v5_0
   LDA   #$A1
   STA   __zpabi_check__v5_1
   LDY   #$04
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v0_4
   STA   __zpabi_ckd__v0_5
   STA   __zpabi_ckd__v0_6
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v1_4
   STA   __zpabi_ckd__v1_5
   STA   __zpabi_ckd__v1_6
   STA   __zpabi_ckd__v2_1
   LDA   #$0D
   STA   __zpabi_ckd__v1_0
   LDA   #$0E
   STA   __zpabi_ckd__v2_0
   LDA   #$01
   STA   __zpabi_ckd__v4
   LDA   #$11
   STA   __zpabi_ckd__v5_0
   LDA   #$A1
   STA   __zpabi_ckd__v5_1
   LDY   #$04
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
