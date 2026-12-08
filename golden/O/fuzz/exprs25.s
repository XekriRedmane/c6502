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
__zpabi_check__v3	EQU	$84
__zpabi_ckd__v3	EQU	$84
__zpabi_check__v4	EQU	$85
__zpabi_ckd__v4	EQU	$85
__zpabi_check__v5_0	EQU	$86
__zpabi_ckd8__v5_0	EQU	$86
__zpabi_ckd__v5_0	EQU	$86
__zpabi_check__v5_1	EQU	$87
__zpabi_ckd8__v5_1	EQU	$87
__zpabi_ckd__v5_1	EQU	$87
__zpabi_check__v5_2	EQU	$88
__zpabi_ckd8__v5_2	EQU	$88
__zpabi_ckd__v5_2	EQU	$88
__zpabi_check__v5_3	EQU	$89
__zpabi_ckd8__v5_3	EQU	$89
__zpabi_ckd__v5_3	EQU	$89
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
__local_check__3	EQU	$93
__local_ckd__v0_1	EQU	$93
__local_check__4	EQU	$94
__local_ckd__v0_0	EQU	$94
__local_check__5	EQU	$95
__local_ckd11__0	EQU	$95
__local_check__6	EQU	$96
__local_ckd11__1	EQU	$96
__local_ckd8__v0_0	EQU	$96
__local_ckd9__0	EQU	$96
__local_check__7	EQU	$97
__local_ckd10__v0_0	EQU	$97
__local_ckd8__1	EQU	$97
__local_check__8	EQU	$98
__local_ckd8__2	EQU	$98
__local_check__9	EQU	$99
__local_ckd11__v4	EQU	$99
__local_ckd8__3	EQU	$99
__local_check__v1	EQU	$9A
__local_ckd11__r	EQU	$9A
__local_ckd8__4	EQU	$9A
__local_check__v0_1	EQU	$9B
__local_ckd8__5	EQU	$9B
__local_check__v0_0	EQU	$9C
__local_ckd8__6	EQU	$9C
__local_ckd8__v0_1	EQU	$9F
__local_ckd8__r	EQU	$A0

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__v1,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v1 locals=__local_ckd10__v0_1,__local_ckd10__v1,__local_ckd10__v0_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false param_regs=A,X,Y
; def ckd11 params=__zpabi_ckd11__v4 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__v4,__local_ckd11__r indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__0,__local_ckd8__v0_0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__v0_1,__local_ckd8__r,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd9 params=__zpabi_ckd9__v1 locals=__local_ckd9__v1,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run1 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run2 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v0_0
   LDA   __zpabi_ckd8__v5_0
   CMP   #$13
   LDA   __zpabi_ckd8__v5_1
   SBC   #$00
   LDA   __zpabi_ckd8__v5_2
   SBC   #$00
   LDA   __zpabi_ckd8__v5_3
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0C
   CLC
   ADC   __local_ckd8__v0_0
   STA   __local_ckd8__6
   TXA
   ADC   #$00
   STA   __local_ckd8__v0_1
   JSR   ckd8@run1
   STA   __local_ckd8__5
   JSR   ckd8@run1
   STA   __local_ckd8__4
   JSR   ckd8@run1
   STA   __local_ckd8__3
   JSR   ckd8@run1
   STA   __local_ckd8__2
   JSR   ckd8@run1
   STA   __local_ckd8__1
   JSR   ckd8@run1
   STA   __local_ckd8__v0_0
   LDA   #$00
   BVC   .ckd_novf@1
   LDA   #$01
.ckd_novf@1:
   TAY
   LDA   __local_ckd8__v0_1
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__5
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+4
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+5
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+6
   LDA   __local_ckd8__v0_0
   STA   __local_ckd8__r+7
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$C4
   BNE   .or_true@0
   LDA   __local_ckd8__6
   CMP   #$C7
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

ckd8@run1:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd9:
   SUBROUTINE

   CMP   #$0B
   LDA   #$07
   ADC   #$00
   STA   __local_ckd9__0
   SEC
   JSR   ckd9@run2
   SBC   #$00
   JSR   ckd9@run2
   ROL
   EOR   #$01
   LDY   #$00
   ORA   #$00
   BNE   .or_true@2
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__0
   CMP   #$08
   BNE   .or_true@2
   TYA
   LDX   #$00
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run2:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   RTS

ckd10:
   SUBROUTINE

   CMP   #$04
   TXA
   SBC   #$00
   TYA
   ADC   #$00
   STA   __local_ckd10__v0_0
   JSR   ckd8@run1
   BCS   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__v0_0
   CMP   #$81
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v4
   SEC
   SBC   #$03
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd11__0
   LDA   __local_ckd11__v4
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd11__1
   LDA   __local_ckd11__v4
   CLC
   ADC   __local_ckd11__0
   BCC   .carry_inc@0
   INC   __local_ckd11__1
   CLC
.carry_inc@0:
   ADC   #$02
   BCC   .carry_inc@1
   INC   __local_ckd11__1
