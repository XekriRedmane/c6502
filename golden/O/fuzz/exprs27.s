SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v5	EQU	$26
v1	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_1	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_0	EQU	$87
__local_check__0	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_check__1	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__2	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__3	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__4	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_check__5	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_check__6	EQU	$8E
__local_ckd10__r	EQU	$8E
__local_ckd8__r	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_check__7	EQU	$8F
__local_ckd9__8	EQU	$90
__local_ckd9__9	EQU	$91
__local_ckd9__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run2 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v5 size=1 at=auto def=true init=$FF weight=5
; zp v1 size=2 at=auto def=true init=$00,$80 weight=9
; runtime hargs_size=32 hargs_need=29
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__4
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__5
   LDA   v1
   STA   HARGS
   STA   HARGS+4
   LDA   v1+1
   STA   HARGS+1
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   ckd8@run2
   LDA   HARGS+9
   STA   __local_ckd8__2
   LDA   HARGS+10
   STA   __local_ckd8__1
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__2
   INY
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__1
   INY
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__0
   INY
   STA   (__local_ckd8__4),Y
   LDA   #$00
   INY
   STA   (__local_ckd8__4),Y
   INY
   STA   (__local_ckd8__4),Y
   INY
   STA   (__local_ckd8__4),Y
   INY
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$40
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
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

ckd8@run2:
   SUBROUTINE

   STA   HARGS+6
   STA   HARGS+7
   JMP   mul32

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__9
   JSR   ckd9@run0
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$01
   STA   HARGS+4
   LDA   #$80
   STA   HARGS+5
   LDA   #$FF
   JSR   ckd8@run2
   LDA   HARGS+9
   STA   __local_ckd9__6
   LDA   HARGS+10
   STA   __local_ckd9__5
   LDA   HARGS+11
   STA   __local_ckd9__4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__3
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__6
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__4
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__3
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$80
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$80
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   LDA   v5
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   RTS

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__4
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__5
   JSR   ckd9@run0
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   LDA   v1
   STA   HARGS+4
   LDA   v1+1
   STA   HARGS+5
   TYA
   JSR   ckd8@run2
   LDA   HARGS+8
   STA   __local_ckd10__3
   LDA   HARGS+9
   STA   __local_ckd10__2
   LDA   HARGS+10
   STA   __local_ckd10__1
   LDA   HARGS+11
   STA   __local_ckd10__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__2
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__3
   CLC
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$7F
   LDA   __local_ckd10__1
   SBC   #$00
   LDA   __local_ckd10__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$80
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$01
   CMP   #$01
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   LDX   #$00
   RTS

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

   LDA   #$00
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v3
   CLC
   SBC   #$00
   LDA   v3+1
   SBC   #$00
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   LDA   v3+4
   SBC   #$00
   LDA   #$00
   ROL
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__0
   LDA   #$00
   SBC   #$00
   STA   __local_check__r_0
   LDA   v1+1
   BNE   .cmp_true@2
   LDA   v1
   CMP   v5
   BNE   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   EOR   #$01
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   LDA   __local_check__0
   STA   HARGS
   LDA   __local_check__r_0
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   ORA   HARGS+5
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v1+1
   CMP   #$80
   BNE   .jcmp_skip@5
   LDA   v1
   BEQ   .if_end@14
.jcmp_skip@5:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   JSR   ckd9@run0
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STA   HARGS+4
   LDX   #$04
.check@reroll@0:
   LDA   v3,X
   STA   HARGS+8,X
   DEX
   BPL   .check@reroll@0
   JSR   check@run1
   JSR   mul64
   LDA   HARGS+20
   AND   #$01
   STA   __local_check__r_1
   LDA   #$00
   CLC
   SBC   HARGS+16
   LDA   #$00
   SBC   HARGS+17
   LDA   #$00
   SBC   HARGS+18
   LDA   #$00
   SBC   HARGS+19
   LDA   #$00
   SBC   __local_check__r_1
   LDA   #$00
   ROL
   LDY   #$00
   EOR   #$FF
   SEC
   ADC   v3
   STA   __local_check__2
   LDA   v3+1
   SBC   #$00
   STA   __local_check__1
   LDA   v3+2
   SBC   #$00
   STA   __local_check__0
   LDA   v3+3
   SBC   #$00
   STA   __local_check__r_0
   LDA   v3+4
   SBC   #$00
   LSR
   BCS   .jcmp_skip@6
   LDA   __local_check__r_0
   BNE   .jcmp_skip@6
   LDA   __local_check__0
   BNE   .jcmp_skip@6
   LDA   __local_check__1
   BNE   .jcmp_skip@6
   LDA   __local_check__2
   CMP   #$0E
   BEQ   .if_end@15
