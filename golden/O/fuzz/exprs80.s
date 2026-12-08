SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd__v5_0	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd__v5_1	EQU	$85
__zpabi_check__v5_0	EQU	$86
__zpabi_ckd__v5_2	EQU	$86
__zpabi_check__v5_1	EQU	$87
__zpabi_ckd__v5_3	EQU	$87
__zpabi_check__v5_2	EQU	$88
__zpabi_ckd9__v2_0	EQU	$88
__zpabi_ckd__v2_0	EQU	$88
__zpabi_check__v5_3	EQU	$89
__zpabi_ckd9__v2_1	EQU	$89
__zpabi_ckd__v2_1	EQU	$89
__local_main__2	EQU	$8C
__local_main__3	EQU	$8D
__local_check__fail_1	EQU	$8E
__local_ckd__fail_1	EQU	$8E
__local_check__fail_0	EQU	$8F
__local_check__0	EQU	$90
__local_ckd__0	EQU	$90
__local_check__v4	EQU	$91
__local_ckd__v0_1	EQU	$92
__local_check__2	EQU	$93
__local_ckd__v0_0	EQU	$93
__local_check__3	EQU	$94
__local_ckd10__v0_0	EQU	$94
__local_ckd8__v2_1	EQU	$94
__local_ckd9__0	EQU	$94
__local_check__4	EQU	$95
__local_ckd10__0	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__0	EQU	$95
__local_ckd9__v1_1	EQU	$95
__local_check__v0_1	EQU	$96
__local_ckd10__1	EQU	$96
__local_ckd11__v0_1	EQU	$96
__local_ckd8__1	EQU	$96
__local_ckd9__v1_0	EQU	$96
__local_check__v0_0	EQU	$97
__local_ckd10__2	EQU	$97
__local_ckd11__v0_0	EQU	$97
__local_ckd9__1	EQU	$97
__local_ckd11__r	EQU	$98
__local_ckd8__3	EQU	$98
__local_ckd9__2	EQU	$98
__local_ckd8__4	EQU	$99
__local_ckd10__v0_1	EQU	$9A
__local_ckd8__r	EQU	$9A
__local_ckd10__r	EQU	$9B
__local_ckd9__6	EQU	$9C
__local_ckd9__r	EQU	$9F

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__v4,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1 locals=__local_ckd10__v0_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__v0_1,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__v0_1,__local_ckd11__v0_0,__local_ckd11__r indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v2_0,__zpabi_ckd8__v2_1 locals=__local_ckd8__v2_1,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 locals=__local_ckd9__0,__local_ckd9__v1_1,__local_ckd9__v1_0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__r,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16 indirect=false in_cycle=false param_regs=A,X,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 live=ckd:ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   HARGS
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__3
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__4
   STX   HARGS+1
   LDA   #$3C
   STA   HARGS+4
   LDA   #$3F
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd8__1
   LDA   HARGS+10
   STA   __local_ckd8__0
   LDA   HARGS+11
   STA   __local_ckd8__v2_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__3),Y
   LDA   __local_ckd8__1
   INY
   STA   (__local_ckd8__3),Y
   SEC
   LDA   __local_ckd8__0
   SBC   #$01
   LDA   __local_ckd8__v2_1
   SBC   #$00
   BCS   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$3F
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$3C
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

   STA   __local_ckd9__v1_0
   STX   __local_ckd9__v1_1
   LDA   __zpabi_ckd9__v2_0
   CMP   #$13
   LDA   __zpabi_ckd9__v2_1
   SBC   #$00
   LDA   #$0D
   ADC   #$00
   SEC
   SBC   __local_ckd9__v1_0
   STA   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__v1_1
   TAY
   JSR   ckd9@run0
   TAX
   JSR   ckd9@run0
   PHA
   JSR   ckd9@run0
   STA   __local_ckd9__2
   JSR   ckd9@run0
   STA   __local_ckd9__1
   JSR   ckd9@run0
   STA   __local_ckd9__v1_0
   JSR   ckd9@run0
   STA   __local_ckd9__v1_1
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd9__0
   TYA
   STA   __local_ckd9__r+1
   TXA
   STA   __local_ckd9__r+2
   PLA
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+4
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+5
   LDA   __local_ckd9__v1_0
   STA   __local_ckd9__r+6
   LDA   __local_ckd9__v1_1
   STA   __local_ckd9__r+7
   LDA   __local_ckd9__0
   BNE   .or_true@2
   LDA   __local_ckd9__r+7
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__6
   CMP   #$0C
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0_0
   STX   __local_ckd10__v0_1
   TXA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   LDA   __local_ckd10__v0_0
   CLC
   ADC   #$11
   STA   __local_ckd10__v0_0
   BCC   .carry_inc@0
   INC   __local_ckd10__v0_1
   BNE   .carry_inc@0
   INC   __local_ckd10__2
   BNE   .carry_inc@0
   INC   __local_ckd10__1
