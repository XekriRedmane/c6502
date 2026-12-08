SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v0	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd8__r	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd11__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd9__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd11__r	EQU	$92
__local_ckd9__10	EQU	$92
__local_ckd10__11	EQU	$93
__local_ckd9__11	EQU	$93
__local_ckd10__12	EQU	$94
__local_ckd9__12	EQU	$94
__local_ckd10__13	EQU	$95
__local_ckd9__13	EQU	$95
__local_ckd10__14	EQU	$96
__local_ckd9__14	EQU	$96
__local_ckd10__15	EQU	$97
__local_ckd9__15	EQU	$97
__local_ckd10__16	EQU	$98
__local_ckd9__16	EQU	$98
__local_ckd10__17	EQU	$99
__local_ckd10__18	EQU	$9A
__local_ckd10__19	EQU	$9B
__local_ckd9__r	EQU	$9B
__local_ckd10__20	EQU	$9C
__local_ckd10__21	EQU	$9D
__local_ckd10__22	EQU	$9E
__local_ckd10__23	EQU	$9F
__local_ckd10__24	EQU	$A0
__local_ckd10__25	EQU	$A1
__local_ckd10__26	EQU	$A2
__local_ckd10__r	EQU	$A3

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18,__local_ckd10__19,__local_ckd10__20,__local_ckd10__21,__local_ckd10__22,__local_ckd10__23,__local_ckd10__24,__local_ckd10__25,__local_ckd10__26,__local_ckd10__r,__local_ckd10__28,__local_ckd10__29,__local_ckd10__30,__local_ckd10__31,__local_ckd10__32,__local_ckd10__33,__local_ckd10__34,__local_ckd10__35 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18,__local_ckd9__r,__local_ckd9__20 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v1 section=.bss local=false zero=true
; item v2 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=1 at=auto def=true init=$0A weight=5
; zp v0 size=1 at=auto def=true init=$80 weight=3
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v3
   SEC
   SBC   #$11
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   JSR   ckd8@run0
   CLC
   ADC   #$02
   SEC
   SBC   v0
   STA   __local_ckd8__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__1
   JSR   ckd8@run0
   LDX   __local_ckd8__1
   STX   __local_ckd8__r+1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__2
   CMP   #$82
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
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDA   v2+3
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__8
   STA   __local_ckd9__16
   STA   __local_ckd9__15
   STA   __local_ckd9__14
   LDA   v1+1
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__13
   LDA   v1+1
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   TAX
   PHA
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   v1
   SEC
   SBC   v2
   STA   __local_ckd9__12
   LDA   v1+1
   SBC   v2+1
   STA   __local_ckd9__11
   TYA
   SBC   v2+2
   STA   __local_ckd9__10
   TXA
   SBC   v2+3
   STA   __local_ckd9__9
   PLA
   SBC   __local_ckd9__8
   STA   __local_ckd9__8
   LDA   __local_ckd9__2
   SBC   __local_ckd9__16
   STA   __local_ckd9__7
   LDA   __local_ckd9__1
   SBC   __local_ckd9__15
   STA   __local_ckd9__6
   LDA   __local_ckd9__0
   SBC   __local_ckd9__14
   STA   __local_ckd9__5
   LDA   __local_ckd9__12
   STA   __local_ckd9__r
   LDA   __local_ckd9__11
   STA   __local_ckd9__r+1
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__4
   TYA
   SEC
   SBC   __local_ckd9__13
   STA   __local_ckd9__3
   BCS   .carry_inc@0
   DEC   __local_ckd9__4
.carry_inc@0:
   LDA   #$FF
   CMP   __local_ckd9__12
   LDA   #$7F
   SBC   __local_ckd9__11
   LDA   #$00
   SBC   __local_ckd9__10
   LDA   #$00
   SBC   __local_ckd9__9
   LDA   #$00
   SBC   __local_ckd9__8
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   __local_ckd9__4
   ORA   __local_ckd9__3
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@6:
   LDA   #$01
.cmp_end@5:
   AND   __local_ckd9__1
   STA   __local_ckd9__2
   SEC
   LDA   __local_ckd9__11
   SBC   #$80
   LDA   __local_ckd9__10
   SBC   #$FF
   LDA   __local_ckd9__9
   SBC   #$FF
   LDA   __local_ckd9__8
   SBC   #$FF
   LDA   __local_ckd9__7
   SBC   #$FF
   LDA   __local_ckd9__6
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   JSR   ckd8@run0
   STA   __local_ckd9__1
   LDA   __local_ckd9__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd9__1
   STA   __local_ckd9__1
   LDA   __local_ckd9__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd9__3
   CMP   #$FF
   BEQ   .cmp_true@8
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   AND   __local_ckd9__1
   ORA   __local_ckd9__2
   BEQ   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$F7
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__25
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__26
   LDA   v3
   STA   __local_ckd10__8
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_ckd10__7
   STA   __local_ckd10__6
   STA   __local_ckd10__5
   STA   __local_ckd10__4
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   LDA   v3
   STA   __local_ckd10__24
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_ckd10__23
   STA   __local_ckd10__22
   STA   __local_ckd10__21
   STA   __local_ckd10__20
   STA   __local_ckd10__19
   STA   __local_ckd10__18
   STA   __local_ckd10__17
   LDA   __local_ckd10__8
   STA   HARGS
   STA   HARGS+8
   LDA   __local_ckd10__7
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd10__23
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__16
   LDA   HARGS+17
   STA   __local_ckd10__15
   LDA   HARGS+18
   STA   __local_ckd10__14
   LDA   HARGS+19
   STA   __local_ckd10__13
   LDA   HARGS+20
   STA   __local_ckd10__12
   LDA   HARGS+21
   STA   __local_ckd10__11
   LDA   HARGS+22
   STA   __local_ckd10__10
   LDA   HARGS+23
   STA   __local_ckd10__9
   LDA   v3
   BEQ   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@15