.carry_inc@1:
   STA   __local_ckd11__r
   LDA   __local_ckd11__1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$98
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
   STY   __local_ckd__v1
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __local_ckd__v1
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v0_0
   LDX   __local_ckd__v0_1
   LDY   __local_ckd__v1
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v4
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
   STY   __local_check__v1
   LDA   __zpabi_check__v3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_check__9
   LDA   __zpabi_check__v3
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__0
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   #$00
   CLC
   SBC   __zpabi_check__v3
   LDA   #$80
   SBC   __local_check__0
   LDA   #$00
   SBC   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__fail_1
   LDA   #$00
   ROL
   ORA   __zpabi_check__v3
   TAY
   LDA   __local_check__v0_0
   EOR   #$FE
   STA   __local_check__fail_0
   TXA
   EOR   #$FF
   STA   __local_check__fail_1
   TYA
   CMP   __local_check__fail_0
   LDA   __local_check__9
   SBC   __local_check__fail_1
   LDA   #$00
   ROL
   CMP   #$01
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
   LDA   __zpabi_check__v4
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   TAY
   LDA   __zpabi_check__v3
   CMP   #$02
   LDA   __local_check__9
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   __zpabi_check__v4
   CMP   __local_check__v1
   TYA
   SBC   #$00
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   LDX   __local_check__1
   STX   HARGS
   JSR   umul8x8
   TAY
   SEC
   LDA   #$00
   SBC   __zpabi_check__v5_0
   STA   __local_check__3
   LDA   #$00
   SBC   __zpabi_check__v5_1
   STA   __local_check__2
   LDA   #$00
   SBC   __zpabi_check__v5_2
   STA   __local_check__1
   LDA   #$00
   SBC   __zpabi_check__v5_3
   STA   __local_check__0
   LDA   HARGS+1
   EOR   __local_check__3
   STA   __local_check__3
   TYA
   EOR   __local_check__2
   STA   __local_check__2
   LDA   #$00
   EOR   __local_check__1
   STA   __local_check__1
   LDA   #$00
   EOR   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   __local_check__3
   CMP   #$F4
   BEQ   .if_end@13
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v4
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__8
   STA   __local_check__7
   STA   __local_check__6
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v4
   STA   HARGS
   JSR   check@run0
   JSR   mul32
   SEC
   LDA   #$00
   SBC   HARGS+8
   TAY
   LDA   #$00
   SBC   HARGS+9
   STA   __local_check__2
   LDA   #$00
   SBC   HARGS+10
   STA   __local_check__1
   LDA   #$00
   SBC   HARGS+11
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __local_check__v0_0
   EOR   #$FF
   STA   __local_check__5
   LDA   __local_check__v0_1
   EOR   #$FF
   STA   __local_check__4
   LDA   __local_check__v0_0
   CLC
   ADC   #$7F
   STA   __local_check__3
   LDA   __local_check__v0_1
   ADC   #$00
   STA   __local_check__2
   JSR   ckd8@run1
   STA   __local_check__1
   JSR   ckd8@run1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@16
   CMP   __local_check__1
   BNE   .cmp_end@16
   LDA   __local_check__4
   CMP   __local_check__2
   BNE   .thread@0
   LDA   __local_check__5
   CMP   __local_check__3
   BEQ   .cmp_true@15
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   STA   __local_check__4
   LDA   __local_check__v1
   SEC
   SBC   __zpabi_check__v3
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__9
   STA   __local_check__0
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__1
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   LDA   __zpabi_check__v5_3
   STA   HARGS+7
   JSR   sdivmod32
   LDA   __local_check__4
   CMP   HARGS+12
   LDA   #$00
   SBC   HARGS+13
   LDA   #$00
   SBC   HARGS+14
   LDA   #$00
   SBC   HARGS+15
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v4
   STA   HARGS
   LDA   __local_check__8
   STA   HARGS+1
   LDA   __local_check__7
   STA   HARGS+2
   LDA   __local_check__6
   STA   HARGS+3
   JSR   check@run0
   JSR   udivmod32
   LDA   HARGS+15
   CMP   #$7F
   BNE   .jcmp_skip@21
   LDA   HARGS+14
   CMP   #$FF
   BNE   .jcmp_skip@21
   LDA   HARGS+13
   CMP   #$FF
   BNE   .jcmp_skip@21
   LDA   HARGS+12
   CMP   #$96
   BEQ   .if_end@16
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __local_check__v1
   CMP   #$80
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v0_1
   CMP   #$C4
   BNE   .jcmp_skip@22
   LDA   __local_check__v0_0
   CMP   #$BB
   BEQ   .if_end@19
.jcmp_skip@22:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v2_0
   STA   HARGS+4
   LDA   __zpabi_check__v2_1
   STA   HARGS+5
   LDA   __zpabi_check__v2_2
   STA   HARGS+6
   LDA   __zpabi_check__v2_3
   STA   HARGS+7
   RTS

main:
   SUBROUTINE

   LDA   #$80
   STA   __zpabi_check__v2_3
   LDA   #$FF
   STA   __zpabi_check__v3
   LDA   #$96
   STA   __zpabi_check__v4
   LDA   #$0B
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDX   #$C4
   LDY   #$80
   LDA   #$BB
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$80
   STA   __zpabi_ckd__v2_3
   LDA   #$FF
   STA   __zpabi_ckd__v3
   LDA   #$96
   STA   __zpabi_ckd__v4
   LDA   #$0B
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   LDX   #$C4
   LDY   #$80
   LDA   #$BB
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
