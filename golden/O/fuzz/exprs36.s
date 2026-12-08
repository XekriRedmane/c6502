SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v2_0	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd__v2_1	EQU	$83
__zpabi_check__v2_2	EQU	$84
__zpabi_ckd__v2_2	EQU	$84
__zpabi_check__v2_3	EQU	$85
__zpabi_ckd__v2_3	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_ckd__v3_0	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_ckd__v3_1	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_ckd8__v4_0	EQU	$88
__zpabi_ckd__v4_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_ckd8__v4_1	EQU	$89
__zpabi_ckd__v4_1	EQU	$89
__local_main__2	EQU	$8C
__local_main__3	EQU	$8D
__local_check__fail_1	EQU	$8E
__local_ckd__fail_1	EQU	$8E
__local_check__fail_0	EQU	$8F
__local_ckd__0	EQU	$90
__local_check__1	EQU	$91
__local_ckd9__0	EQU	$92
__local_ckd9__1	EQU	$93
__local_ckd9__2	EQU	$94
__local_ckd8__1	EQU	$95
__local_ckd9__3	EQU	$95
__local_check__6	EQU	$96
__local_ckd10__r	EQU	$96
__local_ckd9__4	EQU	$96
__local_check__v5	EQU	$97
__local_ckd9__5	EQU	$97
__local_check__v0_1	EQU	$98
__local_ckd9__v3_1	EQU	$98
__local_check__v0_0	EQU	$99
__local_ckd9__v3_0	EQU	$99
__local_ckd9__6	EQU	$9A
__local_ckd9__r	EQU	$9D

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v5,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__v4_1,__local_ckd10__v4_0,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 locals=__local_ckd8__v3_1,__local_ckd8__v3_0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X,,
; def ckd9 params=__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__v3_1,__local_ckd9__v3_0,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__r,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 live=ckd:ckd8,ckd9 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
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

   CMP   #$07
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run0
   CLC
   ADC   #$06
   SEC
   SBC   __zpabi_ckd8__v4_0
   STA   __local_ckd8__1
   LDA   #$00
   SBC   __zpabi_ckd8__v4_1
   TAY
   LDA   #$00
   SBC   #$00
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   LDA   __local_ckd8__1
   CMP   #$80
   TYA
   SBC   #$FF
   TXA
   SBC   #$FF
   PLA
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@0
   LDA   __local_ckd8__1
   CMP   #$05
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

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v3_0
   STX   __local_ckd9__v3_1
   TXA
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __local_ckd9__v3_0
   SEC
   SBC   __local_ckd9__v3_0
   STA   __local_ckd9__6
   TXA
   SBC   __local_ckd9__v3_1
   STA   __local_ckd9__v3_0
   LDA   __local_ckd9__5
   SBC   __local_ckd9__5
   STA   __local_ckd9__v3_1
   LDA   __local_ckd9__4
   SBC   __local_ckd9__4
   STA   __local_ckd9__5
   LDA   __local_ckd9__3
   SBC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   __local_ckd9__2
   SBC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   __local_ckd9__1
   SBC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   __local_ckd9__0
   SBC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@3
   LDA   #$01
.ckd_novf@3:
   TAY
   LDA   __local_ckd9__v3_0
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__v3_1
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
   LDA   __local_ckd9__6
   ORA   __local_ckd9__r+1
   ORA   __local_ckd9__r+2
   ORA   __local_ckd9__r+3
   ORA   __local_ckd9__r+4
   ORA   __local_ckd9__r+5
   ORA   __local_ckd9__r+6
   ORA   __local_ckd9__r+7
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__r
   TXA
   BMI   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$01
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$69
   CMP   #$69
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd8__v4_1
   LDA   __zpabi_ckd8__v4_0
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
   STY   __local_check__v5
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .lnot_true@4
   LDA   #$00
   BEQ   .lnot_end@5
.lnot_true@4:
   LDA   #$01
.lnot_end@5:
   STA   __local_check__fail_0
   TYA
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__6
   LDA   #$00
   SEC
   SBC   __local_check__v5
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd8@run0
   STA   __local_check__fail_1
   LDA   __local_check__fail_0
   CMP   __local_check__fail_1
   BNE   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   ORA   #$80
   CMP   #$81
   BNE   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_1
   CMP   #$E0
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v1_0
   CMP   #$04
   BEQ   .if_end@13
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v4_0
   SEC
   SBC   __zpabi_check__v4_0
   STA   __local_check__1
   LDA   __zpabi_check__v3_0
   CMP   __local_check__v5
   LDA   __zpabi_check__v3_1
   SBC   __local_check__6
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   JSR   ckd8@run0
   AND   __local_check__1
   EOR   #$FF
   STA   __local_check__1
   LDA   #$00
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@13
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@15
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v3_1
   CMP   #$FF
   BNE   .jcmp_skip@14
   LDA   __zpabi_check__v3_0
   CMP   #$FF
   BEQ   .if_end@16
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v2_0
   STA   HARGS
   STA   HARGS+4
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   STA   HARGS+5
   LDA   __zpabi_check__v2_2
   STA   HARGS+2
   STA   HARGS+6
   LDA   __zpabi_check__v2_3
   STA   HARGS+3
   STA   HARGS+7
   JSR   sdivmod32
   LDA   __zpabi_check__v3_0
   CMP   __zpabi_check__v3_0
   LDA   __zpabi_check__v3_1
   SBC   __zpabi_check__v3_1
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   JSR   ckd8@run0
   STA   HARGS+4
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+12,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   __zpabi_check__v4_1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAY
   TAX
   LDA   __zpabi_check__v4_0
   CMP   HARGS+8
   LDA   __zpabi_check__v4_1
   SBC   HARGS+9
   TYA
   SBC   HARGS+10
   TXA
   SBC   HARGS+11
   BVC   .jcmp_novf@18
   EOR   #$80
.jcmp_novf@18:
   BPL   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v0_0
   CMP   __local_check__v5
   LDA   __local_check__v0_1
   SBC   __local_check__6
   BVC   .cmp_novf@19
   EOR   #$80
.cmp_novf@19:
   JSR   ckd8@run0
   AND   __local_check__v5
   STA   __local_check__1
   LDA   #$45
   AND   __local_check__v5
   AND   __local_check__1
   CMP   #$01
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

   LDA   #$04
   STA   __zpabi_check__v1_0
   LDA   #$E0
   STA   __zpabi_check__v1_1
   LDA   #$02
   STA   __zpabi_check__v2_0
   LDA   #$FF
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   LDA   #$01
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v4_1
   LDX   #$0E
   LDY   #$FF
   LDA   #$F1
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$04
   STA   __zpabi_ckd__v1_0
   LDA   #$E0
   STA   __zpabi_ckd__v1_1
   LDA   #$02
   STA   __zpabi_ckd__v2_0
   LDA   #$FF
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   LDA   #$01
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v4_1
   LDX   #$0E
   LDY   #$FF
   LDA   #$F1
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
