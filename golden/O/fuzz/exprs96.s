SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v1_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v1_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v1_4	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v3_0	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd__v3_1	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd__v4	EQU	$87
__zpabi_check__v1_4	EQU	$88
__zpabi_ckd11__v0_0	EQU	$88
__zpabi_ckd__v0_0	EQU	$88
__zpabi_check__v3_0	EQU	$89
__zpabi_ckd11__v0_1	EQU	$89
__zpabi_ckd__v0_1	EQU	$89
__zpabi_check__v3_1	EQU	$8A
__zpabi_ckd11__v0_2	EQU	$8A
__zpabi_ckd__v0_2	EQU	$8A
__zpabi_check__v4	EQU	$8B
__zpabi_ckd11__v0_3	EQU	$8B
__zpabi_ckd__v0_3	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd8__v5_0	EQU	$8C
__zpabi_ckd__v5_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd8__v5_1	EQU	$8D
__zpabi_ckd__v5_1	EQU	$8D
__zpabi_check__v5_2	EQU	$8E
__zpabi_ckd8__v5_2	EQU	$8E
__zpabi_ckd__v5_2	EQU	$8E
__zpabi_check__v5_3	EQU	$8F
__zpabi_ckd8__v5_3	EQU	$8F
__zpabi_ckd__v5_3	EQU	$8F
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_check__fail_1	EQU	$94
__local_ckd__fail_1	EQU	$94
__local_check__fail_0	EQU	$95
__local_check__0	EQU	$96
__local_ckd__v2	EQU	$96
__local_check__1	EQU	$97
__local_check__2	EQU	$98
__local_check__3	EQU	$99
__local_ckd8__v4	EQU	$99
__local_ckd9__v2	EQU	$99
__local_check__4	EQU	$9A
__local_ckd8__0	EQU	$9A
__local_ckd9__0	EQU	$9A
__local_check__5	EQU	$9B
__local_ckd11__2	EQU	$9B
__local_check__6	EQU	$9C
__local_ckd11__3	EQU	$9C
__local_check__7	EQU	$9D
__local_ckd11__4	EQU	$9D
__local_ckd8__3	EQU	$9D
__local_ckd8__4	EQU	$9E
__local_check__v2	EQU	$9F
__local_ckd11__r	EQU	$A0
__local_ckd8__6	EQU	$A0
__local_ckd8__r	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v1_4,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__v2 indirect=false in_cycle=false param_regs=,,,,,,,,,Y,,,,,,, changes=__zpabi_check__v1_3
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v1_4,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v2,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,Y,,,,,,,
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v4,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__r,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12 indirect=false in_cycle=false param_regs=A,,,,
; def ckd9 params=__zpabi_ckd9__v2 locals=__local_ckd9__v2,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd11:__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=29
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   CLC
   ADC   __zpabi_ckd8__v5_0
   STA   __local_ckd8__6
   LDA   #$00
   ADC   __zpabi_ckd8__v5_1
   TAY
   LDA   #$00
   ADC   __zpabi_ckd8__v5_2
   STA   __local_ckd8__4
   LDA   #$00
   ADC   __zpabi_ckd8__v5_3
   STA   __local_ckd8__3
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__0
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__v4
   TYA
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+3
   SEC
   LDA   __local_ckd8__4
   LDA   __local_ckd8__3
   SBC   #$80
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   LDA   __local_ckd8__v4
   SBC   #$00
   BCS   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__6
   CMP   #$81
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

   STA   __local_ckd9__v2
   SEC
   SBC   __local_ckd9__v2
   STA   __local_ckd9__0
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd9__0
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   #$08
   CMP   #$08
   BNE   .or_true@4
   LDA   #$89
   CMP   #$89
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v0_0
   CLC
   ADC   __zpabi_ckd11__v0_0
   STA   __local_ckd11__4
   LDA   __zpabi_ckd11__v0_1
   ADC   __zpabi_ckd11__v0_1
   STA   __local_ckd11__3
   LDA   __zpabi_ckd11__v0_2
   ADC   __zpabi_ckd11__v0_2
   STA   __local_ckd11__2
   LDA   __zpabi_ckd11__v0_3
   ADC   __zpabi_ckd11__v0_3
   LDX   __local_ckd11__3
   STX   __local_ckd11__r+1
   LDX   __local_ckd11__2
   STX   __local_ckd11__r+2
   STA   __local_ckd11__r+3
   BCS   .or_true@6
   LDA   __local_ckd11__4
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
   LDA   __zpabi_ckd__v4
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __local_ckd__v2
   JSR   ckd9
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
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

   STY   __local_check__v2
   LDA   __zpabi_check__v1_0
   CMP   #$39
   LDA   __zpabi_check__v1_1
   SBC   #$66
   LDA   __zpabi_check__v1_2
   SBC   #$8B
   LDA   __zpabi_check__v1_3
   SBC   #$E8
   LDA   __zpabi_check__v1_4
   SBC   #$07
   LDA   #$00
   SBC   #$F8
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   LDA   __zpabi_check__v5_3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_0
   STA   __local_check__6
   LDA   __zpabi_check__v1_1
   STA   __local_check__5
   LDA   __zpabi_check__v1_2
   STA   __local_check__4
   LDA   __zpabi_check__v1_4
   AND   #$03
   STA   __local_check__7
   LDA   __zpabi_check__v3_1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   __zpabi_check__v3_0
   STA   HARGS+4
   LDA   __zpabi_check__v3_1
   STA   HARGS+5
   JSR   mul32
   LDA   __local_check__6
   ORA   HARGS+8
   STA   __local_check__6
   LDA   __local_check__5
   ORA   HARGS+9
   STA   __local_check__5
   LDA   __local_check__4
   ORA   HARGS+10
   STA   __local_check__4
   LDA   __zpabi_check__v1_3
   ORA   HARGS+11
   STA   __local_check__3
   LDA   __local_check__7
   STA   __local_check__2
   LDA   __local_check__v2
   AND   __zpabi_check__v4
   STA   __local_check__1
   LDA   __zpabi_check__v0_0
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@7
   LDA   __local_check__1
   CMP   __zpabi_check__v0_0
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   STA   HARGS+8
   LDA   __local_check__6
   STA   HARGS
   LDA   __local_check__5
   STA   HARGS+1
   LDA   __local_check__4
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS+3
   LDA   __local_check__2
   JSR   check@run0
   JSR   asl64
   LDA   HARGS+13
   AND   #$03
   CMP   #$02
   BNE   .jcmp_skip@9
   LDA   HARGS+12
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   HARGS+10
   CMP   #$80
   BNE   .jcmp_skip@9
   LDA   HARGS+9
   BEQ   .if_end@13
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v5_3
   BNE   .jcmp_skip@10
   LDA   __zpabi_check__v5_2
   BNE   .jcmp_skip@10
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@10
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .if_end@14
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v1_0
   CMP   #$01
   LDA   __zpabi_check__v1_1
   SBC   #$00
   LDA   __zpabi_check__v1_2
   SBC   #$00
   LDA   __zpabi_check__v1_3
   SBC   #$00
   LDA   __zpabi_check__v1_4
   SBC   #$00
   BCC   .check@ssa_block@6
   LDA   __zpabi_check__v0_0
   ORA   __zpabi_check__v0_1
   ORA   __zpabi_check__v0_2
   ORA   __zpabi_check__v0_3
   BEQ   .if_end@17
