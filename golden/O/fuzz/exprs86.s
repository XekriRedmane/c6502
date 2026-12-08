SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v2_2	EQU	$82
__zpabi_ckd__v2_2	EQU	$82
__zpabi_check__v2_3	EQU	$83
__zpabi_ckd__v2_3	EQU	$83
__zpabi_check__v2_4	EQU	$84
__zpabi_ckd__v2_4	EQU	$84
__zpabi_check__v2_5	EQU	$85
__zpabi_ckd__v2_5	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_ckd__v3_0	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_ckd__v3_1	EQU	$87
__zpabi_check__v3_2	EQU	$88
__zpabi_ckd__v3_2	EQU	$88
__zpabi_check__v5_0	EQU	$89
__zpabi_ckd__v5_0	EQU	$89
__zpabi_check__v5_1	EQU	$8A
__zpabi_ckd__v5_1	EQU	$8A
__zpabi_check__v5_2	EQU	$8B
__zpabi_ckd__v5_2	EQU	$8B
__zpabi_check__v5_3	EQU	$8C
__zpabi_ckd__v5_3	EQU	$8C
__zpabi_check__v5_4	EQU	$8D
__zpabi_ckd__v5_4	EQU	$8D
__zpabi_check__v5_5	EQU	$8E
__zpabi_ckd__v5_5	EQU	$8E
__zpabi_check__v5_6	EQU	$8F
__zpabi_ckd__v5_6	EQU	$8F
__zpabi_check__v5_7	EQU	$90
__zpabi_ckd__v5_7	EQU	$90
__local_main__2	EQU	$93
__local_main__3	EQU	$94
__local_check__fail_1	EQU	$95
__local_ckd__fail_1	EQU	$95
__local_check__fail_0	EQU	$96
__local_ckd__fail_0	EQU	$96
__local_check__0	EQU	$97
__local_ckd__0	EQU	$97
__local_check__1	EQU	$98
__local_check__2	EQU	$99
__local_ckd__v4	EQU	$99
__local_ckd__v1	EQU	$9A
__local_ckd__v0	EQU	$9B
__local_ckd11__0	EQU	$9C
__local_ckd8__0	EQU	$9C
__local_ckd9__0	EQU	$9C
__local_ckd8__v0	EQU	$9D
__local_ckd9__1	EQU	$9D
__local_check__7	EQU	$9E
__local_ckd11__v0	EQU	$9E
__local_ckd8__1	EQU	$9E
__local_ckd9__2	EQU	$9E
__local_check__8	EQU	$9F
__local_ckd11__1	EQU	$9F
__local_ckd9__3	EQU	$9F
__local_check__9	EQU	$A0
__local_ckd11__2	EQU	$A0
__local_ckd9__4	EQU	$A0
__local_check__v0	EQU	$A1
__local_ckd11__3	EQU	$A1
__local_ckd8__r	EQU	$A1
__local_ckd9__5	EQU	$A1
__local_ckd11__4	EQU	$A2
__local_ckd9__6	EQU	$A2
__local_ckd9__v1	EQU	$A3
__local_check__12	EQU	$A4
__local_ckd11__6	EQU	$A4
__local_ckd9__7	EQU	$A4
__local_check__13	EQU	$A5
__local_ckd11__7	EQU	$A5
__local_ckd9__8	EQU	$A5
__local_check__14	EQU	$A6
__local_ckd11__r	EQU	$A6
__local_ckd9__9	EQU	$A6
__local_check__v1	EQU	$A7
__local_ckd9__v0	EQU	$A9
__local_ckd9__r	EQU	$AA

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v2_4,__zpabi_check__v2_5,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5,__zpabi_check__v5_6,__zpabi_check__v5_7 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__v0,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__v1 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,Y,,,,,,,, changes=__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5,__zpabi_check__v5_6
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v2_4,__zpabi_ckd__v2_5,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3,__zpabi_ckd__v5_4,__zpabi_ckd__v5_5,__zpabi_ckd__v5_6,__zpabi_ckd__v5_7 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v4,__local_ckd__v1,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v4 locals=__local_ckd10__v4,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v0,__zpabi_ckd11__v1 locals=__local_ckd11__0,__local_ckd11__v1,__local_ckd11__v0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__r,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v0 locals=__local_ckd8__0,__local_ckd8__v0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v0,__zpabi_ckd9__v1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__v1,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__v0,__local_ckd9__r,__local_ckd9__13 indirect=false in_cycle=false param_regs=A,X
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
; item ckd11@run1 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=32
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v0
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__0
   LDA   __local_ckd8__v0
   CLC
   ADC   __local_ckd8__v0
   STA   __local_ckd8__1
   LDA   __local_ckd8__0
   ADC   __local_ckd8__0
   STA   __local_ckd8__v0
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd8__v0
   STA   __local_ckd8__r+1
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__1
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

   STA   __local_ckd9__v0
   STX   __local_ckd9__v1
   ORA   #$00
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd9__9
   STA   __local_ckd9__8
   STA   __local_ckd9__7
   TXA
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __local_ckd9__v0
   CLC
   ADC   __local_ckd9__v1
   STA   __local_ckd9__v1
   LDA   __local_ckd9__9
   ADC   __local_ckd9__6
   STA   __local_ckd9__6
   LDA   __local_ckd9__8
   ADC   __local_ckd9__5
   STA   __local_ckd9__5
   LDA   __local_ckd9__7
   ADC   __local_ckd9__4
   STA   __local_ckd9__4
   LDA   #$00
   ADC   __local_ckd9__3
   STA   __local_ckd9__3
   LDA   #$00
   ADC   __local_ckd9__2
   STA   __local_ckd9__2
   LDA   #$00
   ADC   __local_ckd9__1
   STA   __local_ckd9__1
   LDA   #$00
   ADC   __local_ckd9__0
   STA   __local_ckd9__0
   LDA   __local_ckd9__v1
   STA   __local_ckd9__r
   LDA   __local_ckd9__6
   STA   __local_ckd9__r+1
   LDA   #$FF
   CMP   __local_ckd9__v1
   LDA   #$7F
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   SBC   __local_ckd9__0
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$80
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   EOR   #$FF
   SEC
   ADC   #$A2
   CMP   #$A3
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__6
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__7
   TXA
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_ckd11__0
   LDA   __local_ckd11__v0
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_ckd11__v0
   STA   HARGS
   STX   HARGS+4
   LDA   __local_ckd11__0
   JSR   ckd11@run1
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd11__4
   LDA   HARGS+10
   STA   __local_ckd11__3
   LDA   HARGS+11
   STA   __local_ckd11__2
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_ckd11__1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__4
   INY
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__3
   INY
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__2
   INY
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__1
   INY
   STA   (__local_ckd11__6),Y
   INY
   STA   (__local_ckd11__6),Y
   INY
   STA   (__local_ckd11__6),Y
   INY
   STA   (__local_ckd11__6),Y
   LDA   __local_ckd11__2
   BMI   .or_true@6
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

