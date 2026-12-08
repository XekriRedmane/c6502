SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd__v5_0	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd__v5_1	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_ckd__v5_2	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_ckd__v5_3	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_ckd10__v1_0	EQU	$88
__zpabi_ckd__v1_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_ckd10__v1_1	EQU	$89
__zpabi_ckd__v1_1	EQU	$89
__zpabi_check__v4_2	EQU	$8A
__zpabi_ckd10__v1_2	EQU	$8A
__zpabi_ckd__v1_2	EQU	$8A
__zpabi_check__v4_3	EQU	$8B
__zpabi_ckd10__v1_3	EQU	$8B
__zpabi_ckd__v1_3	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd11__v4_0	EQU	$8C
__zpabi_ckd8__v4_0	EQU	$8C
__zpabi_ckd__v4_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd11__v4_1	EQU	$8D
__zpabi_ckd8__v4_1	EQU	$8D
__zpabi_ckd__v4_1	EQU	$8D
__zpabi_check__v5_2	EQU	$8E
__zpabi_ckd11__v4_2	EQU	$8E
__zpabi_ckd8__v4_2	EQU	$8E
__zpabi_ckd__v4_2	EQU	$8E
__zpabi_check__v5_3	EQU	$8F
__zpabi_ckd11__v4_3	EQU	$8F
__zpabi_ckd8__v4_3	EQU	$8F
__zpabi_ckd__v4_3	EQU	$8F
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_check__fail_1	EQU	$94
__local_ckd__fail_1	EQU	$94
__local_check__fail_0	EQU	$95
__local_ckd__fail_0	EQU	$95
__local_check__0	EQU	$96
__local_ckd__0	EQU	$96
__local_check__1	EQU	$97
__local_check__2	EQU	$98
__local_ckd__v0_1	EQU	$98
__local_check__3	EQU	$99
__local_ckd__v0_0	EQU	$99
__local_check__4	EQU	$9A
__local_ckd10__0	EQU	$9A
__local_ckd11__0	EQU	$9A
__local_ckd9__v0	EQU	$9A
__local_check__5	EQU	$9B
__local_ckd10__1	EQU	$9B
__local_ckd11__1	EQU	$9B
__local_ckd9__0	EQU	$9B
__local_check__v0_1	EQU	$9C
__local_ckd10__2	EQU	$9C
__local_ckd11__2	EQU	$9C
__local_ckd9__1	EQU	$9C
__local_check__v0_0	EQU	$9D
__local_ckd11__3	EQU	$9D
__local_ckd11__4	EQU	$9E
__local_ckd8__r	EQU	$9E
__local_ckd9__3	EQU	$9E
__local_ckd11__5	EQU	$9F
__local_ckd9__4	EQU	$9F
__local_ckd10__6	EQU	$A0
__local_ckd11__v0_1	EQU	$A0
__local_ckd9__r	EQU	$A0
__local_ckd10__7	EQU	$A1
__local_ckd11__v0_0	EQU	$A1
__local_ckd11__6	EQU	$A2
__local_ckd11__7	EQU	$A3
__local_ckd10__r	EQU	$A4
__local_ckd11__8	EQU	$A4
__local_ckd11__r	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__v0_1,__local_ckd11__v0_0,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__r,__local_ckd11__10 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd8 params=__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1 locals=__local_ckd9__v0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1,__zpabi_ckd11__v4_2,__zpabi_ckd11__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   __zpabi_ckd8__v4_1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__r+3
   LDA   __zpabi_ckd8__v4_1
   STA   __local_ckd8__r+1
   BMI   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$2C
   BNE   .or_true@0
   LDA   __zpabi_ckd8__v4_0
   CMP   #$1C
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

   STA   __local_ckd9__v0
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__3
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__4
   LDA   __local_ckd9__v0
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_ckd9__v0
   STA   HARGS
   LDA   #$DB
   STA   HARGS+4
   LDA   #$C3
   STA   HARGS+5
   LDA   #$FF
   JSR   ckd9@run0
   LDA   HARGS+9
   STA   __local_ckd9__1
   LDA   HARGS+10
   STA   __local_ckd9__0
   LDA   HARGS+11
   STA   __local_ckd9__v0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__v0
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$3C
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$25
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   STA   HARGS+6
   STA   HARGS+7
   JMP   mul32

ckd10:
   SUBROUTINE

   LDA   #$FE
   CLC
   ADC   __zpabi_ckd10__v1_0
   STA   __local_ckd10__7
   LDA   #$00
   ADC   __zpabi_ckd10__v1_1
   STA   __local_ckd10__6
   LDA   #$00
   ADC   __zpabi_ckd10__v1_2
   TAY
   LDA   #$00
   ADC   __zpabi_ckd10__v1_3
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd10__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd10__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd10__0
   LDA   __local_ckd10__6
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__7
   CLC
   SBC   #$FF
   LDA   __local_ckd10__6
   SBC   #$7F
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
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
   BNE   .or_true@4
   LDA   __local_ckd10__7
   CMP   #$FD
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v0_0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__7
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__8
   TXA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd11__5
   LDA   __zpabi_ckd11__v4_3
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   __local_ckd11__v0_0
   STA   HARGS
   STX   HARGS+1
   LDA   __local_ckd11__5
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v4_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v4_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v4_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v4_3
   STA   HARGS+11
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__6
   LDA   HARGS+17
   STA   __local_ckd11__v0_0
   LDA   HARGS+18
   STA   __local_ckd11__v0_1
   LDA   HARGS+19
   STA   __local_ckd11__5
   LDA   HARGS+20
   STA   __local_ckd11__4
   LDA   HARGS+21
   STA   __local_ckd11__3
   LDA   HARGS+22
   STA   __local_ckd11__2
   LDA   HARGS+23
   STA   __local_ckd11__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__v0_0
   INY
   STA   (__local_ckd11__7),Y
   CMP   #$80
   LDA   __local_ckd11__v0_1
   SBC   #$FF
   LDA   __local_ckd11__5
   SBC   #$FF
   LDA   __local_ckd11__4
   SBC   #$FF
   LDA   __local_ckd11__3
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__0
   SBC   #$FF
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__6
   LDA   #$7F
   SBC   __local_ckd11__v0_0
   LDA   #$00
   SBC   __local_ckd11__v0_1
   LDA   #$00
   SBC   __local_ckd11__5
   LDA   #$00
   SBC   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$D3
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$E4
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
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
   LDA   __zpabi_check__v4_0
   AND   __zpabi_check__v5_0
   STA   __local_check__1
   LDA   __zpabi_check__v4_1
   AND   __zpabi_check__v5_1
   STA   __local_check__0
   LDA   __zpabi_check__v4_2
   AND   __zpabi_check__v5_2
   STA   __local_check__fail_0
   LDA   __zpabi_check__v4_3
   AND   __zpabi_check__v5_3
   BNE   .jcmp_skip@10
   LDA   __local_check__fail_0
   BNE   .jcmp_skip@10
   LDA   __local_check__0
   BNE   .jcmp_skip@10
   LDA   __local_check__1
   CMP   #$08
   BEQ   .if_end@12
