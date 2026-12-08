SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v3	EQU	$82
__zpabi_ckd__v3	EQU	$82
__zpabi_check__v4	EQU	$83
__zpabi_ckd__v4	EQU	$83
__zpabi_check__v5_0	EQU	$84
__zpabi_ckd__v5_0	EQU	$84
__zpabi_check__v5_1	EQU	$85
__zpabi_ckd__v5_1	EQU	$85
__local_main__2	EQU	$88
__local_main__3	EQU	$89
__local_check__fail_1	EQU	$8A
__local_ckd__fail_1	EQU	$8A
__local_check__fail_0	EQU	$8B
__local_ckd__fail_0	EQU	$8B
__local_check__0	EQU	$8C
__local_ckd__v0	EQU	$8C
__local_check__1	EQU	$8D
__local_ckd__v2	EQU	$8E
__local_check__3	EQU	$8F
__local_check__4	EQU	$90
__local_ckd11__0	EQU	$90
__local_ckd9__v0	EQU	$90
__local_check__v2	EQU	$91
__local_ckd11__1	EQU	$91
__local_ckd8__0	EQU	$91
__local_ckd9__v4	EQU	$91
__local_check__v0	EQU	$92
__local_ckd11__2	EQU	$92
__local_ckd9__0	EQU	$92
__local_ckd10__v3	EQU	$93
__local_ckd11__4	EQU	$94
__local_ckd11__5	EQU	$95
__local_ckd9__r	EQU	$95
__local_ckd11__r	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v2,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,Y,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v0,__local_ckd__0,__local_ckd__v2,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__v3,__local_ckd10__r,__local_ckd10__4 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v2 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v3,__zpabi_ckd8__v4 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v0,__zpabi_ckd9__v4 locals=__local_ckd9__v0,__local_ckd9__v4,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4 indirect=false in_cycle=false param_regs=A,X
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
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   TXA
   SEC
   SBC   #$13
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0A
   STA   __local_ckd8__0
   ASL
   ASL
   CLC
   ADC   __local_ckd8__0
   ASL
   ASL
   SEC
   SBC   __local_ckd8__0
   CMP   #$BE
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

   CMP   #$10
   LDA   #$02
   ADC   #$00
   STA   __local_ckd9__v0
   TXA
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAY
   TXA
   SEC
   SBC   __local_ckd9__v0
   STA   __local_ckd9__v4
   TYA
   SBC   #$00
   STA   __local_ckd9__0
   LDA   #$00
   BVC   .ckd_novf@3
   LDA   #$01
.ckd_novf@3:
   TAY
   LDA   __local_ckd9__0
   STA   __local_ckd9__r+1
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__v4
   ORA   __local_ckd9__r+1
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v3
   SEC
   JSR   ckd10@run0
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd10__v3
   CMP   #$97
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd11:
   SUBROUTINE

   STA   HARGS+4
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__5
   LDA   #$B5
   STA   HARGS
   LDA   #$07
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd11__2
   LDA   HARGS+10
   STA   __local_ckd11__1
   LDA   HARGS+11
   STA   __local_ckd11__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__2
   INY
   STA   (__local_ckd11__4),Y
   CMP   #$80
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   BCS   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$07
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$B5
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v2
   LDX   __zpabi_ckd__v4
   LDA   __zpabi_ckd__v3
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
   LDX   __zpabi_ckd__v4
   LDA   __local_ckd__v0
   JSR   ckd9
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __zpabi_ckd__v3
   JSR   ckd10
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v2
   JSR   ckd11
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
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
   LDA   __zpabi_check__v4
   CMP   #$03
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
   SEC
   SBC   __local_check__v2
   STA   HARGS
   JSR   ckd10@run0
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   __local_check__v0
   CLC
   SBC   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   JSR   ckd10@run0
   JSR   ckd10@run0
   JSR   ckd10@run0
   JSR   ckd10@run0
   LDA   #$00
   ROL
   ORA   HARGS+4
   STA   __local_check__1
   LDA   HARGS+5
   BNE   .jcmp_skip@5
   LDA   __local_check__1
   CMP   #$01
   BEQ   .if_end@13
.jcmp_skip@5:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __local_check__v0
   CMP   #$80
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v4
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__0
   LDA   __zpabi_check__v4
   EOR   __zpabi_check__v4
   STA   __local_check__1
   LDA   __local_check__0
   EOR   __local_check__0
   STA   __local_check__0
   LDA   __zpabi_check__v5_0
   AND   __local_check__1
   STA   __local_check__4
   LDA   __zpabi_check__v5_1
   AND   __local_check__0
   TAY
   LDA   #$01
   CMP   __local_check__v2
   LDA   #$00
   ROL
   STA   __local_check__0
   TYA
   BNE   .if_end@15
   LDA   __local_check__4
   CMP   __local_check__0
   BNE   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@13
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .if_end@16
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v3
   BEQ   .and_false@17
   LDA   #$02
   BNE   .and_end@18
.and_false@17:
   LDA   #$01
.and_end@18:
   STA   __local_check__3
   LDA   __zpabi_check__v1_0
   STA   __local_check__0
   LDA   __zpabi_check__v1_1
   STA   __local_check__1
   LDX   __zpabi_check__v5_0
   BEQ   .shift_done@15
.shift_loop@14:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .and_false@19
   LDA   #$01
.and_false@19:
.and_end@20:
   AND   __local_check__3
   LDY   #$00
   ORA   #$00
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .lnot_true@16
   TYA
   JMP   .lnot_end@17
.lnot_true@16:
   LDA   #$01
.lnot_end@17:
   STA   __local_check__1
   TYA
   LDX   __local_check__v2
   BEQ   .shift_done@19
.shift_loop@18:
   LSR
   DEX
   BNE   .shift_loop@18
.shift_done@19:
   EOR   __local_check__1
   CMP   #$01
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   __local_check__v0
   CMP   #$80
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$97
   STA   __zpabi_check__v3
   LDA   #$03
   STA   __zpabi_check__v4
   LDA   #$01
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v5_1
   LDY   #$01
   LDA   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$97
   STA   __zpabi_ckd__v3
   LDA   #$03
   STA   __zpabi_ckd__v4
   LDA   #$01
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v5_1
   LDY   #$01
   LDA   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
