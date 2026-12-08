SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v4	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd11__v1_0	EQU	$81
__zpabi_ckd__v1_0	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd11__v1_1	EQU	$82
__zpabi_ckd__v1_1	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd10__v5_0	EQU	$83
__zpabi_ckd8__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v4	EQU	$84
__zpabi_ckd10__v5_1	EQU	$84
__zpabi_ckd8__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd10__v5_2	EQU	$85
__zpabi_ckd8__v5_2	EQU	$85
__zpabi_ckd__v5_2	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd10__v5_3	EQU	$86
__zpabi_ckd8__v5_3	EQU	$86
__zpabi_ckd__v5_3	EQU	$86
__zpabi_check__v5_2	EQU	$87
__zpabi_ckd9__v2_0	EQU	$87
__zpabi_ckd__v2_0	EQU	$87
__zpabi_check__v5_3	EQU	$88
__zpabi_ckd9__v2_1	EQU	$88
__zpabi_ckd__v2_1	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__0	EQU	$8F
__local_check__1	EQU	$90
__local_check__2	EQU	$91
__local_ckd__v0_1	EQU	$91
__local_ckd__v0_0	EQU	$92
__local_check__4	EQU	$93
__local_ckd11__v0_1	EQU	$93
__local_ckd9__0	EQU	$93
__local_check__v3	EQU	$94
__local_ckd10__v0_0	EQU	$94
__local_ckd11__v0_0	EQU	$94
__local_ckd8__0	EQU	$94
__local_ckd9__1	EQU	$94
__local_ckd10__1	EQU	$95
__local_ckd11__0	EQU	$95
__local_ckd8__1	EQU	$95
__local_ckd9__2	EQU	$95
__local_ckd11__1	EQU	$96
__local_ckd8__2	EQU	$96
__local_ckd9__v1_1	EQU	$96
__local_ckd8__3	EQU	$97
__local_ckd9__v1_0	EQU	$97
__local_ckd9__3	EQU	$98
__local_ckd11__r	EQU	$99
__local_ckd8__7	EQU	$9B
__local_ckd9__r	EQU	$9B
__local_ckd8__r	EQU	$9E

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v3 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 locals=__local_ckd10__0,__local_ckd10__v0_0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__v0_1,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1 locals=__local_ckd11__v0_1,__local_ckd11__v0_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false param_regs=A,X,,
; def ckd8 params=__zpabi_ckd8__v4,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17 indirect=false in_cycle=false param_regs=A,,,,
; def ckd9 params=__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__v1_1,__local_ckd9__v1_0,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r indirect=false in_cycle=false param_regs=A,X,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd10:__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 live=ckd:ckd8 forward=ckd>ckd9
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

   SEC
   SBC   #$08
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$07
   CLC
   ADC   __zpabi_ckd8__v5_0
   STA   __local_ckd8__7
   LDA   #$00
   ADC   __zpabi_ckd8__v5_1
   TAY
   LDA   #$00
   ADC   __zpabi_ckd8__v5_2
   TAX
   LDA   #$00
   ADC   __zpabi_ckd8__v5_3
   PHA
   JSR   ckd8@run0
   STA   __local_ckd8__3
   JSR   ckd8@run0
   STA   __local_ckd8__2
   JSR   ckd8@run0
   STA   __local_ckd8__1
   JSR   ckd8@run0
   STA   __local_ckd8__0
   TYA
   STA   __local_ckd8__r+1
   TXA
   STA   __local_ckd8__r+2
   PLA
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+4
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+5
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+6
   LDA   __local_ckd8__0
   BCS   .or_true@0
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$80
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__7
   CMP   #$07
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
   ADC   #$00
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v1_0
   STX   __local_ckd9__v1_1
   LDA   __zpabi_ckd9__v2_1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__2
   STA   __local_ckd9__3
   TXA
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __zpabi_ckd9__v2_0
   CLC
   ADC   __local_ckd9__v1_0
   STA   __local_ckd9__v1_0
   LDA   __zpabi_ckd9__v2_1
   ADC   __local_ckd9__v1_1
   STA   __local_ckd9__v1_1
   LDA   __local_ckd9__2
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   __local_ckd9__3
   ADC   __local_ckd9__0
   STA   __local_ckd9__0
   LDA   __local_ckd9__v1_0
   STA   __local_ckd9__r
   LDA   __local_ckd9__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   #$FF
   CMP   __local_ckd9__v1_0
   LDA   #$00
   SBC   __local_ckd9__v1_1
   LDA   #$00
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__0
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$14
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0_0
   LDA   __zpabi_ckd10__v5_0
   CMP   #$0C
   LDA   __zpabi_ckd10__v5_1
   SBC   #$00
   LDA   __zpabi_ckd10__v5_2
   SBC   #$00
   LDA   __zpabi_ckd10__v5_3
   SBC   #$00
   LDA   #$12
   ADC   #$00
   CLC
   ADC   __local_ckd10__v0_0
   STA   __local_ckd10__1
   TXA
   ADC   #$00
   TAY
   JSR   ckd8@run0
   TAX
   JSR   ckd8@run0
   PHA
   LDA   __local_ckd10__1
   CMP   #$80
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   BCS   .or_true@4
   LDA   __local_ckd10__1
   CMP   #$13
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   CMP   #$03
   TXA
   SBC   #$00
   LDA   #$05
   ADC   #$00
   STA   __local_ckd11__v0_0
   LDA   __zpabi_ckd11__v1_1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd11__1
   STA   __local_ckd11__v0_1
   LDA   __local_ckd11__v0_0
   SEC
   SBC   __zpabi_ckd11__v1_0
   STA   __local_ckd11__0
   LDA   #$00
   SBC   __zpabi_ckd11__v1_1
   TAY
   LDA   #$00
   SBC   __local_ckd11__1
   LDA   #$00
   SBC   __local_ckd11__v0_1
   TAX
   TYA
   STA   __local_ckd11__r+1
   TXA
   BMI   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$1D
   BNE   .or_true@6
   LDA   __local_ckd11__0
   CMP   #$F0
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
   LDA   __zpabi_ckd__v4
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDX   __zpabi_ckd11__v1_1
   LDA   __zpabi_ckd11__v1_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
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

   STX   __local_check__fail_1
   STY   __local_check__v3
   ORA   __local_check__fail_1
   BNE   .vthread@0
   LDA   __zpabi_check__v4
   BEQ   .check@ssa_block@7
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .check@ssa_block@7
.vthread@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@18
.check@ssa_block@7:
   LDA   #$04
   STA   __local_check__fail_0
   LDA   #$00