.jcmp_skip@10:
   LDA   #$01
   STA   __local_check__fail_0
.if_end@12:
   LDA   #$00
   STA   __local_check__fail_1
   LDA   __zpabi_check__v3_1
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v3_0
   CMP   #$04
   BEQ   .if_end@13
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v4_3
   CMP   #$E6
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_2
   CMP   #$34
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_1
   CMP   #$2C
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v4_0
   CMP   #$1C
   BEQ   .if_end@14
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   BNE   .or_true@16
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v5_0
   CMP   __zpabi_check__v2_0
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v2_1
   LDA   __zpabi_check__v5_2
   SBC   __local_check__1
   LDA   __zpabi_check__v5_3
   SBC   __local_check__0
   BCS   .or_true@16
   LDA   #$00
   STA   __local_check__5
   BEQ   .or_end@17
.or_true@16:
   LDA   #$01
   STA   __local_check__5
   LDA   #$00
.or_end@17:
   STA   __local_check__4
   LDA   __local_check__v0_0
   EOR   #$FF
   STA   __local_check__3
   TXA
   EOR   #$FF
   STA   __local_check__2
   LDA   __zpabi_check__v3_1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v1_0
   CLC
   SBC   __zpabi_check__v3_0
   LDA   __zpabi_check__v1_1
   SBC   __zpabi_check__v3_1
   LDA   __zpabi_check__v1_2
   SBC   __local_check__1
   LDA   __zpabi_check__v1_3
   SBC   __local_check__0
   LDA   #$00
   ROL
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS
   LDA   __local_check__2
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   __local_check__5
   CMP   HARGS+6
   LDA   __local_check__4
   SBC   HARGS+7
   BVC   .jcmp_novf@17
   EOR   #$80
.jcmp_novf@17:
   BPL   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v0_1
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   TAY
   TAX
   LDA   __local_check__v0_0
   EOR   __zpabi_check__v4_0
   STA   __local_check__3
   LDA   __local_check__v0_1
   EOR   __zpabi_check__v4_1
   STA   __local_check__2
   TYA
   EOR   __zpabi_check__v4_2
   STA   __local_check__1
   TXA
   EOR   __zpabi_check__v4_3
   STA   __local_check__0
   LDA   __zpabi_check__v4_0
   CMP   __local_check__3
   LDA   __zpabi_check__v4_1
   SBC   __local_check__2
   LDA   __zpabi_check__v4_2
   SBC   __local_check__1
   LDA   __zpabi_check__v4_3
   SBC   __local_check__0
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   ASL
   LDA   #$00
   ROL
   STA   HARGS+4
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   JSR   ckd9@run0
   LDA   HARGS+11
   CMP   #$E6
   BNE   .jcmp_skip@21
   LDA   HARGS+10
   CMP   #$34
   BNE   .jcmp_skip@21
   LDA   HARGS+9
   CMP   #$2C
   BNE   .jcmp_skip@21
   LDA   HARGS+8
   CMP   #$1C
   BEQ   .if_end@19
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v2_1
   CMP   #$E0
   BNE   .jcmp_skip@22
   LDA   __zpabi_check__v2_0
   BEQ   .if_end@20
.jcmp_skip@22:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v3_1
   BNE   .jcmp_skip@23
   LDA   __zpabi_check__v3_0
   CMP   #$04
   BEQ   .if_end@21
.jcmp_skip@23:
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
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   LDA   #$E0
   STA   __zpabi_check__v2_1
   LDA   #$04
   STA   __zpabi_check__v3_0
   LDA   #$1C
   STA   __zpabi_check__v4_0
   LDA   #$2C
   STA   __zpabi_check__v4_1
   LDA   #$34
   STA   __zpabi_check__v4_2
   LDA   #$E6
   STA   __zpabi_check__v4_3
   LDA   #$0A
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDX   #$FF
   TXA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$FF
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   LDA   #$E0
   STA   __zpabi_ckd__v2_1
   LDA   #$04
   STA   __zpabi_ckd__v3_0
   LDA   #$1C
   STA   __zpabi_ckd__v4_0
   LDA   #$2C
   STA   __zpabi_ckd__v4_1
   LDA   #$34
   STA   __zpabi_ckd__v4_2
   LDA   #$E6
   STA   __zpabi_ckd__v4_3
   LDA   #$0A
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   LDX   #$FF
   TXA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
