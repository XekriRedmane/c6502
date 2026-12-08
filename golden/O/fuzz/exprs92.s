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
__zpabi_check__v0_7	EQU	$87
__zpabi_ckd__v0_7	EQU	$87
__zpabi_check__v1_0	EQU	$88
__zpabi_ckd__v3_0	EQU	$88
__zpabi_check__v1_1	EQU	$89
__zpabi_ckd__v3_1	EQU	$89
__zpabi_check__v1_2	EQU	$8A
__zpabi_ckd__v5_0	EQU	$8A
__zpabi_check__v1_3	EQU	$8B
__zpabi_ckd__v5_1	EQU	$8B
__zpabi_check__v3_0	EQU	$8C
__zpabi_ckd10__v1_0	EQU	$8C
__zpabi_ckd__v1_0	EQU	$8C
__zpabi_check__v3_1	EQU	$8D
__zpabi_ckd10__v1_1	EQU	$8D
__zpabi_ckd__v1_1	EQU	$8D
__zpabi_check__v4_0	EQU	$8E
__zpabi_ckd10__v1_2	EQU	$8E
__zpabi_ckd__v1_2	EQU	$8E
__zpabi_check__v4_1	EQU	$8F
__zpabi_ckd10__v1_3	EQU	$8F
__zpabi_ckd__v1_3	EQU	$8F
__zpabi_check__v4_2	EQU	$90
__zpabi_ckd10__v4_0	EQU	$90
__zpabi_ckd11__v4_0	EQU	$90
__zpabi_ckd__v4_0	EQU	$90
__zpabi_check__v4_3	EQU	$91
__zpabi_ckd10__v4_1	EQU	$91
__zpabi_ckd11__v4_1	EQU	$91
__zpabi_ckd__v4_1	EQU	$91
__zpabi_check__v5_0	EQU	$92
__zpabi_ckd10__v4_2	EQU	$92
__zpabi_ckd11__v4_2	EQU	$92
__zpabi_ckd__v4_2	EQU	$92
__zpabi_check__v5_1	EQU	$93
__zpabi_ckd10__v4_3	EQU	$93
__zpabi_ckd11__v4_3	EQU	$93
__zpabi_ckd__v4_3	EQU	$93
__local_main__2	EQU	$96
__local_main__3	EQU	$97
__local_check__fail_1	EQU	$98
__local_ckd__fail_1	EQU	$98
__local_check__fail_0	EQU	$99
__local_ckd__fail_0	EQU	$99
__local_check__0	EQU	$9A
__local_ckd__v2	EQU	$9A
__local_check__1	EQU	$9B
__local_check__2	EQU	$9C
__local_check__3	EQU	$9D
__local_ckd11__v3_1	EQU	$9D
__local_check__4	EQU	$9E
__local_ckd10__1	EQU	$9E
__local_ckd11__v3_0	EQU	$9E
__local_ckd8__0	EQU	$9E
__local_ckd9__v2	EQU	$9E
__local_check__5	EQU	$9F
__local_ckd10__2	EQU	$9F
__local_ckd11__0	EQU	$9F
__local_ckd9__1	EQU	$9F
__local_ckd10__3	EQU	$A0
__local_ckd11__1	EQU	$A0
__local_ckd9__2	EQU	$A0
__local_ckd10__4	EQU	$A1
__local_ckd11__2	EQU	$A1
__local_ckd9__3	EQU	$A1
__local_ckd10__5	EQU	$A2
__local_ckd11__3	EQU	$A2
__local_ckd10__6	EQU	$A3
__local_ckd11__4	EQU	$A3
__local_ckd10__7	EQU	$A4
__local_ckd11__5	EQU	$A4
__local_ckd9__r	EQU	$A4
__local_ckd10__8	EQU	$A5
__local_ckd11__6	EQU	$A5
__local_ckd11__7	EQU	$A6
__local_ckd11__r	EQU	$A7
__local_check__v2	EQU	$A8
__local_ckd10__r	EQU	$A8

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v0_4,__zpabi_check__v0_5,__zpabi_check__v0_6,__zpabi_check__v0_7,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__v2 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v0_4,__zpabi_ckd__v0_5,__zpabi_ckd__v0_6,__zpabi_ckd__v0_7,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v2,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3,__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 locals=__local_ckd11__v3_1,__local_ckd11__v3_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__r,__local_ckd11__9 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd8 params=__zpabi_ckd8__v2 locals=__local_ckd8__v2,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v2 locals=__local_ckd9__0,__local_ckd9__v2,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd11
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run1 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run2 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=32
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   CMP   #$01
   LDA   #$0A
   ADC   #$00
   CLC
   ADC   #$F8
   STA   __local_ckd8__0
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__0
   CMP   #$03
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
   CMP   #$0E
   LDA   #$09
   ADC   #$00
   CLC
   ADC   __local_ckd9__v2
   STA   __local_ckd9__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__v2
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__v2
   STA   __local_ckd9__r+3
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__3
   CMP   #$09
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v1_0
   CMP   #$01
   LDA   __zpabi_ckd10__v1_1
   SBC   #$00
   LDA   __zpabi_ckd10__v1_2
   SBC   #$00
   LDA   __zpabi_ckd10__v1_3
   SBC   #$00
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$13
   SEC
   SBC   __zpabi_ckd10__v4_0
   STA   __local_ckd10__8
   LDA   #$00
   SBC   __zpabi_ckd10__v4_1
   STA   __local_ckd10__7
   LDA   #$00
   SBC   __zpabi_ckd10__v4_2
   STA   __local_ckd10__6
   LDA   #$00
   SBC   __zpabi_ckd10__v4_3
   STA   __local_ckd10__5
   JSR   ckd10@run0
   STA   __local_ckd10__4
   JSR   ckd10@run0
   STA   __local_ckd10__3
   JSR   ckd10@run0
   STA   __local_ckd10__2
   JSR   ckd10@run0
   STA   __local_ckd10__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd10__7
   STX   __local_ckd10__r+1
   LDX   __local_ckd10__6
   STX   __local_ckd10__r+2
   LDX   __local_ckd10__5
   STX   __local_ckd10__r+3
   LDX   __local_ckd10__4
   STX   __local_ckd10__r+4
   LDX   __local_ckd10__3
   STX   __local_ckd10__r+5
   LDX   __local_ckd10__2
   STX   __local_ckd10__r+6
   LDX   __local_ckd10__1
   STX   __local_ckd10__r+7
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+7
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+6
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+5
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+4
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   CMP   #$F0
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$16
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$C7
   BNE   .or_true@4
   LDA   __local_ckd10__8
   CMP   #$24
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDY   #<__local_ckd11__r
   STY   __local_ckd11__6
   LDY   #>__local_ckd11__r
   STY   __local_ckd11__7
   CMP   #$01
   TXA
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0D
   STA   HARGS+8
   LDA   __zpabi_ckd11__v4_0
   STA   HARGS
   LDA   __zpabi_ckd11__v4_1
   STA   HARGS+1
   LDA   __zpabi_ckd11__v4_2
   STA   HARGS+2
   LDA   __zpabi_ckd11__v4_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+9
   JSR   ckd11@run1
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__5
   LDA   HARGS+17
   STA   __local_ckd11__4
   LDA   HARGS+18
   STA   __local_ckd11__3
   LDA   HARGS+19
   STA   __local_ckd11__2
   LDA   HARGS+20
   STA   __local_ckd11__1
   LDA   HARGS+21
   STA   __local_ckd11__0
   LDA   HARGS+22
   STA   __local_ckd11__v3_0
   LDA   HARGS+23
   STA   __local_ckd11__v3_1
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__4
   INY
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__5
   CLC
   SBC   #$FF
   LDA   __local_ckd11__4
   SBC   #$7F
   LDA   __local_ckd11__3
   SBC   #$00
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   __local_ckd11__v3_0
   SBC   #$00
   LDA   __local_ckd11__v3_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$E4
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$23
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run1:
   SUBROUTINE

   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   RTS

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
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
   LDA   __local_ckd__v2
   JSR   ckd9
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
   JSR   ckd11
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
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

   STY   __local_check__v2
   LDA   __zpabi_check__v1_0
   CMP   #$80
   LDA   #$00
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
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
   LDA   __zpabi_check__v0_7
   STA   HARGS+7
   LDA   #$FF
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   JSR   ckd11@run1
   JSR   sdivmod64
   LDA   __zpabi_check__v5_1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v0_7
   CMP   __local_check__0
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_6
   CMP   __local_check__1
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_5
   CMP   __local_check__2
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_4
   CMP   __local_check__3
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_3
   CMP   __local_check__4
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_2
   CMP   __local_check__5
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_1
   CMP   __zpabi_check__v5_1
   BNE   .cmp_true@6
   LDA   __zpabi_check__v0_0
   LDX   #$00
   CMP   __zpabi_check__v5_0
   BEQ   .cmp_end@7
