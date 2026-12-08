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
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd__v4_0	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd__v4_1	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd__v4_2	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd__v4_3	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd11__v3_0	EQU	$88
__zpabi_ckd__v3_0	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd11__v3_1	EQU	$89
__zpabi_ckd__v3_1	EQU	$89
__local_main__2	EQU	$8C
__local_main__3	EQU	$8D
__local_check__fail_1	EQU	$8E
__local_ckd__fail_1	EQU	$8E
__local_check__fail_0	EQU	$8F
__local_check__0	EQU	$90
__local_ckd__0	EQU	$90
__local_check__1	EQU	$91
__local_check__2	EQU	$92
__local_ckd__v1	EQU	$92
__local_ckd__v0	EQU	$93
__local_ckd10__v0	EQU	$94
__local_ckd8__0	EQU	$94
__local_check__5	EQU	$95
__local_ckd10__v1	EQU	$95
__local_ckd11__0	EQU	$95
__local_ckd8__1	EQU	$95
__local_ckd9__1	EQU	$95
__local_check__v5	EQU	$96
__local_ckd11__1	EQU	$96
__local_ckd8__2	EQU	$96
__local_ckd9__v3_1	EQU	$96
__local_check__v1	EQU	$97
__local_ckd11__2	EQU	$97
__local_ckd8__3	EQU	$97
__local_ckd9__v3_0	EQU	$97
__local_check__v0	EQU	$98
__local_ckd10__r	EQU	$98
__local_ckd11__3	EQU	$98
__local_ckd9__r	EQU	$98
__local_ckd11__4	EQU	$99
__local_ckd11__5	EQU	$9A
__local_ckd8__6	EQU	$9A
__local_ckd11__6	EQU	$9B
__local_ckd11__7	EQU	$9C
__local_ckd8__v1	EQU	$9D
__local_ckd8__r	EQU	$9E
__local_ckd11__r	EQU	$9F

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v5,__local_check__v1,__local_check__v0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v1 locals=__local_ckd10__v0,__local_ckd10__v1,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v1,__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1 locals=__local_ckd11__v1,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17 indirect=false in_cycle=false param_regs=A,,
; def ckd8 params=__zpabi_ckd8__v1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__v1,__local_ckd8__r,__local_ckd8__10 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__v3_1,__local_ckd9__v3_0,__local_ckd9__r indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   TAY
   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_ckd8__6
   JSR   ckd8@run0
   TAX
   JSR   ckd8@run0
   PHA
   JSR   ckd8@run0
   STA   __local_ckd8__3
   TYA
   SBC   #$00
   STA   __local_ckd8__v1
   JSR   ckd8@run0
   STA   __local_ckd8__2
   JSR   ckd8@run0
   STA   __local_ckd8__1
   JSR   ckd8@run0
   STA   __local_ckd8__0
   TXA
   STA   __local_ckd8__r+1
   CMP   #$80
   PLA
   SBC   #$00
   LDA   __local_ckd8__3
   SBC   #$00
   LDA   __local_ckd8__v1
   SBC   #$00
   LDA   __local_ckd8__2
   SBC   #$00
   LDA   __local_ckd8__1
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   BCS   .or_true@0
   LDA   __local_ckd8__6
   ORA   __local_ckd8__r+1
   BNE   .or_true@0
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

   STA   __local_ckd9__v3_0
   STX   __local_ckd9__v3_1
   STA   __local_ckd9__r
   TXA
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   #$FF
   CMP   __local_ckd9__v3_0
   LDA   #$00
   SBC   __local_ckd9__v3_1
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$9C
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   CMP   #$0B
   LDA   #$09
   ADC   #$00
   STA   __local_ckd10__v0
   TXA
   SEC
   SBC   __local_ckd10__v0
   STA   __local_ckd10__v1
   JSR   ckd8@run0
   STA   __local_ckd10__v0
   LDA   __local_ckd10__v1
   STA   __local_ckd10__r
   LDA   #$7F
   CMP   __local_ckd10__v1
   LDA   #$00
   SBC   __local_ckd10__v0
   BVC   .jcmp_novf@1
   EOR   #$80
.jcmp_novf@1:
   BMI   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$F7
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   CMP   #$07
   LDA   #$11
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __zpabi_ckd11__v3_0
   STA   __local_ckd11__7
   LDA   __zpabi_ckd11__v3_1
   SBC   #$00
   STA   __local_ckd11__6
   JSR   ckd8@run0
   STA   __local_ckd11__5
   JSR   ckd8@run0
   STA   __local_ckd11__4
   JSR   ckd8@run0
   STA   __local_ckd11__3
   JSR   ckd8@run0
   STA   __local_ckd11__2
   JSR   ckd8@run0
   STA   __local_ckd11__1
   JSR   ckd8@run0
   STA   __local_ckd11__0
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__5
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__4
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__3
   STA   __local_ckd11__r+4
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+5
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+6
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+7
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+7
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$07
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$8B
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STX   __local_ckd__v1
   TXA
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDX   __zpabi_ckd11__v3_1
   LDA   __zpabi_ckd11__v3_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v1
   LDA   __local_ckd__v0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v1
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

   STA   __local_check__v0
   STX   __local_check__v1
   STY   __local_check__v5
   CPX   __local_check__v5
   LDA   #$00
   ROL
   TAX
   LDA   #$45
   STA   __local_check__1
   LDA   #$23
   STA   __local_check__2
   CPX   #$00
   BEQ   .shift_done@4