.if_end@18:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v2_0
   AND   __zpabi_check__v5_0
   STA   __local_check__1
   LDA   __zpabi_check__v2_1
   AND   __zpabi_check__v5_1
   STA   __local_check__0
   LDA   __zpabi_check__v1_0
   CMP   __local_check__1
   LDA   __zpabi_check__v1_1
   SBC   __local_check__0
   BCS   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@19:
   TYA
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__4
   STA   HARGS+1
   STY   HARGS
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   EOR   #$FF
   STA   __local_check__1
   LDA   HARGS+7
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__1
   CMP   #$FE
   BEQ   .if_end@20
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   SEC
   LDA   #$00
   SBC   __local_check__v3
   PHA
   LDA   #$00
   SBC   __local_check__4
   STA   __local_check__2
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   LDA   __zpabi_check__v2_0
   STA   HARGS+2
   LDA   __zpabi_check__v2_1
   STA   HARGS+3
   JSR   sdivmod16
   PLA
   SEC
   SBC   HARGS+4
   STA   HARGS+2
   LDA   __local_check__2
   SBC   HARGS+5
   STA   HARGS+3
   LDA   __local_check__v3
   STA   HARGS
   LDA   __local_check__4
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   HARGS+4
   CMP   #$FF
   BEQ   .if_end@21
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v1_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__2
   LDA   #$FB
   SEC
   SBC   __local_check__v3
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   TAY
   EOR   #$FF
   SEC
   ADC   #$00
   STA   HARGS+4
   LDA   #$00
   SBC   #$00
   STA   HARGS+5
   TYA
   SBC   #$00
   STA   HARGS+6
   LDA   #$00
   SBC   #$00
   STA   HARGS+7
   LDA   __zpabi_check__v1_0
   STA   HARGS
   LDA   __zpabi_check__v1_1
   STA   HARGS+1
   LDA   __local_check__2
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+15
   BNE   .jcmp_skip@15
   LDA   HARGS+14
   BNE   .jcmp_skip@15
   LDA   HARGS+13
   CMP   #$E2
   BNE   .jcmp_skip@15
   LDA   HARGS+12
   CMP   #$15
   BEQ   .if_end@22
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$15
   STA   __zpabi_check__v1_0
   LDA   #$E2
   STA   __zpabi_check__v1_1
   LDA   #$FF
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   LDA   #$9E
   STA   __zpabi_check__v4
   LDA   #$00
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   LDA   #$80
   STA   __zpabi_check__v5_3
   LDX   #$00
   LDY   #$01
   TXA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$15
   STA   __zpabi_ckd__v1_0
   LDA   #$E2
   STA   __zpabi_ckd__v1_1
   LDA   #$FF
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   LDA   #$9E
   STA   __zpabi_ckd__v4
   LDA   #$00
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   LDA   #$80
   STA   __zpabi_ckd__v5_3
   LDX   #$00
   LDY   #$01
   TXA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
