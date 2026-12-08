SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_ckd__v5_0	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_ckd__v5_1	EQU	$83
__zpabi_check__v3_2	EQU	$84
__zpabi_ckd__v5_2	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_ckd__v5_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd10__v3_0	EQU	$86
__zpabi_ckd__v3_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd10__v3_1	EQU	$87
__zpabi_ckd__v3_1	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd10__v3_2	EQU	$88
__zpabi_ckd__v3_2	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd10__v3_3	EQU	$89
__zpabi_ckd__v3_3	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_ckd8__v4_0	EQU	$8A
__zpabi_ckd9__v4_0	EQU	$8A
__zpabi_ckd__v4_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_ckd8__v4_1	EQU	$8B
__zpabi_ckd9__v4_1	EQU	$8B
__zpabi_ckd__v4_1	EQU	$8B
__zpabi_check__v5_2	EQU	$8C
__zpabi_ckd8__v4_2	EQU	$8C
__zpabi_ckd9__v4_2	EQU	$8C
__zpabi_ckd__v4_2	EQU	$8C
__zpabi_check__v5_3	EQU	$8D
__zpabi_ckd8__v4_3	EQU	$8D
__zpabi_ckd9__v4_3	EQU	$8D
__zpabi_ckd__v4_3	EQU	$8D
__local_main__2	EQU	$90
__local_main__3	EQU	$91
__local_check__fail	EQU	$92
__local_ckd__fail_1	EQU	$92
__local_check__0	EQU	$93
__local_ckd__fail_0	EQU	$93
__local_check__1	EQU	$94
__local_ckd__0	EQU	$94
__local_check__3	EQU	$96
__local_ckd__v1	EQU	$96
__local_ckd__v0_1	EQU	$97
__local_check__v0_1	EQU	$98
__local_ckd__v0_0	EQU	$98
__local_check__v0_0	EQU	$99
__local_ckd11__v1	EQU	$99
__local_ckd10__v1	EQU	$9A
__local_ckd11__v0_1	EQU	$9A
__local_ckd8__1	EQU	$9A
__local_ckd9__1	EQU	$9A
__local_ckd11__v0_0	EQU	$9B
__local_ckd8__2	EQU	$9B
__local_ckd11__0	EQU	$9C
__local_ckd8__3	EQU	$9C
__local_ckd11__1	EQU	$9D
__local_ckd8__4	EQU	$9D
__local_ckd11__2	EQU	$9E
__local_ckd8__5	EQU	$9E
__local_ckd11__3	EQU	$9F
__local_ckd8__6	EQU	$9F
__local_ckd11__r	EQU	$A0
__local_ckd8__7	EQU	$A0
__local_ckd9__9	EQU	$A2
__local_ckd9__10	EQU	$A3
__local_ckd9__11	EQU	$A4
__local_ckd8__12	EQU	$A5
__local_ckd9__12	EQU	$A5
__local_ckd8__13	EQU	$A6
__local_ckd9__13	EQU	$A6
__local_ckd8__14	EQU	$A7
__local_ckd9__14	EQU	$A7
__local_ckd8__15	EQU	$A8
__local_ckd9__r	EQU	$A8
__local_ckd8__r	EQU	$AB

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__v1,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 locals=__local_ckd10__0,__local_ckd10__v1,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false param_regs=A,,,,
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v1 locals=__local_ckd11__v1,__local_ckd11__v0_1,__local_ckd11__v0_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false param_regs=A,X,Y
; def ckd8 params=__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17,__local_ckd8__r,__local_ckd8__19,__local_ckd8__20,__local_ckd8__21,__local_ckd8__22,__local_ckd8__23,__local_ckd8__24,__local_ckd8__25 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__r,__local_ckd9__16 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 live=ckd:ckd8 forward=ckd>ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run1 section=.text local=true zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   __zpabi_ckd8__v4_3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__15
   STA   __local_ckd8__14
   STA   __local_ckd8__13
   STA   __local_ckd8__12
   LSR
   LDA   __local_ckd8__13
   ROR
   TAY
   LDA   __local_ckd8__14
   ROR
   TAX
   LDA   __local_ckd8__15
   ROR
   PHA
   LDA   __zpabi_ckd8__v4_3
   ROR
   PHA
   LDA   __zpabi_ckd8__v4_2
   ROR
   PHA
   LDA   __zpabi_ckd8__v4_1
   ROR
   PHA
   LDA   __zpabi_ckd8__v4_0
   ROR
   PHA
   LDA   #$00
   ROR
   SEC
   SBC   __zpabi_ckd8__v4_0
   STA   __local_ckd8__7
   PLA
   SBC   __zpabi_ckd8__v4_1
   STA   __local_ckd8__6
   PLA
   SBC   __zpabi_ckd8__v4_2
   STA   __local_ckd8__5
   PLA
   SBC   __zpabi_ckd8__v4_3
   STA   __local_ckd8__4
   PLA
   SBC   __local_ckd8__15
   STA   __local_ckd8__3
   PLA
   SBC   __local_ckd8__14
   STA   __local_ckd8__2
   TXA
   SBC   __local_ckd8__13
   STA   __local_ckd8__1
   TYA
   SBC   __local_ckd8__12
   LDX   __local_ckd8__6
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__5
   STX   __local_ckd8__r+2
   LDX   __local_ckd8__4
   STX   __local_ckd8__r+3
   LDX   __local_ckd8__3
   STX   __local_ckd8__r+4
   LDX   __local_ckd8__2
   STX   __local_ckd8__r+5
   LDX   __local_ckd8__1
   STX   __local_ckd8__r+6
   STA   __local_ckd8__r+7
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+7
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   CMP   #$C0
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$80
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__7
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
   STA   __local_ckd9__13
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__14
   LDA   __zpabi_ckd9__v4_3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd9__12
   STA   __local_ckd9__11
   STA   __local_ckd9__10
   STA   __local_ckd9__1
   LDA   __zpabi_ckd9__v4_0
   LSR
   LDA   #$00
   ROR
   STA   __local_ckd9__9
   LDA   __local_ckd9__1
   ORA   __local_ckd9__10
   ORA   __local_ckd9__11
   ORA   __local_ckd9__12
   JSR   ckd9@run1
   BEQ   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@5:
   LDA   #$01
