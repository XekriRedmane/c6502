SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v0	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_ckd10__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd11__r	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__r	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd8__10	EQU	$92
__local_ckd10__11	EQU	$93
__local_ckd8__11	EQU	$93
__local_ckd10__12	EQU	$94
__local_ckd8__12	EQU	$94
__local_ckd10__13	EQU	$95
__local_ckd8__13	EQU	$95
__local_ckd10__14	EQU	$96
__local_ckd10__15	EQU	$97
__local_ckd10__16	EQU	$98
__local_ckd10__r	EQU	$9B
__local_ckd8__r	EQU	$9B

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18,__local_ckd10__r,__local_ckd10__20 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17,__local_ckd8__18,__local_ckd8__r,__local_ckd8__20,__local_ckd8__21,__local_ckd8__22,__local_ckd8__23,__local_ckd8__24,__local_ckd8__25,__local_ckd8__26 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run3 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run2 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v0 size=2 at=auto def=true init=$03,$00 weight=8
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v3+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__13
   STA   __local_ckd8__12
   STA   __local_ckd8__11
   STA   __local_ckd8__10
   LDA   v0+1
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__9
   LDA   v0+1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   v3
   SEC
   SBC   v0
   STA   __local_ckd8__8
   LDA   v3+1
   SBC   v0+1
   STA   __local_ckd8__7
   LDA   v3+2
   SBC   __local_ckd8__5
   STA   __local_ckd8__6
   LDA   v3+3
   SBC   __local_ckd8__4
   STA   __local_ckd8__5
   LDA   __local_ckd8__13
   SBC   __local_ckd8__3
   STA   __local_ckd8__4
   LDA   __local_ckd8__12
   SBC   __local_ckd8__2
   STA   __local_ckd8__3
   LDA   __local_ckd8__11
   SBC   __local_ckd8__1
   STA   __local_ckd8__2
   LDA   __local_ckd8__10
   SBC   __local_ckd8__0
   LDX   __local_ckd8__8
   STX   __local_ckd8__r
   LDX   __local_ckd8__7
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__6
   STX   __local_ckd8__r+2
   LDX   __local_ckd8__5
   STX   __local_ckd8__r+3
   LDX   __local_ckd8__4
   STX   __local_ckd8__r+4
   LDX   __local_ckd8__3
   STX   __local_ckd8__r+5
   LDX   __local_ckd8__2
   STX   __local_ckd8__r+6
   STA   __local_ckd8__r+7
   JSR   ckd8@run3
   STA   __local_ckd8__1
   TYA
   CLC
   ADC   __local_ckd8__9
   STA   __local_ckd8__0
   BCC   .carry_inc@0
   INC   __local_ckd8__1
.carry_inc@0:
   LDA   __local_ckd8__1
   ORA   __local_ckd8__0
   BEQ   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@5:
   LDA   #$01
.cmp_end@4:
   LSR
   BCS   .or_true@0
   LDA   __local_ckd8__r+7
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$FE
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

ckd8@run3:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   v3
   CMP   #$13
   LDA   v3+1
   SBC   #$00
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd9@run2
   LDY   #$00
   STY   HARGS
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run2:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd10:
   SUBROUTINE

   LDA   v0+1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_ckd10__10
   STA   __local_ckd10__9
   STA   __local_ckd10__8
   STA   __local_ckd10__16
   STA   __local_ckd10__15
   STA   __local_ckd10__14
   LDA   v5+1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_ckd10__5
   STA   __local_ckd10__4
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__13
   LDA   __local_ckd10__4
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   v0
   SEC
   SBC   v5
   STA   __local_ckd10__12
   LDA   v0+1
   SBC   v5+1
   STA   __local_ckd10__11
   LDA   __local_ckd10__10
   SBC   __local_ckd10__5
   STA   __local_ckd10__10
   LDA   __local_ckd10__9
   SBC   __local_ckd10__4
   STA   __local_ckd10__9
   LDA   __local_ckd10__8
   SBC   __local_ckd10__3
   STA   __local_ckd10__8
   LDA   __local_ckd10__16
   SBC   __local_ckd10__2
   STA   __local_ckd10__7
   LDA   __local_ckd10__15
   SBC   __local_ckd10__1
   STA   __local_ckd10__6
   LDA   __local_ckd10__14
   SBC   __local_ckd10__0
   STA   __local_ckd10__5
   LDA   __local_ckd10__12
   STA   __local_ckd10__r
   LDA   __local_ckd10__11
   STA   __local_ckd10__r+1
   JSR   ckd8@run3
   STA   __local_ckd10__4
   TYA
   CLC
   ADC   __local_ckd10__13
   STA   __local_ckd10__3
   BCC   .carry_inc@1
   INC   __local_ckd10__4
.carry_inc@1:
   LDA   #$FF
   CMP   __local_ckd10__12
   LDA   #$7F
   SBC   __local_ckd10__11
   LDA   #$00
   SBC   __local_ckd10__10
   LDA   #$00
   SBC   __local_ckd10__9
   LDA   #$00
   SBC   __local_ckd10__8
   LDA   #$00
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
   LDA   #$00
   SBC   __local_ckd10__5
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   __local_ckd10__4
   ORA   __local_ckd10__3
   BEQ   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@15
