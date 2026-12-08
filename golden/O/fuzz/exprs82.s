SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v1_2	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd__v1_3	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd__v2_0	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd__v2_1	EQU	$85
__zpabi_check__v4	EQU	$86
__zpabi_ckd__v4	EQU	$86
__zpabi_check__v5_0	EQU	$87
__zpabi_ckd10__v5_0	EQU	$87
__zpabi_ckd__v5_0	EQU	$87
__zpabi_check__v5_1	EQU	$88
__zpabi_ckd10__v5_1	EQU	$88
__zpabi_ckd__v5_1	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__0	EQU	$8F
__local_check__1	EQU	$90
__local_check__2	EQU	$91
__local_ckd8__v2_1	EQU	$91
__local_check__3	EQU	$92
__local_ckd10__v4	EQU	$92
__local_ckd8__v3	EQU	$92
__local_ckd9__0	EQU	$92
__local_check__4	EQU	$93
__local_ckd8__v2_0	EQU	$93
__local_check__5	EQU	$94
__local_check__6	EQU	$95
__local_ckd10__3	EQU	$95
__local_check__7	EQU	$96
__local_ckd8__r	EQU	$96
__local_check__8	EQU	$97
__local_check__9	EQU	$98
__local_ckd10__r	EQU	$98
__local_check__10	EQU	$99
__local_check__v3	EQU	$9A
__local_check__v0_1	EQU	$9B
__local_check__v0_0	EQU	$9C

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v4,__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 locals=__local_ckd10__0,__local_ckd10__v4,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false param_regs=A,,
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v2_0,__zpabi_ckd8__v2_1,__zpabi_ckd8__v3 locals=__local_ckd8__v2_1,__local_ckd8__v3,__local_ckd8__v2_0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3 indirect=false in_cycle=false param_regs=A,X,Y
; def ckd9 params=__zpabi_ckd9__v4 locals=__local_ckd9__v4,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd10:__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   CMP   #$13
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$07
   STA   __local_ckd8__v2_1
   TYA
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAX
   TYA
   CLC
   ADC   __local_ckd8__v2_1
   STA   __local_ckd8__v3
   TXA
   ADC   #$00
   STA   __local_ckd8__v2_0
   LDA   #$00
   BVC   .ckd_novf@3
   LDA   #$01
.ckd_novf@3:
   TAY
   LDA   __local_ckd8__v2_0
   STA   __local_ckd8__r+1
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__v3
   CMP   #$08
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

   CLC
   ADC   #$E2
   STA   __local_ckd9__0
   LDA   #$45
   ADC   #$00
   CMP   #$45
   BNE   .or_true@2
   LDA   __local_ckd9__0
   CMP   #$E3
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v4
   LDA   __zpabi_ckd10__v5_0
   CMP   #$08
   LDA   __zpabi_ckd10__v5_1
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0E
   CLC
   ADC   __local_ckd10__v4
   STA   __local_ckd10__3
   LDA   #$00
   ADC   #$00
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   TYA
   STA   __local_ckd10__r+1
   TXA
   STA   __local_ckd10__r+2
   PLA
   BCS   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__3
   CMP   #$10
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$8B
   CMP   #$8B
   BNE   .or_true@6
   LDA   #$A4
   CMP   #$A4
   BNE   .or_true@6
   LDA   #$2A
   CMP   #$2A
   BNE   .or_true@6
   LDA   #$91
   CMP   #$91
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDA   __zpabi_ckd__v2_0
   LDX   __zpabi_ckd__v2_1
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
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
   LDA   __zpabi_ckd__v4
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
   LDA   #$00
   RTS

check:
   SUBROUTINE

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__3
   LDA   __zpabi_check__v5_0
   STA   __local_check__5
   LDA   __zpabi_check__v5_1
   STA   __local_check__6
   LDX   __zpabi_check__v2_0
   BEQ   .shift_done@7
.shift_loop@6:
   LDA   __local_check__6
   ASL
   ROR   __local_check__6
   ROR   __local_check__5
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@9
.shift_loop@8:
   LDA   __local_check__6
   ASL
   ROR   __local_check__6
   ROR   __local_check__5
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   __local_check__6
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   __local_check__3
   SEC
   SBC   __local_check__5
   STA   __local_check__4
   LDA   #$00
   SBC   __local_check__6
   STA   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   STA   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__fail_0
   STA   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__fail_1
   AND   #$0F
   EOR   #$08
   SEC
   SBC   #$08
   BNE   .jcmp_skip@12
   LDA   __local_check__fail_0
   BNE   .jcmp_skip@12
   LDA   __local_check__0
   BNE   .jcmp_skip@12
   LDA   __local_check__1
   BNE   .jcmp_skip@12
   LDA   __local_check__2
   BNE   .jcmp_skip@12
   LDA   __local_check__3
   BNE   .jcmp_skip@12
   LDA   __local_check__4
   CMP   #$01
   BEQ   .if_end@12
.jcmp_skip@12:
   LDA   #$01
   STA   __local_check__fail_0
.if_end@12:
   LDA   #$00
   STA   __local_check__fail_1
   LDA   __local_check__v0_1
   BNE   .jcmp_skip@13
   LDA   __local_check__v0_0
   CMP   #$01
   BEQ   .if_end@13
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BEQ   .and_false@14
   LDA   #$01
   STA   __local_check__9
   LDA   #$00
   BEQ   .and_end@15
.and_false@14:
   STA   __local_check__9
