SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v3	EQU	$82
__zpabi_ckd__v3	EQU	$82
__zpabi_check__v4_0	EQU	$83
__zpabi_ckd__v4_0	EQU	$83
__zpabi_check__v4_1	EQU	$84
__zpabi_ckd__v4_1	EQU	$84
__zpabi_check__v4_2	EQU	$85
__zpabi_ckd__v4_2	EQU	$85
__zpabi_check__v4_3	EQU	$86
__zpabi_ckd__v4_3	EQU	$86
__zpabi_check__v4_4	EQU	$87
__zpabi_ckd__v4_4	EQU	$87
__zpabi_check__v4_5	EQU	$88
__zpabi_ckd__v4_5	EQU	$88
__zpabi_check__v4_6	EQU	$89
__zpabi_ckd__v4_6	EQU	$89
__zpabi_check__v4_7	EQU	$8A
__zpabi_ckd__v4_7	EQU	$8A
__zpabi_check__v5_0	EQU	$8B
__zpabi_ckd__v5_0	EQU	$8B
__zpabi_check__v5_1	EQU	$8C
__zpabi_ckd__v5_1	EQU	$8C
__local_main__2	EQU	$8F
__local_main__3	EQU	$90
__local_check__fail_1	EQU	$91
__local_ckd__fail_1	EQU	$91
__local_check__fail_0	EQU	$92
__local_ckd__fail_0	EQU	$92
__local_check__0	EQU	$93
__local_ckd__0	EQU	$93
__local_check__v1	EQU	$94
__local_check__1	EQU	$95
__local_ckd__v1	EQU	$95
__local_check__2	EQU	$96
__local_ckd__v0_1	EQU	$96
__local_check__3	EQU	$97
__local_ckd__v0_0	EQU	$97
__local_check__4	EQU	$98
__local_ckd8__0	EQU	$98
__local_check__5	EQU	$99
__local_ckd10__v1	EQU	$99
__local_ckd11__v1	EQU	$99
__local_ckd8__1	EQU	$99
__local_ckd9__0	EQU	$99
__local_check__6	EQU	$9A
__local_ckd10__v0_0	EQU	$9A
__local_ckd11__0	EQU	$9A
__local_ckd8__2	EQU	$9A
__local_ckd9__1	EQU	$9A
__local_check__v0_1	EQU	$9C
__local_ckd8__4	EQU	$9C
__local_ckd9__r	EQU	$9C
__local_check__v0_0	EQU	$9D
__local_ckd10__r	EQU	$9D
__local_ckd11__r	EQU	$9D
__local_ckd8__5	EQU	$9D
__local_ckd8__r	EQU	$9E

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v4_4,__zpabi_check__v4_5,__zpabi_check__v4_6,__zpabi_check__v4_7,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__v1,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v4_4,__zpabi_ckd__v4_5,__zpabi_ckd__v4_6,__zpabi_ckd__v4_7,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v1 locals=__local_ckd10__v0_1,__local_ckd10__v1,__local_ckd10__v0_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false param_regs=A,X,Y
; def ckd11 params=__zpabi_ckd11__v1,__zpabi_ckd11__v3 locals=__local_ckd11__v3,__local_ckd11__v1,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__r,__local_ckd11__4 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 locals=__local_ckd9__v5_1,__local_ckd9__0,__local_ckd9__1,__local_ckd9__v5_0,__local_ckd9__r indirect=false in_cycle=false param_regs=A,X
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
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   HARGS
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__4
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__5
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   LDA   #$72
   STA   HARGS+4
   LDA   #$58
   STA   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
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
   SEC
   LDA   __local_ckd8__1
   SBC   #$01
   LDA   __local_ckd8__0
   SBC   #$00
   BCS   .or_true@0
   LDA   __local_ckd8__r
   ORA   __local_ckd8__r+1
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

   LDY   #<__local_ckd9__r
   STY   __local_ckd9__0
   LDY   #>__local_ckd9__r
   STY   __local_ckd9__1
   CMP   #$07
   TXA
   SBC   #$00
   LDA   #$04
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd9__0),Y
   LDA   __local_ckd9__r
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STY   __local_ckd10__v1
   CMP   #$14
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$03
   SEC
   SBC   __local_ckd10__v1
   STA   __local_ckd10__v0_0
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   ROL
   EOR   #$01
   TAX
   TYA
   STA   __local_ckd10__r+1
   TXA
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__v0_0
   CMP   #$02
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v1
   CPX   #$0B
   LDA   #$0F
   ADC   #$00
   CLC
   ADC   __local_ckd11__v1
   STA   __local_ckd11__0
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__v1
   LDA   #$00
   BVC   .ckd_novf@1
   LDA   #$01
