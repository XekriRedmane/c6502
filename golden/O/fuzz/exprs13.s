SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v5_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v5_1	EQU	$85
__zpabi_check__v2_0	EQU	$86
__zpabi_ckd__v5_2	EQU	$86
__zpabi_check__v2_1	EQU	$87
__zpabi_ckd__v5_3	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd__v5_4	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd__v5_5	EQU	$89
__zpabi_check__v4_0	EQU	$8A
__zpabi_ckd10__v4_0	EQU	$8A
__zpabi_ckd__v4_0	EQU	$8A
__zpabi_check__v4_1	EQU	$8B
__zpabi_ckd10__v4_1	EQU	$8B
__zpabi_ckd__v4_1	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd11__v0_0	EQU	$8C
__zpabi_ckd9__v0_0	EQU	$8C
__zpabi_ckd__v0_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd11__v0_1	EQU	$8D
__zpabi_ckd9__v0_1	EQU	$8D
__zpabi_ckd__v0_1	EQU	$8D
__zpabi_check__v5_2	EQU	$8E
__zpabi_ckd11__v0_2	EQU	$8E
__zpabi_ckd9__v0_2	EQU	$8E
__zpabi_ckd__v0_2	EQU	$8E
__zpabi_check__v5_3	EQU	$8F
__zpabi_ckd11__v0_3	EQU	$8F
__zpabi_ckd9__v0_3	EQU	$8F
__zpabi_ckd__v0_3	EQU	$8F
__zpabi_check__v5_4	EQU	$90
__zpabi_ckd11__v1_0	EQU	$90
__zpabi_ckd9__v1_0	EQU	$90
__zpabi_ckd__v1_0	EQU	$90
__zpabi_check__v5_5	EQU	$91
__zpabi_ckd11__v1_1	EQU	$91
__zpabi_ckd9__v1_1	EQU	$91
__zpabi_ckd__v1_1	EQU	$91
__local_main__2	EQU	$94
__local_main__3	EQU	$95
__local_check__fail_1	EQU	$96
__local_ckd__fail_1	EQU	$96
__local_check__fail_0	EQU	$97
__local_ckd__fail_0	EQU	$97
__local_check__0	EQU	$98
__local_ckd__0	EQU	$98
__local_check__1	EQU	$99
__local_check__2	EQU	$9A
__local_ckd11__0	EQU	$9A
__local_check__3	EQU	$9B
__local_ckd10__v1_0	EQU	$9B
__local_ckd11__1	EQU	$9B
__local_ckd8__1	EQU	$9B
__local_ckd9__1	EQU	$9B
__local_check__4	EQU	$9C
__local_ckd10__0	EQU	$9C
__local_ckd11__2	EQU	$9C
__local_ckd8__2	EQU	$9C
__local_ckd9__2	EQU	$9C
__local_check__5	EQU	$9D
__local_ckd10__1	EQU	$9D
__local_ckd11__3	EQU	$9D
__local_ckd8__r	EQU	$9D
__local_ckd9__3	EQU	$9D
__local_check__6	EQU	$9E
__local_ckd10__2	EQU	$9E
__local_ckd9__r	EQU	$9E
__local_ckd11__r	EQU	$A0
__local_ckd10__6	EQU	$A2
__local_ckd10__r	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7 indirect=false in_cycle=false
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3,__zpabi_ckd__v5_4,__zpabi_ckd__v5_5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__v1_1,__local_ckd10__v1_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__r,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16 indirect=false in_cycle=false param_regs=A,X,,
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3,__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3,__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd11:__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 member=ckd9:__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1 member=ckd9:__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run1 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=30
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   HARGS
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__1
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__2
   LDA   #$00
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd8__1),Y
   LDA   __local_ckd8__r
   BNE   .or_true@0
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

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   __zpabi_ckd9__v1_0
   CMP   #$0A
   LDA   __zpabi_ckd9__v1_1
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd9@run0
   ADC   #$06
   STA   __local_ckd9__1
   LDA   __zpabi_ckd9__v0_0
   CMP   #$0F
   LDA   __zpabi_ckd9__v0_1
   SBC   #$00
   LDA   __zpabi_ckd9__v0_2
   SBC   #$00
   LDA   __zpabi_ckd9__v0_3
   SBC   #$00
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   JSR   ckd9@run0
   ADC   #$03
   LDX   __local_ckd9__1
   STX   HARGS
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd9__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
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
   LDA   __local_ckd9__r
   CMP   #$12
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   RTS

