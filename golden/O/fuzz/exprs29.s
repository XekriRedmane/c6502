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
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v1_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v1_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd__v1_2	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd__v1_3	EQU	$87
__zpabi_check__v2_0	EQU	$88
__zpabi_ckd__v2_0	EQU	$88
__zpabi_check__v2_1	EQU	$89
__zpabi_ckd__v2_1	EQU	$89
__zpabi_check__v4_0	EQU	$8A
__zpabi_ckd__v5	EQU	$8A
__zpabi_check__v4_1	EQU	$8B
__zpabi_ckd11__v4_0	EQU	$8B
__zpabi_ckd8__v4_0	EQU	$8B
__zpabi_ckd9__v4_0	EQU	$8B
__zpabi_ckd__v4_0	EQU	$8B
__zpabi_check__v4_2	EQU	$8C
__zpabi_ckd11__v4_1	EQU	$8C
__zpabi_ckd8__v4_1	EQU	$8C
__zpabi_ckd9__v4_1	EQU	$8C
__zpabi_ckd__v4_1	EQU	$8C
__zpabi_check__v4_3	EQU	$8D
__zpabi_ckd11__v4_2	EQU	$8D
__zpabi_ckd8__v4_2	EQU	$8D
__zpabi_ckd9__v4_2	EQU	$8D
__zpabi_ckd__v4_2	EQU	$8D
__zpabi_check__v5	EQU	$8E
__zpabi_ckd11__v4_3	EQU	$8E
__zpabi_ckd8__v4_3	EQU	$8E
__zpabi_ckd9__v4_3	EQU	$8E
__zpabi_ckd__v4_3	EQU	$8E
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_check__fail_1	EQU	$93
__local_ckd__fail_1	EQU	$93
__local_check__fail_0	EQU	$94
__local_ckd__fail_0	EQU	$94
__local_ckd__0	EQU	$95
__local_check__1	EQU	$96
__local_check__2	EQU	$97
__local_ckd11__0	EQU	$97
__local_ckd9__v5	EQU	$97
__local_check__3	EQU	$98
__local_ckd10__1	EQU	$98
__local_ckd11__1	EQU	$98
__local_ckd8__0	EQU	$98
__local_ckd9__0	EQU	$98
__local_check__4	EQU	$99
__local_ckd11__2	EQU	$99
__local_ckd9__1	EQU	$99
__local_check__v3	EQU	$9A
__local_ckd9__3	EQU	$9B
__local_ckd9__4	EQU	$9C
__local_ckd11__6	EQU	$9D
__local_ckd9__r	EQU	$9D
__local_ckd11__7	EQU	$9E
__local_ckd10__9	EQU	$A0
__local_ckd10__10	EQU	$A1
__local_ckd11__r	EQU	$A1
__local_ckd10__11	EQU	$A2
__local_ckd10__12	EQU	$A3
__local_ckd10__13	EQU	$A4
__local_ckd10__14	EQU	$A5
__local_ckd10__15	EQU	$A6
__local_ckd10__16	EQU	$A7
__local_ckd10__17	EQU	$A8
__local_ckd10__18	EQU	$A9
__local_ckd10__19	EQU	$AA
__local_ckd10__20	EQU	$AB
__local_ckd10__21	EQU	$AC
__local_ckd10__22	EQU	$AD
__local_ckd10__23	EQU	$AE
__local_ckd10__24	EQU	$AF
__local_ckd10__25	EQU	$B0
__local_ckd10__26	EQU	$B1
__local_ckd10__27	EQU	$B2
__local_ckd10__v5	EQU	$B3
__local_ckd10__r	EQU	$B4

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v3 indirect=false in_cycle=false param_regs=,,,,,,,,,,Y,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,,Y,,,,,
; def ckd10 params=__zpabi_ckd10__v5 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18,__local_ckd10__19,__local_ckd10__20,__local_ckd10__21,__local_ckd10__22,__local_ckd10__23,__local_ckd10__24,__local_ckd10__25,__local_ckd10__26,__local_ckd10__27,__local_ckd10__v5,__local_ckd10__r,__local_ckd10__29,__local_ckd10__30 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v3,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__v3,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r indirect=false in_cycle=false param_regs=A,,,,
; def ckd9 params=__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3,__zpabi_ckd9__v5 locals=__local_ckd9__v5,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run2 section=.text local=true zero=false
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

   JSR   ckd8@run2
   CLC
   ADC   #$13
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v4_0
   CMP   #$02
   LDA   __zpabi_ckd8__v4_1
   SBC   #$00
   LDA   __zpabi_ckd8__v4_2
   SBC   #$00
   LDA   __zpabi_ckd8__v4_3
   SBC   #$00
   LDA   #$04
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __local_ckd8__0
   BCC   .or_true@0
   CMP   #$0E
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

