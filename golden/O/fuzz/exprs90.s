SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v2_2	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd__v5	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd10__v3_0	EQU	$84
__zpabi_ckd__v3_0	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd10__v3_1	EQU	$85
__zpabi_ckd__v3_1	EQU	$85
__zpabi_check__v2_2	EQU	$86
__zpabi_ckd10__v3_2	EQU	$86
__zpabi_ckd__v3_2	EQU	$86
__zpabi_check__v3_0	EQU	$87
__zpabi_ckd10__v3_3	EQU	$87
__zpabi_ckd__v3_3	EQU	$87
__zpabi_check__v3_1	EQU	$88
__zpabi_ckd10__v1_0	EQU	$88
__zpabi_ckd8__v1_0	EQU	$88
__zpabi_ckd__v1_0	EQU	$88
__zpabi_check__v3_2	EQU	$89
__zpabi_ckd10__v1_1	EQU	$89
__zpabi_ckd8__v1_1	EQU	$89
__zpabi_ckd__v1_1	EQU	$89
__zpabi_check__v3_3	EQU	$8A
__zpabi_ckd10__v1_2	EQU	$8A
__zpabi_ckd8__v1_2	EQU	$8A
__zpabi_ckd__v1_2	EQU	$8A
__zpabi_check__v5	EQU	$8B
__zpabi_ckd10__v1_3	EQU	$8B
__zpabi_ckd8__v1_3	EQU	$8B
__zpabi_ckd__v1_3	EQU	$8B
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_check__fail_1	EQU	$90
__local_ckd__fail_1	EQU	$90
__local_check__fail_0	EQU	$91
__local_ckd__fail_0	EQU	$91
__local_check__0	EQU	$92
__local_ckd__v0_1	EQU	$92
__local_check__1	EQU	$93
__local_ckd__v0_0	EQU	$93
__local_check__4	EQU	$96
__local_ckd10__0	EQU	$96
__local_ckd8__0	EQU	$96
__local_ckd9__v0_1	EQU	$96
__local_check__5	EQU	$97
__local_ckd10__1	EQU	$97
__local_ckd8__1	EQU	$97
__local_ckd9__0	EQU	$97
__local_check__6	EQU	$98
__local_ckd10__2	EQU	$98
__local_ckd8__2	EQU	$98
__local_ckd9__1	EQU	$98
__local_check__7	EQU	$99
__local_ckd10__3	EQU	$99
__local_ckd8__3	EQU	$99
__local_ckd9__2	EQU	$99
__local_check__v0_1	EQU	$9A
__local_ckd10__4	EQU	$9A
__local_ckd8__4	EQU	$9A
__local_ckd9__3	EQU	$9A
__local_check__v0_0	EQU	$9B
__local_ckd8__5	EQU	$9B
__local_ckd9__4	EQU	$9B
__local_ckd8__6	EQU	$9C
__local_ckd9__5	EQU	$9C
__local_ckd10__r	EQU	$9D
__local_ckd8__7	EQU	$9D
__local_ckd9__6	EQU	$9D
__local_ckd8__8	EQU	$9E
__local_ckd9__7	EQU	$9E
__local_ckd11__v5	EQU	$9F
__local_ckd9__8	EQU	$9F
__local_ckd11__r	EQU	$A0
__local_ckd9__r	EQU	$A0
__local_ckd8__r	EQU	$A1

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,,Y,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v0_1,__local_ckd__v0_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,,Y,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v5 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__v5,__local_ckd11__r,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__r,__local_ckd8__12 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1 locals=__local_ckd9__v0_1,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__r,__local_ckd9__10 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run1 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   __zpabi_ckd8__v1_3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   TAX
   PHA
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v1_0
   CLC
   ADC   #$81
   STA   __local_ckd8__8
   LDA   __zpabi_ckd8__v1_1
   ADC   #$FF
   STA   __local_ckd8__7
   LDA   __zpabi_ckd8__v1_2
   ADC   #$FF
   STA   __local_ckd8__6
   LDA   __zpabi_ckd8__v1_3
   ADC   #$FF
   STA   __local_ckd8__5
   TYA
   ADC   #$FF
   STA   __local_ckd8__4
   TXA
   ADC   #$FF
   STA   __local_ckd8__3
   PLA
   ADC   #$FF
   STA   __local_ckd8__2
   LDA   __local_ckd8__0
   ADC   #$FF
   STA   __local_ckd8__0
   LDA   __local_ckd8__8
   STA   __local_ckd8__r
   LDA   __local_ckd8__7
   STA   __local_ckd8__r+1
   CMP   #$80
   LDA   __local_ckd8__6
   SBC   #$FF
   LDA   __local_ckd8__5
   SBC   #$FF
   LDA   __local_ckd8__4
   SBC   #$FF
   LDA   __local_ckd8__3
   SBC   #$FF
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__0
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd8@run1
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__8
   LDA   #$7F
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   JSR   ckd8@run1
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$81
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