.jcmp_skip@6:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v1
   ORA   v3
   STA   __local_check__7
   LDA   v1+1
   ORA   v3+1
   TAX
   LDA   v1
   CLC
   SBC   v1
   LDA   v1+1
   SBC   v1+1
   TYA
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__7
   STA   __local_check__2
   TXA
   SBC   #$00
   STA   __local_check__1
   LDA   v3+2
   SBC   #$00
   STA   __local_check__0
   LDA   v3+3
   SBC   #$00
   STA   __local_check__r_0
   LDA   v3+4
   SBC   #$00
   LDX   __local_check__2
   STX   __local_check__7
   LDX   __local_check__1
   STX   __local_check__6
   LDX   __local_check__0
   STX   __local_check__5
   LDX   __local_check__r_0
   STX   __local_check__4
   AND   #$01
   STA   __local_check__3
   LDX   #$03
.check@reroll@1:
   LDA   v0,X
   STA   HARGS+8,X
   DEX
   BPL   .check@reroll@1
   LDX   #$04
.check@reroll@2:
   LDA   v3,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@2
   TYA
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   SEC
   LDA   #$00
   SBC   HARGS+24
   TAY
   LDA   #$00
   SBC   HARGS+25
   TAX
   LDA   #$00
   SBC   HARGS+26
   PHA
   LDA   #$00
   SBC   HARGS+27
   STA   __local_check__r_0
   LDA   #$00
   SBC   HARGS+28
   AND   #$01
   STA   __local_check__r_1
   TYA
   CMP   __local_check__7
   TXA
   SBC   __local_check__6
   PLA
   SBC   __local_check__5
   LDA   __local_check__r_0
   SBC   __local_check__4
   LDA   __local_check__r_1
   SBC   __local_check__3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   ORA   v4
   TAY
   LDA   v1+1
   ORA   v4+1
   TAX
   TYA
   CLC
   SBC   v3
   TXA
   SBC   v3+1
   LDA   v4+2
   SBC   v3+2
   LDA   v4+3
   SBC   v3+3
   LDA   #$00
   SBC   v3+4
   LDA   #$00
   ROL
   CLC
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$01
   SEC
   SBC   v0
   TAY
   LDA   #$00
   SBC   v0+1
   STA   __local_check__1
   LDA   #$00
   SBC   v0+2
   STA   __local_check__0
   LDA   #$00
   SBC   v0+3
   STA   __local_check__r_0
   LDA   #$00
   SBC   #$00
   AND   #$01
   STA   __local_check__r_1
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   BEQ   .lnot_true@7
   LDA   #$00
   BEQ   .lnot_end@8
.lnot_true@7:
   LDA   #$01
.lnot_end@8:
   STA   __local_check__7
   LDA   #$00
   STA   __local_check__6
   LDY   #$00
   STY   __local_check__5
   STY   __local_check__4
   STY   __local_check__3
   STY   HARGS+9
   STA   HARGS+10
   LDA   v5
   STA   HARGS+8
   STY   HARGS+11
   STY   HARGS+12
   LDX   #$04
.check@reroll@3:
   LDA   v3,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@3
   JSR   check@run1
   JSR   udivmod64
   LDA   HARGS+24
   EOR   #$FF
   STA   __local_check__2
   LDA   HARGS+25
   EOR   #$FF
   STA   __local_check__1
   LDA   HARGS+26
   EOR   #$FF
   STA   __local_check__0
   LDA   HARGS+27
   EOR   #$FF
   STA   __local_check__r_0
   LDA   HARGS+28
   EOR   #$FF
   AND   #$01
   STA   __local_check__r_1
   LDA   __local_check__3
   CMP   __local_check__r_1
   BNE   .if_end@19
   LDA   __local_check__4
   CMP   __local_check__r_0
   BNE   .if_end@19
   LDA   __local_check__5
   CMP   __local_check__0
   BNE   .if_end@19
   LDA   __local_check__6
   CMP   __local_check__1
   BNE   .if_end@19
   LDA   __local_check__7
   CMP   __local_check__2
   BNE   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   TYA
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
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
   DC.L  $10000000

v2:
   DC.B  $08

v3:
   DC.B  $0E
   DS.B  4

v4:
   DS.B  4

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v1
   LDA   #$80
   STA   v1+1
   LDA   #$FF
   STA   v5
   RTS