ckd8@run2:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__3
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__4
   TYA
   SEC
   SBC   #$0C
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run2
   CLC
   ADC   #$0B
   STA   __local_ckd9__v5
   LDA   __zpabi_ckd9__v4_1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_ckd9__v4_0
   STA   HARGS
   LDA   __zpabi_ckd9__v4_1
   STA   HARGS+1
   LDA   __local_ckd9__v5
   STA   HARGS+4
   LDA   #$00
   JSR   ckd9@run1
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd9__1
   LDA   HARGS+10
   STA   __local_ckd9__0
   LDA   HARGS+11
   STA   __local_ckd9__v5
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__v5
   INY
   STA   (__local_ckd9__3),Y
   ORA   #$00
   BMI   .or_true@2
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   ORA   __local_ckd9__r+2
   ORA   __local_ckd9__r+3
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run1:
   SUBROUTINE

   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   RTS

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v5
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__26
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__27
   LDA   __local_ckd10__v5
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd10__25
   LDA   __local_ckd10__v5
   ASL
   STA   __local_ckd10__17
   LDA   __local_ckd10__25
   ROL
   STA   __local_ckd10__18
   LDA   #$00
   STA   __local_ckd10__19
   ROL   __local_ckd10__19
   STA   __local_ckd10__20
   ROL   __local_ckd10__20
   STA   __local_ckd10__21
   ROL   __local_ckd10__21
   STA   __local_ckd10__22
   ROL   __local_ckd10__22
   STA   __local_ckd10__23
   ROL   __local_ckd10__23
   ROL
   STA   __local_ckd10__24
   LDA   __local_ckd10__17
   ASL
   ASL
   ASL
   ASL
   ASL
   ASL
   TAY
   LDA   #$00
   SEC
   SBC   __local_ckd10__17
   STA   __local_ckd10__16
   LDA   #$00
   SBC   __local_ckd10__18
   STA   __local_ckd10__15
   LDA   #$00
   SBC   __local_ckd10__19
   STA   __local_ckd10__14
   LDA   #$00
   SBC   __local_ckd10__20
   STA   __local_ckd10__13
   LDA   #$00
   SBC   __local_ckd10__21
   STA   __local_ckd10__12
   LDA   #$00
   SBC   __local_ckd10__22
   STA   __local_ckd10__11
   LDA   #$00
   SBC   __local_ckd10__23
   STA   __local_ckd10__10
   TYA
   SBC   __local_ckd10__24
   STA   __local_ckd10__9
   LDA   __local_ckd10__25
   ORA   __local_ckd10__v5
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@6:
   LDA   #$01
.cmp_end@5:
   CLC
   ADC   __local_ckd10__v5
   STA   HARGS+8
   LDA   __local_ckd10__25
   ADC   #$00
   STA   HARGS+9
   JSR   ckd10@run0
   STA   HARGS+10
   JSR   ckd10@run0
   STA   HARGS+11
   JSR   ckd10@run0
   STA   HARGS+12
   JSR   ckd10@run0
   STA   HARGS+13
   JSR   ckd10@run0
   STA   HARGS+14
   JSR   ckd10@run0
   STA   HARGS+15
   LDA   __local_ckd10__16
   STA   HARGS
   LDA   __local_ckd10__15
   STA   HARGS+1
   LDA   __local_ckd10__14
   STA   HARGS+2
   LDA   __local_ckd10__13
   STA   HARGS+3
   LDA   __local_ckd10__12
   STA   HARGS+4
   LDA   __local_ckd10__11
   STA   HARGS+5
   LDA   __local_ckd10__10
   STA   HARGS+6
   LDA   __local_ckd10__9
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd10__25
   ORA   __local_ckd10__v5
   BEQ   .cmp_end@7
   LDA   #$01
