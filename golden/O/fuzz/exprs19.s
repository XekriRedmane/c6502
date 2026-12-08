SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v0	EQU	$28
v5	EQU	$29
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd10__r	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_check__4	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_check__5	EQU	$8F
__local_ckd8__r	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd9__8	EQU	$90
__local_ckd9__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__r,__local_ckd9__12 indirect=false in_cycle=false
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
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=2 at=auto def=true init=$51,$98 weight=10
; zp v0 size=1 at=auto def=true init=$01 weight=4
; zp v5 size=1 at=auto def=true init=$80 weight=4
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v2
   CMP   #$0E
   LDA   v2+1
   SBC   #$00
   LDA   v2+2
   SBC   #$00
   LDA   v2+3
   SBC   #$00
   LDA   #$01
   ADC   #$00
   STA   __local_ckd8__4
   LDA   v3+1
   STA   __local_ckd8__3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   LDA   v3
   CLC
   ADC   __local_ckd8__4
   BCC   .carry_inc@0
   INC   __local_ckd8__3
   BNE   .carry_inc@0
   INC   __local_ckd8__2
   BNE   .carry_inc@0
   INC   __local_ckd8__1
.carry_inc@0:
   STA   __local_ckd8__r
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+3
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$98
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$53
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

   LDA   v4+3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   TAY
   TAX
   PHA
   STA   __local_ckd9__2
   LDA   v4
   SEC
   SBC   #$01
   STA   __local_ckd9__0
   LDA   v4+1
   SBC   #$00
   STA   __local_ckd9__8
   LDA   v4+2
   SBC   #$00
   STA   __local_ckd9__7
   LDA   v4+3
   SBC   #$00
   STA   __local_ckd9__6
   TYA
   SBC   #$00
   STA   __local_ckd9__5
   TXA
   SBC   #$00
   STA   __local_ckd9__4
   PLA
   SBC   #$00
   STA   __local_ckd9__3
   BCS   .carry_inc@1
   DEC   __local_ckd9__2
.carry_inc@1:
   LDA   __local_ckd9__0
   STA   __local_ckd9__r
   LDA   __local_ckd9__8
   STA   __local_ckd9__r+1
   CMP   #$80
   LDA   __local_ckd9__7
   SBC   #$FF
   LDA   __local_ckd9__6
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   LDA   __local_ckd9__4
   SBC   #$FF
   LDA   __local_ckd9__3
   SBC   #$FF
   LDA   __local_ckd9__2
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   #$FF
   CMP   __local_ckd9__0
   LDA   #$7F
   SBC   __local_ckd9__8
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__2
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v3
   CMP   #$01
   LDA   v3+1
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$04
   STA   __local_ckd10__1
   LDA   v3
   CMP   #$11
   LDA   v3+1
   SBC   #$00
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$07
   EOR   #$FF
   SEC
   ADC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd10__1
   STX   __local_ckd10__r+1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__2
   CMP   #$FD
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$FF
   CMP   #$FF
   BNE   .or_true@6
   LDA   #$00
   BNE   .or_true@6
   LDA   #$02
   CMP   #$02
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

   LDA   v0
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
   LDA   v5
   STA   HARGS+2
   JSR   check@run1
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .jcmp_skip@8
   LDA   HARGS+4
   CMP   #$31
   BEQ   .if_end@13
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v3
   SEC
   SBC   v5
   STA   HARGS
   LDA   v3+1
   SBC   #$00
   JSR   check@run0
   LDA   HARGS+4
   STA   __local_check__r_0
   LDA   HARGS+5
   STA   __local_check__r_1
   LDA   v0
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   HARGS+3
   LDA   v5
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   v0
   STA   HARGS+2
   JSR   sdivmod16
   LDA   HARGS+6
   STA   HARGS
   LDA   HARGS+7
   JSR   check@run0
   LDA   __local_check__r_0
   ORA   HARGS+4
   STA   __local_check__r_2
   LDA   __local_check__r_1
   ORA   HARGS+5
   BNE   .jcmp_skip@11
   LDA   __local_check__r_2
   CMP   #$01
   BEQ   .if_end@14
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v3+1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   TAY
   TAX
   LDA   v3
   SEC
   SBC   v2
   STA   __local_check__r_0
   LDA   v3+1
   SBC   v2+1
   STA   __local_check__r_1
   TYA
   SBC   v2+2
   STA   __local_check__r_2
   TXA
   SBC   v2+3
   LDX   __local_check__r_0
   STX   __local_check__3
   LDX   __local_check__r_1
   STX   __local_check__2
   LDX   __local_check__r_2
   STX   __local_check__1
   AND   #$7F
   STA   __local_check__0
   LDA   v0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   HARGS+1
   LDA   v1
   STA   HARGS+2
   LDA   v0
   STA   HARGS
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__r_2
   AND   #$7F
   STA   __local_check__r_3
   LDA   __local_check__3
   ORA   HARGS+4
   STA   __local_check__r_0
   LDA   __local_check__2
   ORA   HARGS+5
   STA   __local_check__r_1
   LDA   __local_check__1
   ORA   __local_check__r_2
   STA   __local_check__r_2
   LDA   __local_check__0
   ORA   __local_check__r_3
   CMP   #$7F
   BNE   .jcmp_skip@18
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@18
   LDA   __local_check__r_1
   CMP   #$98
   BNE   .jcmp_skip@18
   LDA   __local_check__r_0
   CMP   #$FF
   BEQ   .if_end@15
