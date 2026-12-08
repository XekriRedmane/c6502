SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v3	EQU	$80
__zpabi_ckd__v3	EQU	$80
__zpabi_check__v4_0	EQU	$81
__zpabi_ckd__v4_0	EQU	$81
__zpabi_check__v4_1	EQU	$82
__zpabi_ckd__v4_1	EQU	$82
__zpabi_check__v4_2	EQU	$83
__zpabi_ckd__v4_2	EQU	$83
__zpabi_check__v4_3	EQU	$84
__zpabi_ckd__v4_3	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd__v5_0	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd__v5_1	EQU	$86
__zpabi_check__v5_2	EQU	$87
__zpabi_ckd__v5_2	EQU	$87
__local_main__2	EQU	$8A
__local_main__3	EQU	$8B
__local_check__fail_1	EQU	$8C
__local_ckd__fail_1	EQU	$8C
__local_check__fail_0	EQU	$8D
__local_ckd__fail_0	EQU	$8D
__local_check__0	EQU	$8E
__local_ckd__0	EQU	$8E
__local_check__1	EQU	$8F
__local_check__2	EQU	$90
__local_ckd__v2	EQU	$90
__local_check__3	EQU	$91
__local_ckd__v0	EQU	$91
__local_check__4	EQU	$92
__local_ckd8__v2	EQU	$92
__local_check__5	EQU	$93
__local_ckd10__v2	EQU	$93
__local_ckd11__v2	EQU	$93
__local_ckd8__v0	EQU	$93
__local_check__6	EQU	$94
__local_ckd10__1	EQU	$94
__local_ckd11__0	EQU	$94
__local_ckd8__0	EQU	$94
__local_check__7	EQU	$95
__local_ckd10__2	EQU	$95
__local_ckd8__1	EQU	$95
__local_check__8	EQU	$96
__local_ckd10__3	EQU	$96
__local_ckd8__2	EQU	$96
__local_check__v2	EQU	$97
__local_ckd10__4	EQU	$97
__local_ckd11__r	EQU	$97
__local_check__v1	EQU	$98
__local_ckd10__5	EQU	$98
__local_check__v0	EQU	$99
__local_ckd10__6	EQU	$99
__local_ckd8__r	EQU	$99
__local_ckd10__7	EQU	$9A
__local_ckd10__8	EQU	$9B
__local_ckd10__9	EQU	$9C
__local_ckd10__10	EQU	$9D
__local_ckd10__r	EQU	$9E

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__v2,__local_check__v1,__local_check__v0,__local_check__9 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v2 locals=__local_ckd10__0,__local_ckd10__v2,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v0,__zpabi_ckd11__v2 locals=__local_ckd11__v0,__local_ckd11__v2,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__r,__local_ckd11__4 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v0,__zpabi_ckd8__v2 locals=__local_ckd8__v2,__local_ckd8__v0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run1 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run2 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v0
   CPX   #$10
   LDA   #$00
   ROL
   STA   __local_ckd8__v2
   LDA   __local_ckd8__v0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   TAX
   PHA
   LDA   __local_ckd8__v0
   CLC
   ADC   __local_ckd8__v2
   STA   __local_ckd8__v0
   TYA
   ADC   #$00
   STA   __local_ckd8__2
   TXA
   ADC   #$00
   STA   __local_ckd8__1
   PLA
   ADC   #$00
   STA   __local_ckd8__0
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__0
   STA   __local_ckd8__r+3
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__v0
   CMP   #$0C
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

   LDA   #$FF
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$F3
   CMP   #$F3
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v2
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__9
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__10
   LDA   __local_ckd10__v2
   ROR
   ROR
   AND   #$80
   STA   __local_ckd10__8
   LDA   #$00
   SEC
   SBC   __local_ckd10__v2
   STA   __local_ckd10__7
   JSR   ckd10@run1
   STA   __local_ckd10__6
   JSR   ckd10@run1
   STA   __local_ckd10__5
   JSR   ckd10@run1
   STA   __local_ckd10__4
   JSR   ckd10@run1
   STA   __local_ckd10__3
   JSR   ckd10@run1
   STA   __local_ckd10__2
   JSR   ckd10@run1
   STA   __local_ckd10__1
   BCS   .carry_inc@0
   DEC   __local_ckd10__8