.cmp_true@6:
   LDX   #$01
.cmp_end@7:
   STX   __local_check__0
   LDA   HARGS+31
   BNE   .cmp_true@9
   LDA   HARGS+30
   BNE   .cmp_true@9
   LDA   HARGS+29
   BNE   .cmp_true@9
   LDA   HARGS+28
   BNE   .cmp_true@9
   LDA   HARGS+27
   BNE   .cmp_true@9
   LDA   HARGS+26
   BNE   .cmp_true@9
   LDA   HARGS+25
   BNE   .cmp_true@9
   LDA   HARGS+24
   CMP   __local_check__0
   BNE   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__1
   JSR   ckd10@run0
   ORA   __local_check__1
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v4_0
   ORA   __zpabi_check__v4_1
   ORA   __zpabi_check__v4_2
   ORA   __zpabi_check__v4_3
   BEQ   .if_end@16
   LDA   __local_check__v2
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
   LDA   __zpabi_check__v0_0
   STA   HARGS+8
   LDA   __zpabi_check__v0_1
   STA   HARGS+9
   LDA   __zpabi_check__v0_2
   STA   HARGS+10
   LDA   __zpabi_check__v0_3
   STA   HARGS+11
   LDA   __zpabi_check__v0_4
   STA   HARGS+12
   LDA   __zpabi_check__v0_5
   STA   HARGS+13
   LDA   __zpabi_check__v0_6
   STA   HARGS+14
   LDA   __zpabi_check__v0_7
   STA   HARGS+15
   JSR   sdivmod64
   LDA   HARGS+31
   AND   #$03
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_check__0
   LDA   HARGS+24
   ORA   HARGS+25
   ORA   HARGS+26
   ORA   HARGS+27
   ORA   HARGS+28
   ORA   HARGS+29
   ORA   HARGS+30
   ORA   __local_check__0
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v4_3
   CMP   #$0F
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_2
   CMP   #$E9
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_1
   CMP   #$38
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_0
   CMP   #$EF
   BEQ   .vthread@0
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   __zpabi_check__v4_0
.vthread@0:
   CLC
   SBC   #$00
   LDA   __zpabi_check__v4_1
   SBC   #$01
   JSR   check@run2
   STA   __local_check__0
   LDA   __zpabi_check__v4_0
   CMP   __local_check__0
   LDA   __zpabi_check__v4_1
   SBC   #$00
   JSR   check@run2
   EOR   #$FF
   SEC
   ADC   __zpabi_check__v5_0
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   SBC   #$00
   BNE   .jcmp_skip@13
   LDA   __local_check__1
   CMP   #$08
   BEQ   .if_end@19
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v1_0
   EOR   #$FF
   TAY
   LDA   __zpabi_check__v1_1
   EOR   #$FF
   STA   __local_check__2
   LDA   __zpabi_check__v1_2
   EOR   #$FF
   STA   __local_check__1
   LDA   __zpabi_check__v1_3
   EOR   #$FF
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .lnot_true@14
   LDA   #$00
   BEQ   .lnot_end@15
