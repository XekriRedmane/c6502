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
__zpabi_check__v2_2	EQU	$84
__zpabi_ckd__v2_2	EQU	$84
__zpabi_check__v2_3	EQU	$85
__zpabi_ckd__v2_3	EQU	$85
__zpabi_check__v2_4	EQU	$86
__zpabi_ckd__v2_4	EQU	$86
__zpabi_check__v2_5	EQU	$87
__zpabi_ckd__v2_5	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_ckd__v5_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_ckd__v5_1	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_ckd9__v4_0	EQU	$8A
__zpabi_ckd__v4_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_ckd9__v4_1	EQU	$8B
__zpabi_ckd__v4_1	EQU	$8B
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_check__fail	EQU	$90
__local_ckd__fail_1	EQU	$90
__local_check__0	EQU	$91
__local_ckd__fail_0	EQU	$91
__local_check__1	EQU	$92
__local_ckd__0	EQU	$92
__local_check__2	EQU	$93
__local_check__3	EQU	$94
__local_ckd__v3	EQU	$94
__local_check__4	EQU	$95
__local_ckd10__v3	EQU	$95
__local_check__5	EQU	$96
__local_ckd9__1	EQU	$96
__local_check__v3	EQU	$97
__local_ckd10__1	EQU	$97
__local_ckd9__2	EQU	$97
__local_check__v0_1	EQU	$98
__local_ckd10__2	EQU	$98
__local_check__v0_0	EQU	$99
__local_ckd10__r	EQU	$99
__local_ckd11__2	EQU	$99
__local_ckd9__r	EQU	$99
__local_ckd11__r	EQU	$9C

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v2_4,__zpabi_check__v2_5,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,Y,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v2_4,__zpabi_ckd__v2_5,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v3 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v3 locals=__local_ckd10__v3,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__v5_1,__local_ckd11__v5_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v3,__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__v3,__local_ckd9__r indirect=false in_cycle=false param_regs=A,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1 live=ckd:ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=10
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #$A0
   CMP   #$A0
   BNE   .or_true@0
   LDA   #$85
   CMP   #$85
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

   TAY
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__1
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__2
   LDA   __zpabi_ckd9__v4_0
   CMP   #$13
   LDA   __zpabi_ckd9__v4_1
   SBC   #$00
   LDA   #$01
   ADC   #$00
   STA   HARGS
   TYA
   CMP   #$0F
   LDA   #$13
   ADC   #$00
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd9__1),Y
   LDA   __local_ckd9__r
   CMP   #$14
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v3
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__1
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__2
   LDA   __local_ckd10__v3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+3
   LDA   #$80
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   LDA   __local_ckd10__v3
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+5
   LDY   #$01
   STA   (__local_ckd10__1),Y
   LDA   HARGS+4
   DEY
   STA   (__local_ckd10__1),Y
   LDA   __local_ckd10__r+1
   CMP   #$40
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   CMP   #$05
   TXA
   SBC   #$00
   LDA   #$03
   ADC   #$00
   CLC
   ADC   #$FF
   STA   __local_ckd11__2
   LDA   #$00
   ADC   #$00
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   BCS   .or_true@6
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__2
   CMP   #$02
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v3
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
   LDA   __local_ckd__v3
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v3
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v5_1
   LDA   __zpabi_ckd__v5_0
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
   STY   __local_check__v3
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v4_0
   STA   __local_check__0
   LDA   __zpabi_check__v1_1
   ORA   __zpabi_check__v4_1
   BNE   .jcmp_skip@2
   LDA   __local_check__0
   LDX   #$00
   CMP   #$01
   BEQ   .if_end@12
.jcmp_skip@2:
   LDX   #$01
.if_end@12:
   STX   __local_check__fail
   LDY   #$00
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@15
   LDA   __zpabi_check__v5_0
   CLC
   ADC   __zpabi_check__v2_0
   STA   __local_check__5
   LDA   __zpabi_check__v5_1
   ADC   __zpabi_check__v2_1
   STA   __local_check__4
   TYA
   ADC   __zpabi_check__v2_2
   STA   __local_check__3
   TYA
   ADC   __zpabi_check__v2_3
   STA   __local_check__2
   TYA
   ADC   __zpabi_check__v2_4
   STA   __local_check__1
   TYA
   ADC   __zpabi_check__v2_5
   STA   __local_check__0
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __local_check__5
   TAX
   LDA   __zpabi_check__v4_1
   ADC   __local_check__4
   STA   __local_check__4
   TYA
   ADC   __local_check__3
   STA   __local_check__3
   TYA
   ADC   __local_check__2
   STA   __local_check__2
   TYA
   ADC   __local_check__1
   STA   __local_check__1
   TYA
   ADC   __local_check__0
   STA   __local_check__0
   TXA
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@15
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@15:
   LDA   #$00
   STA   __local_check__0
   STA   __local_check__1
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@4
.shift_loop@3:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@16
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@16:
   LDA   __zpabi_check__v1_0
   CMP   __zpabi_check__v5_0
   LDA   __zpabi_check__v1_1
   SBC   __zpabi_check__v5_1
   TYA
   ROL
   STA   __local_check__1
   LDA   #$0E
   CMP   __zpabi_check__v1_0
   LDA   #$0C
   SBC   __zpabi_check__v1_1
   TYA
   ROL
   EOR   __local_check__1
   EOR   #$FF
   SEC
   ADC   #$07
   CMP   #$07
   BEQ   .if_end@22
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@22:
   LDA   __local_check__v3
   CLC
   SBC   __zpabi_check__v4_0
   TYA
   SBC   __zpabi_check__v4_1
   TYA
   ROL
   STA   __local_check__1
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .lnot_true@5
   TYA
   JMP   .lnot_end@6
.lnot_true@5:
   LDA   #$01
.lnot_end@6:
   STA   __local_check__0
   LDA   __local_check__1
   CMP   __local_check__0
   TYA
   ROL
   EOR   __zpabi_check__v2_0
   STA   __local_check__5
   TYA
   EOR   __zpabi_check__v2_1
   STA   __local_check__4
   TYA
   EOR   __zpabi_check__v2_2
   STA   __local_check__3
   TYA
   EOR   __zpabi_check__v2_3
   STA   __local_check__2
   TYA
   EOR   __zpabi_check__v2_4
   STA   __local_check__1
   TYA
   EOR   __zpabi_check__v2_5
   CMP   #$80
   BNE   .jcmp_skip@7
   LDA   __local_check__1
   BNE   .jcmp_skip@7
   LDA   __local_check__2
   BNE   .jcmp_skip@7
   LDA   __local_check__3
   BNE   .jcmp_skip@7
   LDA   __local_check__4
   BNE   .jcmp_skip@7
   LDA   __local_check__5
   CMP   #$01
   BEQ   .if_end@23
.jcmp_skip@7:
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@23:
   LDA   __zpabi_check__v4_0
   CLC
   SBC   __zpabi_check__v1_0
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v1_1
   TYA
   ROL
   STA   __local_check__0
   TYA
   CMP   __local_check__0
   ROL
   AND   __zpabi_check__v2_0
   BEQ   .if_end@24
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@24:
   TYA
   TAX
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v5_0
   LDA   #$80
   STA   __zpabi_check__v2_5
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v2_4
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v5_1
   TAX
   LDY   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v5_0
   LDA   #$80
   STA   __zpabi_ckd__v2_5
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v2_4
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v5_1
   TAX
   LDY   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