.check@ssa_block@6:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v0_0
   STA   HARGS
   LDA   __zpabi_check__v0_1
   STA   HARGS+1
   LDA   __zpabi_check__v0_2
   STA   HARGS+2
   LDA   __zpabi_check__v0_3
   STA   HARGS+3
   LDA   __zpabi_check__v1_0
   STA   HARGS+8
   LDA   __zpabi_check__v1_1
   STA   HARGS+9
   LDA   __zpabi_check__v1_2
   STA   HARGS+10
   LDA   __zpabi_check__v1_3
   STA   HARGS+11
   LDA   __zpabi_check__v1_4
   STA   HARGS+12
   LDA   #$00
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+20
   AND   #$03
   STA   __local_check__4
   LDA   __zpabi_check__v4
   BEQ   .and_false@18
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BEQ   .and_false@18
   LDA   #$01
.and_false@18:
.and_end@19:
   STA   __local_check__3
   LDA   __zpabi_check__v5_0
   EOR   #$26
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   EOR   #$7E
   TAY
   LDA   __zpabi_check__v5_2
   EOR   #$DC
   STA   HARGS+10
   LDA   __zpabi_check__v5_3
   EOR   #$E8
   STA   HARGS+11
   LDA   __local_check__3
   ORA   __local_check__1
   STA   HARGS+8
   TYA
   STA   HARGS+9
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   __local_check__4
   JSR   check@run0
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+24
   ORA   HARGS+25
   ORA   HARGS+26
   ORA   HARGS+27
   ORA   HARGS+28
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v3_1
   CMP   #$80
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v3_0
   BEQ   .if_end@21
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v0_0
   SEC
   SBC   #$FF
   TAY
   LDA   __zpabi_check__v0_1
   SBC   #$00
   STA   __local_check__3
   LDA   __zpabi_check__v0_2
   SBC   #$00
   STA   __local_check__2
   LDA   __zpabi_check__v0_3
   SBC   #$00
   STA   __local_check__1
   LDA   #$00
   SBC   #$00
   AND   #$03
   STA   __local_check__0
   TYA
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BNE   .if_end@24
   CMP   __zpabi_check__v1_4
   BNE   .cmp_end@13
   CMP   __zpabi_check__v1_3
   BNE   .cmp_end@13
   CMP   __zpabi_check__v1_2
   BNE   .cmp_end@13
   LDA   #$23
   CMP   __zpabi_check__v1_1
   BNE   .thread@1
   LDA   #$45
   CMP   __zpabi_check__v1_0
   BEQ   .cmp_true@12
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   TAX
   LDY   #$00
   LDA   #$46
   ORA   __zpabi_check__v0_0
   STA   __local_check__4
   LDA   #$79
   ORA   __zpabi_check__v0_1
   STA   __local_check__3
   LDA   #$37
   ORA   __zpabi_check__v0_2
   STA   __local_check__2
   LDA   #$AC
   ORA   __zpabi_check__v0_3
   STA   __local_check__1
   TXA
   EOR   __local_check__4
   TAX
   TYA
   EOR   __local_check__3
   STA   __local_check__3
   TYA
   EOR   __local_check__2
   STA   __local_check__2
   TYA
   EOR   __local_check__1
   STA   __local_check__1
   TYA
   EOR   #$02
   STA   __local_check__0
   TXA
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BNE   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   #$07
   ORA   __zpabi_check__v4
   STA   HARGS
   LDA   __zpabi_check__v4
   STA   HARGS+1
   JSR   udivmod8
   LDY   #$00
   LDA   HARGS+2
   CLC
   ADC   __zpabi_check__v1_0
   STA   __local_check__4
   TYA
   ADC   __zpabi_check__v1_1
   STA   __local_check__3
   TYA
   ADC   __zpabi_check__v1_2
   STA   __local_check__2
   TYA
   ADC   __zpabi_check__v1_3
   STA   __local_check__1
   TYA
   ADC   __zpabi_check__v1_4
   AND   #$03
   CMP   #$02
   BNE   .jcmp_skip@15
   LDA   __local_check__1
   BNE   .jcmp_skip@15
   LDA   __local_check__2
   BNE   .jcmp_skip@15
   LDA   __local_check__3
   BNE   .jcmp_skip@15
   LDA   __local_check__4
   CMP   #$01
   BEQ   .if_end@25
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   RTS

main:
   SUBROUTINE

   LDA   #$02
   STA   __zpabi_check__v1_4
   LDA   #$80
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4
   LDA   #$01
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDY   #$B2
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$02
   STA   __zpabi_ckd__v1_4
   LDA   #$80
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v4
   LDA   #$01
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   LDY   #$B2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
