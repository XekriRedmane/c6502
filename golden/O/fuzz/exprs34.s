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
__zpabi_check__v0_4	EQU	$84
__zpabi_ckd__v0_4	EQU	$84
__zpabi_check__v0_5	EQU	$85
__zpabi_ckd__v0_5	EQU	$85
__zpabi_check__v0_6	EQU	$86
__zpabi_ckd__v0_6	EQU	$86
__zpabi_check__v2	EQU	$87
__zpabi_ckd__v2	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd__v4_0	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd__v4_1	EQU	$89
__zpabi_check__v3_2	EQU	$8A
__zpabi_ckd__v5	EQU	$8A
__zpabi_check__v3_3	EQU	$8B
__zpabi_ckd11__v3_0	EQU	$8B
__zpabi_ckd__v3_0	EQU	$8B
__zpabi_check__v4_0	EQU	$8C
__zpabi_ckd11__v3_1	EQU	$8C
__zpabi_ckd__v3_1	EQU	$8C
__zpabi_check__v4_1	EQU	$8D
__zpabi_ckd11__v3_2	EQU	$8D
__zpabi_ckd__v3_2	EQU	$8D
__zpabi_check__v5	EQU	$8E
__zpabi_ckd11__v3_3	EQU	$8E
__zpabi_ckd__v3_3	EQU	$8E
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_check__fail_1	EQU	$93
__local_ckd__fail_1	EQU	$93
__local_check__fail_0	EQU	$94
__local_check__0	EQU	$95
__local_ckd__0	EQU	$95
__local_check__1	EQU	$96
__local_check__2	EQU	$97
__local_ckd10__v4	EQU	$97
__local_ckd8__v4	EQU	$97
__local_ckd9__0	EQU	$97
__local_check__3	EQU	$98
__local_ckd11__1	EQU	$98
__local_ckd8__0	EQU	$98
__local_ckd9__v5	EQU	$98
__local_check__4	EQU	$99
__local_ckd10__1	EQU	$99
__local_ckd8__1	EQU	$99
__local_ckd9__1	EQU	$99
__local_check__5	EQU	$9A
__local_ckd10__2	EQU	$9A
__local_ckd8__2	EQU	$9A
__local_check__6	EQU	$9B
__local_ckd8__3	EQU	$9B
__local_check__7	EQU	$9C
__local_ckd8__4	EQU	$9C
__local_ckd9__r	EQU	$9C
__local_check__8	EQU	$9D
__local_ckd10__r	EQU	$9D
__local_ckd8__5	EQU	$9D
__local_check__9	EQU	$9E
__local_ckd8__6	EQU	$9E
__local_check__10	EQU	$9F
__local_ckd8__7	EQU	$9F
__local_check__11	EQU	$A0
__local_ckd8__8	EQU	$A0
__local_check__v1	EQU	$A1
__local_ckd8__9	EQU	$A1
__local_ckd8__r	EQU	$A2

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v0_4,__zpabi_check__v0_5,__zpabi_check__v0_6,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__v1 indirect=false in_cycle=false param_regs=,,,,,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v0_4,__zpabi_ckd__v0_5,__zpabi_ckd__v0_6,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__v4,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3,__zpabi_ckd11__v5 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__v5,__local_ckd11__r indirect=false in_cycle=false param_regs=,,,,Y
; def ckd8 params=__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v5 locals=__local_ckd9__0,__local_ckd9__v5,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v4
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__8
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__9
   LDA   __local_ckd8__v4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd8__v4
   STA   HARGS
   LDA   #$62
   STA   HARGS+8
   LDA   #$D2
   STA   HARGS+9
   LDA   #$3D
   STA   HARGS+10
   LDA   #$B8
   STA   HARGS+11
   LDA   #$00
   STA   HARGS+12
   LDY   #$00
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd8__7
   LDA   HARGS+17
   STA   __local_ckd8__6
   LDA   HARGS+18
   STA   __local_ckd8__5
   LDA   HARGS+19
   STA   __local_ckd8__4
   LDA   HARGS+20
   STA   __local_ckd8__3
   LDA   HARGS+21
   STA   __local_ckd8__2
   LDA   HARGS+22
   STA   __local_ckd8__1
   LDA   HARGS+23
   STA   __local_ckd8__v4
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__6
   INY
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__v4
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__0
   LDA   #$FF
   CMP   __local_ckd8__7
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
   SBC   __local_ckd8__v4
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__0
   BNE   .or_true@0
   LDA   __local_ckd8__r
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

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v5
   ORA   #$00
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd9__0
   LDA   #$01
   CLC
   ADC   __local_ckd9__v5
   STA   __local_ckd9__1
   LDA   #$00
   ADC   __local_ckd9__0
   STA   __local_ckd9__v5
   LDA   #$00
   BVC   .ckd_novf@5
   LDA   #$01
