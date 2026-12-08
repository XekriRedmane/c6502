SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_ckd__v5_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_ckd__v5_1	EQU	$81
__zpabi_check__v2_2	EQU	$82
__zpabi_ckd10__v4_0	EQU	$82
__zpabi_ckd11__v4_0	EQU	$82
__zpabi_ckd__v4_0	EQU	$82
__zpabi_check__v2_3	EQU	$83
__zpabi_ckd10__v4_1	EQU	$83
__zpabi_ckd11__v4_1	EQU	$83
__zpabi_ckd__v4_1	EQU	$83
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd10__v4_2	EQU	$84
__zpabi_ckd11__v4_2	EQU	$84
__zpabi_ckd__v4_2	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd10__v4_3	EQU	$85
__zpabi_ckd11__v4_3	EQU	$85
__zpabi_ckd__v4_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd9__v2_0	EQU	$86
__zpabi_ckd__v2_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd9__v2_1	EQU	$87
__zpabi_ckd__v2_1	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd9__v2_2	EQU	$88
__zpabi_ckd__v2_2	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd9__v2_3	EQU	$89
__zpabi_ckd__v2_3	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_ckd9__v3_0	EQU	$8A
__zpabi_ckd__v3_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_ckd9__v3_1	EQU	$8B
__zpabi_ckd__v3_1	EQU	$8B
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_check__fail_1	EQU	$90
__local_ckd__fail_1	EQU	$90
__local_check__fail_0	EQU	$91
__local_check__0	EQU	$92
__local_ckd__0	EQU	$92
__local_ckd10__0	EQU	$94
__local_ckd8__0	EQU	$94
__local_ckd10__1	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__v0_1	EQU	$95
__local_ckd9__1	EQU	$95
__local_check__v1	EQU	$96
__local_ckd10__2	EQU	$96
__local_ckd11__2	EQU	$96
__local_ckd8__v0_0	EQU	$96
__local_ckd10__3	EQU	$97
__local_ckd11__3	EQU	$97
__local_ckd8__1	EQU	$97
__local_ckd10__4	EQU	$98
__local_ckd11__r	EQU	$9A
__local_ckd8__r	EQU	$9A
__local_ckd10__r	EQU	$9B

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__v1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1 locals=__local_ckd8__0,__local_ckd8__v0_1,__local_ckd8__v0_0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3,__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3 live=ckd:ckd8 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1 member=ckd9:__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1 live=ckd:ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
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

   STA   __local_ckd8__v0_0
   STX   __local_ckd8__v0_1
   TXA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __local_ckd8__v0_0
   SEC
   SBC   __local_ckd8__v0_0
   STA   __local_ckd8__v0_0
   TXA
   SBC   __local_ckd8__v0_1
   TAY
   LDA   __local_ckd8__1
   SBC   __local_ckd8__1
   LDA   __local_ckd8__0
   SBC   __local_ckd8__0
   TAX
   TYA
   STA   __local_ckd8__r+1
   TXA
   BMI   .or_true@0
   LDA   __local_ckd8__v0_0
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

   LDA   __zpabi_ckd9__v3_0
   CMP   #$11
   LDA   __zpabi_ckd9__v3_1
   SBC   #$00
   LDA   #$14
   ADC   #$00
   STA   __local_ckd9__1
   LDA   __zpabi_ckd9__v2_0
   CMP   #$12
   LDA   __zpabi_ckd9__v2_1
   SBC   #$00
   LDA   __zpabi_ckd9__v2_2
   SBC   #$00
   LDA   __zpabi_ckd9__v2_3
   SBC   #$00
   LDA   #$0C
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __local_ckd9__1
   STA   __local_ckd9__1
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd9__1
   CMP   #$08
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v4_0
   SEC
   SBC   #$77
   STA   __local_ckd10__4
   LDA   __zpabi_ckd10__v4_1
   SBC   #$D0
   STA   __local_ckd10__3
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__0
   LDA   __local_ckd10__4
   STA   __local_ckd10__r
   LDA   __local_ckd10__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__4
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
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$92
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$13
   SEC
   SBC   __zpabi_ckd11__v4_0
   STA   __local_ckd11__3
   LDA   #$2D
   SBC   __zpabi_ckd11__v4_1
   STA   __local_ckd11__2
   LDA   #$A2
   SBC   __zpabi_ckd11__v4_2
   STA   __local_ckd11__1
   LDA   #$F0
   SBC   __zpabi_ckd11__v4_3
   LDX   __local_ckd11__2
   STX   __local_ckd11__r+1
   LDX   __local_ckd11__1
   STX   __local_ckd11__r+2
   CMP   #$F0
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$A2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$2D
   BNE   .or_true@6
   LDA   __local_ckd11__3
   CMP   #$0A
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
   BEQ   .if_end@8
.ckd@ssa_block@1:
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
   LDA   #$00
   RTS

check:
   SUBROUTINE

   STY   __local_check__v1
   LDA   __zpabi_check__v5_1
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   __zpabi_check__v5_0
   CMP   #$FF
   BNE   .jcmp_skip@4
   LDA   #$00
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   BEQ   .if_end@12
.jcmp_skip@4:
   LDA   #$01
   STA   __local_check__fail_0
   LDY   #$00
   STY   __local_check__fail_1
.if_end@12:
   LDA   #$01
   AND   __local_check__v1
   CMP   #$01
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __local_check__v1
   CMP   #$2F
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   LDA   #$45
   STA   HARGS+4
   LDA   #$23
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __local_check__v1
   CMP   #$2F
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v5_0
   CMP   #$45
   LDA   __zpabi_check__v5_1
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   AND   #$01
   ASL
   CMP   #$02
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v3_0
   CMP   __zpabi_check__v4_0
   LDA   __zpabi_check__v3_1
   SBC   __zpabi_check__v4_1
   LDA   #$00
   SBC   __zpabi_check__v4_2
   LDA   #$00
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   STA   __local_check__0
   LDA   #$00
   CMP   __zpabi_check__v3_1
   BNE   .if_end@21
   LDA   __local_check__0
   CMP   __zpabi_check__v3_0
   BNE   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$A6
   STA   __zpabi_check__v2_0
   LDA   #$4F
   STA   __zpabi_check__v2_1
   LDA   #$E6
   STA   __zpabi_check__v2_2
   LDA   #$CA
   STA   __zpabi_check__v2_3
   LDA   #$EE
   STA   __zpabi_check__v3_0
   LDA   #$44
   STA   __zpabi_check__v3_1
   LDA   #$09
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDA   #$FF
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$2F
   LDA   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$A6
   STA   __zpabi_ckd__v2_0
   LDA   #$4F
   STA   __zpabi_ckd__v2_1
   LDA   #$E6
   STA   __zpabi_ckd__v2_2
   LDA   #$CA
   STA   __zpabi_ckd__v2_3
   LDA   #$EE
   STA   __zpabi_ckd__v3_0
   LDA   #$44
   STA   __zpabi_ckd__v3_1
   LDA   #$09
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDA   #$FF
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDX   #$00
   LDY   #$2F
   LDA   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