ckd10:
   SUBROUTINE

   CMP   #$10
   TXA
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd9@run0
   ADC   __zpabi_ckd10__v4_0
   STA   __local_ckd10__6
   LDA   __zpabi_ckd10__v4_1
   ADC   #$00
   TAY
   JSR   ckd10@run1
   TAX
   JSR   ckd10@run1
   PHA
   JSR   ckd10@run1
   STA   __local_ckd10__2
   JSR   ckd10@run1
   STA   __local_ckd10__1
   JSR   ckd10@run1
   STA   __local_ckd10__0
   JSR   ckd10@run1
   STA   __local_ckd10__v1_0
   TYA
   STA   __local_ckd10__r+1
   TXA
   STA   __local_ckd10__r+2
   PLA
   STA   __local_ckd10__r+3
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+4
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+5
   LDA   __local_ckd10__0
   STA   __local_ckd10__r+6
   LDA   __local_ckd10__v1_0
   BCS   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r+6
   BNE   .or_true@4
   LDA   __local_ckd10__r+5
   BNE   .or_true@4
   LDA   __local_ckd10__r+4
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$BE
   BNE   .or_true@4
   LDA   __local_ckd10__6
   CMP   #$A4
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run1:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v0_0
   CMP   #$01
   LDA   __zpabi_ckd11__v0_1
   SBC   #$00
   LDA   __zpabi_ckd11__v0_2
   SBC   #$00
   LDA   __zpabi_ckd11__v0_3
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   JSR   ckd9@run0
   ADC   #$0B
   STA   __local_ckd11__2
   LDA   __zpabi_ckd11__v1_1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   __local_ckd11__2
   SEC
   SBC   __zpabi_ckd11__v1_0
   STA   __local_ckd11__3
   LDA   #$00
   SBC   __zpabi_ckd11__v1_1
   TAY
   LDA   #$00
   SBC   __local_ckd11__1
   TAX
   LDA   #$00
   SBC   __local_ckd11__0
   PHA
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   BMI   .or_true@6
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__3
   CMP   #$0B
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd11__v1_1
   LDA   __zpabi_ckd11__v1_0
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
   LDX   __zpabi_ckd11__v1_1
   LDA   __zpabi_ckd11__v1_0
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

   LDA   __zpabi_check__v3_1
   BNE   .jcmp_skip@6
   LDA   __zpabi_check__v3_0
   CMP   #$01
   BNE   .jcmp_skip@6
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@6:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   __zpabi_check__v5_4
   STA   HARGS+4
   LDA   __zpabi_check__v5_5
   STA   HARGS+5
   LDA   #$45
   STA   HARGS+8
   LDA   #$23
   STA   HARGS+9
   LDA   #$01
   STA   HARGS+10
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+11
   LDY   #$00
   STY   HARGS+12
   STY   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+29
   STA   __local_check__2
   LDA   __zpabi_check__v3_0
   SEC
   SBC   __zpabi_check__v4_0
   STA   __local_check__1
   LDA   __zpabi_check__v3_1
   SBC   __zpabi_check__v4_1
   STA   __local_check__0
   LDA   HARGS+24
   SEC
   SBC   __local_check__1
   STA   __local_check__1
   LDA   HARGS+25
   SBC   __local_check__0
   STA   __local_check__0
   LDA   HARGS+26
   SBC   #$00
   STA   __local_check__5
   LDA   HARGS+27
   SBC   #$00
   STA   __local_check__4
   LDA   HARGS+28
   SBC   #$00
   STA   __local_check__3
   BCS   .carry_inc@0
   DEC   __local_check__2
.carry_inc@0:
   LDA   __local_check__1
   CMP   #$7F
   LDA   __local_check__0
   SBC   #$00
   LDA   __local_check__5
   SBC   #$00
   LDA   __local_check__4
   SBC   #$00
   LDA   __local_check__3
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   BCS   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v2_0
   BNE   .if_end@16
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BNE   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v1_0
   EOR   __zpabi_check__v4_0
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   EOR   __zpabi_check__v4_1
   STA   __local_check__0
   LDA   __zpabi_check__v1_0
   CLC
   SBC   __local_check__1
   LDA   __zpabi_check__v1_1
   SBC   __local_check__0
   LDA   #$00
   ROL
   STA   __local_check__6
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v0_0
   STA   HARGS+4
   LDA   __zpabi_check__v0_1
   STA   HARGS+5
   LDA   __zpabi_check__v0_2
   STA   HARGS+6
   LDA   __zpabi_check__v0_3
   STA   HARGS+7
   JSR   mul32
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   BNE   .or_true@17
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BEQ   .or_end@18
.or_true@17:
   LDA   #$01
.or_end@18:
   CMP   HARGS+8
   LDA   #$00
   SBC   HARGS+9
   LDA   #$00
   SBC   HARGS+10
   LDA   #$00
   SBC   HARGS+11
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   JSR   ckd9@run0
   SBC   __local_check__6
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5_0
   LDA   #$A4
   STA   __zpabi_check__v4_0
   LDA   #$BE
   STA   __zpabi_check__v4_1
   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   STA   __zpabi_check__v5_4
   STA   __zpabi_check__v5_5
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5_0
   LDA   #$A4
   STA   __zpabi_ckd__v4_0
   LDA   #$BE
   STA   __zpabi_ckd__v4_1
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   STA   __zpabi_ckd__v5_4
   STA   __zpabi_ckd__v5_5
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
