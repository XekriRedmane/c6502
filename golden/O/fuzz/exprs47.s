SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v4	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd10__v2_0	EQU	$83
__zpabi_ckd__v2_0	EQU	$83
__zpabi_check__v2_2	EQU	$84
__zpabi_ckd10__v2_1	EQU	$84
__zpabi_ckd__v2_1	EQU	$84
__zpabi_check__v2_3	EQU	$85
__zpabi_ckd10__v2_2	EQU	$85
__zpabi_ckd__v2_2	EQU	$85
__zpabi_check__v4	EQU	$86
__zpabi_ckd10__v2_3	EQU	$86
__zpabi_ckd__v2_3	EQU	$86
__zpabi_check__v5_0	EQU	$87
__zpabi_ckd11__v5_0	EQU	$87
__zpabi_ckd9__v5_0	EQU	$87
__zpabi_ckd__v5_0	EQU	$87
__zpabi_check__v5_1	EQU	$88
__zpabi_ckd11__v5_1	EQU	$88
__zpabi_ckd9__v5_1	EQU	$88
__zpabi_ckd__v5_1	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_ckd__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__0	EQU	$8F
__local_check__1	EQU	$90
__local_check__2	EQU	$91
__local_ckd__v3	EQU	$91
__local_check__3	EQU	$92
__local_ckd10__0	EQU	$92
__local_ckd11__0	EQU	$92
__local_ckd8__0	EQU	$92
__local_ckd9__0	EQU	$92
__local_check__v3	EQU	$93
__local_ckd10__1	EQU	$93
__local_ckd11__1	EQU	$93
__local_ckd8__1	EQU	$93
__local_ckd9__1	EQU	$93
__local_check__v0_1	EQU	$94
__local_ckd10__2	EQU	$94
__local_ckd11__2	EQU	$94
__local_ckd8__2	EQU	$94
__local_ckd9__2	EQU	$94
__local_check__v0_0	EQU	$95
__local_ckd10__3	EQU	$95
__local_ckd11__v3	EQU	$95
__local_ckd8__3	EQU	$95
__local_ckd9__v4	EQU	$95
__local_ckd10__4	EQU	$96
__local_ckd11__3	EQU	$96
__local_ckd8__v3	EQU	$96
__local_ckd9__3	EQU	$96
__local_ckd10__5	EQU	$97
__local_ckd11__4	EQU	$97
__local_ckd8__r	EQU	$97
__local_ckd9__4	EQU	$97
__local_ckd10__6	EQU	$98
__local_ckd11__5	EQU	$98
__local_ckd9__5	EQU	$98
__local_ckd10__v4	EQU	$99
__local_ckd11__r	EQU	$99
__local_ckd10__7	EQU	$9A
__local_ckd10__8	EQU	$9B
__local_ckd9__r	EQU	$9B
__local_ckd10__9	EQU	$9C
__local_ckd10__r	EQU	$9D

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v3 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1,__zpabi_ckd10__v2_2,__zpabi_ckd10__v2_3,__zpabi_ckd10__v4 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__v4,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13 indirect=false in_cycle=false param_regs=,,,,Y
; def ckd11 params=__zpabi_ckd11__v3,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__v3,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7 indirect=false in_cycle=false param_regs=A,,
; def ckd8 params=__zpabi_ckd8__v3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__v3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v4,__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__v4,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__r,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11 indirect=false in_cycle=false param_regs=A,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd10:__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1,__zpabi_ckd10__v2_2,__zpabi_ckd10__v2_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 member=ckd9:__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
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

   STA   __local_ckd8__v3
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__2
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__3
   LDA   __local_ckd8__v3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__1
   LDA   __local_ckd8__v3
   SEC
   SBC   #$0C
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd8@run0
   EOR   #$01
   CLC
   ADC   #$0B
   STA   HARGS+2
   LDA   __local_ckd8__v3
   STA   HARGS
   LDA   __local_ckd8__1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   STA   __local_ckd8__0
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_ckd8__2),Y
   LDA   __local_ckd8__0
   INY
   STA   (__local_ckd8__2),Y
   ORA   #$00
   BMI   .or_true@0
   LDA   __local_ckd8__r
   ORA   __local_ckd8__r+1
   BNE   .or_true@0
   TAX
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v4
   LDA   __zpabi_ckd9__v5_1
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   LDA   __local_ckd9__v4
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __zpabi_ckd9__v5_0
   CLC
   ADC   __local_ckd9__v4
   STA   __local_ckd9__3
   LDA   __zpabi_ckd9__v5_1
   ADC   __local_ckd9__2
   STA   __local_ckd9__v4
   LDA   __local_ckd9__5
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   __local_ckd9__4
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@7
   LDA   #$01