ckd8@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   RTS

ckd9:
   SUBROUTINE

   STA   HARGS+8
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__7
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #$A3
   STA   HARGS
   LDA   #$6D
   STA   HARGS+1
   LDA   #$8C
   STA   HARGS+2
   LDA   #$1B
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+10
   STA   HARGS+11
   STX   HARGS+9
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STY   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd9__6
   LDA   HARGS+17
   STA   __local_ckd9__5
   LDA   HARGS+18
   STA   __local_ckd9__4
   LDA   HARGS+19
   STA   __local_ckd9__3
   LDA   HARGS+20
   STA   __local_ckd9__2
   LDA   HARGS+21
   STA   __local_ckd9__1
   LDA   HARGS+22
   STA   __local_ckd9__0
   LDA   HARGS+23
   STA   __local_ckd9__v0_1
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__6
   CLC
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   LDA   __local_ckd9__4
   SBC   #$00
   LDA   __local_ckd9__3
   SBC   #$00
   LDA   __local_ckd9__2
   SBC   #$00
   LDA   __local_ckd9__1
   SBC   #$00
   LDA   __local_ckd9__0
   SBC   #$00
   LDA   __local_ckd9__v0_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$92
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$5D
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v3_0
   CMP   #$01
   LDA   __zpabi_ckd10__v3_1
   SBC   #$00
   LDA   __zpabi_ckd10__v3_2
   SBC   #$00
   LDA   __zpabi_ckd10__v3_3
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd8@run1
   EOR   #$01
   CLC
   ADC   #$0F
   STA   __local_ckd10__0
   LDA   __zpabi_ckd10__v1_1
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd10__4
   STA   __local_ckd10__3
   LDA   __zpabi_ckd10__v1_0
   CLC
   ADC   __local_ckd10__0
   STA   __local_ckd10__2
   LDA   __zpabi_ckd10__v1_1
   ADC   #$00
   STA   __local_ckd10__0
   BCC   .carry_inc@0
   INC   __local_ckd10__4
   BNE   .carry_inc@0
   INC   __local_ckd10__3
.carry_inc@0:
   LDA   __local_ckd10__2
   STA   __local_ckd10__r
   CMP   #$80
   LDA   __local_ckd10__0
   SBC   #$FF
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   JSR   ckd8@run1
   STA   __local_ckd10__1
   LDA   #$7F
   CMP   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd8@run1
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$0F
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v5
   ORA   #$00
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_ckd11__r+1
   STA   __local_ckd11__r+2
   STA   __local_ckd11__r+3
   STA   __local_ckd11__r+4
   STA   __local_ckd11__r+5
   STA   __local_ckd11__r+6
   STA   __local_ckd11__r+7
   BMI   .or_true@6
   LDA   __local_ckd11__v5
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   ORA   __local_ckd11__r+4
   ORA   __local_ckd11__r+5
   ORA   __local_ckd11__r+6
   ORA   __local_ckd11__r+7
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
   JSR   ckd9
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v5
   JSR   ckd11
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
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
   LDA   #$FF
   ORA   __zpabi_check__v2_0
   TAY
   LDA   #$FF
   ORA   __zpabi_check__v2_1
   STA   __local_check__fail_1
   LDA   #$FF
   ORA   __zpabi_check__v2_2
   STA   __local_check__1
   TYA
   CLC
   ADC   __local_check__v0_0
   STA   __local_check__fail_0
   TXA
   ADC   __local_check__fail_1
   STA   __local_check__fail_1
   BCC   .carry_inc@1
   INC   __local_check__1
