SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v4	EQU	$84
__zpabi_ckd__v4	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd9__v5_0	EQU	$85
__zpabi_ckd__v5_0	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd9__v5_1	EQU	$86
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
__local_ckd10__v4	EQU	$8F
__local_ckd9__v4	EQU	$8F
__local_ckd10__0	EQU	$90
__local_ckd11__0	EQU	$90
__local_ckd8__v5_0	EQU	$90
__local_ckd9__0	EQU	$90
__local_ckd10__1	EQU	$91
__local_ckd11__1	EQU	$91
__local_ckd9__1	EQU	$91
__local_ckd11__2	EQU	$92
__local_ckd9__2	EQU	$92
__local_check__6	EQU	$93
__local_ckd11__3	EQU	$93
__local_ckd9__3	EQU	$93
__local_check__v2	EQU	$94
__local_ckd10__r	EQU	$94
__local_ckd9__4	EQU	$94
__local_check__v0	EQU	$95
__local_ckd9__5	EQU	$95
__local_ckd11__r	EQU	$96
__local_ckd9__r	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v2,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,Y,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,Y,,,,,
; def ckd10 params=__zpabi_ckd10__v4 locals=__local_ckd10__v4,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v4 locals=__local_ckd11__v4,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 locals=__local_ckd8__v5_1,__local_ckd8__v5_0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v4,__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 locals=__local_ckd9__v4,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r,__local_ckd9__7 indirect=false in_cycle=false param_regs=A,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd9:__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1 live=ckd:ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   CMP   #$05
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run0
   CLC
   ADC   #$0D
   SEC
   SBC   #$FE
   STA   __local_ckd8__v5_0
   LDA   #$00
   SBC   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__v5_0
   CMP   #$0F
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

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDX   #<__local_ckd9__r
   STX   __local_ckd9__4
   LDX   #>__local_ckd9__r
   STX   __local_ckd9__5
   CMP   #$09
   LDA   #$02
   ADC   #$00
   STA   __local_ckd9__v4
   LDA   __zpabi_ckd9__v5_1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd9__v4
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_ckd9__v5_0
   STA   HARGS+4
   LDA   __zpabi_ckd9__v5_1
   STA   HARGS+5
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd9__3
   LDA   HARGS+9
   STA   __local_ckd9__2
   LDA   HARGS+10
   STA   __local_ckd9__1
   LDA   HARGS+11
   STA   __local_ckd9__v4
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__4),Y
   LDA   __local_ckd9__2
   INY
   STA   (__local_ckd9__4),Y
   LDA   __local_ckd9__v4
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__0
   LDA   #$FF
   CMP   __local_ckd9__3
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   SBC   __local_ckd9__v4
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__0
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$56
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$D7
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v4
   CLC
   ADC   __local_ckd10__v4
   STA   __local_ckd10__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd10__0
   LDA   #$00
   BVC   .ckd_novf@4
   LDA   #$01
.ckd_novf@4:
   TAY
   LDA   __local_ckd10__0
   STA   __local_ckd10__r+1
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__1
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   CLC
   ADC   #$FF
   STA   __local_ckd11__3
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd11__2
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd11__0
   LDA   #$00
   BVC   .ckd_novf@5
   LDA   #$01
.ckd_novf@5:
   TAY
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+3
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__3
   CMP   #$7F
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd9__v5_1
   LDA   __zpabi_ckd9__v5_0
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
   LDA   __zpabi_ckd__v4
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __zpabi_ckd__v4
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v4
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
   STY   __local_check__v2
   TYA
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__6
   LDA   __zpabi_check__v5_1
   JSR   ckd8@run0
   EOR   #$01
   STA   __local_check__fail_0
   TYA
   EOR   __local_check__fail_0
   ORA   __local_check__6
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
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v3_0
   CMP   __local_check__v2
   LDA   __zpabi_check__v3_1
   SBC   __local_check__6
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd8@run0
   STA   __local_check__0
   LDA   __zpabi_check__v5_1
   BNE   .thread@0
   LDA   __zpabi_check__v5_0
   CMP   __local_check__0
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   HARGS
   LDA   __local_check__v0
   JSR   umul8x8
   ORA   HARGS+1
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __local_check__v2
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   #$00
   CMP   __zpabi_check__v1_1
   BNE   .cmp_end@13
   LDA   __local_check__v0
   CMP   __zpabi_check__v1_0
   BEQ   .cmp_true@12
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   STA   HARGS+4
   LDA   __zpabi_check__v1_0
   STA   HARGS
   LDA   __zpabi_check__v1_1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   lsr32
   LDA   HARGS+5
   CMP   __zpabi_check__v1_0
   LDA   HARGS+6
   SBC   __zpabi_check__v1_1
   LDA   HARGS+7
   SBC   #$00
   LDA   HARGS+8
   SBC   #$00
   BCS   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v3_0
   STA   HARGS
   LDA   __zpabi_check__v3_1
   STA   HARGS+1
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+4
   STA   HARGS
   LDA   HARGS+5
   STA   HARGS+1
   LDA   __zpabi_check__v1_0
   STA   HARGS+2
   LDA   __zpabi_check__v1_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   __zpabi_check__v4
   ORA   __zpabi_check__v3_0
   TAY
   LDA   __local_check__v0
   EOR   __zpabi_check__v3_0
   STA   __local_check__1
   LDA   #$00
   EOR   __zpabi_check__v3_1
   STA   __local_check__0
   TYA
   CMP   __local_check__1
   LDA   __zpabi_check__v3_1
   SBC   __local_check__0
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   JSR   ckd8@run0
   ORA   HARGS+6
   STA   __local_check__1
   LDA   HARGS+7
   CMP   #$1D
   BNE   .jcmp_skip@16
   LDA   __local_check__1
   CMP   #$47
   BEQ   .if_end@18
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v2
   STA   HARGS
   STA   HARGS+2
   LDA   __local_check__6
   STA   HARGS+1
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+5
   BMI   .jcmp_skip@19
   BNE   .jcmp_skip@19
   LDA   HARGS+4
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@19:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$97
   STA   __zpabi_check__v1_0
   LDA   #$7A
   STA   __zpabi_check__v1_1
   LDA   #$EA
   STA   __zpabi_check__v3_0
   LDA   #$CC
   STA   __zpabi_check__v3_1
   LDA   #$80
   STA   __zpabi_check__v4
   LDA   #$9D
   STA   __zpabi_check__v5_0
   LDA   #$C7
   STA   __zpabi_check__v5_1
   LDY   #$01
   LDA   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$97
   STA   __zpabi_ckd__v1_0
   LDA   #$7A
   STA   __zpabi_ckd__v1_1
   LDA   #$EA
   STA   __zpabi_ckd__v3_0
   LDA   #$CC
   STA   __zpabi_ckd__v3_1
   LDA   #$80
   STA   __zpabi_ckd__v4
   LDA   #$9D
   STA   __zpabi_ckd__v5_0
   LDA   #$C7
   STA   __zpabi_ckd__v5_1
   LDY   #$01
   LDA   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
