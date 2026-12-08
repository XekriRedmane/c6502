SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v2_0	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd__v2_1	EQU	$83
__zpabi_check__v4	EQU	$84
__zpabi_ckd__v4	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd11__v5_0	EQU	$85
__zpabi_ckd__v5_0	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd11__v5_1	EQU	$86
__zpabi_ckd__v5_1	EQU	$86
__local_main__2	EQU	$89
__local_main__3	EQU	$8A
__local_check__fail_1	EQU	$8B
__local_ckd__fail_1	EQU	$8B
__local_check__fail_0	EQU	$8C
__local_ckd__fail_0	EQU	$8C
__local_check__0	EQU	$8D
__local_ckd__0	EQU	$8D
__local_check__1	EQU	$8E
__local_check__2	EQU	$8F
__local_ckd__v3	EQU	$8F
__local_check__3	EQU	$90
__local_ckd__v0	EQU	$90
__local_check__4	EQU	$91
__local_ckd10__v3	EQU	$91
__local_ckd11__v0	EQU	$91
__local_ckd8__v0	EQU	$91
__local_ckd9__v5_1	EQU	$91
__local_ckd11__0	EQU	$92
__local_ckd8__0	EQU	$92
__local_ckd9__v5_0	EQU	$92
__local_check__v0	EQU	$93
__local_ckd10__0	EQU	$93
__local_ckd11__1	EQU	$93
__local_ckd9__0	EQU	$93
__local_ckd11__2	EQU	$94
__local_ckd11__3	EQU	$95
__local_ckd8__2	EQU	$95
__local_ckd9__2	EQU	$95
__local_ckd10__r	EQU	$96
__local_ckd11__4	EQU	$96
__local_ckd9__3	EQU	$96
__local_ckd11__5	EQU	$97
__local_ckd9__r	EQU	$97
__local_ckd8__r	EQU	$98
__local_ckd11__7	EQU	$99
__local_ckd11__8	EQU	$9A
__local_ckd11__r	EQU	$9B

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,Y,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v3,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v3 locals=__local_ckd10__v3,__local_ckd10__v0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v0,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__v0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__r,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16 indirect=false in_cycle=false param_regs=A,,
; def ckd8 params=__zpabi_ckd8__v0,__zpabi_ckd8__v4 locals=__local_ckd8__v0,__local_ckd8__0,__local_ckd8__v4,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 locals=__local_ckd9__v5_1,__local_ckd9__v5_0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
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

   SEC
   SBC   #$04
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$10
   STA   __local_ckd8__0
   CPX   #$06
   LDA   #$10
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __local_ckd8__0
   STA   __local_ckd8__2
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd8__v0
   TYA
   STA   __local_ckd8__r+1
   TXA
   STA   __local_ckd8__r+2
   PLA
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__v0
   BNE   .or_true@0
   LDA   __local_ckd8__2
   ORA   __local_ckd8__r+1
   ORA   __local_ckd8__r+2
   ORA   __local_ckd8__r+3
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
   STY   __local_ckd9__2
   LDY   #>__local_ckd9__r
   STY   __local_ckd9__3
   CMP   #$0B
   TXA
   SBC   #$00
   LDA   #$0D
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   LDA   #$92
   STA   HARGS+4
   LDA   #$37
   STA   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd9__0
   LDA   HARGS+10
   STA   __local_ckd9__v5_0
   LDA   HARGS+11
   STA   __local_ckd9__v5_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__v5_0
   INY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__v5_1
   INY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$02
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$D2
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$6A
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   TAY
   CPX   #$0A
   LDA   #$0B
   ADC   #$00
   STA   __local_ckd10__0
   TYA
   SEC
   SBC   #$0B
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd10__v3
   CLC
   ADC   __local_ckd10__0
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   ADC   #$00
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd10__0
   CLC
   ADC   __local_ckd10__v3
   STA   __local_ckd10__r
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$0B
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__7
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__8
   LDA   __local_ckd11__v0
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_ckd11__v0
   STA   HARGS
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v5_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v5_1
   STA   HARGS+9
   TYA
   STA   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+17
   STA   __local_ckd11__5
   LDA   HARGS+18
   STA   __local_ckd11__4
   LDA   HARGS+19
   STA   __local_ckd11__3
   LDA   HARGS+20
   STA   __local_ckd11__2
   LDA   HARGS+21
   STA   __local_ckd11__1
   LDA   HARGS+22
   STA   __local_ckd11__0
   LDA   HARGS+23
   STA   __local_ckd11__v0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__5
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__4
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__3
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__2
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__1
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__0
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__v0
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__r
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   ORA   __local_ckd11__r+4
   ORA   __local_ckd11__r+5
   ORA   __local_ckd11__r+6
   ORA   __local_ckd11__r+7
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v3
   LDX   __zpabi_ckd__v4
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
   LDX   __zpabi_ckd11__v5_1
   LDA   __zpabi_ckd11__v5_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v3
   LDA   __local_ckd__v0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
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
   TYA
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __local_check__v0
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   TAY
   LDA   __local_check__v0
   CMP   __zpabi_check__v5_0
   TYA
   SBC   __zpabi_check__v5_1
   LDA   #$00
   ROL
   TAX
   LDA   #$00
   STA   __local_check__0
   STA   __local_check__1
   CPX   #$00
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v2_0
   EOR   __zpabi_check__v5_0
   STA   __local_check__2
   LDA   __zpabi_check__v2_1
   EOR   __zpabi_check__v5_1
   STA   __local_check__1
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   BEQ   .lnot_true@9
   LDA   #$00
   BEQ   .lnot_end@10
.lnot_true@9:
   LDA   #$01
.lnot_end@10:
   EOR   __local_check__2
   STA   __local_check__3
   LDA   __local_check__1
   STA   __local_check__2
   LDA   __zpabi_check__v4
   BEQ   .and_false@15
   LDA   #$02
   LDX   #$01
   CMP   __local_check__v0
   BEQ   .and_end@16
.and_false@15:
   LDX   #$00
.and_end@16:
   STX   __local_check__1
   LDA   __local_check__3
   CLC
   SBC   __local_check__1
   LDA   __local_check__2
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v2_1
   CMP   #$80
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v2_0
   BEQ   .vthread@0
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   __zpabi_check__v2_0
.vthread@0:
   STA   HARGS
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v1_0
   STA   HARGS+2
   LDA   __zpabi_check__v1_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   __zpabi_check__v2_1
   ASL
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   #$38
   EOR   __zpabi_check__v4
   CMP   __local_check__4
   LDA   #$3E
   SBC   #$00
   LDA   #$D5
   SBC   #$00
   LDA   #$4E
   SBC   #$00
   LDA   HARGS+4
   ADC   #$00
   STA   __local_check__1
   LDA   #$00
   ADC   #$00
   BNE   .jcmp_skip@12
   LDA   __local_check__1
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __local_check__v0
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   BNE   .thread@0
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .cmp_true@15
.thread@0:
   LDA   #$00
.cmp_true@15:
.cmp_end@16:
   STA   __local_check__0
   LDA   __local_check__v0
   CMP   __local_check__0
   LDA   __local_check__3
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   LDA   __local_check__1
   SBC   #$00
   BCS   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   LDA   #$80
   STA   __zpabi_check__v2_1
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v4
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDY   #$00
   LDA   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   LDA   #$80
   STA   __zpabi_ckd__v2_1
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v4
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDY   #$00
   LDA   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
