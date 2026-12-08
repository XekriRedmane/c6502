SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd11__v2_0	EQU	$84
__zpabi_ckd__v2_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd11__v2_1	EQU	$85
__zpabi_ckd__v2_1	EQU	$85
__zpabi_check__v2_0	EQU	$86
__zpabi_ckd11__v2_2	EQU	$86
__zpabi_ckd__v2_2	EQU	$86
__zpabi_check__v2_1	EQU	$87
__zpabi_ckd11__v2_3	EQU	$87
__zpabi_ckd__v2_3	EQU	$87
__zpabi_check__v2_2	EQU	$88
__zpabi_ckd8__v5_0	EQU	$88
__zpabi_ckd__v5_0	EQU	$88
__zpabi_check__v2_3	EQU	$89
__zpabi_ckd8__v5_1	EQU	$89
__zpabi_ckd__v5_1	EQU	$89
__zpabi_check__v3_0	EQU	$8A
__zpabi_ckd8__v5_2	EQU	$8A
__zpabi_ckd__v5_2	EQU	$8A
__zpabi_check__v3_1	EQU	$8B
__zpabi_ckd8__v5_3	EQU	$8B
__zpabi_ckd__v5_3	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd10__v0_0	EQU	$8C
__zpabi_ckd9__v0_0	EQU	$8C
__zpabi_ckd__v0_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd10__v0_1	EQU	$8D
__zpabi_ckd9__v0_1	EQU	$8D
__zpabi_ckd__v0_1	EQU	$8D
__zpabi_check__v5_2	EQU	$8E
__zpabi_ckd10__v0_2	EQU	$8E
__zpabi_ckd9__v0_2	EQU	$8E
__zpabi_ckd__v0_2	EQU	$8E
__zpabi_check__v5_3	EQU	$8F
__zpabi_ckd10__v0_3	EQU	$8F
__zpabi_ckd9__v0_3	EQU	$8F
__zpabi_ckd__v0_3	EQU	$8F
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_check__fail_1	EQU	$94
__local_ckd__fail_1	EQU	$94
__local_check__fail_0	EQU	$95
__local_check__0	EQU	$96
__local_ckd__0	EQU	$96
__local_check__1	EQU	$97
__local_check__2	EQU	$98
__local_ckd11__0	EQU	$98
__local_check__3	EQU	$99
__local_ckd11__1	EQU	$99
__local_ckd8__1	EQU	$99
__local_ckd9__1	EQU	$99
__local_check__4	EQU	$9A
__local_ckd11__2	EQU	$9A
__local_ckd8__2	EQU	$9A
__local_check__v4	EQU	$9B
__local_ckd11__3	EQU	$9B
__local_ckd8__3	EQU	$9B
__local_ckd8__4	EQU	$9C
__local_ckd10__6	EQU	$9E
__local_ckd10__7	EQU	$9F
__local_ckd11__7	EQU	$9F
__local_ckd8__r	EQU	$9F
__local_ckd10__r	EQU	$A2
__local_ckd11__r	EQU	$A2

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v4 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v0_2,__zpabi_ckd10__v0_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd10:__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v0_2,__zpabi_ckd10__v0_3 member=ckd9:__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd11:__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 forward=ckd>ckd8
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
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #$01
   SEC
   SBC   __zpabi_ckd8__v5_0
   STA   __local_ckd8__4
   LDA   #$80
   SBC   __zpabi_ckd8__v5_1
   STA   __local_ckd8__3
   LDA   #$FF
   SBC   #$00
   STA   __local_ckd8__2
   LDA   #$FF
   SBC   #$00
   STA   __local_ckd8__1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+3
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$80
   BNE   .or_true@0
   LDA   __local_ckd8__4
   CMP   #$01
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

   LDA   __zpabi_ckd9__v0_0
   CMP   #$12
   JSR   ckd9@run0
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   JSR   ckd9@run1
   ADC   #$0A
   STA   __local_ckd9__1
   LDA   __zpabi_ckd9__v0_0
   CMP   #$0D
   JSR   ckd9@run0
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   JSR   ckd9@run1
   ADC   #$13
   CLC
   ADC   __local_ckd9__1
   STA   __local_ckd9__1
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd9__1
   CMP   #$1E
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd9@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   RTS

ckd9@run0:
   SUBROUTINE

   LDA   __zpabi_ckd9__v0_1
   SBC   #$00
   LDA   __zpabi_ckd9__v0_2
   SBC   #$00
   LDA   __zpabi_ckd9__v0_3
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v0_0
   CMP   #$12
   LDA   __zpabi_ckd10__v0_1
   SBC   #$00
   LDA   __zpabi_ckd10__v0_2
   SBC   #$00
   LDA   __zpabi_ckd10__v0_3
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd9@run1
   ADC   #$9E
   STA   __local_ckd10__7
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd10__6
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   LDX   __local_ckd10__6
   STX   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__7
   CMP   #$9E
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v2_0
   CLC
   ADC   __zpabi_ckd11__v2_0
   STA   __local_ckd11__7
   LDA   #$00
   ADC   __zpabi_ckd11__v2_1
   TAY
   LDA   #$00
   ADC   __zpabi_ckd11__v2_2
   TAX
   LDA   #$00
   ADC   __zpabi_ckd11__v2_3
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__0
   TYA
   STA   __local_ckd11__r+1
   SEC
   TXA
   SBC   #$01
   PLA
   SBC   #$00
   LDA   __local_ckd11__3
   SBC   #$00
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   BCS   .or_true@6
   LDA   __local_ckd11__7
   ORA   __local_ckd11__r+1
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
   BEQ   .if_end@8