.ckd_novf@7:
   TAY
   LDA   __local_ckd9__v4
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+3
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__3
   CMP   #$F4
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__8
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__9
   TYA
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_ckd10__6
   LDA   __zpabi_ckd10__v2_3
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   STY   HARGS
   LDA   __local_ckd10__6
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd10__v2_0
   STA   HARGS+8
   LDA   __zpabi_ckd10__v2_1
   STA   HARGS+9
   LDA   __zpabi_ckd10__v2_2
   STA   HARGS+10
   LDA   __zpabi_ckd10__v2_3
   STA   HARGS+11
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__7
   LDA   HARGS+17
   STA   __local_ckd10__v4
   LDA   HARGS+18
   STA   __local_ckd10__6
   LDA   HARGS+19
   STA   __local_ckd10__5
   LDA   HARGS+20
   STA   __local_ckd10__4
   LDA   HARGS+21
   STA   __local_ckd10__3
   LDA   HARGS+22
   STA   __local_ckd10__2
   LDA   HARGS+23
   STA   __local_ckd10__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__v4
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__6
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__5
   INY
   STA   (__local_ckd10__8),Y
   SEC
   LDA   __local_ckd10__6
   LDA   __local_ckd10__5
   SBC   #$80
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   LDA   __local_ckd10__0
   SBC   #$FF
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   JSR   ckd8@run0
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__7
   SBC   __local_ckd10__v4
   LDA   #$FF
   SBC   __local_ckd10__6
   LDA   #$7F
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   JSR   ckd8@run0
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$F5
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v3
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__5
   LDA   __local_ckd11__v3
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_ckd11__2
   LDA   __zpabi_ckd11__v5_1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd11__v3
   STA   HARGS
   LDA   __local_ckd11__2
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_ckd11__v5_0
   STA   HARGS+4
   LDA   __zpabi_ckd11__v5_1
   STA   HARGS+5
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd11__3
   LDA   HARGS+9
   STA   __local_ckd11__v3
   LDA   HARGS+10
   STA   __local_ckd11__2
   LDA   HARGS+11
   STA   __local_ckd11__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__v3
   INY
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__0
   JSR   ckd8@run0
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__3
   SBC   __local_ckd11__v3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   JSR   ckd8@run0
   ORA   __local_ckd11__1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   ORA   __local_ckd11__r+1
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v3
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
   LDA   __zpabi_ckd__v4
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDY   __zpabi_ckd__v4
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v3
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
   STY   __local_check__v3
   LDA   #$80
   SEC
   SBC   __local_check__v3
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   ckd8@run0
   CLC
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BNE   .or_true@13
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   BEQ   .or_end@14
.or_true@13:
   LDA   #$01
.or_end@14:
   STA   __local_check__3
   LDA   __zpabi_check__v4
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__2
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .and_false@17
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BEQ   .and_false@17
   LDA   #$01
.and_false@17:
.and_end@18:
   STA   __local_check__1
   LDA   __local_check__2
   BNE   .cmp_true@24
   LDA   __zpabi_check__v4
   LDX   #$00
   CMP   __local_check__1
   BEQ   .cmp_end@25
.cmp_true@24:
   LDX   #$01
.cmp_end@25:
   STX   __local_check__0
   LDA   __local_check__3
   CMP   __local_check__0
   BCS   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@19:
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v1_0
   STA   HARGS+2
   LDA   __zpabi_check__v1_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+7
   CMP   #$7F
   BNE   .jcmp_skip@27
   LDA   HARGS+6
   CMP   #$FF
   BEQ   .if_end@20
.jcmp_skip@27:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BNE   .if_end@24
   LDA   __zpabi_check__v4
   AND   __local_check__v0_0
   STA   HARGS+2
   LDA   __local_check__2
   AND   __local_check__v0_1
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   ORA   HARGS+7
   BNE   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@24:
   LDA   __local_check__v3
   SEC
   SBC   __zpabi_check__v4
   BVC   .jcmp_novf@28
   EOR   #$80
.jcmp_novf@28:
   BPL   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   LDA   __local_check__v3
   BEQ   .if_end@26
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@26:
   LDA   __zpabi_check__v1_0
   STA   __local_check__0
   LDA   __zpabi_check__v1_1
   STA   __local_check__1
   LDX   __local_check__v3
   BEQ   .shift_done@30
.shift_loop@29:
   LSR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@29
.shift_done@30:
   LDA   __local_check__v0_1
   CMP   __local_check__1
   BNE   .if_end@27
   LDA   __local_check__v0_0
   CMP   __local_check__0
   BNE   .if_end@27
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@27:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   LDA   #$80
   STA   __zpabi_check__v1_1
   LDA   #$01
   STA   __zpabi_check__v2_0
   LDA   #$F5
   STA   __zpabi_check__v4
   LDA   #$FF
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$00
   LDA   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   LDA   #$80
   STA   __zpabi_ckd__v1_1
   LDA   #$01
   STA   __zpabi_ckd__v2_0
   LDA   #$F5
   STA   __zpabi_ckd__v4
   LDA   #$FF
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDX   #$00
   LDY   #$00
   LDA   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