.cmp_end@7:
   STA   __local_ckd10__1
   LDA   HARGS+23
   CMP   #$7F
   BNE   .cmp_true@8
   LDA   HARGS+22
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+21
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+20
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+19
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+18
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+17
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+16
   CMP   #$FE
   BNE   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__16
   LDY   #$00
   STA   (__local_ckd10__26),Y
   LDA   __local_ckd10__15
   INY
   STA   (__local_ckd10__26),Y
   LDA   __local_ckd10__16
   CLC
   SBC   #$FF
   LDA   __local_ckd10__15
   SBC   #$7F
   LDA   __local_ckd10__14
   SBC   #$00
   LDA   __local_ckd10__13
   SBC   #$00
   LDA   __local_ckd10__12
   SBC   #$00
   LDA   __local_ckd10__11
   SBC   #$00
   LDA   __local_ckd10__10
   SBC   #$00
   LDA   __local_ckd10__9
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v4_0
   CMP   #$0F
   LDA   __zpabi_ckd11__v4_1
   SBC   #$00
   LDA   __zpabi_ckd11__v4_2
   SBC   #$00
   LDA   __zpabi_ckd11__v4_3
   SBC   #$00
   LDA   #$05
   ADC   #$00
   CLC
   ADC   __zpabi_ckd11__v4_0
   STA   __local_ckd11__7
   LDA   #$00
   ADC   __zpabi_ckd11__v4_1
   STA   __local_ckd11__6
   LDA   #$00
   ADC   __zpabi_ckd11__v4_2
   TAY
   LDA   #$00
   ADC   __zpabi_ckd11__v4_3
   TAX
   JSR   ckd10@run0
   PHA
   JSR   ckd10@run0
   STA   __local_ckd11__2
   JSR   ckd10@run0
   STA   __local_ckd11__1
   JSR   ckd10@run0
   STA   __local_ckd11__0
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__7
   CLC
   SBC   #$FF
   LDA   __local_ckd11__6
   SBC   #$7F
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$06
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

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
   LDY   __zpabi_ckd__v5
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __zpabi_ckd__v5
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

   STY   __local_check__v3
   LDA   __zpabi_check__v0_3
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v0_2
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v0_1
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v0_0
   CMP   #$01
   BNE   .jcmp_skip@11
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@11:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   LDY   #$FF
   STY   HARGS
   STY   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STY   HARGS+4
   LDA   #$00
   JSR   ckd9@run1
   JSR   udivmod32
   LDA   HARGS+12
   EOR   #$FF
   STA   __local_check__3
   LDA   HARGS+13
   EOR   #$FF
   STA   __local_check__2
   LDA   HARGS+14
   EOR   #$FF
   STA   __local_check__1
   LDA   HARGS+15
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@14
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@14
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@14
   LDA   __local_check__3
   CMP   #$FF
   BEQ   .if_end@13
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __local_check__v3
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   JSR   ckd9@run1
   LDA   __zpabi_check__v0_0
   STA   HARGS
   LDA   __zpabi_check__v0_1
   STA   HARGS+1
   LDA   __zpabi_check__v0_2
   STA   HARGS+2
   LDA   __zpabi_check__v0_3
   STA   HARGS+3
   LDA   __local_check__v3
   STA   HARGS+4
   JSR   sdivmod32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   HARGS+8
   CMP   #$FF
   BEQ   .if_end@15
.jcmp_skip@19:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __local_check__v3
   CMP   #$FF
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   __local_check__v3
.vthread@0:
   SEC
   SBC   __zpabi_check__v5
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   ASL
   LDA   #$00
   ROL
   AND   __local_check__v3
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   TAY
   TAX
   LDA   __zpabi_check__v2_0
   AND   __zpabi_check__v4_0
   STA   __local_check__v3
   LDA   __zpabi_check__v2_1
   AND   __zpabi_check__v4_1
   STA   __local_check__4
   TYA
   AND   __zpabi_check__v4_2
   STA   __local_check__3
   TXA
   AND   __zpabi_check__v4_3
   STA   __local_check__2
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   TAY
   TAX
   LDA   __zpabi_check__v2_0
   CMP   __zpabi_check__v1_0
   LDA   __zpabi_check__v2_1
   SBC   __zpabi_check__v1_1
   TYA
   SBC   __zpabi_check__v1_2
   TXA
   SBC   __zpabi_check__v1_3
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   JSR   ckd8@run2
   STA   HARGS+4
   LDA   __local_check__v3
   STA   HARGS
   LDA   __local_check__4
   STA   HARGS+1
   LDA   __local_check__3
   STA   HARGS+2
   LDA   __local_check__2
   STA   HARGS+3
   JSR   asl32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v1_0
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   LDA   #$96
   STA   __zpabi_check__v2_0
   LDA   #$64
   STA   __zpabi_check__v2_1
   LDA   #$80
   STA   __zpabi_check__v4_3
   STA   __zpabi_check__v5
   LDY   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v1_0
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   LDA   #$96
   STA   __zpabi_ckd__v2_0
   LDA   #$64
   STA   __zpabi_ckd__v2_1
   LDA   #$80
   STA   __zpabi_ckd__v4_3
   STA   __zpabi_ckd__v5
   LDY   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