.cmp_end@4:
   CLC
   ADC   __zpabi_ckd9__v4_0
   STA   HARGS+8
   LDA   __zpabi_ckd9__v4_1
   ADC   #$00
   STA   HARGS+9
   LDA   __zpabi_ckd9__v4_2
   ADC   #$00
   STA   HARGS+10
   LDA   __zpabi_ckd9__v4_3
   ADC   #$00
   STA   HARGS+11
   LDA   __local_ckd9__12
   ADC   #$00
   STA   HARGS+12
   LDA   __local_ckd9__11
   ADC   #$00
   STA   HARGS+13
   LDA   __local_ckd9__10
   ADC   #$00
   STA   HARGS+14
   LDA   __local_ckd9__1
   ADC   #$00
   STA   HARGS+15
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STA   HARGS+6
   LDA   __local_ckd9__9
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd9__1
   ORA   __local_ckd9__10
   ORA   __local_ckd9__11
   ORA   __local_ckd9__12
   JSR   ckd9@run1
   BEQ   .cmp_end@6
   LDA   #$01
.cmp_end@6:
   STA   __local_ckd9__1
   LDA   HARGS+23
   CMP   #$80
   BNE   .cmp_true@7
   LDA   HARGS+22
   BNE   .cmp_true@7
   LDA   HARGS+21
   BNE   .cmp_true@7
   LDA   HARGS+20
   BNE   .cmp_true@7
   LDA   HARGS+19
   BNE   .cmp_true@7
   LDA   HARGS+18
   BNE   .cmp_true@7
   LDA   HARGS+17
   BNE   .cmp_true@7
   LDA   HARGS+16
   BEQ   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
   AND   __local_ckd9__1
   STA   __local_ckd9__1
   LDA   #$00
   EOR   #$FF
   SEC
   SBC   #$FF
   LDY   #$00
   STA   (__local_ckd9__13),Y
   LDA   #$00
   CLC
   JSR   ckd9@run0
   JSR   ckd9@run0
   JSR   ckd9@run0
   SBC   #$00
   LDA   __local_ckd9__9
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd9__1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run1:
   SUBROUTINE

   ORA   __zpabi_ckd9__v4_3
   ORA   __zpabi_ckd9__v4_2
   ORA   __zpabi_ckd9__v4_1
   ORA   __zpabi_ckd9__v4_0
   RTS

