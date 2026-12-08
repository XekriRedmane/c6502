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
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v4	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd10__v2_0	EQU	$85
__zpabi_ckd__v2_0	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd10__v2_1	EQU	$86
__zpabi_ckd__v2_1	EQU	$86
__local_main__2	EQU	$89
__local_main__3	EQU	$8A
__local_check__fail_1	EQU	$8B
__local_ckd__fail_1	EQU	$8B
__local_check__fail_0	EQU	$8C
__local_ckd__fail_0	EQU	$8C
__local_check__0	EQU	$8D
__local_ckd__v3	EQU	$8D
__local_check__1	EQU	$8E
__local_check__2	EQU	$8F
__local_ckd__v0	EQU	$8F
__local_check__3	EQU	$90
__local_check__4	EQU	$91
__local_ckd10__0	EQU	$91
__local_ckd11__0	EQU	$91
__local_ckd9__0	EQU	$91
__local_ckd10__v0	EQU	$92
__local_ckd11__v5_1	EQU	$92
__local_ckd8__v3	EQU	$92
__local_ckd9__1	EQU	$92
__local_check__6	EQU	$93
__local_ckd10__1	EQU	$93
__local_ckd8__v2_1	EQU	$93
__local_ckd9__2	EQU	$93
__local_check__7	EQU	$94
__local_ckd10__2	EQU	$94
__local_ckd8__v2_0	EQU	$94
__local_ckd9__3	EQU	$94
__local_check__v3	EQU	$95
__local_ckd10__3	EQU	$95
__local_ckd8__1	EQU	$95
__local_ckd9__4	EQU	$95
__local_check__v0	EQU	$96
__local_ckd8__2	EQU	$96
__local_ckd9__5	EQU	$96
__local_ckd8__3	EQU	$97
__local_ckd9__6	EQU	$97
__local_ckd10__r	EQU	$98
__local_ckd8__4	EQU	$98
__local_ckd9__v3	EQU	$98
__local_ckd8__5	EQU	$99
__local_ckd9__7	EQU	$99
__local_ckd11__8	EQU	$9A
__local_ckd8__6	EQU	$9A
__local_ckd11__9	EQU	$9B
__local_ckd11__10	EQU	$9C
__local_ckd9__r	EQU	$9C
__local_ckd11__11	EQU	$9D
__local_ckd8__r	EQU	$9D
__local_ckd11__12	EQU	$9E
__local_ckd11__13	EQU	$9F
__local_ckd11__14	EQU	$A0
__local_ckd11__15	EQU	$A1
__local_ckd11__16	EQU	$A2
__local_ckd11__17	EQU	$A3
__local_ckd11__v5_0	EQU	$A4
__local_ckd11__r	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v3,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,Y,,, changes=__zpabi_check__v4
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v3,__local_ckd__0,__local_ckd__v0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1 locals=__local_ckd10__0,__local_ckd10__v0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7 indirect=false in_cycle=false param_regs=A,,
; def ckd11 params=__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__0,__local_ckd11__v5_1,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17,__local_ckd11__v5_0,__local_ckd11__r,__local_ckd11__19,__local_ckd11__20,__local_ckd11__21,__local_ckd11__22,__local_ckd11__23,__local_ckd11__24,__local_ckd11__25,__local_ckd11__26 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v2_0,__zpabi_ckd8__v2_1,__zpabi_ckd8__v3 locals=__local_ckd8__0,__local_ckd8__v3,__local_ckd8__v2_1,__local_ckd8__v2_0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X,Y
; def ckd9 params=__zpabi_ckd9__v3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__v3,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1 member=ckd10:__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run1 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v2_0
   STX   __local_ckd8__v2_1
   TYA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAX
   PHA
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   TYA
   SEC
   SBC   __local_ckd8__v2_0
   STA   __local_ckd8__v2_0
   TXA
   SBC   __local_ckd8__v2_1
   STA   __local_ckd8__v3
   PLA
   SBC   #$00
   STA   __local_ckd8__6
   LDA   __local_ckd8__5
   SBC   #$00
   STA   __local_ckd8__5
   LDA   __local_ckd8__4
   SBC   #$00
   STA   __local_ckd8__4
   LDA   __local_ckd8__3
   SBC   #$00
   STA   __local_ckd8__3
   LDA   __local_ckd8__2
   SBC   #$00
   STA   __local_ckd8__2
   LDA   __local_ckd8__1
   SBC   #$00
   STA   __local_ckd8__1
   LDA   __local_ckd8__v2_0
   STA   __local_ckd8__r
   JSR   ckd8@run0
   STA   __local_ckd8__v2_1
   JSR   ckd8@run0
   TAY
   LDA   #$FF
   CMP   __local_ckd8__v2_0
   LDA   #$00
   SBC   __local_ckd8__v3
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
   SBC   __local_ckd8__1
   LDA   #$00
   ROL
   STA   __local_ckd8__v3
   TYA
   ORA   __local_ckd8__v2_1
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__v3
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$47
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

   LDA   #$00
   SBC   #$00
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v3
   ORA   #$00
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __local_ckd9__v3
   CLC
   ADC   __local_ckd9__v3
   STA   __local_ckd9__7
   LDA   __local_ckd9__6
   ADC   __local_ckd9__6
   STA   __local_ckd9__v3
   LDA   __local_ckd9__5
   ADC   __local_ckd9__5
   STA   __local_ckd9__6
   LDA   __local_ckd9__4
   ADC   __local_ckd9__4
   STA   __local_ckd9__5
   LDA   __local_ckd9__3
   ADC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   __local_ckd9__2
   ADC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   __local_ckd9__1
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   __local_ckd9__0
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@8
   LDA   #$01
