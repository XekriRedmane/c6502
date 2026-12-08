SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_ckd__v4_0	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_ckd__v4_1	EQU	$83
__zpabi_check__v3_2	EQU	$84
__zpabi_ckd__v5_0	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_ckd__v5_1	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd10__v3_0	EQU	$86
__zpabi_ckd11__v3_0	EQU	$86
__zpabi_ckd9__v3_0	EQU	$86
__zpabi_ckd__v3_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd10__v3_1	EQU	$87
__zpabi_ckd11__v3_1	EQU	$87
__zpabi_ckd9__v3_1	EQU	$87
__zpabi_ckd__v3_1	EQU	$87
__zpabi_check__v5_0	EQU	$88
__zpabi_ckd10__v3_2	EQU	$88
__zpabi_ckd11__v3_2	EQU	$88
__zpabi_ckd9__v3_2	EQU	$88
__zpabi_ckd__v3_2	EQU	$88
__zpabi_check__v5_1	EQU	$89
__zpabi_ckd10__v3_3	EQU	$89
__zpabi_ckd11__v3_3	EQU	$89
__zpabi_ckd9__v3_3	EQU	$89
__zpabi_ckd__v3_3	EQU	$89
__local_main__2	EQU	$8C
__local_main__3	EQU	$8D
__local_check__fail_1	EQU	$8E
__local_ckd__fail_1	EQU	$8E
__local_check__fail_0	EQU	$8F
__local_ckd__fail_0	EQU	$8F
__local_check__0	EQU	$90
__local_ckd__0	EQU	$90
__local_check__1	EQU	$91
__local_check__2	EQU	$92
__local_ckd__v2	EQU	$92
__local_check__3	EQU	$93
__local_ckd10__0	EQU	$93
__local_ckd11__v2	EQU	$93
__local_ckd8__v5_1	EQU	$93
__local_ckd10__v1_1	EQU	$94
__local_ckd11__0	EQU	$94
__local_ckd8__v5_0	EQU	$94
__local_ckd9__1	EQU	$94
__local_ckd10__v1_0	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__0	EQU	$95
__local_ckd11__2	EQU	$96
__local_ckd8__1	EQU	$96
__local_check__7	EQU	$97
__local_ckd10__2	EQU	$97
__local_ckd11__3	EQU	$97
__local_ckd9__r	EQU	$97
__local_check__v2	EQU	$98
__local_ckd10__3	EQU	$98
__local_ckd11__4	EQU	$98
__local_check__v0	EQU	$99
__local_ckd10__r	EQU	$99
__local_ckd11__5	EQU	$99
__local_ckd8__r	EQU	$99
__local_ckd11__6	EQU	$9A
__local_ckd11__7	EQU	$9B
__local_ckd11__8	EQU	$9C
__local_ckd11__9	EQU	$9D
__local_ckd11__r	EQU	$9E

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v2,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2 indirect=false in_cycle=false param_regs=A,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 locals=__local_ckd10__0,__local_ckd10__v1_1,__local_ckd10__v1_0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd11 params=__zpabi_ckd11__v2,__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 locals=__local_ckd11__v2,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13 indirect=false in_cycle=false param_regs=A,,,,
; def ckd8 params=__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 locals=__local_ckd8__v5_1,__local_ckd8__v5_0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 member=ckd9:__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd11 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v5_0
   STX   __local_ckd8__v5_1
   TXA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __local_ckd8__v5_0
   CLC
   ADC   __local_ckd8__v5_0
   STA   __local_ckd8__v5_0
   TXA
   ADC   __local_ckd8__v5_1
   STA   __local_ckd8__v5_1
   BCC   .carry_inc@0
   INC   __local_ckd8__1
   BNE   .carry_inc@0
   INC   __local_ckd8__0
.carry_inc@0:
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__v5_0
   STA   __local_ckd8__r
   LDA   #$FF
   CMP   __local_ckd8__v5_0
   LDA   #$7F
   SBC   __local_ckd8__v5_1
   LDA   #$00
   SBC   __local_ckd8__1
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BMI   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$02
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

   LDA   __zpabi_ckd9__v3_0
   CMP   #$0A
   LDA   __zpabi_ckd9__v3_1
   SBC   #$00
   LDA   __zpabi_ckd9__v3_2
   SBC   #$00
   LDA   __zpabi_ckd9__v3_3
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$04
   STA   __local_ckd9__1
   EOR   #$FF
   SEC
   ADC   #$00
   BCS   .carry_inc@1
   DEC   __local_ckd9__1
