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
__local_check__r_1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd11__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd8__r	EQU	$92
__local_ckd10__r	EQU	$93
__local_ckd9__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__r,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18 indirect=false in_cycle=false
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
; item ckd9@run2 section=.text local=true zero=false
; item ckd9@run1 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.bss local=false zero=true
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v0 size=1 at=auto def=true init=$01 weight=6
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__8
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__9
   LDA   #$FE
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   STA   HARGS+2
   LDA   #$7F
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+9
   STA   HARGS+10
   LDA   v1
   STA   HARGS+8
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STY   HARGS+15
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
   STA   __local_ckd8__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__6
   INY
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__7
   CLC
   SBC   #$FF
   LDA   __local_ckd8__6
   SBC   #$7F
   LDA   __local_ckd8__5
   SBC   #$00
   LDA   __local_ckd8__4
   SBC   #$00
   LDA   __local_ckd8__3
   SBC   #$00
   LDA   __local_ckd8__2
   SBC   #$00
   LDA   __local_ckd8__1
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$E6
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

   LDA   v0
   SEC
   SBC   v0
   STA   __local_ckd9__8
   JSR   ckd9@run1
   TAY
   JSR   ckd9@run1
   TAX
   JSR   ckd9@run1
   PHA
   JSR   ckd9@run1
   STA   __local_ckd9__4
   JSR   ckd9@run1
   STA   __local_ckd9__3
   JSR   ckd9@run1
   STA   __local_ckd9__2
   JSR   ckd9@run1
   STA   __local_ckd9__1
   JSR   ckd9@run2
   STA   __local_ckd9__0
   TYA
   STA   __local_ckd9__r+1
   TXA
   STA   __local_ckd9__r+2
   PLA
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__4
   STA   __local_ckd9__r+4
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+5
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+6
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+7
   LDA   __local_ckd9__0
   BNE   .or_true@2
   LDA   __local_ckd9__8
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

ckd9@run2:
   SUBROUTINE

   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9@run1:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__9
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__10
   LDA   v3+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   v4
   STA   HARGS
   LDA   v4+1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd10@reroll@0:
   LDA   v3,X
   STA   HARGS+8,X
   DEX
   BPL   .ckd10@reroll@0
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__8
   LDA   HARGS+17
   STA   __local_ckd10__7
   LDA   HARGS+18
   STA   __local_ckd10__6
   LDA   HARGS+19
   STA   __local_ckd10__5
   LDA   HARGS+20
   STA   __local_ckd10__4
   LDA   HARGS+21
   STA   __local_ckd10__3
   LDA   HARGS+22
   STA   __local_ckd10__2
   LDA   HARGS+23
   STA   __local_ckd10__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd10__9),Y
   LDA   __local_ckd10__7
   INY
   STA   (__local_ckd10__9),Y
   CMP   #$80
   LDA   __local_ckd10__6
   SBC   #$FF
   LDA   __local_ckd10__5
   SBC   #$FF
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   LDA   __local_ckd10__0
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__8
   LDA   #$7F
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
   LDA   #$00
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   ORA   __local_ckd10__r+1
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v2
   CMP   #$08
   LDA   v2+1
   SBC   #$00
   LDA   v2+2
   SBC   #$00
   LDA   v2+3
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   JSR   ckd9@run2
   CLC
   ADC   #$01
   SEC
   SBC   v0
   STA   __local_ckd11__2
   JSR   ckd9@run1
   TAY
   JSR   ckd9@run2
   TAX
   TYA
   STA   __local_ckd11__r+1
   TXA
   BNE   .or_true@6
   LDA   __local_ckd11__2
   ORA   __local_ckd11__r+1
   BNE   .or_true@6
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
   BNE   .thread@0
   LDA   v5
   CMP   v0
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   HARGS
   SEC
   LDA   #$00
   SBC   v0
   STA   HARGS+2
   JSR   ckd9@run1
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   v0
   AND   HARGS+4
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   JSR   check@run0
   BNE   .or_true@13
   LDA   #$01
   BNE   .or_end@14
.or_true@13:
   LDA   #$00
.or_end@14:
   STA   __local_check__0
   LDA   v2
   CLC
   ADC   #$FF
   STA   __local_check__r_0
   LDA   v2+1
   ADC   #$FF
   STA   __local_check__r_1
   LDA   v2+2
   ADC   #$00
   STA   __local_check__r_2
   LDA   v2+3
   ADC   #$00
   BNE   .cmp_true@8
   LDA   __local_check__r_2
   BNE   .cmp_true@8
   LDA   __local_check__r_1
   BNE   .cmp_true@8
   LDA   __local_check__r_0
   CMP   #$01
   BNE   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   ORA   __local_check__0
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDX   #$03
.check@reroll@0:
   LDA   v2,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+4
   LDY   #$01
   STY   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   #$7F
   CLC
   ADC   v5
   STA   __local_check__r_0
   LDA   #$00
   ADC   v5+1
   STA   __local_check__r_1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   HARGS+12
   AND   __local_check__r_0
   STA   __local_check__r_0
   LDA   HARGS+13
   AND   __local_check__r_1
   STA   __local_check__r_1
   LDA   HARGS+14
   AND   __local_check__r_2
   STA   __local_check__r_2
   LDA   HARGS+15
   AND   __local_check__r_3
   STA   __local_check__r_3
   LDA   #$01
   CMP   __local_check__r_0
   LDA   #$00
   SBC   __local_check__r_1
   LDA   #$00
   SBC   __local_check__r_2
   LDA   #$00
   SBC   __local_check__r_3
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   JSR   ckd9@run2
   CMP   #$01
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   #$00
.vthread@0:
   SEC
   SBC   v3
   TAY
   LDA   v3
   SBC   v3+1
   STA   __local_check__r_1
   LDA   v3+1
   SBC   v3+2
   STA   __local_check__r_2
   LDA   v3+2
   SBC   v3+3
   STA   __local_check__r_3
   TYA
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   JSR   check@run0
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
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

v1:
   DC.B  $0D

v2:
   DC.L  $FFFFFFFF

v3:
   DS.B  4

v4:
   DS.B  4

v5:
   DC.W  $8000

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v0
   RTS