.jcmp_skip@18:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v3+1
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   HARGS+2
   STA   HARGS+3
   JSR   check@run1
   LDA   #$45
   STA   HARGS+4
   LDA   #$23
   STA   HARGS+5
   LDA   #$01
   STA   HARGS+6
   LDA   #$00
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   STA   __local_check__5
   LDA   HARGS+9
   STA   __local_check__4
   LDA   HARGS+10
   STA   __local_check__3
   LDA   HARGS+11
   STA   __local_check__2
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDX   #$03
.check@reroll@1:
   LDA   v2,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   JSR   mul32
   LDA   HARGS+8
   STA   __local_check__1
   LDA   HARGS+9
   STA   __local_check__0
   LDA   HARGS+10
   STA   __local_check__r_0
   LDA   HARGS+11
   STA   __local_check__r_1
   LDA   v0
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   HARGS+1
   LDA   v0
   STA   HARGS
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul16
   LDA   __local_check__1
   CLC
   SBC   __local_check__5
   LDA   __local_check__0
   SBC   __local_check__4
   LDA   __local_check__r_0
   SBC   __local_check__3
   LDA   __local_check__r_1
   SBC   __local_check__2
   LDA   #$00
   ROL
   SEC
   SBC   HARGS+4
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$00
   CMP   v4+3
   BNE   .if_end@19
   CMP   v4+2
   BNE   .if_end@19
   CMP   v4+1
   BNE   .if_end@19
   LDA   #$07
   CMP   v4
   BNE   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   v4+3
   CMP   #$80
   BNE   .jcmp_skip@23
   LDA   v4+2
   BNE   .jcmp_skip@23
   LDA   v4+1
   BNE   .jcmp_skip@23
   LDA   v4
   BEQ   .if_end@20
.jcmp_skip@23:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v3+1
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   TAY
   AND   #$7F
   TAX
   LDA   v3
   SEC
   SBC   v2
   STA   __local_check__r_0
   LDA   v3+1
   SBC   v2+1
   STA   __local_check__r_1
   TYA
   SBC   v2+2
   STA   __local_check__r_2
   TXA
   SBC   v2+3
   CMP   #$FF
   BNE   .jcmp_skip@26
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@26
   LDA   __local_check__r_1
   CMP   #$98
   BNE   .jcmp_skip@26
   LDA   __local_check__r_0
   CMP   #$51
   BEQ   .if_end@21
.jcmp_skip@26:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   v3
   STA   HARGS
   LDA   v3+1
   STA   HARGS+1
   RTS

check@run0:
   SUBROUTINE

   STA   HARGS+1
   LDA   v3
   STA   HARGS+2
   LDA   v3+1
   STA   HARGS+3
   JMP   sdivmod16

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
   DC.B  $FF

v2:
   DC.L  $80000000

v4:
   DC.L  $80000000

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v0
   LDA   #$51
   STA   v3
   LDA   #$98
   STA   v3+1
   LDA   #$80
   STA   v5
   RTS