.carry_inc@1:
   LDA   __local_check__1
   AND   #$03
   EOR   #$02
   SEC
   SBC   #$02
   BNE   .jcmp_skip@11
   LDA   __local_check__fail_1
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   __local_check__fail_0
   CMP   #$FE
   BNE   .jcmp_skip@11
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@11:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_3
   CMP   #$80
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v1_2
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v1_1
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v1_0
   BEQ   .if_end@13
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v5
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v3_3
   CMP   #$80
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v3_2
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v3_1
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v3_0
   BEQ   .if_end@15
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __local_check__v0_0
   STA   HARGS
   STX   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v3_0
   STA   HARGS+4
   LDA   __zpabi_check__v3_1
   STA   HARGS+5
   LDA   __zpabi_check__v3_2
   STA   HARGS+6
   LDA   __zpabi_check__v3_3
   JSR   check@run0
   LDA   HARGS+8
   CMP   __zpabi_check__v3_0
   LDA   HARGS+9
   SBC   __zpabi_check__v3_1
   LDA   #$00
   SBC   __zpabi_check__v3_2
   LDA   #$00
   SBC   __zpabi_check__v3_3
   BVC   .jcmp_novf@16
   EOR   #$80
.jcmp_novf@16:
   BPL   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v1_3
   CMP   #$80
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v1_2
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v1_1
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v1_0
   BEQ   .vthread@0
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
   LDA   __zpabi_check__v1_0
.vthread@0:
   STA   HARGS
   LDA   __zpabi_check__v1_1
   STA   HARGS+1
   LDA   __zpabi_check__v1_2
   STA   HARGS+2
   LDA   __zpabi_check__v1_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   LDA   #$80
   JSR   check@run0
   LDA   HARGS+12
   STA   __local_check__7
   LDA   HARGS+13
   STA   __local_check__6
   LDA   HARGS+14
   STA   __local_check__5
   LDA   HARGS+15
   STA   __local_check__4
   LDA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v2_2
   STA   HARGS+2
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+3
   LDA   __zpabi_check__v2_0
   STA   HARGS+4
   LDA   __zpabi_check__v2_1
   STA   HARGS+5
   LDA   __zpabi_check__v2_2
   STA   HARGS+6
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   JSR   check@run0
   LDA   HARGS+10
   AND   #$03
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_check__1
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__0
   LDA   __local_check__7
   CMP   HARGS+8
   LDA   __local_check__6
   SBC   HARGS+9
   LDA   __local_check__5
   SBC   __local_check__1
   LDA   __local_check__4
   SBC   __local_check__0
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   JSR   ckd8@run1
   EOR   #$01
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v0_1
   CMP   #$FF
   BNE   .jcmp_skip@21
   LDA   __local_check__v0_0
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   STA   HARGS+7
   JMP   sdivmod32

main:
   SUBROUTINE

   LDA   #$80
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_3
   LDA   #$FE
   STA   __zpabi_check__v2_2
   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v5
   LDX   #$FF
   LDY   #$0B
   TXA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$80
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v3_3
   LDA   #$FE
   STA   __zpabi_ckd__v2_2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v5
   LDX   #$FF
   LDY   #$0B
   TXA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