.shift_loop@3:
   ASL   __local_check__1
   ROL   __local_check__2
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   __zpabi_check__v4_0
   CLC
   SBC   __zpabi_check__v4_0
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v4_1
   LDA   __zpabi_check__v4_2
   SBC   __zpabi_check__v4_2
   LDA   __zpabi_check__v4_3
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   TAX
   TYA
   EOR   #$FF
   STA   __local_check__fail_0
   LDA   #$00
   EOR   #$FF
   STA   __local_check__fail_1
   TXA
   CMP   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__fail_1
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   __local_check__1
   ADC   #$00
   STA   __local_check__fail_1
   BCC   .carry_inc@0
   INC   __local_check__2
.carry_inc@0:
   LDA   __local_check__2
   CMP   #$46
   BNE   .jcmp_skip@6
   LDA   __local_check__fail_1
   CMP   #$8A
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
   LDA   __zpabi_check__v4_0
   ORA   __local_check__v5
   STA   HARGS+4
   LDA   __zpabi_check__v4_1
   STA   HARGS+5
   LDA   __zpabi_check__v4_2
   STA   HARGS+6
   LDA   __zpabi_check__v4_3
   STA   HARGS+7
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   __local_check__v5
   AND   __local_check__v1
   CLC
   ADC   __zpabi_check__v3_0
   STA   __local_check__1
   LDA   #$00
   ADC   __zpabi_check__v3_1
   STA   __local_check__0
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   __local_check__1
   STA   HARGS+4
   LDA   __local_check__0
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BEQ   .check@ssa_block@10
   LDA   __zpabi_check__v2_0
   EOR   #$02
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   BNE   .if_end@21
.check@ssa_block@10:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v3_0
   LSR
   LDA   #$00
   ROR
   TAY
   LDA   #$00
   SEC
   SBC   __zpabi_check__v3_0
   STA   __local_check__0
   TYA
   SBC   __zpabi_check__v3_1
   STA   __local_check__1
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BNE   .or_true@22
   TAX
   JMP   .or_end@23
.or_true@22:
   LDX   #$01
.or_end@23:
   BEQ   .shift_done@10
.shift_loop@9:
   LSR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   SEC
   LDA   #$00
   SBC   __local_check__v1
   TAX
   BEQ   .shift_done@12
.shift_loop@11:
   LSR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@11
.shift_done@12:
   LDA   __local_check__1
   CMP   #$7C
   BNE   .jcmp_skip@13
   LDA   __local_check__0
   CMP   #$32
   BEQ   .if_end@24
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@24:
   LDA   __zpabi_check__v2_0
   ORA   __local_check__v0
   STA   __local_check__5
   LDA   __zpabi_check__v2_0
   CMP   __local_check__v0
   LDA   __zpabi_check__v2_1
   SBC   #$00
   LDA   __zpabi_check__v2_2
   SBC   #$00
   LDA   __zpabi_check__v2_3
   SBC   #$00
   LDA   #$00
   ROL
   EOR   __local_check__v5
   LDY   #$00
   CMP   __local_check__5
   TYA
   SBC   __zpabi_check__v2_1
   TYA
   SBC   __zpabi_check__v2_2
   TYA
   SBC   __zpabi_check__v2_3
   BCC   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   LDA   __local_check__v1
   BEQ   .if_end@26
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@26:
   LDA   __local_check__v0
   CMP   __local_check__v5
   BNE   .cmp_true@14
   TYA
   JMP   .cmp_end@15
.cmp_true@14:
   LDA   #$01
.cmp_end@15:
   STA   __local_check__1
   LDA   #$07
   CLC
   SBC   __zpabi_check__v4_0
   TYA
   SBC   __zpabi_check__v4_1
   TYA
   SBC   __zpabi_check__v4_2
   TYA
   SBC   __zpabi_check__v4_3
   TYA
   ROL
   AND   __local_check__1
   TAY
   LDA   __local_check__v1
   CLC
   SBC   #$01
   TYA
   ADC   #$00
   BEQ   .if_end@29
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@29:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$3F
   STA   __zpabi_check__v2_0
   LDA   #$7F
   STA   __zpabi_check__v2_1
   LDA   #$95
   STA   __zpabi_check__v2_2
   LDA   #$7E
   STA   __zpabi_check__v2_3
   LDA   #$9C
   STA   __zpabi_check__v3_0
   LDA   #$07
   STA   __zpabi_check__v3_1
   LDA   #$00
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   LDA   #$80
   STA   __zpabi_check__v4_3
   LDX   #$00
   LDY   #$00
   LDA   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$3F
   STA   __zpabi_ckd__v2_0
   LDA   #$7F
   STA   __zpabi_ckd__v2_1
   LDA   #$95
   STA   __zpabi_ckd__v2_2
   LDA   #$7E
   STA   __zpabi_ckd__v2_3
   LDA   #$9C
   STA   __zpabi_ckd__v3_0
   LDA   #$07
   STA   __zpabi_ckd__v3_1
   LDA   #$00
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   LDA   #$80
   STA   __zpabi_ckd__v4_3
   LDX   #$00
   LDY   #$00
   LDA   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
