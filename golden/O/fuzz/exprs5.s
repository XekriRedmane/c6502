SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v2_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v2_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v3_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v3_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd__v4_0	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd__v4_1	EQU	$87
__zpabi_check__v2_0	EQU	$88
__zpabi_ckd__v4_2	EQU	$88
__zpabi_check__v2_1	EQU	$89
__zpabi_ckd__v4_3	EQU	$89
__zpabi_check__v2_2	EQU	$8A
__zpabi_ckd11__v1_0	EQU	$8A
__zpabi_ckd8__v1_0	EQU	$8A
__zpabi_ckd__v1_0	EQU	$8A
__zpabi_check__v2_3	EQU	$8B
__zpabi_ckd11__v1_1	EQU	$8B
__zpabi_ckd8__v1_1	EQU	$8B
__zpabi_ckd__v1_1	EQU	$8B
__zpabi_check__v3_0	EQU	$8C
__zpabi_ckd11__v1_2	EQU	$8C
__zpabi_ckd8__v1_2	EQU	$8C
__zpabi_ckd__v1_2	EQU	$8C
__zpabi_check__v3_1	EQU	$8D
__zpabi_ckd11__v1_3	EQU	$8D
__zpabi_ckd8__v1_3	EQU	$8D
__zpabi_ckd__v1_3	EQU	$8D
__zpabi_check__v4_0	EQU	$8E
__zpabi_ckd11__v0_0	EQU	$8E
__zpabi_ckd9__v0_0	EQU	$8E
__zpabi_ckd__v0_0	EQU	$8E
__zpabi_check__v4_1	EQU	$8F
__zpabi_ckd11__v0_1	EQU	$8F
__zpabi_ckd9__v0_1	EQU	$8F
__zpabi_ckd__v0_1	EQU	$8F
__zpabi_check__v4_2	EQU	$90
__zpabi_ckd11__v0_2	EQU	$90
__zpabi_ckd9__v0_2	EQU	$90
__zpabi_ckd__v0_2	EQU	$90
__zpabi_check__v4_3	EQU	$91
__zpabi_ckd11__v0_3	EQU	$91
__zpabi_ckd9__v0_3	EQU	$91
__zpabi_ckd__v0_3	EQU	$91
__local_main__2	EQU	$94
__local_main__3	EQU	$95
__local_check__fail	EQU	$96
__local_ckd__fail_1	EQU	$96
__local_check__0	EQU	$97
__local_ckd__fail_0	EQU	$97
__local_check__1	EQU	$98
__local_ckd__0	EQU	$98
__local_ckd__v5	EQU	$9A
__local_ckd10__0	EQU	$9B
__local_ckd11__0	EQU	$9B
__local_ckd9__0	EQU	$9B
__local_ckd10__1	EQU	$9C
__local_ckd11__1	EQU	$9C
__local_ckd9__1	EQU	$9C
__local_ckd10__2	EQU	$9D
__local_ckd11__2	EQU	$9D
__local_ckd9__2	EQU	$9D
__local_ckd10__v5	EQU	$9E
__local_ckd11__3	EQU	$9E
__local_ckd9__3	EQU	$9E
__local_ckd11__4	EQU	$9F
__local_ckd9__4	EQU	$9F
__local_ckd11__5	EQU	$A0
__local_ckd8__4	EQU	$A0
__local_ckd9__5	EQU	$A0
__local_ckd10__r	EQU	$A1
__local_ckd11__6	EQU	$A1
__local_ckd8__5	EQU	$A1
__local_ckd9__6	EQU	$A1
__local_ckd11__7	EQU	$A2
__local_ckd9__v5	EQU	$A2
__local_ckd11__8	EQU	$A3
__local_ckd8__7	EQU	$A3
__local_ckd9__7	EQU	$A3
__local_ckd11__9	EQU	$A4
__local_ckd8__8	EQU	$A4
__local_ckd11__10	EQU	$A5
__local_ckd8__r	EQU	$A5
__local_ckd11__r	EQU	$A6
__local_ckd9__r	EQU	$A6

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v5 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v5 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__v5,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3,__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__r,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3,__zpabi_ckd8__v5 locals=__local_ckd8__0,__local_ckd8__v5,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__r,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16 indirect=false in_cycle=false param_regs=,,,,Y
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3,__zpabi_ckd9__v5 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__v5,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd11:__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 member=ckd9:__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8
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

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__7
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__8
   TYA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+1
   LDA   __zpabi_ckd8__v1_0
   CMP   #$02
   LDA   __zpabi_ckd8__v1_1
   SBC   #$00
   LDA   __zpabi_ckd8__v1_2
   SBC   #$00
   LDA   __zpabi_ckd8__v1_3
   SBC   #$00
   LDA   #$13
   ADC   #$00
   STA   HARGS+2
   STY   HARGS
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   STA   __local_ckd8__5
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd8__4
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_ckd8__7),Y
   LDA   __local_ckd8__5
   INY
   STA   (__local_ckd8__7),Y
   LDA   __local_ckd8__4
   INY
   STA   (__local_ckd8__7),Y
   INY
   STA   (__local_ckd8__7),Y
   INY
   STA   (__local_ckd8__7),Y
   INY
   STA   (__local_ckd8__7),Y
   INY
   STA   (__local_ckd8__7),Y
   INY
   STA   (__local_ckd8__7),Y
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$85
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

   STY   __local_ckd9__v5
   TYA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __zpabi_ckd9__v0_0
   CLC
   ADC   __local_ckd9__v5
   STA   __local_ckd9__7
   LDA   #$00
   ADC   __local_ckd9__6
   STA   __local_ckd9__v5
   LDA   #$00
   ADC   __local_ckd9__5
   STA   __local_ckd9__6
   LDA   #$00
   ADC   __local_ckd9__4
   STA   __local_ckd9__5
   LDA   #$00
   ADC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   #$00
   ADC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   #$00
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   #$00
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@6
   LDA   #$01
