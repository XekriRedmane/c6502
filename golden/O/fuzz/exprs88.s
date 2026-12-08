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
__zpabi_check__v2	EQU	$86
__zpabi_ckd__v2	EQU	$86
__zpabi_check__v3_0	EQU	$87
__zpabi_ckd__v3_0	EQU	$87
__zpabi_check__v3_1	EQU	$88
__zpabi_ckd__v3_1	EQU	$88
__zpabi_check__v3_2	EQU	$89
__zpabi_ckd__v3_2	EQU	$89
__zpabi_check__v3_3	EQU	$8A
__zpabi_ckd__v3_3	EQU	$8A
__zpabi_check__v3_4	EQU	$8B
__zpabi_ckd__v3_4	EQU	$8B
__zpabi_check__v3_5	EQU	$8C
__zpabi_ckd__v3_5	EQU	$8C
__zpabi_check__v4_0	EQU	$8D
__zpabi_ckd__v4_0	EQU	$8D
__zpabi_check__v4_1	EQU	$8E
__zpabi_ckd__v4_1	EQU	$8E
__zpabi_check__v5_0	EQU	$8F
__zpabi_ckd__v5_0	EQU	$8F
__zpabi_check__v5_1	EQU	$90
__zpabi_ckd__v5_1	EQU	$90
__zpabi_check__v5_2	EQU	$91
__zpabi_ckd__v5_2	EQU	$91
__zpabi_check__v5_3	EQU	$92
__zpabi_ckd__v5_3	EQU	$92
__zpabi_check__v5_4	EQU	$93
__zpabi_ckd__v5_4	EQU	$93
__zpabi_check__v5_5	EQU	$94
__zpabi_ckd__v5_5	EQU	$94
__local_main__2	EQU	$97
__local_main__3	EQU	$98
__local_check__fail_1	EQU	$99
__local_ckd__fail_1	EQU	$99
__local_check__fail_0	EQU	$9A
__local_ckd__fail_0	EQU	$9A
__local_check__0	EQU	$9B
__local_ckd__v1	EQU	$9B
__local_check__1	EQU	$9C
__local_check__2	EQU	$9D
__local_check__3	EQU	$9E
__local_ckd10__v2	EQU	$9E
__local_ckd9__v1	EQU	$9E
__local_check__4	EQU	$9F
__local_ckd9__0	EQU	$9F
__local_check__v1	EQU	$A0
__local_ckd9__1	EQU	$A0
__local_ckd8__v2	EQU	$A1
__local_ckd9__2	EQU	$A1
__local_ckd9__3	EQU	$A2
__local_ckd9__4	EQU	$A3
__local_ckd9__5	EQU	$A4
__local_ckd9__6	EQU	$A5
__local_ckd9__7	EQU	$A6
__local_ckd9__8	EQU	$A7
__local_ckd9__r	EQU	$A8

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v0_4,__zpabi_check__v0_5,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v3_4,__zpabi_check__v3_5,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v1 indirect=false in_cycle=false param_regs=,,,,,,Y,,,,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v0_4,__zpabi_ckd__v0_5,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v3_4,__zpabi_ckd__v3_5,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3,__zpabi_ckd__v5_4,__zpabi_ckd__v5_5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v1,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,Y,,,,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v2 locals=__local_ckd10__v2,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10 indirect=false in_cycle=false param_regs=A
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v2 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__v2,__local_ckd8__r,__local_ckd8__4 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v1 locals=__local_ckd9__v1,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__r,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16 indirect=false in_cycle=false param_regs=A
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
; item ckd9@run1 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v2
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   ORA   __local_ckd8__v2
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

   LDX   #<__local_ckd9__r
   STX   __local_ckd9__7
   LDX   #>__local_ckd9__r
   STX   __local_ckd9__8
   SEC
   SBC   #$0A
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd9@run1
   CLC
   ADC   #$0F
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
   LDY   #$09
   STY   HARGS+8
   LDY   #$00
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   EOR   #$FF
   TAY
   LDA   HARGS+17
   EOR   #$FF
   TAX
   LDA   HARGS+18
   EOR   #$FF
   PHA
   LDA   HARGS+19
   EOR   #$FF
   STA   __local_ckd9__3
   LDA   HARGS+20
   EOR   #$FF
   STA   __local_ckd9__2
   LDA   HARGS+21
   EOR   #$FF
   STA   __local_ckd9__1
   LDA   HARGS+22
   EOR   #$FF
   STA   __local_ckd9__0
   LDA   HARGS+23
   EOR   #$FF
   STA   __local_ckd9__v1
   TYA
   SEC
   SBC   #$FF
   STA   __local_ckd9__6
   TXA
   SBC   #$FF
   STA   __local_ckd9__5
   PLA
   SBC   #$FF
   STA   __local_ckd9__4
   LDA   __local_ckd9__3
   SBC   #$FF
   STA   __local_ckd9__3
   LDA   __local_ckd9__2
   SBC   #$FF
   STA   __local_ckd9__2
   LDA   __local_ckd9__1
   SBC   #$FF
   STA   __local_ckd9__1
   LDA   __local_ckd9__0
   SBC   #$FF
   STA   __local_ckd9__0
   LDA   __local_ckd9__v1
   SBC   #$FF
   STA   __local_ckd9__v1
   LDA   __local_ckd9__6
   LDY   #$00
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__4
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__3
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__2
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__v1
   INY
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   CMP   #$FF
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
   LDA   __local_ckd9__r
   CMP   #$79
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd10:
   SUBROUTINE

   SEC
   SBC   #$0E
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   JSR   ckd9@run1
   CLC
   ADC   #$04
   STA   __local_ckd10__v2
   CMP   #$01
   JSR   ckd10@run0
   SBC   #$00
   JSR   ckd10@run0
   ROL
   EOR   #$01
   DEC   __local_ckd10__v2
   LDY   #$00
   ORA   #$00
   BNE   .or_true@4
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__v2
   CMP   #$03
   BNE   .or_true@4
   TYA
   LDX   #$00
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   #$80
   CMP   #$80
   BNE   .or_true@6
   LDA   #$00
   BEQ   .tail@0