.carry_inc@0:
   LDA   __local_ckd10__7
   STA   HARGS
   LDA   __local_ckd10__6
   STA   HARGS+1
   LDA   __local_ckd10__5
   STA   HARGS+2
   LDA   __local_ckd10__4
   STA   HARGS+3
   LDA   __local_ckd10__3
   STA   HARGS+4
   LDA   __local_ckd10__2
   STA   HARGS+5
   LDA   __local_ckd10__1
   STA   HARGS+6
   LDA   __local_ckd10__8
   STA   HARGS+7
   LDA   #$FF
   STA   HARGS+8
   LDY   #$FF
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STA   HARGS+14
   LDA   #$7F
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   CMP   __local_ckd10__v2
   BNE   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@3:
   LDA   #$01
.cmp_end@4:
   AND   #$01
   STA   __local_ckd10__v2
   LDA   __local_ckd10__7
   EOR   #$FF
   SEC
   SBC   #$FF
   LDY   #$00
   STA   (__local_ckd10__9),Y
   LDA   __local_ckd10__7
   CLC
   SBC   #$80
   LDA   __local_ckd10__6
   SBC   #$00
   LDA   __local_ckd10__5
   SBC   #$00
   LDA   __local_ckd10__4
   SBC   #$00
   LDA   __local_ckd10__3
   SBC   #$00
   LDA   __local_ckd10__2
   SBC   #$00
   LDA   __local_ckd10__1
   SBC   #$00
   LDA   __local_ckd10__8
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd10__v2
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$FF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run1:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd11:
   SUBROUTINE

   STX   __local_ckd11__v2
   SEC
   SBC   #$05
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0D
   SEC
   SBC   __local_ckd11__v2
   STA   __local_ckd11__0
   JSR   ckd10@run1
   STA   __local_ckd11__v2
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd11__v2
   STX   __local_ckd11__r+1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__0
   CMP   #$0F
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v2
   LDX   __local_ckd__v2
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
   LDA   __local_ckd__v2
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __local_ckd__v2
   LDA   __local_ckd__v0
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

   STA   __local_check__v0
   STX   __local_check__v1
   STY   __local_check__v2
   ORA   #$00
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__8
   LDA   #$02
   SEC
   SBC   __local_check__v0
   STA   __local_check__2
   LDA   #$00
   SBC   __local_check__8
   STA   __local_check__1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__0
   STA   __local_check__fail_0
   LDA   __local_check__v0
   BEQ   .cmp_true@12
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v3
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__7
   LDA   __zpabi_check__v3
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__6
   STA   __local_check__5
   STA   __local_check__4
   LDA   __zpabi_check__v4_0
   AND   __zpabi_check__v3
   STA   HARGS+4
   LDA   __zpabi_check__v4_1
   AND   __local_check__6
   STA   HARGS+5
   LDA   __zpabi_check__v4_2
   AND   __local_check__5
   STA   HARGS+6
   LDA   __zpabi_check__v4_3
   AND   __local_check__4
   STA   HARGS+7
   LDA   __local_check__fail_1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+12,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   LDA   __local_check__2
   STA   HARGS
   LDA   __local_check__1
   STA   HARGS+1
   LDA   __local_check__0
   STA   HARGS+2
   LDA   __local_check__fail_0
   STA   HARGS+3
   JSR   mul32
   JSR   check@run2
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
   SEC
   SBC   __zpabi_check__v3
   TAY
   LDA   __zpabi_check__v3
   SBC   __local_check__6
   TAX
   LDA   __local_check__6
   SBC   __local_check__5
   PHA
   LDA   __local_check__5
   SBC   __local_check__4
   STA   __local_check__0
   TYA
   CMP   __zpabi_check__v4_0
   TXA
   SBC   __zpabi_check__v4_1
   PLA
   SBC   __zpabi_check__v4_2
   LDA   __local_check__0
   SBC   __zpabi_check__v4_3
   BCS   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __local_check__v0
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   check@run0
   LDA   __local_check__v0
   STA   HARGS+4
   JSR   udivmod32
   JSR   check@run2
   ORA   HARGS+11
   BNE   .or_true@14
   LDA   __local_check__v2
   STA   HARGS+4
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+3
   STA   HARGS+7
   JSR   udivmod32
   JSR   check@run2
   BEQ   .or_end@15