.lnot_true@14:
   LDA   #$01
.lnot_end@15:
   STA   __local_check__0
   LDA   #$01
   CMP   __local_check__0
   JSR   ckd10@run0
   JSR   ckd10@run0
   JSR   ckd10@run0
   JSR   ckd10@run0
   JSR   ckd10@run0
   BVC   .jcmp_novf@16
   EOR   #$80
.jcmp_novf@16:
   BPL   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run2:
   SUBROUTINE

   LDA   __zpabi_check__v4_2
   SBC   #$00
   LDA   __zpabi_check__v4_3
   SBC   #$00
   LDA   #$00
   ROL
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v0_0
   LDA   #$9C
   STA   __zpabi_check__v3_0
   LDA   #$D6
   STA   __zpabi_check__v3_1
   LDA   #$EF
   STA   __zpabi_check__v4_0
   LDA   #$38
   STA   __zpabi_check__v4_1
   LDA   #$E9
   STA   __zpabi_check__v4_2
   LDA   #$0F
   STA   __zpabi_check__v4_3
   LDA   #$09
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v0_4
   STA   __zpabi_check__v0_5
   STA   __zpabi_check__v0_6
   STA   __zpabi_check__v0_7
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v5_1
   LDY   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v0_0
   LDA   #$9C
   STA   __zpabi_ckd__v3_0
   LDA   #$D6
   STA   __zpabi_ckd__v3_1
   LDA   #$EF
   STA   __zpabi_ckd__v4_0
   LDA   #$38
   STA   __zpabi_ckd__v4_1
   LDA   #$E9
   STA   __zpabi_ckd__v4_2
   LDA   #$0F
   STA   __zpabi_ckd__v4_3
   LDA   #$09
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v0_4
   STA   __zpabi_ckd__v0_5
   STA   __zpabi_ckd__v0_6
   STA   __zpabi_ckd__v0_7
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v5_1
   LDY   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