.ckd_novf@8:
   TAY
   LDA   __local_ckd9__v3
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
   LDA   __local_ckd9__7
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0
   ORA   #$00
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   TAY
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   LDA   __local_ckd10__v0
   CLC
   ADC   __zpabi_ckd10__v2_0
   STA   __local_ckd10__1
   TYA
   ADC   __zpabi_ckd10__v2_1
   STA   __local_ckd10__0
   BCC   .carry_inc@0
   INC   __local_ckd10__3
   BNE   .carry_inc@0
   INC   __local_ckd10__2
.carry_inc@0:
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__1
   STA   __local_ckd10__r
   LDA   __local_ckd10__2
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__v0
   LDA   #$FF
   CMP   __local_ckd10__1
   SBC   __local_ckd10__0
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__v0
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$06
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$3C
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v5_0
   STX   __local_ckd11__v5_1
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__16
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__17
   LDA   __local_ckd11__v5_0
   LSR
   LDA   #$00
   ROR
   STA   __local_ckd11__15
   LDA   #$00
   SEC
   SBC   __local_ckd11__v5_0
   STA   __local_ckd11__14
   LDA   #$00
   SBC   __local_ckd11__v5_1
   STA   __local_ckd11__13
   JSR   ckd8@run0
   STA   __local_ckd11__12
   JSR   ckd8@run0
   STA   __local_ckd11__11
   JSR   ckd8@run0
   STA   __local_ckd11__10
   JSR   ckd8@run0
   STA   __local_ckd11__9
   JSR   ckd8@run0
   STA   __local_ckd11__8
   BCS   .carry_inc@1
   DEC   __local_ckd11__15
.carry_inc@1:
   TXA
   ORA   __local_ckd11__v5_0
   BEQ   .cmp_true@13
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@13:
   LDA   #$01
.cmp_end@12:
   CLC
   ADC   __local_ckd11__v5_0
   STA   HARGS+8
   TXA
   ADC   #$00
   STA   HARGS+9
   JSR   ckd11@run1
   STA   HARGS+10
   JSR   ckd11@run1
   STA   HARGS+11
   JSR   ckd11@run1
   STA   HARGS+12
   JSR   ckd11@run1
   STA   HARGS+13
   JSR   ckd11@run1
   STA   HARGS+14
   JSR   ckd11@run1
   STA   HARGS+15
   LDA   __local_ckd11__14
   STA   HARGS
   LDA   __local_ckd11__13
   STA   HARGS+1
   LDA   __local_ckd11__12
   STA   HARGS+2
   LDA   __local_ckd11__11
   STA   HARGS+3
   LDA   __local_ckd11__10
   STA   HARGS+4
   LDA   __local_ckd11__9
   STA   HARGS+5
   LDA   __local_ckd11__8
   STA   HARGS+6
   LDA   __local_ckd11__15
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd11__v5_1
   ORA   __local_ckd11__v5_0
   BEQ   .cmp_end@14
   LDA   #$01