.or_true@14:
   LDA   #$01
.or_end@15:
   STA   __local_check__6
   LDA   #$45
   ORA   __zpabi_check__v5_0
   STA   __local_check__5
   LDA   #$23
   ORA   __zpabi_check__v5_1
   STA   __local_check__4
   LDA   #$01
   ORA   __zpabi_check__v5_2
   STA   __local_check__3
   LDA   __zpabi_check__v4_0
   CMP   __zpabi_check__v4_0
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v4_1
   LDA   __zpabi_check__v4_2
   SBC   __zpabi_check__v4_2
   LDA   __zpabi_check__v4_3
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   CLC
   SBC   __local_check__5
   LDA   #$00
   SBC   __local_check__4
   LDA   #$00
   SBC   __local_check__3
   LDA   #$00
   ROL
   CMP   __local_check__6
   BCC   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __local_check__v1
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v3
   STA   HARGS
   LDA   __local_check__7
   STA   HARGS+1
   LDA   __local_check__v0
   STA   HARGS+2
   LDA   __local_check__8
   STA   HARGS+3
   JSR   sdivmod16
   LDA   __local_check__v1
   EOR   #$FF
   STA   __local_check__1
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_check__0
   LDA   HARGS+4
   CMP   __local_check__1
   LDA   HARGS+5
   SBC   __local_check__0
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   HARGS+8
   JSR   check@run0
   LDA   #$00
   STA   HARGS+4
   STA   HARGS+5
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STA   HARGS+13
   ASL
   TYA
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+14
   STA   HARGS+15
   JSR   sdivmod64
   LDA   HARGS+21
   AND   #$03
   EOR   #$02
   SEC
   SBC   #$02
   BNE   .jcmp_skip@23
   LDA   HARGS+20
   BNE   .jcmp_skip@23
   LDA   HARGS+19
   BNE   .jcmp_skip@23
   LDA   HARGS+18
   BNE   .jcmp_skip@23
   LDA   HARGS+17
   BNE   .jcmp_skip@23
   LDA   HARGS+16
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@23:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __local_check__v2
   CMP   #$FF
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __local_check__v0
   EOR   #$FF
   STA   __local_check__3
   LDA   __local_check__8
   EOR   #$FF
   STA   __local_check__2
   LDA   __local_check__v1
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__0
   LDA   __local_check__v2
   CLC
   ADC   __local_check__v1
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__0
   LDX   __zpabi_check__v3
   BEQ   .shift_done@27
.shift_loop@26:
   LSR   __local_check__v2
   DEX
   BNE   .shift_loop@26
.shift_done@27:
   CMP   #$00
   BNE   .cmp_true@28
   LDA   __local_check__1
   LDX   #$00
   CMP   __local_check__v2
   BEQ   .cmp_end@29
.cmp_true@28:
   LDX   #$01
.cmp_end@29:
   STX   __local_check__0
   LDA   __local_check__2
   BNE   .if_end@21
   LDA   __local_check__3
   CMP   __local_check__0
   BNE   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run2:
   SUBROUTINE

   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v3
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDA   #$79
   STA   __zpabi_check__v5_0
   LDA   #$6C
   STA   __zpabi_check__v5_1
   LDA   #$32
   STA   __zpabi_check__v5_2
   LDX   #$00
   LDY   #$FF
   LDA   #$0B
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v3
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDA   #$79
   STA   __zpabi_ckd__v5_0
   LDA   #$6C
   STA   __zpabi_ckd__v5_1
   LDA   #$32
   STA   __zpabi_ckd__v5_2
   LDX   #$00
   LDY   #$FF
   LDA   #$0B
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
