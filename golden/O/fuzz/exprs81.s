SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v4	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd11__v0_0	EQU	$81
__zpabi_ckd__v0_0	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd11__v0_1	EQU	$82
__zpabi_ckd__v0_1	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd11__v0_2	EQU	$83
__zpabi_ckd__v0_2	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd11__v0_3	EQU	$84
__zpabi_ckd__v0_3	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd10__v1_0	EQU	$85
__zpabi_ckd11__v1_0	EQU	$85
__zpabi_ckd8__v1_0	EQU	$85
__zpabi_ckd__v1_0	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd10__v1_1	EQU	$86
__zpabi_ckd11__v1_1	EQU	$86
__zpabi_ckd8__v1_1	EQU	$86
__zpabi_ckd__v1_1	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd10__v1_2	EQU	$87
__zpabi_ckd11__v1_2	EQU	$87
__zpabi_ckd8__v1_2	EQU	$87
__zpabi_ckd__v1_2	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd10__v1_3	EQU	$88
__zpabi_ckd11__v1_3	EQU	$88
__zpabi_ckd8__v1_3	EQU	$88
__zpabi_ckd__v1_3	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd8__v3_0	EQU	$89
__zpabi_ckd__v3_0	EQU	$89
__zpabi_check__v3_2	EQU	$8A
__zpabi_ckd8__v3_1	EQU	$8A
__zpabi_ckd__v3_1	EQU	$8A
__zpabi_check__v3_3	EQU	$8B
__zpabi_ckd8__v3_2	EQU	$8B
__zpabi_ckd__v3_2	EQU	$8B
__zpabi_check__v4	EQU	$8C
__zpabi_ckd8__v3_3	EQU	$8C
__zpabi_ckd__v3_3	EQU	$8C
__zpabi_check__v5_0	EQU	$8D
__zpabi_ckd9__v5_0	EQU	$8D
__zpabi_ckd__v5_0	EQU	$8D
__zpabi_check__v5_1	EQU	$8E
__zpabi_ckd9__v5_1	EQU	$8E
__zpabi_ckd__v5_1	EQU	$8E
__zpabi_check__v5_2	EQU	$8F
__zpabi_ckd9__v5_2	EQU	$8F
__zpabi_ckd__v5_2	EQU	$8F
__zpabi_check__v5_3	EQU	$90
__zpabi_ckd9__v5_3	EQU	$90
__zpabi_ckd__v5_3	EQU	$90
__local_main__2	EQU	$93
__local_main__3	EQU	$94
__local_check__fail	EQU	$95
__local_ckd__fail_1	EQU	$95
__local_check__0	EQU	$96
__local_ckd__fail_0	EQU	$96
__local_check__1	EQU	$97
__local_ckd__0	EQU	$97
__local_check__2	EQU	$98
__local_check__3	EQU	$99
__local_ckd10__0	EQU	$99
__local_ckd11__0	EQU	$99
__local_check__4	EQU	$9A
__local_ckd10__1	EQU	$9A
__local_ckd11__1	EQU	$9A
__local_ckd8__1	EQU	$9A
__local_ckd9__v4	EQU	$9A
__local_check__5	EQU	$9B
__local_ckd10__2	EQU	$9B
__local_ckd11__2	EQU	$9B
__local_ckd8__2	EQU	$9B
__local_check__v2	EQU	$9C
__local_ckd10__3	EQU	$9C
__local_ckd11__3	EQU	$9C
__local_ckd10__v4	EQU	$9D
__local_ckd11__4	EQU	$9D
__local_ckd11__5	EQU	$9E
__local_ckd8__r	EQU	$9E
__local_ckd11__6	EQU	$9F
__local_ckd10__r	EQU	$A0
__local_ckd11__8	EQU	$A1
__local_ckd11__9	EQU	$A2
__local_ckd11__r	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v2 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3,__zpabi_ckd10__v4 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__v4,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false param_regs=,,,,Y
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3,__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3,__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1,__zpabi_ckd8__v3_2,__zpabi_ckd8__v3_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v4,__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 locals=__local_ckd9__0,__local_ckd9__v4,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r indirect=false in_cycle=false param_regs=A,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd11:__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd11 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd8:__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1,__zpabi_ckd8__v3_2,__zpabi_ckd8__v3_3 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd9:__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 live=ckd:ckd8 forward=ckd>ckd9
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

   LDA   __zpabi_ckd8__v1_0
   CMP   #$0D
   LDA   __zpabi_ckd8__v1_1
   SBC   #$00
   LDA   __zpabi_ckd8__v1_2
   SBC   #$00
   LDA   __zpabi_ckd8__v1_3
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run0
   EOR   #$FF
   SEC
   ADC   __zpabi_ckd8__v3_0
   STA   __local_ckd8__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd8__1
   STX   __local_ckd8__r+1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__2
   CMP   #$FD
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

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$04
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v4
   LDA   __zpabi_ckd9__v5_0
   CMP   #$0A
   LDA   __zpabi_ckd9__v5_1
   SBC   #$00
   LDA   __zpabi_ckd9__v5_2
   SBC   #$00
   LDA   __zpabi_ckd9__v5_3
   SBC   #$00
   LDA   #$13
   ADC   #$00
   CLC
   ADC   __local_ckd9__v4
   STA   __local_ckd9__v4
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd9__v4
   CMP   #$94
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   STY   __local_ckd10__v4
   LDA   __zpabi_ckd10__v1_0
   CMP   #$06
   LDA   __zpabi_ckd10__v1_1
   SBC   #$00
   LDA   __zpabi_ckd10__v1_2
   SBC   #$00
   LDA   __zpabi_ckd10__v1_3
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd8@run0
   STA   __local_ckd10__3
   TYA
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   __local_ckd10__3
   SEC
   SBC   __local_ckd10__v4
   STA   __local_ckd10__v4
   LDA   #$00
   SBC   __local_ckd10__2
   STA   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   STA   __local_ckd10__1
   LDA   #$00
   BVC   .ckd_novf@5
   LDA   #$01
