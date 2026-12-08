SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
v5	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_ckd11__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd11__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd8__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd8__9	EQU	$91
__local_ckd8__10	EQU	$92
__local_ckd10__r	EQU	$93
__local_ckd9__r	EQU	$93
__local_ckd8__r	EQU	$95

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__r indirect=false in_cycle=false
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
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v3 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$FF weight=3
; zp v5 size=1 at=auto def=true init=$01 weight=3
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v0+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   TAX
   PHA
   STA   __local_ckd8__4
   LDA   v0
   CLC
   ADC   v2
   STA   __local_ckd8__3
   LDA   v0+1
   ADC   #$00
   STA   __local_ckd8__10
   LDA   v0+2
   ADC   #$00
   STA   __local_ckd8__9
   LDA   v0+3
   ADC   #$00
   STA   __local_ckd8__8
   TYA
   ADC   #$00
   STA   __local_ckd8__7
   TXA
   ADC   #$00
   STA   __local_ckd8__6
   PLA
   ADC   #$00
   STA   __local_ckd8__5
   LDA   __local_ckd8__4
   ADC   #$00
   STA   __local_ckd8__4
   LDA   #$00
   ROL
   TAY
   LDA   __local_ckd8__3
   STA   __local_ckd8__r
   LDA   #$7F
   CMP   __local_ckd8__3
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
   SBC   __local_ckd8__4
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   TYA
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   TAY
   LDA   __local_ckd8__3
   CMP   #$80
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r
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

   LDA   v0+1
   STA   __local_ckd9__8
   LDA   v0+2
   STA   __local_ckd9__7
   LDA   v0+3
   STA   __local_ckd9__6
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   LDA   v0
   CLC
   ADC   v2
   STA   __local_ckd9__0
   BCC   .carry_inc@0
   INC   __local_ckd9__8
   BNE   .carry_inc@0
   INC   __local_ckd9__7
   BNE   .carry_inc@0
   INC   __local_ckd9__6
   BNE   .carry_inc@0
   INC   __local_ckd9__5
   BNE   .carry_inc@0
   INC   __local_ckd9__4
   BNE   .carry_inc@0
   INC   __local_ckd9__3
   BNE   .carry_inc@0
   INC   __local_ckd9__2
.carry_inc@0:
   STA   __local_ckd9__r
   LDA   __local_ckd9__8
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__2
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   #$FF
   CMP   __local_ckd9__0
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
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__1
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v5
   CLC
   ADC   #$5C
   STA   __local_ckd10__8
   LDA   #$00
   ADC   #$A2
   TAY
   JSR   ckd10@run0
   TAX
   JSR   ckd10@run0
   PHA
   JSR   ckd10@run0
   STA   __local_ckd10__4
   JSR   ckd10@run0
   STA   __local_ckd10__3
   JSR   ckd10@run0
   STA   __local_ckd10__2
   JSR   ckd10@run0
   STA   __local_ckd10__1
   TYA
   STA   __local_ckd10__r+1
   TXA
   STA   __local_ckd10__r+2
   PLA
   STA   __local_ckd10__r+3
   LDA   __local_ckd10__4
   STA   __local_ckd10__r+4
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+5
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+6
   LDA   __local_ckd10__1
   BCS   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r+6
   BNE   .or_true@4
   LDA   __local_ckd10__r+5
   BNE   .or_true@4
   LDA   __local_ckd10__r+4
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$A2
   BNE   .or_true@4
   LDA   __local_ckd10__8
   CMP   #$5D
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   v5
   CMP   #$0C
   LDA   #$02
   ADC   #$00
   STA   __local_ckd11__2
   LDA   v1
   CMP   #$10
   LDA   v1+1
   SBC   #$00
   LDA   v1+2
   SBC   #$00
   LDA   v1+3
   SBC   #$00
   LDA   #$0E
   ADC   #$00
   STA   __local_ckd11__0
   CLC
   ADC   __local_ckd11__2
   JSR   ckd10@run0
   LDA   #$00
   ROL
   TAY
   LDA   __local_ckd11__2
   CLC
   ADC   __local_ckd11__0
   STA   __local_ckd11__r
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$10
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

   SEC
   LDA   #$00
   SBC   v0
   STA   __local_check__r_2
   LDA   #$00
   SBC   v0+1
   STA   __local_check__r_3
   LDA   #$00
   SBC   v0+2
   STA   __local_check__fail_0
   LDA   #$00
   SBC   v0+3
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__fail_0
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_3
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@10:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v2
   EOR   #$FF
   STA   __local_check__r_2
   LDA   #$00
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   __local_check__r_2
   BEQ   .if_end@13
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v0+3
   BNE   .jcmp_skip@12
   LDA   v0+2
   BNE   .jcmp_skip@12
   LDA   v0+1
   BNE   .jcmp_skip@12
   LDA   v0
   CMP   #$01
   BEQ   .if_end@14
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v3
   EOR   v0
   STA   HARGS+4
   LDA   #$00
   EOR   v0+1
   STA   HARGS+5
   LDA   #$00
   EOR   v0+2
   STA   HARGS+6
   LDA   #$00
   EOR   v0+3
   STA   HARGS+7
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   v0
   CMP   #$79
   LDA   v0+1
   SBC   #$6B
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__r_3
   LDA   v5
   CMP   __local_check__r_3
   LDA   #$00
   ROL
   STA   __local_check__r_3
   LDA   HARGS+15
   BNE   .if_end@15
   LDA   HARGS+14
   BNE   .if_end@15
   LDA   HARGS+13
   BNE   .if_end@15
   LDA   HARGS+12
   CMP   __local_check__r_3
   BNE   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v3
   ORA   #$02
   EOR   #$45
   CMP   #$47
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$07
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v1,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   udivmod32
   LDA   #$01
   CMP   HARGS+12
   LDA   #$00
   ROL
   LDX   #$FF
   SEC
.div_loop@17:
   INX
   SBC   #$7F
   BCS   .div_loop@17
   ADC   #$7F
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
   DC.L  $00000001

v1:
   DC.L  $00000001

v3:
   DS.B  1

v4:
   DC.B  $0A

__zp_init:
   SUBROUTINE

   LDA   #$FF
   STA   v2
   LDA   #$01
   STA   v5
   RTS