.or_true@6:
   LDA   #$01
.tail@0:
   LDX   #$00
   RTS

ckd:
   SUBROUTINE

   STY   __local_ckd__v1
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
   LDA   __local_ckd__v1
   JSR   ckd9
   STX   __local_ckd__v1
   ORA   __local_ckd__v1
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __zpabi_ckd__v2
   JSR   ckd10
   STX   __local_ckd__v1
   ORA   __local_ckd__v1
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__v1
   ORA   __local_ckd__v1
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

   STY   __local_check__v1
   TYA
   BEQ   .vthread@0
   LDA   #$01
   BNE   .check@ssa_block@3
.vthread@0:
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   TYA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_check__4
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v3_0
   CMP   __local_check__v1
   LDA   __zpabi_check__v3_1
   SBC   __local_check__4
   LDA   __zpabi_check__v3_2
   SBC   __local_check__3
   LDA   __zpabi_check__v3_3
   SBC   __local_check__2
   LDA   __zpabi_check__v3_4
   SBC   __local_check__1
   LDA   __zpabi_check__v3_5
   SBC   __local_check__0
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd9@run1
   STA   __local_check__2
   STY   HARGS
   LDA   __local_check__4
   STA   HARGS+1
   LDA   __zpabi_check__v4_0
   STA   HARGS+2
   LDA   __zpabi_check__v4_1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   CMP   __local_check__2
   LDA   HARGS+5
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   BCS   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@15:
   LDA   __local_check__v1
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v4_1
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __zpabi_check__v4_0
   CMP   #$FF
   BEQ   .if_end@17
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$80
   AND   __zpabi_check__v4_0
   STA   __local_check__1
   LDA   __zpabi_check__v4_1
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   __local_check__1
   CMP   #$80
   BEQ   .if_end@18
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __zpabi_check__v0_0
   LDA   #$9A
   STA   __zpabi_check__v3_0
   LDA   #$91
   STA   __zpabi_check__v3_1
   LDA   #$B0
   STA   __zpabi_check__v3_2
   LDA   #$22
   STA   __zpabi_check__v3_3
   LDA   #$2B
   STA   __zpabi_check__v3_4
   LDA   #$07
   STA   __zpabi_check__v3_5
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   LDA   #$06
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v0_4
   STA   __zpabi_check__v0_5
   STA   __zpabi_check__v2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   STA   __zpabi_check__v5_4
   STA   __zpabi_check__v5_5
   LDY   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$05
   STA   __zpabi_ckd__v0_0
   LDA   #$9A
   STA   __zpabi_ckd__v3_0
   LDA   #$91
   STA   __zpabi_ckd__v3_1
   LDA   #$B0
   STA   __zpabi_ckd__v3_2
   LDA   #$22
   STA   __zpabi_ckd__v3_3
   LDA   #$2B
   STA   __zpabi_ckd__v3_4
   LDA   #$07
   STA   __zpabi_ckd__v3_5
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   LDA   #$06
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v0_4
   STA   __zpabi_ckd__v0_5
   STA   __zpabi_ckd__v2
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   STA   __zpabi_ckd__v5_4
   STA   __zpabi_ckd__v5_5
   LDY   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