.and_end@15:
   STA   __local_check__8
   TYA
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__10
   TYA
   ORA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __local_check__10
   ORA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v4
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAY
   TAX
   PHA
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   HARGS+6
   CMP   __local_check__9
   LDA   HARGS+7
   SBC   __local_check__8
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   LDA   __local_check__1
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .lnot_true@19
   LDA   #$00
   BEQ   .lnot_end@20
.lnot_true@19:
   LDA   #$01
.lnot_end@20:
   STA   __local_check__2
   LDA   __zpabi_check__v5_0
   AND   __zpabi_check__v2_0
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   AND   __zpabi_check__v2_1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@22
   LDA   __local_check__2
   CMP   __local_check__1
   BEQ   .cmp_true@21
   LDA   #$00
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   BVC   .jcmp_novf@24
   EOR   #$80
.jcmp_novf@24:
   BMI   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v2_0
   SEC
   SBC   __zpabi_check__v4
   STA   __local_check__0
   LDA   __zpabi_check__v2_1
   SBC   #$00
   STA   __local_check__1
   LDA   __local_check__v3
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   LDA   #$7F
   EOR   __local_check__v3
   STA   HARGS
   LDA   #$00
   EOR   __local_check__4
   STA   HARGS+1
   LDA   #$00
   EOR   __local_check__3
   STA   HARGS+2
   LDA   #$00
   EOR   __local_check__2
   STA   HARGS+3
   LDA   #$02
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDX   HARGS+12
   BEQ   .shift_done@28
.shift_loop@27:
   LDA   __local_check__1
   ASL
   ROR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   LDA   __local_check__1
   BNE   .jcmp_skip@29
   LDA   __local_check__0
   CMP   #$03
   BEQ   .if_end@18
.jcmp_skip@29:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   #$01
   CLC
   ADC   __zpabi_check__v2_0
   TAY
   LDA   #$00
   ADC   __zpabi_check__v2_1
   STA   __local_check__6
   LDA   #$00
   ADC   __local_check__5
   STA   __local_check__5
   LDA   #$00
   ADC   __local_check__4
   STA   __local_check__4
   LDA   #$00
   ADC   __local_check__3
   STA   __local_check__3
   LDA   #$00
   ADC   __local_check__2
   STA   __local_check__2
   LDA   #$00
   ADC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__0
   AND   #$0F
   EOR   #$08
   SEC
   SBC   #$08
   STA   __local_check__0
   TYA
   ORA   __local_check__6
   ORA   __local_check__5
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .and_false@19
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __zpabi_check__v2_0
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v2_1
   ORA   __local_check__1
   BEQ   .and_false@19
   LDA   #$01
.and_false@19:
.and_end@20:
   STA   __local_check__9
   LDA   __local_check__v3
   ORA   __local_check__v0_0
   STA   __local_check__1
   LDA   __local_check__10
   ORA   __local_check__v0_1
   STA   __local_check__5
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_check__4
   TAY
   TAX
   STA   __local_check__7
   SEC
   SBC   #$80
   STA   __local_check__0
   TYA
   SBC   #$00
   STA   __local_check__3
   TXA
   SBC   #$00
   STA   __local_check__2
   BCS   .carry_inc@0
   DEC   __local_check__7
.carry_inc@0:
   LDA   __local_check__5
   STA   __local_check__6
   LDA   __local_check__4
   STA   __local_check__5
   LDA   __local_check__0
   STA   __local_check__4
   LDA   __local_check__7
   AND   #$0F
   LDX   __local_check__6
   STX   __local_check__7
   LDX   __local_check__5
   STX   __local_check__6
   LDX   __local_check__4
   STX   __local_check__5
   LDX   __local_check__3
   STX   __local_check__4
   LDX   __local_check__2
   STX   __local_check__3
   EOR   #$08
   SEC
   SBC   #$08
   TAY
   LDA   __local_check__9
   ORA   __local_check__1
   STA   __local_check__1
   TYA
   CMP   #$FF
   BNE   .jcmp_skip@34
   LDA   __local_check__3
   CMP   #$FF
   BNE   .jcmp_skip@34
   LDA   __local_check__4
   CMP   #$FF
   BNE   .jcmp_skip@34
   LDA   __local_check__5
   CMP   #$80
   BNE   .jcmp_skip@34
   LDA   __local_check__6
   BNE   .jcmp_skip@34
   LDA   __local_check__7
   BNE   .jcmp_skip@34
   LDA   __local_check__1
   CMP   #$01
   BEQ   .if_end@21
.jcmp_skip@34:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __local_check__v0_1
   BNE   .jcmp_skip@35
   LDA   __local_check__v0_0
   CMP   #$01
   BEQ   .if_end@22
.jcmp_skip@35:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   __local_check__v3
   CMP   #$01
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

   LDA   #$0D
   STA   __zpabi_check__v1_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_1
   LDA   #$04
   STA   __zpabi_check__v2_0
   LDA   #$01
   STA   __zpabi_check__v4
   LDA   #$D0
   STA   __zpabi_check__v5_0
   LDA   #$1F
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$01
   TYA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0D
   STA   __zpabi_ckd__v1_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v2_1
   LDA   #$04
   STA   __zpabi_ckd__v2_0
   LDA   #$01
   STA   __zpabi_ckd__v4
   LDA   #$D0
   STA   __zpabi_ckd__v5_0
   LDA   #$1F
   STA   __zpabi_ckd__v5_1
   LDX   #$00
   LDY   #$01
   TYA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
