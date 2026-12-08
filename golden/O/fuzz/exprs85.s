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
__zpabi_check__v3_2	EQU	$84
__zpabi_ckd__v3_2	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_ckd__v3_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd__v5	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd8__v4_0	EQU	$87
__zpabi_ckd__v4_0	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd8__v4_1	EQU	$88
__zpabi_ckd__v4_1	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd8__v4_2	EQU	$89
__zpabi_ckd__v4_2	EQU	$89
__zpabi_check__v5	EQU	$8A
__zpabi_ckd8__v4_3	EQU	$8A
__zpabi_ckd__v4_3	EQU	$8A
__local_main__2	EQU	$8D
__local_main__3	EQU	$8E
__local_check__fail_1	EQU	$8F
__local_ckd__fail_1	EQU	$8F
__local_check__fail_0	EQU	$90
__local_ckd__fail_0	EQU	$90
__local_check__0	EQU	$91
__local_ckd__0	EQU	$91
__local_check__1	EQU	$92
__local_ckd__v2	EQU	$93
__local_check__3	EQU	$94
__local_ckd__v0	EQU	$94
__local_check__v2	EQU	$95
__local_ckd8__v0	EQU	$95
__local_check__v0	EQU	$96
__local_ckd11__0	EQU	$96
__local_ckd8__0	EQU	$96
__local_ckd10__1	EQU	$97
__local_ckd11__1	EQU	$97
__local_ckd8__1	EQU	$97
__local_ckd9__1	EQU	$97
__local_ckd10__2	EQU	$98
__local_ckd8__2	EQU	$98
__local_ckd9__2	EQU	$98
__local_ckd10__r	EQU	$99
__local_ckd9__r	EQU	$99
__local_ckd11__r	EQU	$9A
__local_ckd8__r	EQU	$9B

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__v2,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,Y,,,,,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,,,Y,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v2 locals=__local_ckd10__v2,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v0 locals=__local_ckd11__v0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v0,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__v0,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false param_regs=A,,,,
; def ckd9 params=__zpabi_ckd9__v0 locals=__local_ckd9__v0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   EOR   #$FF
   SEC
   ADC   __zpabi_ckd8__v4_0
   STA   __local_ckd8__2
   LDA   __zpabi_ckd8__v4_1
   SBC   #$00
   STA   __local_ckd8__1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__0
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__v0
   LDA   __local_ckd8__2
   STA   __local_ckd8__r
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+1
   LDA   #$FF
   CMP   __local_ckd8__2
   LDA   #$7F
   SBC   __local_ckd8__1
   LDA   #$00
   SBC   __local_ckd8__0
   LDA   #$00
   SBC   __local_ckd8__v0
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BMI   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$4E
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

   LDX   #<__local_ckd9__r
   STX   __local_ckd9__1
   LDX   #>__local_ckd9__r
   STX   __local_ckd9__2
   CMP   #$11
   LDA   #$0F
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   #$F8
   STA   HARGS+2
   LDA   #$62
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   LDY   #$01
   STA   (__local_ckd9__1),Y
   LDA   HARGS+4
   DEY
   STA   (__local_ckd9__1),Y
   LDA   __local_ckd9__r+1
   CMP   #$2F
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$80
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   HARGS
   LDA   #<__local_ckd10__r
   STA   __local_ckd10__1
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__2
   CPX   #$0E
   LDA   #$07
   ADC   #$00
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd10__1),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd10__1),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd10__1),Y
   INY
   STA   (__local_ckd10__1),Y
   LDA   __local_ckd10__r+3
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$05
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$98
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   CLC
   ADC   #$01
   STA   __local_ckd11__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__0
   LDA   #$00
   BVC   .ckd_novf@1
   LDA   #$01
.ckd_novf@1:
   TAY
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+1
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__1
   CMP   #$B4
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
   LDA   __local_ckd__v0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v2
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
   STY   __local_check__v2
   LDA   __zpabi_check__v3_0
   EOR   #$07
   STA   __local_check__3
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .lnot_true@2
   LDA   #$00
   BEQ   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   PHA
   LDA   __zpabi_check__v3_0
   STA   HARGS
   LDA   __zpabi_check__v3_1
   STA   HARGS+1
   LDA   __zpabi_check__v3_2
   STA   HARGS+2
   LDA   __zpabi_check__v3_3
   STA   HARGS+3
   LDA   #$7F
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   PLA
   CMP   HARGS+8
   LDA   #$00
   SBC   HARGS+9
   LDA   #$00
   SBC   HARGS+10
   LDA   #$00
   SBC   HARGS+11
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   AND   __local_check__3
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$7F
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v3_0
   STA   HARGS+4
   LDA   __zpabi_check__v3_1
   STA   HARGS+5
   LDA   __zpabi_check__v3_2
   STA   HARGS+6
   LDA   __zpabi_check__v3_3
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+11
   BNE   .jcmp_skip@5
   LDA   HARGS+10
   BNE   .jcmp_skip@5
   LDA   HARGS+9
   BNE   .jcmp_skip@5
   LDA   HARGS+8
   CMP   #$81
   BEQ   .if_end@14
.jcmp_skip@5:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   #$00
   CMP   __zpabi_check__v4_3
   BNE   .cmp_true@6
   CMP   __zpabi_check__v4_2
   BNE   .cmp_true@6
   LDA   #$FE
   CMP   __zpabi_check__v4_1
   BNE   .cmp_true@6
   LDA   #$FF
   LDX   #$00
   CMP   __zpabi_check__v4_0
   BEQ   .cmp_end@7
.cmp_true@6:
   LDX   #$01
.cmp_end@7:
   STX   HARGS+4
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   JSR   asr32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __local_check__v2
   CMP   #$80
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   __local_check__v2
.vthread@0:
   ORA   __zpabi_check__v1_0
   TAY
   LDA   __zpabi_check__v1_0
   SEC
   SBC   #$01
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   SBC   #$00
   STA   __local_check__0
   SEC
   LDA   #$00
   SBC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   STA   __local_check__0
   TYA
   AND   __local_check__1
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   AND   __local_check__0
   BNE   .jcmp_skip@9
   LDA   __local_check__1
   CMP   #$82
   BEQ   .if_end@17
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v0
   EOR   __zpabi_check__v5
   CMP   #$B2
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

   LDA   #$0F
   STA   __zpabi_check__v1_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDA   #$FF
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   LDA   #$01
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v5
   LDY   #$80
   LDA   #$B3
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0F
   STA   __zpabi_ckd__v1_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDA   #$FF
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   LDA   #$01
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v5
   LDY   #$80
   LDA   #$B3
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
