SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r_1	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_0	EQU	$87
__local_check__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_check__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__2	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd8__4	EQU	$8C
__local_check__5	EQU	$8D
__local_ckd11__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd8__6	EQU	$8E
__local_ckd8__7	EQU	$8F
__local_ckd9__r	EQU	$8F
__local_ckd8__8	EQU	$90
__local_ckd8__9	EQU	$91
__local_ckd8__10	EQU	$92
__local_ckd8__11	EQU	$93
__local_ckd8__12	EQU	$94
__local_ckd8__13	EQU	$95
__local_ckd8__r	EQU	$98

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__r,__local_ckd9__8 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run4 section=.text local=true zero=false
; item ckd8@run3 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run1 section=.text local=true zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run2 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v0 section=.bss local=false zero=true
; item v1 section=.bss local=false zero=true
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v2+1
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__13
   LDA   v2+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   #$FE
   SEC
   SBC   v2
   STA   __local_ckd8__12
   LDA   #$FF
   SBC   v2+1
   STA   __local_ckd8__11
   LDA   #$FF
   SBC   __local_ckd8__5
   STA   __local_ckd8__10
   LDA   #$FF
   SBC   __local_ckd8__4
   STA   __local_ckd8__9
   LDA   #$FF
   SBC   __local_ckd8__3
   STA   __local_ckd8__8
   LDA   #$FF
   SBC   __local_ckd8__2
   STA   __local_ckd8__7
   LDA   #$FF
   SBC   __local_ckd8__1
   STA   __local_ckd8__6
   LDA   #$FF
   SBC   __local_ckd8__0
   STA   __local_ckd8__5
   LDA   __local_ckd8__12
   STA   __local_ckd8__r
   JSR   ckd8@run4
   TAY
   JSR   ckd8@run4
   STA   __local_ckd8__4
   TYA
   CLC
   ADC   __local_ckd8__13
   STA   __local_ckd8__3
   BCC   .carry_inc@0
   INC   __local_ckd8__4
.carry_inc@0:
   LDA   #$7F
   CMP   __local_ckd8__12
   LDA   #$00
   SBC   __local_ckd8__11
   LDA   #$00
   SBC   __local_ckd8__10
   LDA   #$00
   SBC   __local_ckd8__9
   LDA   #$00
   SBC   __local_ckd8__8
   LDA   #$00
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   ORA   __local_ckd8__3
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   STA   __local_ckd8__2
   LDA   __local_ckd8__12
   CMP   #$80
   LDA   __local_ckd8__11
   SBC   #$FF
   LDA   __local_ckd8__10
   SBC   #$FF
   LDA   __local_ckd8__9
   SBC   #$FF
   LDA   __local_ckd8__8
   SBC   #$FF
   LDA   __local_ckd8__7
   SBC   #$FF
   LDA   __local_ckd8__6
   SBC   #$FF
   LDA   __local_ckd8__5
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd8@run3
   STA   __local_ckd8__1
   LDA   __local_ckd8__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd8__1
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd8__3
   CMP   #$FF
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   AND   __local_ckd8__1
   ORA   __local_ckd8__2
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$FD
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

ckd8@run4:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd8@run3:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDA   v3
   CMP   #$10
   LDA   v3+1
   SBC   #$00
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   LDA   #$08
   ADC   #$00
   SEC
   SBC   v0
   STA   __local_ckd9__2
   LDA   #$00
   SBC   v0+1
   TAY
   LDA   #$00
   SBC   v0+2
   LDA   #$00
   SBC   v0+3
   JSR   ckd8@run4
   JSR   ckd8@run4
   JSR   ckd8@run4
   JSR   ckd8@run4
   TAX
   TYA
   STA   __local_ckd9__r+1
   TXA
   BMI   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__2
   CMP   #$09
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v2
   CMP   #$0E
   LDA   v2+1
   SBC   #$00
   LDA   #$09
   ADC   #$00
   CLC
   ADC   #$03
   STA   __local_ckd10__2
   LDA   #$B8
   ADC   #$00
   BCS   .or_true@4
   CMP   #$B8
   BNE   .or_true@4
   LDA   __local_ckd10__2
   CMP   #$0C
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v5
   CMP   #$01
   JSR   ckd11@run0
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   JSR   ckd8@run3
   CLC
   ADC   #$0F
   STA   __local_ckd11__2
   LDA   v4
   CMP   #$14
   LDA   v4+1
   SBC   #$00
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   JSR   ckd8@run3
   CLC
   ADC   #$0B
   STA   __local_ckd11__0
   CLC
   ADC   __local_ckd11__2
   JSR   ckd11@run1
   ADC   #$00
   JSR   ckd11@run1
   ROL
   TAX
   LDA   __local_ckd11__2
   CLC
   ADC   __local_ckd11__0
   STA   __local_ckd11__r
   LDY   #$00
   TXA
   BNE   .or_true@6
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$1A
   BNE   .or_true@6
   TYA
   LDX   #$00
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run1:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   RTS

ckd11@run0:
   SUBROUTINE

   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   RTS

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

   JSR   check@run2
   BEQ   .and_false@12
   LDA   v4+1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   v4
   ORA   v4+1
   ORA   __local_check__fail_0
   ORA   __local_check__fail_1
   BEQ   .and_false@12
   LDA   #$01
   STA   HARGS
   LDA   #$00
   BEQ   .and_end@13
