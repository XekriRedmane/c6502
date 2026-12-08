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
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd__v3_0	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd__v3_1	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd9__v4_0	EQU	$86
__zpabi_ckd__v4_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd9__v4_1	EQU	$87
__zpabi_ckd__v4_1	EQU	$87
__local_main__2	EQU	$8A
__local_main__3	EQU	$8B
__local_check__fail_1	EQU	$8C
__local_ckd__fail_1	EQU	$8C
__local_check__fail_0	EQU	$8D
__local_ckd__v0	EQU	$8E
__local_check__1	EQU	$8F
__local_ckd8__0	EQU	$91
__local_check__v0	EQU	$92
__local_ckd10__v4_0	EQU	$92
__local_ckd8__1	EQU	$92
__local_ckd9__0	EQU	$92
__local_ckd8__v4_0	EQU	$93
__local_ckd9__1	EQU	$93
__local_ckd8__2	EQU	$94
__local_ckd9__r	EQU	$96
__local_ckd8__v4_1	EQU	$97
__local_ckd8__r	EQU	$98

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__v5,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__v4_1,__local_ckd10__v4_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__v4_0,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__v4_1,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v0,__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1 locals=__local_ckd9__v0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1 live=ckd:ckd8,ckd9 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v4_0
   STX   __local_ckd8__v4_1
   CMP   #$01
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   JSR   ckd8@run0
   CLC
   ADC   #$04
   STA   __local_ckd8__1
   TXA
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd8__2
   STA   __local_ckd8__0
   LDA   __local_ckd8__1
   CLC
   ADC   __local_ckd8__v4_0
   STA   __local_ckd8__v4_0
   LDA   #$00
   ADC   __local_ckd8__v4_1
   TAY
   LDA   #$00
   ADC   __local_ckd8__2
   LDA   #$00
   ADC   __local_ckd8__0
   TAX
   TYA
   STA   __local_ckd8__r+1
   TXA
   BMI   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__v4_0
   CMP   #$08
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

   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   CLC
   ADC   __zpabi_ckd9__v4_0
   STA   __local_ckd9__1
   LDA   __zpabi_ckd9__v4_1
   ADC   #$00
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
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$04
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   CMP   #$0A
   TXA
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   JSR   ckd8@run0
   CLC
   ADC   #$11
   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_ckd10__v4_0
   JSR   ckd8@run0
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__v4_0
   CMP   #$EF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$E7
   CMP   #$E7
   BNE   .or_true@6
   LDA   #$07
   CMP   #$07
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   LDX   __zpabi_ckd9__v4_1
   LDA   __zpabi_ckd9__v4_0
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __local_ckd__v0
   JSR   ckd9
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd9__v4_1
   LDA   __zpabi_ckd9__v4_0
   JSR   ckd10
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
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

   STA   __local_check__v0
   LDA   __zpabi_check__v3_0
   SEC
   SBC   #$01
   STA   __local_check__fail_0
   LDA   __zpabi_check__v3_1
   SBC   #$00
   STA   __local_check__fail_1
   LDA   #$01
   CMP   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__fail_1
   LDA   #$00
   ROL
   TAX
   LDA   __zpabi_check__v3_1
   LSR
   STA   __local_check__1
   LDA   __zpabi_check__v3_0
   ROR
   LSR   __local_check__1
   ROR
   PHA
   SEC
   LDA   #$00
   SBC   __zpabi_check__v3_0
   STA   __local_check__fail_1
   LDA   #$00
   SBC   __zpabi_check__v3_1
   STA   __local_check__fail_0
   PLA
   EOR   __local_check__fail_1
   STA   __local_check__fail_1
   LDA   __local_check__1
   EOR   __local_check__fail_0
   PHA
   TXA
   ORA   __local_check__fail_1
   STA   __local_check__fail_1
   PLA
   CMP   #$FF
   BNE   .jcmp_skip@5
   LDA   __local_check__fail_1
   CMP   #$FB
   BNE   .jcmp_skip@5
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@16
.jcmp_skip@5:
   LDA   #$04
   STA   __local_check__fail_0
   LDA   #$00
.if_end@16:
   STA   __local_check__fail_1
   TYA
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   TAX
   LDA   __zpabi_check__v3_0
   CMP   __zpabi_check__v1_0
   LDA   __zpabi_check__v3_1
   SBC   __zpabi_check__v1_1
   LDA   #$00
   ROL
   EOR   #$07
   STA   __local_check__1
   TXA
   BNE   .thread@0
   CPY   __local_check__v0
   BEQ   .cmp_true@8
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   CMP   __local_check__1
   JSR   ckd8@run0
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@18:
   LDA   __zpabi_check__v4_1
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v4_0
   CMP   #$03
   BEQ   .if_end@19
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   CPY   #$68
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v2_0
   STA   HARGS+2
   LDA   __zpabi_check__v2_1
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   CMP   __zpabi_check__v4_0
   LDA   HARGS+5
   SBC   __zpabi_check__v4_1
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   JSR   ckd8@run0
   TAX
   LDA   #$00
   CPX   #$00
   BEQ   .shift_done@14
.shift_loop@13:
   LSR
   DEX
   BNE   .shift_loop@13
.shift_done@14:
   ORA   #$00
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

   LDA   #$06
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v3_0
   LDA   #$03
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4_1
   LDY   #$68
   LDA   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$06
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v3_0
   LDA   #$03
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v4_1
   LDY   #$68
   LDA   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
