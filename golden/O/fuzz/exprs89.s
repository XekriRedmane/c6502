SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__0	EQU	$86
__local_ckd__0	EQU	$86
__local_check__1	EQU	$87
__local_check__2	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__3	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__4	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__5	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__6	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_check__7	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_check__8	EQU	$8E
__local_ckd10__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_check__9	EQU	$8F
__local_ckd10__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd10__r	EQU	$92
__local_ckd9__r	EQU	$94

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__r,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18,__local_ckd9__19 indirect=false in_cycle=false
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
; item main section=.text local=false zero=false
; item v0 section=.bss local=false zero=true
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; runtime hargs_size=32 hargs_need=29
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #$AF
   CMP   #$AF
   BNE   .or_true@0
   LDA   #$C0
   CMP   #$C0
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

   LDA   v2+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   v3
   SEC
   SBC   v2
   STA   __local_ckd9__8
   LDA   v3+1
   SBC   v2+1
   STA   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__5
   STA   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__4
   STA   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd9__7
   STX   __local_ckd9__r+1
   LDX   __local_ckd9__6
   STX   __local_ckd9__r+2
   LDX   __local_ckd9__5
   STX   __local_ckd9__r+3
   LDX   __local_ckd9__4
   STX   __local_ckd9__r+4
   LDX   __local_ckd9__3
   STX   __local_ckd9__r+5
   LDX   __local_ckd9__2
   STX   __local_ckd9__r+6
   LDX   __local_ckd9__1
   STX   __local_ckd9__r+7
   CMP   #$01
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
   CMP   #$80
   BNE   .or_true@2
   LDA   __local_ckd9__8
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__8
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__9
   LDX   #$03
.ckd10@reroll@0:
   LDA   v1,X
   STA   HARGS,X
   DEX
   BPL   .ckd10@reroll@0
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   v4
   STA   HARGS+8
   LDA   v4+1
   STA   HARGS+9
   TYA
   STA   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__7
   LDA   HARGS+17
   STA   __local_ckd10__6
   LDA   HARGS+18
   STA   __local_ckd10__5
   LDA   HARGS+19
   STA   __local_ckd10__4
   LDA   HARGS+20
   STA   __local_ckd10__3
   LDA   HARGS+21
   STA   __local_ckd10__2
   LDA   HARGS+22
   STA   __local_ckd10__1
   LDA   HARGS+23
   STA   __local_ckd10__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__6
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__7
   CLC
   SBC   #$FF
   LDA   __local_ckd10__6
   SBC   #$FF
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
   LDA   __local_ckd10__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$6F
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$E6
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$00
   BNE   .or_true@6
   LDA   #$FD
   CMP   #$FD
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

   LDA   v0
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v1
   ORA   v1+1
   ORA   v1+2
   ORA   v1+3
   BEQ   .lnot_true@2
   LDA   #$00
   BEQ   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   CLC
   ADC   v2
   TAY
   LDA   #$00
   ADC   v2+1
   TAX
   TYA
   CMP   v0
   TXA
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v2
   EOR   #$FF
   STA   __local_check__5
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   TAY
   TAX
   STA   __local_check__2
   LDA   __local_check__5
   SEC
   SBC   v3
   STA   __local_check__1
   TYA
   SBC   v3+1
   STA   __local_check__0
   TXA
   SBC   #$00
   STA   __local_check__3
   BCS   .carry_inc@0
   DEC   __local_check__2
.carry_inc@0:
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__3
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@15
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$02
   STY   HARGS+8
   LDY   #$00
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+24
   STA   __local_check__8
   LDA   HARGS+25
   STA   __local_check__7
   LDA   HARGS+26
   STA   __local_check__6
   LDA   HARGS+27
   STA   __local_check__5
   LDA   HARGS+28
   STA   __local_check__4
   LDX   #$03
.check@reroll@1:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   LDA   #$07
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   __local_check__8
   SEC
   SBC   HARGS+12
   STA   __local_check__3
   LDA   __local_check__7
   SBC   HARGS+13
   STA   __local_check__2
   LDA   __local_check__6
   SBC   HARGS+14
   STA   __local_check__1
   LDA   __local_check__5
   SBC   HARGS+15
   STA   __local_check__0
   BCS   .carry_inc@1
   DEC   __local_check__4
.carry_inc@1:
   LDA   __local_check__3
   STA   __local_check__9
   LDA   __local_check__2
   STA   __local_check__8
   LDA   __local_check__1
   STA   __local_check__7
   LDA   __local_check__0
   STA   __local_check__6
   LDA   __local_check__4
   AND   #$01
   STA   __local_check__5
   LDA   v2+1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   TAY
   TAX
   AND   #$01
   PHA
   LDA   v2
   CMP   __local_check__9
   LDA   v2+1
   SBC   __local_check__8
   TYA
   SBC   __local_check__7
   TXA
   SBC   __local_check__6
   PLA
   SBC   __local_check__5
   BCC   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   #$00
   SEC
   SBC   v3
   TAY
   LDA   #$00
   SBC   v3+1
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   LDA   #$80
   SBC   #$00
   STA   __local_check__1
   LDA   #$00
   SBC   #$00
   AND   #$01
   STA   __local_check__0
   TYA
   CMP   v4
   TXA
   SBC   v4+1
   PLA
   SBC   v4+2
   LDA   __local_check__1
   SBC   v4+3
   LDA   __local_check__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   CLC
   SBC   v4
   LDA   v1+1
   SBC   v4+1
   LDA   v1+2
   SBC   v4+2
   LDA   v1+3
   SBC   v4+3
   LDA   #$00
   ROL
   STA   HARGS+1
   LDA   #$01
   STA   HARGS
   JSR   udivmod8
   LDA   v4
   CLC
   SBC   #$01
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__0
   LDA   HARGS+2
   CMP   __local_check__0
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v1
   CMP   #$36
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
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
   DS.B  1

v1:
   DC.L  $23FD7E36

v2:
   DC.W  $8000

v3:
   DS.B  2

v4:
   DC.L  $00000009

v5:
   DS.B  4