.and_false@12:
   STA   HARGS
.and_end@13:
   STA   HARGS+1
   LDA   v2
   STA   HARGS+2
   LDA   v2+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+4
   CMP   #$01
   BNE   .check@ssa_block@3
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   v3
   STA   HARGS
   STA   HARGS+4
   LDA   v3+1
   STA   HARGS+1
   STA   HARGS+5
   LDA   v3+2
   STA   HARGS+2
   STA   HARGS+6
   LDA   v3+3
   STA   HARGS+3
   STA   HARGS+7
   JSR   mul32
   LDA   #$00
   AND   HARGS+8
   TAY
   LDA   #$00
   AND   HARGS+9
   STA   __local_check__0
   LDA   #$00
   AND   HARGS+10
   STA   __local_check__r_0
   LDA   #$00
   AND   HARGS+11
   STA   __local_check__r_1
   TYA
   ORA   __local_check__0
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@15:
   LDA   v4+1
   CMP   #$80
   BNE   .jcmp_skip@14
   LDA   v4
   BEQ   .if_end@16
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   v3+3
   CMP   v3+3
   BNE   .cmp_true@15
   LDA   v3+2
   CMP   v3+2
   BNE   .cmp_true@15
   LDA   v3+1
   CMP   v3+1
   BNE   .cmp_true@15
   LDA   v3
   CMP   v3
   BNE   .cmp_true@15
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   TAY
   SEC
   LDA   #$00
   SBC   v5
   STA   __local_check__1
   LDA   #$00
   SBC   v5+1
   STA   __local_check__0
   LDA   #$00
   SBC   v5+2
   STA   __local_check__r_0
   LDA   #$00
   SBC   v5+3
   STA   __local_check__r_1
   TYA
   CMP   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   LDA   #$00
   SBC   __local_check__r_0
   LDA   #$00
   SBC   __local_check__r_1
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDA   #$00
   ROL
   STA   HARGS+4
   LDX   #$03
.check@reroll@0:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   JSR   asl32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   BEQ   .if_end@20
   LDA   v3
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   v3+3
   CMP   v5+3
   BNE   .thread@1
   LDA   v3+2
   CMP   v5+2
   BNE   .thread@1
   LDA   v3+1
   CMP   v5+1
   BNE   .thread@1
   LDA   v3
   CMP   v5
   BEQ   .cmp_true@19
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   __local_check__r_1
   LDA   v5
   CMP   __local_check__r_1
   JSR   ckd11@run0
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BMI   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@25:
   LDA   v1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_check__0
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   TAY
   TAX
   LDA   v1
   CMP   v5
   LDA   __local_check__0
   SBC   v5+1
   TYA
   SBC   v5+2
   TXA
   SBC   v5+3
   BVC   .jcmp_novf@27
   EOR   #$80
.jcmp_novf@27:
   BPL   .or_true@29
   JSR   check@run2
   BEQ   .check@ssa_block@21
   LDA   v5
   ORA   v5+1
   ORA   v5+2
   ORA   v5+3
   BNE   .or_true@29
.check@ssa_block@21:
   BEQ   .or_end@30
.or_true@29:
   LDA   #$01
.or_end@30:
   STA   __local_check__5
   LDA   v0
   CLC
   ADC   v3
   STA   __local_check__1
   LDA   v0+1
   ADC   v3+1
   STA   __local_check__0
   LDA   v0+2
   ADC   v3+2
   STA   __local_check__3
   LDA   v0+3
   ADC   v3+3
   STA   __local_check__2
   LDA   v4
   ORA   v4+1
   BEQ   .and_false@33
   LDA   v2
   ORA   v2+1
   BEQ   .and_false@33
   LDA   #$01
.and_false@33:
.and_end@34:
   STA   __local_check__r_0
   LDA   __local_check__1
   SEC
   SBC   __local_check__r_0
   STA   __local_check__r_0
   LDA   __local_check__0
   SBC   #$00
   STA   __local_check__r_1
   LDA   __local_check__3
   SBC   #$00
   STA   __local_check__3
   BCS   .carry_inc@1
   DEC   __local_check__2
.carry_inc@1:
   LDA   __local_check__5
   CLC
   ADC   __local_check__r_0
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__r_1
   STA   __local_check__0
   LDA   #$00
   ADC   __local_check__3
   STA   __local_check__r_0
   LDA   #$00
   ADC   __local_check__2
   CMP   #$80
   BNE   .jcmp_skip@28
   LDA   __local_check__r_0
   BNE   .jcmp_skip@28
   LDA   __local_check__0
   BNE   .jcmp_skip@28
   LDA   __local_check__1
   BEQ   .if_end@35
.jcmp_skip@28:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@35:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run2:
   SUBROUTINE

   LDA   v3
   ORA   v3+1
   ORA   v3+2
   ORA   v3+3
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v0:
   DS.B  4

v1:
   DS.B  1

v2:
   DC.W  $0001

v3:
   DC.L  $80000000

v4:
   DC.W  $8000

v5:
   DC.L  $FFFFFFFF