.ckd_novf@5:
   TAY
   LDA   __local_ckd9__v5
   STA   __local_ckd9__r+1
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$02
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v4
   ORA   #$00
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd10__2
   LDA   __local_ckd10__v4
   CLC
   ADC   #$7E
   STA   __local_ckd10__1
   BCC   .carry_inc@0
   INC   __local_ckd10__2
.carry_inc@0:
   LDA   __local_ckd10__2
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_ckd10__r+3
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+1
   BMI   .or_true@4
   LDA   __local_ckd10__r+3
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__1
   CMP   #$7E
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v3_0
   CMP   #$08
   LDA   __zpabi_ckd11__v3_1
   SBC   #$00
   LDA   __zpabi_ckd11__v3_2
   SBC   #$00
   LDA   __zpabi_ckd11__v3_3
   SBC   #$00
   LDA   #$0A
   ADC   #$00
   STA   __local_ckd11__1
   TYA
   SEC
   SBC   #$0B
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   __local_ckd11__1
   STA   __local_ckd11__1
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd11__1
   CMP   #$0A
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd__v4_1
   LDA   __zpabi_ckd__v4_0
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __zpabi_ckd__v5
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v4_1
   LDA   __zpabi_ckd__v4_0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDY   __zpabi_ckd__v5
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

   STY   __local_check__v1
   LDA   __zpabi_check__v2
   CMP   #$80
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
   TYA
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__11
   TYA
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__10
   STA   __local_check__9
   STA   __local_check__7
   LDA   __zpabi_check__v3_0
   AND   __local_check__v1
   STA   HARGS
   LDA   __zpabi_check__v3_1
   AND   __local_check__10
   STA   HARGS+1
   LDA   __zpabi_check__v3_2
   AND   __local_check__9
   STA   HARGS+2
   LDA   __zpabi_check__v3_3
   AND   __local_check__7
   STA   HARGS+3
   LDA   __zpabi_check__v0_0
   STA   HARGS+4
   JSR   lsr32
   LDA   #$00
   CMP   HARGS+5
   SBC   HARGS+6
   LDA   #$00
   SBC   HARGS+7
   LDA   #$80
   SBC   HARGS+8
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v5
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__8
   LDA   __zpabi_check__v5
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__6
   STA   __local_check__5
   STA   __local_check__4
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v5
   STA   HARGS
   JSR   check@run0
   JSR   mul32
   LDA   __zpabi_check__v3_0
   CLC
   SBC   HARGS+8
   LDA   __zpabi_check__v3_1
   SBC   HARGS+9
   LDA   __zpabi_check__v3_2
   SBC   HARGS+10
   LDA   __zpabi_check__v3_3
   SBC   HARGS+11
   LDA   #$00
   ROL
   EOR   #$FF
   CLC
   ADC   __zpabi_check__v3_0
   LDA   __zpabi_check__v3_1
   SBC   #$00
   LDA   __zpabi_check__v3_2
   SBC   #$00
   LDA   __zpabi_check__v3_3
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v5
   STA   HARGS
   LDA   __local_check__6
   STA   HARGS+1
   LDA   __local_check__5
   STA   HARGS+2
   LDA   __local_check__4
   STA   HARGS+3
   JSR   check@run0
   JSR   udivmod32
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+12,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   __local_check__v1
   STA   HARGS+4
   LDA   __local_check__10
   STA   HARGS+5
   LDA   __local_check__9
   STA   HARGS+6
   LDA   __local_check__7
   STA   HARGS+7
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
   BNE   .jcmp_skip@20
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@20
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@20
   LDA   __local_check__3
   CMP   #$FF
   BEQ   .if_end@18