ckd9@run0:
   SUBROUTINE

   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   RTS

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v1
   LDA   __zpabi_ckd10__v3_0
   CMP   #$0F
   LDA   __zpabi_ckd10__v3_1
   SBC   #$00
   LDA   __zpabi_ckd10__v3_2
   SBC   #$00
   LDA   __zpabi_ckd10__v3_3
   SBC   #$00
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0D
   SEC
   SBC   __local_ckd10__v1
   BCC   .or_true@4
   CMP   #$07
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v0_0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   TYA
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STY   HARGS
   LDA   __local_ckd11__v0_0
   STA   HARGS+4
   STX   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd11__1
   LDA   HARGS+9
   STA   __local_ckd11__0
   LDA   HARGS+10
   STA   __local_ckd11__v0_0
   LDA   HARGS+11
   STA   __local_ckd11__v1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__0
   INY
   STA   (__local_ckd11__2),Y
   CMP   #$80
   LDA   __local_ckd11__v0_0
   SBC   #$FF
   LDA   __local_ckd11__v1
   SBC   #$FF
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__v0_1
   LDA   #$FF
   CMP   __local_ckd11__1
   LDA   #$7F
   SBC   __local_ckd11__0
   LDA   #$00
   SBC   __local_ckd11__v0_0
   LDA   #$00
   SBC   __local_ckd11__v1
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__v0_1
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

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
   STY   __local_ckd__v1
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
   LDA   __local_ckd__v1
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v0_0
   LDX   __local_ckd__v0_1
   LDY   __local_ckd__v1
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
   EOR   #$FF
   CLC
   ADC   __zpabi_check__v2_0
   LDA   __zpabi_check__v2_1
   SBC   __local_check__v0_1
   LDA   #$00
   ROL
   STA   __local_check__3
   LDA   __zpabi_check__v3_0
   EOR   #$7F
   CMP   #$45
   LDA   __zpabi_check__v3_1
   SBC   #$00
   LDA   __zpabi_check__v3_2
   SBC   #$00
   LDA   __zpabi_check__v3_3
   SBC   #$00
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   ASL
   LDA   #$00
   ROL
   CMP   __local_check__3
   LDA   #$00
   ROL
   EOR   #$01
   LDX   #$00
   CMP   #$01
   BEQ   .if_end@12
.check@ssa_block@1:
   LDX   #$01
.if_end@12:
   STX   __local_check__fail
   LDX   #$00
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@13
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@13:
   CPY   #$06
   BEQ   .if_end@14
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@14:
   LDA   __zpabi_check__v5_3
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_2
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .if_end@15
.jcmp_skip@16:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@15:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@20
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@20:
   TYA
   BMI   .sx_neg@17
   TXA
   JMP   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__1
   TXA
   CMP   __zpabi_check__v2_1
   BNE   .cmp_end@20
   LDA   #$02
   CMP   __zpabi_check__v2_0
   BEQ   .cmp_true@19
   TXA
   JMP   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   __local_check__0
   LDA   __local_check__1
   BNE   .cmp_true@22
   CPY   __local_check__0
   BNE   .cmp_true@22
   TXA
   JMP   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   STA   __local_check__0
   LDA   __zpabi_check__v2_1
   BNE   .if_end@21
   LDA   __zpabi_check__v2_0
   CMP   __local_check__0
   BNE   .if_end@21
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@21:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$72
   STA   __zpabi_check__v2_0
   LDA   #$07
   STA   __zpabi_check__v2_1
   LDA   #$01
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5_0
   LDA   #$80
   STA   __zpabi_check__v4_3
   LDA   #$00
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   TAX
   LDY   #$06
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$72
   STA   __zpabi_ckd__v2_0
   LDA   #$07
   STA   __zpabi_ckd__v2_1
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5_0
   LDA   #$80
   STA   __zpabi_ckd__v4_3
   LDA   #$00
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   TAX
   LDY   #$06
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