.ckd_novf@1:
   TAY
   LDA   __local_ckd11__v1
   STA   __local_ckd11__r+1
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__0
   CMP   #$11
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
   BNE   .ckd@ssa_block@1
   STA   __local_ckd__fail_0
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$00
   STA   __local_ckd__fail_0
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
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
   LDX   __zpabi_ckd__v3
   LDA   __local_ckd__v1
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v1
   SEC
   LDA   #$00
   SBC   __zpabi_check__v5_0
   STA   __local_check__fail_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   ORA   __local_check__fail_0
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v3
   CMP   #$02
   LDA   #$00
   ROL
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   BCS   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v3
   CMP   #$80
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   __zpabi_check__v3
.vthread@0:
   LDX   __local_check__v1
   BEQ   .shift_done@3
.shift_loop@2:
   LSR
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   PHA
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   LDA   __zpabi_check__v4_4
   STA   HARGS+4
   LDA   __zpabi_check__v4_5
   STA   HARGS+5
   LDA   __zpabi_check__v4_6
   STA   HARGS+6
   LDA   __zpabi_check__v4_7
   STA   HARGS+7
   STY   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   PLA
   CLC
   SBC   HARGS+16
   LDA   #$00
   SBC   HARGS+17
   LDA   #$00
   SBC   HARGS+18
   LDA   #$00
   SBC   HARGS+19
   LDA   #$00
   SBC   HARGS+20
   LDA   #$00
   SBC   HARGS+21
   LDA   #$00
   SBC   HARGS+22
   LDA   #$00
   SBC   HARGS+23
   LDA   __zpabi_check__v4_0
   ADC   #$00
   STA   __local_check__6
   LDA   __zpabi_check__v4_1
   ADC   #$00
   STA   __local_check__5
   LDA   __zpabi_check__v4_2
   ADC   #$00
   STA   __local_check__4
   LDA   __zpabi_check__v4_3
   ADC   #$00
   STA   __local_check__3
   LDA   __zpabi_check__v4_4
   ADC   #$00
   STA   __local_check__2
   LDA   __zpabi_check__v4_5
   ADC   #$00
   STA   __local_check__1
   LDA   __zpabi_check__v4_6
   ADC   #$00
   STA   __local_check__v1
   LDA   __zpabi_check__v4_7
   ADC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__v1
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__3
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__4
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__5
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __local_check__6
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@4:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v3
   AND   #$3F
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   #$00
   CMP   __zpabi_check__v4_7
   BNE   .cmp_true@5
   CMP   __zpabi_check__v4_6
   BNE   .cmp_true@5
   CMP   __zpabi_check__v4_5
   BNE   .cmp_true@5
   CMP   __zpabi_check__v4_4
   BNE   .cmp_true@5
   CMP   __zpabi_check__v4_3
   BNE   .cmp_true@5
   CMP   __zpabi_check__v4_2
   BNE   .cmp_true@5
   LDA   #$01
   CMP   __zpabi_check__v4_1
   BNE   .cmp_end@6
   LDA   #$00
   CMP   __zpabi_check__v4_0
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   __local_check__1
   SEC
   LDA   #$00
   SBC   __local_check__v0_0
   STA   __local_check__v1
   LDA   #$00
   SBC   __local_check__v0_1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@9
   LDA   __local_check__1
   CMP   __local_check__v1
   BEQ   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   AND   #$3F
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

   LDA   #$FF
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   STA   __zpabi_check__v4_4
   STA   __zpabi_check__v4_5
   STA   __zpabi_check__v4_6
   STA   __zpabi_check__v4_7
   LDA   #$80
   STA   __zpabi_check__v3
   LDA   #$00
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   TAX
   LDY   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$FF
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   STA   __zpabi_ckd__v4_4
   STA   __zpabi_ckd__v4_5
   STA   __zpabi_ckd__v4_6
   STA   __zpabi_ckd__v4_7
   LDA   #$80
   STA   __zpabi_ckd__v3
   LDA   #$00
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   TAX
   LDY   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