.cmp_end@14:
   STA   __local_ckd11__v5_1
   LDA   HARGS+23
   CMP   #$7F
   BNE   .cmp_true@15
   LDA   HARGS+22
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+21
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+20
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+19
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+18
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+17
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   HARGS+16
   CMP   #$FF
   BNE   .cmp_true@15
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   AND   __local_ckd11__v5_1
   STA   __local_ckd11__0
   LDA   __local_ckd11__14
   LDY   #$00
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__13
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__12
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__11
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__10
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__9
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__8
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__15
   INY
   STA   (__local_ckd11__16),Y
   LDA   __local_ckd11__0
   BNE   .or_true@6
   LDA   __local_ckd11__r+7
   CMP   #$7F
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$FF
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run1:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v3
   LDA   __zpabi_ckd10__v2_0
   LDX   __zpabi_ckd10__v2_1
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
   LDA   __local_ckd__v3
   JSR   ckd9
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v0
   JSR   ckd10
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
   JSR   ckd11
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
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
   STY   __local_check__v3
   ORA   #$00
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__3
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __local_check__v0
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5_1
   SBC   __local_check__3
   CMP   #$FF
   BNE   .jcmp_skip@20
   LDA   __local_check__fail_0
   CMP   #$FE
   BNE   .jcmp_skip@20
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@13
.jcmp_skip@20:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@13:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v4
   BNE   .vthread@1
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.vthread@1:
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_check__2
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v4
   STA   HARGS+2
   LDA   __local_check__2
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   CMP   __zpabi_check__v4
   LDA   HARGS+7
   SBC   __local_check__2
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   TAY
   SEC
   LDA   #$00
   SBC   __local_check__v0
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__3
   STA   __local_check__0
   TYA
   CLC
   ADC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@24
   LDA   __local_check__1
   CMP   #$FD
   BEQ   .if_end@15
.jcmp_skip@24:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v4
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_check__7
   STA   __local_check__6
   ORA   #$80
   STA   __local_check__4
   LDA   __local_check__v3
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   __local_check__0
   LDA   __zpabi_check__v5_0
   CLC
   ADC   __local_check__v3
   STA   __local_check__3
   LDA   #$00
   ADC   __local_check__0
   STA   __local_check__2
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v4
   CLC
   ADC   __local_check__3
   STA   __local_check__3
   LDA   __local_check__7
   ADC   __local_check__2
   STA   __local_check__2
   LDA   __local_check__6
   ADC   __local_check__1
   STA   __local_check__1
   LDA   __local_check__4
   ADC   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@31
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@31
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@31
   LDA   __local_check__3
   CMP   #$80
   BEQ   .if_end@17
.jcmp_skip@31:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$FF
   CLC
   SBC   __zpabi_check__v2_0
   LDA   #$FF
   SBC   __zpabi_check__v2_1
   JSR   ckd8@run0
   JSR   ckd8@run0
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v0
   BEQ   .check@ssa_block@10
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BNE   .if_end@21
.check@ssa_block@10:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$0E
   STA   __zpabi_check__v1_0
   LDA   #$39
   STA   __zpabi_check__v2_0
   LDA   #$06
   STA   __zpabi_check__v2_1
   LDA   #$FF
   STA   __zpabi_check__v4
   LDA   #$01
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v5_1
   LDY   #$80
   LDA   #$03
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0E
   STA   __zpabi_ckd__v1_0
   LDA   #$39
   STA   __zpabi_ckd__v2_0
   LDA   #$06
   STA   __zpabi_ckd__v2_1
   LDA   #$FF
   STA   __zpabi_ckd__v4
   LDA   #$01
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v5_1
   LDY   #$80
   LDA   #$03
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