.ckd_novf@6:
   TAY
   LDA   __local_ckd9__v5
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__6
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__5
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__4
   STA   __local_ckd9__r+4
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+5
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+6
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+7
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+7
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__7
   CMP   #$07
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v5
   ORA   #$00
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   #$FE
   CLC
   ADC   __local_ckd10__v5
   STA   __local_ckd10__v5
   LDA   #$FF
   ADC   __local_ckd10__2
   STA   __local_ckd10__2
   LDA   #$FF
   ADC   __local_ckd10__1
   TAY
   LDA   #$7F
   ADC   __local_ckd10__0
   TAX
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__v5
   CLC
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$7F
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__v5
   CMP   #$05
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__9
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__10
   LDA   __zpabi_ckd11__v1_0
   CMP   #$05
   LDA   __zpabi_ckd11__v1_1
   SBC   #$00
   LDA   __zpabi_ckd11__v1_2
   SBC   #$00
   LDA   __zpabi_ckd11__v1_3
   SBC   #$00
   LDA   #$14
   ADC   #$00
   STA   __local_ckd11__0
   LDA   __zpabi_ckd11__v0_3
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   __local_ckd11__0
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
   LDA   __zpabi_ckd11__v0_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v0_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v0_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v0_3
   STA   HARGS+11
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__8
   LDA   HARGS+17
   STA   __local_ckd11__7
   LDA   HARGS+18
   STA   __local_ckd11__6
   LDA   HARGS+19
   STA   __local_ckd11__5
   LDA   HARGS+20
   STA   __local_ckd11__4
   LDA   HARGS+21
   STA   __local_ckd11__3
   LDA   HARGS+22
   STA   __local_ckd11__2
   LDA   HARGS+23
   STA   __local_ckd11__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__9),Y
   LDA   __local_ckd11__7
   INY
   STA   (__local_ckd11__9),Y
   LDA   __local_ckd11__6
   INY
   STA   (__local_ckd11__9),Y
   LDA   __local_ckd11__5
   INY
   STA   (__local_ckd11__9),Y
   SEC
   LDA   __local_ckd11__6
   LDA   __local_ckd11__5
   SBC   #$80
   LDA   __local_ckd11__4
   SBC   #$FF
   LDA   __local_ckd11__3
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__0
   SBC   #$FF
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__8
   SBC   __local_ckd11__7
   LDA   #$FF
   SBC   __local_ckd11__6
   LDA   #$7F
   SBC   __local_ckd11__5
   LDA   #$00
   SBC   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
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

   STY   __local_ckd__v5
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
   LDY   __local_ckd__v5
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v5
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

   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   BEQ   .if_end@16
.check@ssa_block@5:
   LDA   #$04
.if_end@16:
   STA   __local_check__fail
   LDX   #$00
   LDA   __zpabi_check__v2_0
   LSR
   TXA
   ROR
   TAY
   LDA   __zpabi_check__v2_0
   AND   __zpabi_check__v3_0
   STA   __local_check__1
   LDA   __zpabi_check__v2_1
   AND   __zpabi_check__v3_1
   STA   __local_check__0
   TXA
   SEC
   SBC   __local_check__1
   STA   __local_check__1
   TYA
   SBC   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@18
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@18:
   LDA   __zpabi_check__v2_3
   CMP   #$EC
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v2_2
   CMP   #$1D
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v2_1
   CMP   #$7D
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v2_0
   CMP   #$A0
   BEQ   .if_end@21
.jcmp_skip@15:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@21:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$80
   STA   __zpabi_check__v0_3
   LDA   #$A0
   STA   __zpabi_check__v2_0
   LDA   #$7D
   STA   __zpabi_check__v2_1
   LDA   #$1D
   STA   __zpabi_check__v2_2
   LDA   #$EC
   STA   __zpabi_check__v2_3
   LDA   #$0F
   STA   __zpabi_check__v3_0
   LDA   #$0E
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDY   #$07
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$80
   STA   __zpabi_ckd__v0_3
   LDA   #$A0
   STA   __zpabi_ckd__v2_0
   LDA   #$7D
   STA   __zpabi_ckd__v2_1
   LDA   #$1D
   STA   __zpabi_ckd__v2_2
   LDA   #$EC
   STA   __zpabi_ckd__v2_3
   LDA   #$0F
   STA   __zpabi_ckd__v3_0
   LDA   #$0E
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDY   #$07
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