ckd11@run1:
   SUBROUTINE

   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   RTS

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STX   __local_ckd__v1
   STY   __local_ckd__v4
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
   LDX   __local_ckd__v1
   LDA   __local_ckd__v0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v4
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __local_ckd__v1
   LDA   __local_ckd__v0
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
   STX   __local_check__v1
   TXA
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$FF
   EOR   __zpabi_check__v3_0
   TAY
   LDA   #$FF
   EOR   __zpabi_check__v3_1
   STA   __local_check__1
   LDA   #$01
   EOR   __zpabi_check__v3_2
   STA   __local_check__0
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .check@ssa_block@9
   LDA   __local_check__v0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__2
   LDA   #$00
   CMP   __zpabi_check__v3_2
   BNE   .cmp_true@16
   CMP   __zpabi_check__v3_1
   BNE   .cmp_true@16
   LDA   #$02
   CMP   __zpabi_check__v3_0
   BNE   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   EOR   __local_check__v0
   ORA   __local_check__2
   BNE   .if_end@20
.check@ssa_block@9:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@20:
   LDA   #$FF
   CLC
   SBC   __zpabi_check__v2_0
   LDA   #$FF
   SBC   __zpabi_check__v2_1
   LDA   #$FF
   SBC   __zpabi_check__v2_2
   LDA   #$7F
   SBC   __zpabi_check__v2_3
   LDA   #$00
   SBC   __zpabi_check__v2_4
   LDA   #$00
   SBC   __zpabi_check__v2_5
   LDA   #$00
   ROL
   EOR   __zpabi_check__v5_0
   STA   __local_check__9
   LDA   __zpabi_check__v5_1
   STA   __local_check__8
   LDA   __zpabi_check__v5_2
   STA   __local_check__7
   LDA   __zpabi_check__v5_7
   STA   __local_check__2
   LDA   __local_check__v0
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_check__1
   LDA   #$01
   SEC
   SBC   __local_check__v0
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   __local_check__v0
   LDA   #$00
   SBC   __local_check__1
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   LDA   __local_check__9
   SBC   #$00
   LDA   __local_check__8
   SBC   #$00
   LDA   __local_check__7
   SBC   #$00
   LDA   __zpabi_check__v5_3
   SBC   #$00
   LDA   __zpabi_check__v5_4
   SBC   #$00
   LDA   __zpabi_check__v5_5
   SBC   #$00
   LDA   __zpabi_check__v5_6
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@21:
   TXA
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__14
   TXA
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_check__13
   STA   __local_check__12
   TAY
   PHA
   STA   __local_check__v0
   STA   __local_check__9
   STA   __local_check__8
   LDA   #$FF
   ORA   __local_check__v1
   STA   __local_check__7
   LDA   #$7F
   ORA   __local_check__13
   CPX   __local_check__7
   EOR   #$FF
   ADC   __local_check__13
   LDA   __local_check__12
   SBC   __local_check__12
   TYA
   SBC   __local_check__12
   PLA
   SBC   __local_check__12
   LDA   __local_check__v0
   SBC   __local_check__12
   LDA   __local_check__9
   SBC   __local_check__12
   LDA   __local_check__8
   SBC   __local_check__12
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   ASL
   LDA   #$00
   ROL
   LDY   #$00
   BNE   .jcmp_skip@29
   CMP   #$01
   BEQ   .if_end@22