.ckd_novf@5:
   TAY
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+3
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__v4
   CMP   #$84
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__8
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__9
   LDA   __zpabi_ckd11__v1_3
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd11__3
   LDA   __zpabi_ckd11__v0_1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v0_0
   STA   HARGS
   LDA   __zpabi_ckd11__v0_1
   STA   HARGS+1
   LDA   __zpabi_ckd11__v1_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v1_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v1_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v1_3
   STA   HARGS+11
   LDA   __local_ckd11__3
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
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
   STA   __local_ckd11__0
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
   LDA   __local_ckd11__3
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__2
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__1
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__0
   INY
   STA   (__local_ckd11__8),Y
   LDA   __local_ckd11__r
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

   STY   __local_check__v2
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   #$07
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   ORA   #$45
   TAY
   LDA   HARGS+9
   ORA   #$23
   STA   __local_check__1
   LDA   HARGS+10
   ORA   #$01
   STA   __local_check__0
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   HARGS+11
   BEQ   .check@ssa_block@6
   LDA   __zpabi_check__v4
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__5
   LDA   __zpabi_check__v4
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__1
   LDA   __zpabi_check__v4
   ORA   #$80
   PHA
   LDA   __local_check__1
   STA   __local_check__3
   STA   __local_check__2
   LDA   #$7F
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __zpabi_check__v4
   STA   HARGS+2
   LDA   __local_check__5
   STA   HARGS+3
   JSR   udivmod16
   PLA
   SEC
   SBC   HARGS+6
   STA   __local_check__0
   LDA   __local_check__3
   SBC   HARGS+7
   STA   __local_check__fail
   LDA   __local_check__2
   SBC   #$00
   STA   __local_check__2
   BCS   .carry_inc@0
   DEC   __local_check__1
.carry_inc@0:
   LDA   __local_check__0
   ORA   __local_check__fail
   ORA   __local_check__2
   ORA   __local_check__1
   BEQ   .check@ssa_block@6
   LDA   #$00
   BEQ   .if_end@17
.check@ssa_block@6:
   LDA   #$08
.if_end@17:
   STA   __local_check__fail
   LDX   #$00
   LDA   __zpabi_check__v3_0
   CMP   #$01
   LDA   __zpabi_check__v3_1
   SBC   #$00
   LDA   __zpabi_check__v3_2
   SBC   #$00
   LDA   __zpabi_check__v3_3
   SBC   #$00
   TXA
   ROL
   STA   __local_check__0
   LDA   __local_check__v2
   BMI   .sx_neg@14
   TXA
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__5
   LDA   __local_check__0
   ORA   __local_check__v2
   STA   __local_check__4
   LDA   __zpabi_check__v3_0
   AND   __zpabi_check__v5_0
   STA   __local_check__3
   LDA   __zpabi_check__v3_1
   AND   __zpabi_check__v5_1
   STA   __local_check__2
   LDA   __zpabi_check__v3_2
   AND   __zpabi_check__v5_2
   STA   __local_check__1
   LDA   __zpabi_check__v3_3
   AND   __zpabi_check__v5_3
   STA   __local_check__0
   TXA
   CMP   __local_check__0
   BNE   .cmp_true@16
   CMP   __local_check__1
   BNE   .cmp_true@16
   CMP   __local_check__2
   BNE   .cmp_true@16
   CMP   __local_check__3
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   EOR   #$FF
   SEC
   ADC   __local_check__4
   STA   __local_check__0
   BCS   .carry_inc@1
   DEC   __local_check__5
.carry_inc@1:
   LDA   __local_check__5
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   __local_check__0
   CMP   #$FF
   BEQ   .if_end@21
.jcmp_skip@19:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@21:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   LDA   #$FF
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   LDA   #$01
   STA   __zpabi_check__v3_0
   LDA   #$80
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v4
   STA   __zpabi_check__v5_3
   LDY   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   LDA   #$FF
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   LDA   #$80
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v4
   STA   __zpabi_ckd__v5_3
   LDY   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