.jcmp_skip@20:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v0_6
   ASL
   LDA   #$00
   ROL
   TAX
   LDA   __zpabi_check__v5
   STA   __local_check__0
   LDA   __local_check__8
   STA   __local_check__1
   CPX   #$00
   BEQ   .shift_done@22
.shift_loop@21:
   LDA   __local_check__1
   ASL
   ROR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@21
.shift_done@22:
   LDA   __local_check__1
   BNE   .jcmp_skip@23
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@23:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __local_check__v1
   CLC
   SBC   __zpabi_check__v3_0
   LDA   __local_check__10
   SBC   __zpabi_check__v3_1
   LDA   __local_check__9
   SBC   __zpabi_check__v3_2
   LDA   __local_check__7
   SBC   __zpabi_check__v3_3
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   #$FF
   CMP   __zpabi_check__v0_6
   BNE   .thread@0
   CMP   __zpabi_check__v0_5
   BNE   .thread@0
   CMP   __zpabi_check__v0_4
   BNE   .thread@0
   CMP   __zpabi_check__v0_3
   BNE   .thread@0
   CMP   __zpabi_check__v0_2
   BNE   .thread@0
   CMP   __zpabi_check__v0_1
   BNE   .thread@0
   CMP   __zpabi_check__v0_0
   BEQ   .cmp_true@24
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@25
.cmp_true@24:
   LDA   #$01
.cmp_end@25:
   CMP   __local_check__1
   BNE   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v0_0
   EOR   __zpabi_check__v2
   STA   __local_check__7
   LDA   __zpabi_check__v0_1
   STA   __local_check__6
   LDA   __zpabi_check__v0_2
   STA   __local_check__5
   LDA   __zpabi_check__v0_3
   STA   __local_check__4
   LDA   __zpabi_check__v2
   BEQ   .and_false@21
   LDA   #$01
   STA   __local_check__3
   LDA   #$00
   BEQ   .and_end@22
.and_false@21:
   STA   __local_check__3
.and_end@22:
   STA   __local_check__2
   LDA   __local_check__v1
   STA   HARGS
   LDA   __local_check__11
   STA   HARGS+1
   LDA   __zpabi_check__v5
   STA   HARGS+2
   LDA   __local_check__8
   STA   HARGS+3
   JSR   sdivmod16
   LDA   __local_check__3
   EOR   HARGS+6
   STA   __local_check__3
   LDA   __local_check__2
   EOR   HARGS+7
   STA   __local_check__2
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __local_check__7
   CLC
   SBC   __local_check__3
   LDA   __local_check__6
   SBC   __local_check__2
   LDA   __local_check__5
   SBC   __local_check__1
   LDA   __local_check__4
   SBC   __local_check__0
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v3_0
   STA   HARGS+4
   LDA   __zpabi_check__v3_1
   STA   HARGS+5
   LDA   __zpabi_check__v3_2
   STA   HARGS+6
   LDA   __zpabi_check__v3_3
   STA   HARGS+7
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v0_4
   STA   __zpabi_check__v0_5
   STA   __zpabi_check__v0_6
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v4_0
   LDA   #$80
   STA   __zpabi_check__v2
   STA   __zpabi_check__v4_1
   LDA   #$01
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5
   LDY   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v0_4
   STA   __zpabi_ckd__v0_5
   STA   __zpabi_ckd__v0_6
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   STA   __zpabi_ckd__v4_0
   LDA   #$80
   STA   __zpabi_ckd__v2
   STA   __zpabi_ckd__v4_1
   LDA   #$01
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5
   LDY   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