.carry_inc@1:
   STA   __local_ckd9__r
   LDA   __local_ckd9__1
   CMP   #$03
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$FC
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v1_0
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__2
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__3
   LDA   __zpabi_ckd10__v3_0
   CMP   #$13
   LDA   __zpabi_ckd10__v3_1
   SBC   #$00
   LDA   __zpabi_ckd10__v3_2
   SBC   #$00
   LDA   __zpabi_ckd10__v3_3
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$01
   STA   HARGS+4
   LDA   __local_ckd10__v1_0
   STA   HARGS
   STX   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd10__v1_0
   LDA   HARGS+10
   STA   __local_ckd10__v1_1
   LDA   HARGS+11
   STA   __local_ckd10__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__2),Y
   LDA   __local_ckd10__v1_0
   INY
   STA   (__local_ckd10__2),Y
   SEC
   LDA   __local_ckd10__v1_1
   SBC   #$01
   LDA   __local_ckd10__0
   SBC   #$00
   BCS   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$22
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$E8
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v2
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__8
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__9
   LDA   __zpabi_ckd11__v3_3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   __local_ckd11__v2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v3_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v3_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v3_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v3_3
   STA   HARGS+11
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__7
   LDA   HARGS+17
   STA   __local_ckd11__6
   LDA   HARGS+18
   STA   __local_ckd11__5
   LDA   HARGS+19
   STA   __local_ckd11__4
   LDA   HARGS+20
   STA   __local_ckd11__3
   LDA   HARGS+21
   STA   __local_ckd11__2
   LDA   HARGS+22
   STA   __local_ckd11__1
   LDA   HARGS+23
   STA   __local_ckd11__v2
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__6
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__5
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__4
   INY
   STA   (__local_ckd11__8),Y
   SEC
   LDA   __local_ckd11__5
   LDA   __local_ckd11__4
   SBC   #$80
   LDA   __local_ckd11__3
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__1
   SBC   #$FF
   LDA   __local_ckd11__v2
   SBC   #$FF
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__0
   LDA   #$FF
   CMP   __local_ckd11__7
   SBC   __local_ckd11__6
   LDA   #$FF
   SBC   __local_ckd11__5
   LDA   #$7F
   SBC   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__1
   LDA   #$00
   SBC   __local_ckd11__v2
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__0
   BNE   .or_true@6
   LDA   __local_ckd11__r
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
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
   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v2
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

   STA   __local_check__v0
   STY   __local_check__v2
   ORA   #$00
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_check__7
   LDA   __local_check__v0
   EOR   #$FF
   STA   HARGS+2
   LDA   __local_check__7
   EOR   #$FF
   STA   HARGS+3
   STY   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   mul16
   LDA   #$00
   SEC
   SBC   HARGS+4
   STA   __local_check__fail_0
   LDA   HARGS+4
   SBC   HARGS+5
   ORA   __local_check__fail_0
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDY   #$00
   STY   HARGS
   STY   HARGS+1
   STA   HARGS+2
   LDA   #$80
   STA   HARGS+3
   LDA   __zpabi_check__v1_0
   STA   HARGS+4
   LDA   __zpabi_check__v1_1
   STA   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   __local_check__v0
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   LDA   HARGS+8
   SEC
   SBC   __local_check__v0
   STA   __local_check__0
   LDA   HARGS+9
   SBC   __local_check__3
   STA   __local_check__3
   LDA   HARGS+10
   SBC   __local_check__2
   STA   __local_check__2
   LDA   HARGS+11
   SBC   __local_check__1
   TAY
   LDA   #$01
   ORA   __local_check__0
   STA   __local_check__0
   TYA
   BNE   .jcmp_skip@13
   LDA   __local_check__2
   CMP   #$03
   BNE   .jcmp_skip@13
   LDA   __local_check__3
   CMP   #$AA
   BNE   .jcmp_skip@13
   LDA   __local_check__0
   CMP   #$BF
   BEQ   .if_end@17
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v0
   ORA   __local_check__7
   BEQ   .jcmp_skip@14
   LDA   __zpabi_check__v5_0
   SEC
   SBC   #$80
   TAY
   LDA   __zpabi_check__v5_1
   SBC   #$00
   STA   __local_check__2
   LDA   #$00
   SBC   #$00
   STA   __local_check__1
   LDA   #$00
   SBC   #$00
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BNE   .if_end@20
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v1_0
   CMP   #$E8
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v3_3
   BPL   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@24:
   LDA   __zpabi_check__v1_1
   CMP   #$22
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v1_0
   CMP   #$E8
   BEQ   .if_end@25
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   LDA   #$00
   CMP   __zpabi_check__v1_1
   BNE   .cmp_end@17
   LDA   __local_check__v2
   CMP   __zpabi_check__v1_0
   BEQ   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   STA   __local_check__0
   LDA   #$00
   CMP   __zpabi_check__v4_1
   BNE   .if_end@26
   LDA   __local_check__0
   CMP   __zpabi_check__v4_0
   BNE   .if_end@26
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@26:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$E8
   STA   __zpabi_check__v1_0
   LDA   #$22
   STA   __zpabi_check__v1_1
   LDA   #$06
   STA   __zpabi_check__v4_0
   LDA   #$01
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v5_1
   LDY   #$00
   LDA   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$E8
   STA   __zpabi_ckd__v1_0
   LDA   #$22
   STA   __zpabi_ckd__v1_1
   LDA   #$06
   STA   __zpabi_ckd__v4_0
   LDA   #$01
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v5_1
   LDY   #$00
   LDA   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