.cmp_true@16:
   LDA   #$01
.cmp_end@15:
   AND   __local_ckd10__1
   STA   __local_ckd10__2
   SEC
   LDA   __local_ckd10__11
   SBC   #$80
   LDA   __local_ckd10__10
   SBC   #$FF
   LDA   __local_ckd10__9
   SBC   #$FF
   LDA   __local_ckd10__8
   SBC   #$FF
   LDA   __local_ckd10__7
   SBC   #$FF
   LDA   __local_ckd10__6
   SBC   #$FF
   LDA   __local_ckd10__5
   SBC   #$FF
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   JSR   ckd9@run2
   STA   __local_ckd10__1
   LDA   __local_ckd10__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd10__3
   CMP   #$FF
   BEQ   .cmp_true@18
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   AND   __local_ckd10__1
   ORA   __local_ckd10__2
   BEQ   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$04
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   v2
   CMP   #$0E
   LDA   v2+1
   SBC   #$00
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   ckd9@run2
   CLC
   ADC   #$06
   STA   HARGS
   LDA   v1
   JSR   umul8x8
   STA   __local_ckd11__1
   LDA   HARGS+1
   LDY   #$00
   STA   (__local_ckd11__2),Y
   CLC
   SBC   #$FF
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$EC
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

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
   LDA   __local_ckd__fail_0
   RTS

check:
   SUBROUTINE

   LDA   v5+1
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   v4
   ORA   v5
   TAY
   LDA   v4+1
   ORA   v5+1
   TAX
   LDA   v4+2
   ORA   __local_check__fail_0
   PHA
   LDA   v4+3
   ORA   __local_check__fail_1
   STA   __local_check__fail_1
   TYA
   CLC
   SBC   v1
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_check__fail_1
   SBC   #$00
   LDA   #$00
   ROL
   STA   HARGS+2
   JSR   check@run1
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   BNE   .jcmp_skip@24
   LDA   HARGS+4
   CMP   #$01
   BNE   .jcmp_skip@24
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@13
.jcmp_skip@24:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@13:
   STA   __local_check__fail_1
   LDA   v0+1
   BNE   .jcmp_skip@25
   LDA   v0
   CMP   #$03
   BEQ   .if_end@14
.jcmp_skip@25:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@14:
   LDA   v3
   ORA   v3+1
   ORA   v3+2
   ORA   v3+3
   BEQ   .and_false@15
   LDA   #$01
   STA   HARGS
   LDA   #$00
   BEQ   .and_end@16
.and_false@15:
   STA   HARGS
.and_end@16:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v3,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   sdivmod32
   LDA   HARGS+12
   STA   __local_check__3
   LDA   HARGS+13
   STA   __local_check__2
   LDA   HARGS+14
   STA   __local_check__1
   LDA   HARGS+15
   STA   __local_check__0
   LDA   v0+1
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_check__r_2
   LDA   v4+3
   BNE   .cmp_true@28
   LDA   v4+2
   BNE   .cmp_true@28
   LDA   v4+1
   BNE   .cmp_true@28
   LDA   v4
   BEQ   .cmp_end@29
.cmp_true@28:
   LDA   #$01
.cmp_end@29:
   STA   HARGS+4
   LDA   v0
   STA   HARGS
   LDA   v0+1
   STA   HARGS+1
   LDA   __local_check__r_2
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDX   #$03
.check@reroll@1:
   LDA   HARGS+8,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   LDA   __local_check__3
   STA   HARGS
   LDA   __local_check__2
   STA   HARGS+1
   LDA   __local_check__1
   STA   HARGS+2
   LDA   __local_check__0
   JSR   check@run0
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   v0+1
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   #$FF
   CMP   v0
   SBC   v0+1
   LDA   #$FF
   SBC   __local_check__r_2
   LDA   #$7F
   SBC   __local_check__r_3
   BCS   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v2+1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_check__1
   LDA   v0+1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   v4
   CLC
   ADC   v0
   STA   HARGS+4
   LDA   v4+1
   ADC   v0+1
   STA   HARGS+5
   LDA   v4+2
   ADC   __local_check__r_2
   STA   HARGS+6
   LDA   v4+3
   ADC   __local_check__r_3
   STA   HARGS+7
   JSR   check@run1
   LDA   __local_check__1
   STA   HARGS+2
   JSR   check@run0
   BEQ   .check@ssa_block@10
   LDA   v0
   ORA   v0+1
   BNE   .if_end@21
.check@ssa_block@10:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   v3+3
   BNE   .jcmp_skip@37
   LDA   v3+2
   BNE   .jcmp_skip@37
   LDA   v3+1
   BNE   .jcmp_skip@37
   LDA   v3
   CMP   #$01
   BEQ   .if_end@22
.jcmp_skip@37:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   v2
   STA   HARGS
   LDA   v2+1
   STA   HARGS+1
   RTS

check@run0:
   SUBROUTINE

   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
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

v1:
   DC.B  $D2

v2:
   DC.W  $0001

v3:
   DC.L  $00000001

v4:
   DC.L  $A93F32A9

v5:
   DC.W  $FFFF

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v0+1
   LDA   #$03
   STA   v0
   RTS
