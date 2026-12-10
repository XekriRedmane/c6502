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
__local_ckd9__2	EQU	$9D
__local_ckd10__v5	EQU	$9E
__local_ckd9__3	EQU	$9E
__local_ckd9__4	EQU	$9F
__local_ckd9__5	EQU	$A0
__local_ckd9__6	EQU	$A1
__local_ckd9__v5	EQU	$A2
__local_ckd9__7	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v5 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v5 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__v5 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3,__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3,__zpabi_ckd8__v5 locals=__local_ckd8__0,__local_ckd8__v5,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6 indirect=false in_cycle=false param_regs=,,,,Y
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3,__zpabi_ckd9__v5 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__v5,__local_ckd9__7 indirect=false in_cycle=false param_regs=,,,,Y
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
   BMI   .or_true@0
   BNE   .or_true@0
   LDA   HARGS+4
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
   BVC   .vthread@2
   LDA   #$01
   BNE   .vthread@3
.vthread@2:
   LDA   __local_ckd9__1
   BNE   .or_true@2
   LDA   __local_ckd9__2
   BNE   .or_true@2
   LDA   __local_ckd9__3
   BNE   .or_true@2
   LDA   __local_ckd9__4
   BNE   .or_true@2
   LDA   __local_ckd9__5
   BNE   .or_true@2
   LDA   __local_ckd9__6
   BNE   .or_true@2
   LDA   __local_ckd9__v5
   BNE   .or_true@2
   LDA   __local_ckd9__7
   CMP   #$07
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
.vthread@3:
   LDX   #$00
   RTS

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
   LDA   __local_ckd10__2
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
   SEC
   LDA   HARGS+18
   LDA   HARGS+19
   SBC   #$80
   LDA   HARGS+20
   SBC   #$FF
   LDA   HARGS+21
   SBC   #$FF
   LDA   HARGS+22
   SBC   #$FF
   LDA   HARGS+23
   SBC   #$FF
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   HARGS+16
   SBC   HARGS+17
   LDA   #$FF
   SBC   HARGS+18
   LDA   #$7F
   SBC   HARGS+19
   LDA   #$00
   SBC   HARGS+20
   LDA   #$00
   SBC   HARGS+21
   LDA   #$00
   SBC   HARGS+22
   LDA   #$00
   SBC   HARGS+23
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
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
   LDA   #$00
   STA   __local_ckd__fail_0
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