.cmp_true@16:
   LDA   #$01
.cmp_end@15:
   CLC
   ADC   __local_ckd10__8
   STA   HARGS+8
   LDA   __local_ckd10__7
   ADC   #$00
   STA   HARGS+9
   LDA   __local_ckd10__6
   ADC   #$00
   STA   HARGS+10
   LDA   __local_ckd10__5
   ADC   #$00
   STA   HARGS+11
   LDA   __local_ckd10__4
   ADC   #$00
   STA   HARGS+12
   LDA   __local_ckd10__3
   ADC   #$00
   STA   HARGS+13
   LDA   __local_ckd10__2
   ADC   #$00
   STA   HARGS+14
   LDA   __local_ckd10__1
   ADC   #$00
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
   LDA   v3
   BEQ   .cmp_end@17
   LDA   #$01
.cmp_end@17:
   STA   __local_ckd10__1
   LDA   HARGS+23
   CMP   __local_ckd10__17
   BNE   .cmp_true@18
   LDA   HARGS+22
   CMP   __local_ckd10__18
   BNE   .cmp_true@18
   LDA   HARGS+21
   CMP   __local_ckd10__19
   BNE   .cmp_true@18
   LDA   HARGS+20
   CMP   __local_ckd10__20
   BNE   .cmp_true@18
   LDA   HARGS+19
   CMP   __local_ckd10__21
   BNE   .cmp_true@18
   LDA   HARGS+18
   CMP   __local_ckd10__22
   BNE   .cmp_true@18
   LDA   HARGS+17
   CMP   __local_ckd10__23
   BNE   .cmp_true@18
   LDA   HARGS+16
   CMP   __local_ckd10__24
   BNE   .cmp_true@18
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__16
   LDY   #$00
   STA   (__local_ckd10__25),Y
   CLC
   SBC   #$7F
   LDA   __local_ckd10__15
   SBC   #$00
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
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$64
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v3
   SEC
   SBC   #$0E
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   ASL
   JSR   ckd8@run0
   CLC
   ADC   #$04
   STA   __local_ckd11__2
   LDA   v3
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_ckd11__0
   LDA   __local_ckd11__2
   SEC
   SBC   v3
   STA   __local_ckd11__7
   LDA   #$00
   SBC   __local_ckd11__0
   STA   __local_ckd11__6
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_ckd11__r+7
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+7
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$FA
   BNE   .or_true@6
   LDA   #$00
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
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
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

   LDA   #$98
   AND   v4
   STA   __local_check__r_2
   LDA   #$C8
   AND   v4+1
   STA   __local_check__r_3
   LDA   v4+2
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   TAY
   LDA   __local_check__r_2
   AND   v2
   TAX
   LDA   __local_check__r_3
   AND   v2+1
   STA   __local_check__r_3
   LDA   v4+2
   AND   v2+2
   STA   __local_check__fail_0
   TYA
   AND   v2+3
   STA   __local_check__fail_1
   TXA
   ORA   __local_check__r_3
   ORA   __local_check__fail_0
   ORA   __local_check__fail_1
   BNE   .check@ssa_block@3
   LDA   v4
   ORA   v4+1
   ORA   v4+2
   BNE   .check@ssa_block@3
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   v4+2
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   TAY
   LDA   v4
   ORA   v2
   STA   __local_check__1
   LDA   v4+1
   ORA   v2+1
   STA   __local_check__0
   LDA   v4+2
   ORA   v2+2
   STA   __local_check__r_0
   TYA
   ORA   v2+3
   STA   __local_check__r_1
   LDA   v0
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__r_3
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_check__1
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __local_check__r_0
   STA   HARGS+2
   LDA   __local_check__r_1
   STA   HARGS+3
   LDA   v0
   STA   HARGS+4
   LDA   __local_check__r_3
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+8
   EOR   v2
   STA   __local_check__r_0
   LDA   HARGS+9
   EOR   v2+1
   STA   __local_check__r_1
   LDA   HARGS+10
   EOR   v2+2
   STA   __local_check__r_2
   LDA   HARGS+11
   EOR   v2+3
   BNE   .jcmp_skip@34
   LDA   __local_check__r_2
   BNE   .jcmp_skip@34
   LDA   __local_check__r_1
   BNE   .jcmp_skip@34
   LDA   __local_check__r_0
   CMP   #$09
   BEQ   .if_end@16
.jcmp_skip@34:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   v0
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS
   STA   HARGS+1
   LDA   v0
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+5
   BNE   .jcmp_skip@37
   LDA   HARGS+4
   CMP   #$80
   BEQ   .if_end@17
.jcmp_skip@37:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   ORA   v1+1
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v2+3
   BNE   .jcmp_skip@38
   LDA   v2+2
   BNE   .jcmp_skip@38
   LDA   v2+1
   BNE   .jcmp_skip@38
   LDA   v2
   CMP   #$09
   BEQ   .if_end@21
.jcmp_skip@38:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v1:
   DS.B  2

v2:
   DC.L  $00000009

v4:
   DS.B  3

v5:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$80
   STA   v0
   LDA   #$0A
   STA   v3
   RTS