.ckd@ssa_block@1:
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
   LDA   #$00
   RTS

check:
   SUBROUTINE

   STY   __local_check__v4
   LDA   __zpabi_check__v1_1
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v1_0
   CMP   #$FF
   BEQ   .check@asm_ssa_split@0
.jcmp_skip@7:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BNE   .check@asm_ssa_split@1
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_2
   ORA   __zpabi_check__v5_3
   BNE   .check@asm_ssa_split@2
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
   BEQ   .or_end@14
.check@asm_ssa_split@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .sink@0
.check@asm_ssa_split@1:
.check@asm_ssa_split@2:
.or_true@13:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.sink@0:
   STA   __local_check__fail_1
   LDA   #$01
.or_end@14:
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   BNE   .cmp_true@8
   LDA   __zpabi_check__v1_0
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   EOR   __local_check__1
   LDX   #$00
   CMP   __zpabi_check__v5_0
   TXA
   SBC   __zpabi_check__v5_1
   TXA
   SBC   __zpabi_check__v5_2
   TXA
   SBC   __zpabi_check__v5_3
   BCS   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   STX   __local_check__fail_1
.if_end@15:
   TYA
   ORA   __zpabi_check__v2_0
   EOR   #$FF
   STA   __local_check__1
   TXA
   EOR   __zpabi_check__v2_1
   BNE   .jcmp_skip@11
   LDA   __local_check__1
   CMP   #$7F
   BEQ   .if_end@16
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v0_0
   CMP   __zpabi_check__v2_0
   LDA   __zpabi_check__v0_1
   SBC   __zpabi_check__v2_1
   LDA   __zpabi_check__v0_2
   SBC   __zpabi_check__v2_2
   LDA   __zpabi_check__v0_3
   SBC   __zpabi_check__v2_3
   TXA
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v3_0
   CLC
   SBC   __zpabi_check__v2_0
   LDA   __zpabi_check__v3_1
   SBC   __zpabi_check__v2_1
   TXA
   SBC   __zpabi_check__v2_2
   TXA
   SBC   __zpabi_check__v2_3
   TXA
   ROL
   AND   #$01
   STA   __local_check__1
   TXA
   AND   __local_check__1
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v1_0
   CMP   #$FF
   LDA   __zpabi_check__v1_1
   SBC   #$7F
   TXA
   SBC   #$00
   TXA
   SBC   #$00
   TXA
   ROL
   STA   __local_check__3
   LDA   __zpabi_check__v0_0
   CLC
   ADC   __zpabi_check__v2_0
   PHA
   LDA   __zpabi_check__v0_1
   ADC   __zpabi_check__v2_1
   STA   __local_check__2
   LDA   __zpabi_check__v0_2
   ADC   __zpabi_check__v2_2
   STA   __local_check__1
   LDA   __zpabi_check__v0_3
   ADC   __zpabi_check__v2_3
   STA   __local_check__4
   PLA
   SEC
   SBC   __local_check__v4
   STA   __local_check__0
   LDA   __local_check__2
   SBC   #$00
   STA   __local_check__2
   LDA   __local_check__1
   SBC   #$00
   STA   __local_check__1
   BCS   .carry_inc@0
   DEC   __local_check__4
.carry_inc@0:
   LDA   __local_check__3
   SEC
   SBC   __local_check__0
   STA   __local_check__3
   TXA
   SBC   __local_check__2
   STA   __local_check__2
   TXA
   SBC   __local_check__1
   STA   __local_check__1
   TXA
   SBC   __local_check__4
   BNE   .jcmp_skip@12
   LDA   __local_check__1
   BNE   .jcmp_skip@12
   LDA   __local_check__2
   BNE   .jcmp_skip@12
   LDA   __local_check__3
   CMP   #$73
   BEQ   .if_end@21
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   TYA
   STA   HARGS
   STA   HARGS+1
   JSR   udivmod8
   LDA   HARGS+2
   BEQ   .and_false@22
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BEQ   .and_false@22
   LDA   #$01
   STA   __local_check__2
   LDA   #$00
   STA   __local_check__1
   BEQ   .and_end@23
.and_false@22:
   STA   __local_check__2
   STA   __local_check__1
.and_end@23:
   CMP   __zpabi_check__v1_1
   BNE   .cmp_true@13
   LDA   __local_check__v4
   CMP   __zpabi_check__v1_0
   BNE   .cmp_true@13
   LDA   #$00
   BEQ   .cmp_end@14
.cmp_true@13:
   LDA   #$01
.cmp_end@14:
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   LDA   #$00
   SBC   __zpabi_check__v5_2
   LDA   #$00
   SBC   __zpabi_check__v5_3
   LDA   #$00
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__2
   BCS   .carry_inc@1
   DEC   __local_check__1
.carry_inc@1:
   ORA   __local_check__1
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
   BEQ   .if_end@27
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BNE   .if_end@27
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@27:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$0E
   STA   __zpabi_check__v0_0
   LDA   #$FF
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   LDA   #$60
   STA   __zpabi_check__v3_0
   LDA   #$BA
   STA   __zpabi_check__v3_1
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDY   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0E
   STA   __zpabi_ckd__v0_0
   LDA   #$FF
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   LDA   #$60
   STA   __zpabi_ckd__v3_0
   LDA   #$BA
   STA   __zpabi_ckd__v3_1
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   LDY   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