.carry_inc@0:
   STA   __local_ckd10__r
   CMP   #$80
   LDA   __local_ckd10__v0_1
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   LDA   __local_ckd10__1
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__0
   LDA   #$7F
   CMP   __local_ckd10__v0_0
   LDA   #$00
   SBC   __local_ckd10__v0_1
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__1
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__0
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$11
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v0_0
   STX   __local_ckd11__v0_1
   STA   __local_ckd11__r
   CMP   #$80
   TXA
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$7F
   CMP   __local_ckd11__v0_0
   LDA   #$00
   SBC   __local_ckd11__v0_1
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
   LDX   __zpabi_ckd9__v2_1
   LDA   __zpabi_ckd9__v2_0
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v4
   TYA
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__0
   SEC
   LDA   #$00
   SBC   __local_check__v4
   STA   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   __local_check__fail_0
   CMP   #$FD
   BNE   .jcmp_skip@8
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@8:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$7F
   CLC
   ADC   __zpabi_check__v2_0
   STA   __local_check__2
   LDA   #$00
   ADC   __zpabi_check__v2_1
   TAY
   LDA   __zpabi_check__v3_0
   SEC
   SBC   __local_check__v4
   STA   __local_check__v4
   LDA   __zpabi_check__v3_1
   SBC   __local_check__0
   STA   __local_check__0
   TYA
   CMP   __local_check__0
   BNE   .thread@0
   LDA   __local_check__2
   CMP   __local_check__v4
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __local_check__0
   LDA   __zpabi_check__v3_0
   CMP   __local_check__0
   LDA   __zpabi_check__v3_1
   SBC   #$00
   BCS   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v1_0
   CLC
   ADC   __zpabi_check__v3_0
   STA   __local_check__v4
   LDA   __zpabi_check__v1_1
   ADC   __zpabi_check__v3_1
   BNE   .jcmp_skip@12
   LDA   __local_check__v4
   CMP   #$02
   BEQ   .if_end@14
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   JSR   check@run1
   LDA   __zpabi_check__v1_0
   STA   HARGS+2
   LDA   __zpabi_check__v1_1
   STA   HARGS+3
   JSR   mul16
   LDA   #$01
   CLC
   SBC   HARGS+4
   LDA   #$00
   SBC   HARGS+5
   LDA   #$00
   ROL
   LDX   __zpabi_check__v2_0
   BEQ   .shift_done@14
.shift_loop@13:
   LSR
   DEX
   BNE   .shift_loop@13
.shift_done@14:
   ORA   #$00
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$00
   CMP   __zpabi_check__v5_3
   BNE   .cmp_true@15
   CMP   __zpabi_check__v5_2
   BNE   .cmp_true@15
   CMP   __zpabi_check__v5_1
   BNE   .cmp_true@15
   CMP   __zpabi_check__v5_0
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   AND   __zpabi_check__v1_0
   STA   __local_check__0
   LDA   #$00
   STA   __local_check__v4
   SEC
   SBC   __zpabi_check__v5_0
   TAX
   BEQ   .shift_done@19
.shift_loop@18:
   ASL   __local_check__0
   ROL   __local_check__v4
   DEX
   BNE   .shift_loop@18
.shift_done@19:
   LDA   __local_check__0
   ORA   __local_check__v4
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$FF
   ORA   __zpabi_check__v3_0
   STA   HARGS+2
   LDA   #$FF
   ORA   __zpabi_check__v3_1
   STA   HARGS+3
   JSR   check@run1
   JSR   udivmod16
   LDX   HARGS+6
   LDA   #$80
   CPX   #$00
   BEQ   .check@ssa_block@8
.shift_loop@20:
   LSR
   DEX
   BNE   .shift_loop@20
   CMP   #$40
   BEQ   .if_end@19
.check@ssa_block@8:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   #$02
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   STA   __local_check__4
   LDA   HARGS+9
   STA   __local_check__3
   LDA   HARGS+10
   STA   __local_check__2
   LDA   HARGS+11
   STA   __local_check__v4
   LDA   __zpabi_check__v2_0
   STA   HARGS
   STA   HARGS+2
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   __zpabi_check__v2_0
   CMP   __local_check__4
   LDA   #$00
   SBC   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   LDA   #$00
   SBC   __local_check__v4
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__v4
   LDA   __local_check__v0_1
   CMP   HARGS+5
   BNE   .cmp_true@23
   LDA   __local_check__v0_0
   LDX   #$00
   CMP   HARGS+4
   BEQ   .cmp_end@24
.cmp_true@23:
   LDX   #$01
.cmp_end@24:
   STX   __local_check__0
   LDA   __local_check__v4
   CMP   __local_check__0
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_2
   ORA   __zpabi_check__v5_3
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   __zpabi_check__v3_0
   STA   HARGS
   LDA   __zpabi_check__v3_1
   STA   HARGS+1
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v3_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   TAX
   LDY   #$03
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v3_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   TAX
   LDY   #$03
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