.jcmp_skip@29:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   LDA   __local_check__14
   BMI   .sx_neg@30
   TYA
   JMP   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   PHA
   STX   HARGS
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   LDA   __local_check__14
   STA   HARGS+1
   PLA
   AND   #$03
   STA   HARGS+5
   LDA   __zpabi_check__v2_0
   STA   HARGS+8
   LDA   __zpabi_check__v2_1
   STA   HARGS+9
   LDA   __zpabi_check__v2_2
   STA   HARGS+10
   LDA   __zpabi_check__v2_3
   STA   HARGS+11
   LDA   __zpabi_check__v2_4
   STA   HARGS+12
   LDA   __zpabi_check__v2_5
   STA   HARGS+13
   TYA
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDX   #$04
.check@reroll@0:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   HARGS+21
   AND   #$03
   JSR   ckd11@run1
   LDA   __zpabi_check__v5_0
   STA   HARGS+8
   LDA   __zpabi_check__v5_1
   STA   HARGS+9
   LDA   __zpabi_check__v5_2
   STA   HARGS+10
   LDA   __zpabi_check__v5_3
   STA   HARGS+11
   LDA   __zpabi_check__v5_4
   STA   HARGS+12
   LDA   __zpabi_check__v5_5
   STA   HARGS+13
   LDA   __zpabi_check__v5_6
   STA   HARGS+14
   LDA   __zpabi_check__v5_7
   STA   HARGS+15
   JSR   sdivmod64
   LDA   HARGS+24
   ORA   HARGS+25
   ORA   HARGS+26
   ORA   HARGS+27
   ORA   HARGS+28
   ORA   HARGS+29
   ORA   HARGS+30
   ORA   HARGS+31
   BNE   .check@ssa_block@14
   JSR   check@run0
   BEQ   .if_end@25
.check@ssa_block@14:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   JSR   check@run0
   BEQ   .if_end@31
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@31:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   ORA   __zpabi_check__v2_4
   ORA   __zpabi_check__v2_5
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v3_0
   LDA   #$0C
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v2_4
   STA   __zpabi_check__v2_5
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   STA   __zpabi_check__v5_4
   STA   __zpabi_check__v5_5
   STA   __zpabi_check__v5_6
   STA   __zpabi_check__v5_7
   TAX
   LDY   #$FF
   LDA   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   LDA   #$0C
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v2_4
   STA   __zpabi_ckd__v2_5
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   STA   __zpabi_ckd__v5_4
   STA   __zpabi_ckd__v5_5
   STA   __zpabi_ckd__v5_6
   STA   __zpabi_ckd__v5_7
   TAX
   LDY   #$FF
   LDA   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
