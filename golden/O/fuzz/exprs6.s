SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v3_0	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v3_1	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd11__v4_0	EQU	$84
__zpabi_ckd8__v4_0	EQU	$84
__zpabi_ckd__v4_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd11__v4_1	EQU	$85
__zpabi_ckd8__v4_1	EQU	$85
__zpabi_ckd__v4_1	EQU	$85
__zpabi_check__v2_0	EQU	$86
__zpabi_ckd8__v0_0	EQU	$86
__zpabi_ckd__v0_0	EQU	$86
__zpabi_check__v2_1	EQU	$87
__zpabi_ckd8__v0_1	EQU	$87
__zpabi_ckd__v0_1	EQU	$87
__zpabi_check__v2_2	EQU	$88
__zpabi_ckd8__v0_2	EQU	$88
__zpabi_ckd__v0_2	EQU	$88
__zpabi_check__v2_3	EQU	$89
__zpabi_ckd8__v0_3	EQU	$89
__zpabi_ckd__v0_3	EQU	$89
__zpabi_check__v3_0	EQU	$8A
__zpabi_ckd10__v5_0	EQU	$8A
__zpabi_ckd9__v5_0	EQU	$8A
__zpabi_ckd__v5_0	EQU	$8A
__zpabi_check__v3_1	EQU	$8B
__zpabi_ckd10__v5_1	EQU	$8B
__zpabi_ckd9__v5_1	EQU	$8B
__zpabi_ckd__v5_1	EQU	$8B
__zpabi_check__v4_0	EQU	$8C
__zpabi_ckd10__v5_2	EQU	$8C
__zpabi_ckd9__v5_2	EQU	$8C
__zpabi_ckd__v5_2	EQU	$8C
__zpabi_check__v4_1	EQU	$8D
__zpabi_ckd10__v5_3	EQU	$8D
__zpabi_ckd9__v5_3	EQU	$8D
__zpabi_ckd__v5_3	EQU	$8D
__zpabi_check__v5_0	EQU	$8E
__zpabi_ckd9__v2_0	EQU	$8E
__zpabi_ckd__v2_0	EQU	$8E
__zpabi_check__v5_1	EQU	$8F
__zpabi_ckd9__v2_1	EQU	$8F
__zpabi_ckd__v2_1	EQU	$8F
__zpabi_check__v5_2	EQU	$90
__zpabi_ckd9__v2_2	EQU	$90
__zpabi_ckd__v2_2	EQU	$90
__zpabi_check__v5_3	EQU	$91
__zpabi_ckd9__v2_3	EQU	$91
__zpabi_ckd__v2_3	EQU	$91
__local_main__2	EQU	$94
__local_main__3	EQU	$95
__local_check__fail_1	EQU	$96
__local_ckd__fail_1	EQU	$96
__local_check__fail_0	EQU	$97
__local_ckd__fail_0	EQU	$97
__local_check__0	EQU	$98
__local_ckd__0	EQU	$98
__local_check__1	EQU	$99
__local_check__2	EQU	$9A
__local_ckd8__0	EQU	$9A
__local_ckd9__0	EQU	$9A
__local_check__3	EQU	$9B
__local_ckd11__1	EQU	$9B
__local_ckd8__1	EQU	$9B
__local_ckd10__2	EQU	$9C
__local_ckd11__2	EQU	$9C
__local_ckd8__2	EQU	$9C
__local_ckd11__3	EQU	$9D
__local_ckd8__3	EQU	$9D
__local_ckd8__4	EQU	$9E
__local_ckd9__4	EQU	$9E
__local_ckd11__v1_0	EQU	$9F
__local_ckd8__5	EQU	$9F
__local_ckd11__r	EQU	$A0
__local_ckd8__6	EQU	$A0
__local_ckd8__7	EQU	$A1
__local_ckd9__r	EQU	$A1
__local_ckd8__8	EQU	$A2
__local_ckd8__9	EQU	$A3
__local_ckd8__10	EQU	$A4
__local_ckd8__11	EQU	$A5
__local_ckd8__12	EQU	$A6
__local_ckd8__r	EQU	$A9

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params=__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__v1_1,__local_ckd11__v1_0,__local_ckd11__r indirect=false in_cycle=false param_regs=A,X,,
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v0_2,__zpabi_ckd8__v0_3,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__r,__local_ckd8__16 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3,__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__r,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd10:__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 member=ckd9:__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd8:__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v0_2,__zpabi_ckd8__v0_3 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3 live=ckd:ckd8 forward=ckd>ckd9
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

   LDA   __zpabi_ckd8__v0_3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__12
   STA   __local_ckd8__11
   STA   __local_ckd8__10
   STA   __local_ckd8__9
   LDA   __zpabi_ckd8__v4_1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v0_0
   SEC
   SBC   __zpabi_ckd8__v4_0
   STA   __local_ckd8__8
   LDA   __zpabi_ckd8__v0_1
   SBC   __zpabi_ckd8__v4_1
   STA   __local_ckd8__7
   LDA   __zpabi_ckd8__v0_2
   SBC   __local_ckd8__5
   STA   __local_ckd8__6
   LDA   __zpabi_ckd8__v0_3
   SBC   __local_ckd8__4
   STA   __local_ckd8__5
   LDA   __local_ckd8__12
   SBC   __local_ckd8__3
   STA   __local_ckd8__4
   LDA   __local_ckd8__11
   SBC   __local_ckd8__2
   STA   __local_ckd8__3
   LDA   __local_ckd8__10
   SBC   __local_ckd8__1
   STA   __local_ckd8__2
   LDA   __local_ckd8__9
   SBC   __local_ckd8__0
   STA   __local_ckd8__0
   LDA   __local_ckd8__8
   STA   __local_ckd8__r
   LDA   __local_ckd8__7
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__8
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$F3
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

   LDA   __zpabi_ckd9__v5_0
   CMP   #$05
   LDA   __zpabi_ckd9__v5_1
   SBC   #$00
   LDA   __zpabi_ckd9__v5_2
   SBC   #$00
   LDA   __zpabi_ckd9__v5_3
   SBC   #$00
   LDA   #$0E
   ADC   #$00
   SEC
   SBC   __zpabi_ckd9__v2_0
   STA   __local_ckd9__4
   LDA   #$00
   SBC   __zpabi_ckd9__v2_1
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
   STA   __local_ckd9__0
   TYA
   STA   __local_ckd9__r+1
   TXA
   STA   __local_ckd9__r+2
   PLA
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__0
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__4
   CMP   #$0E
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v5_0
   CMP   #$12
   LDA   __zpabi_ckd10__v5_1
   SBC   #$00
   LDA   __zpabi_ckd10__v5_2
   SBC   #$00
   LDA   __zpabi_ckd10__v5_3
   SBC   #$00
   LDA   #$02
   ADC   #$00
   CLC
   ADC   #$6A
   STA   __local_ckd10__2
   LDA   #$9F
   ADC   #$00
   BCS   .or_true@4
   CMP   #$9F
   BNE   .or_true@4
   LDA   __local_ckd10__2
   CMP   #$6C
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v1_0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   __zpabi_ckd11__v4_0
   CMP   #$0A
   LDA   __zpabi_ckd11__v4_1
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0E
   STA   __local_ckd11__1
   LDA   __local_ckd11__v1_0
   CMP   #$14
   TXA
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$14
   STA   HARGS+1
   LDA   __local_ckd11__1
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__r
   CMP   #$2C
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
   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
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

   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$07
   CLC
   SBC   __zpabi_check__v2_0
   LDA   #$00
   SBC   __zpabi_check__v2_1
   LDA   #$00
   SBC   __zpabi_check__v2_2
   LDA   #$00
   SBC   __zpabi_check__v2_3
   LDA   #$00
   ROL
   STA   HARGS+4
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   STA   __local_check__0
   LDA   HARGS+9
   STA   __local_check__1
   LDA   HARGS+10
   STA   __local_check__2
   LDA   HARGS+11
   ASL   __local_check__0
   ROL   __local_check__1
   ROL   __local_check__2
   ROL
   BNE   .jcmp_skip@7
   LDA   __local_check__2
   BNE   .jcmp_skip@7
   LDA   __local_check__1
   BNE   .jcmp_skip@7
   LDA   __local_check__0
   CMP   #$02
   BEQ   .if_end@13
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v5_3
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v5_2
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .if_end@15
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v3_1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v5_3
   CMP   __local_check__0
   BNE   .cmp_true@11
   LDA   __zpabi_check__v5_2
   CMP   __local_check__1
   BNE   .cmp_true@11
   LDA   __zpabi_check__v5_1
   CMP   __zpabi_check__v3_1
   BNE   .cmp_true@11
   LDA   __zpabi_check__v5_0
   CMP   __zpabi_check__v3_0
   BNE   .cmp_true@11
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   AND   __zpabi_check__v2_0
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v4_1
   BNE   .jcmp_skip@14
   LDA   __zpabi_check__v4_0
   CMP   #$0C
   BEQ   .if_end@17
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$01
   CMP   __zpabi_check__v3_1
   BNE   .cmp_end@16
   LDA   #$00
   CMP   __zpabi_check__v3_0
   BEQ   .cmp_end@16
   LDA   #$01
.cmp_end@16:
   STA   __local_check__0
   LDA   __zpabi_check__v5_0
   CMP   __local_check__0
   LDA   __zpabi_check__v5_1
   SBC   #$00
   LDA   __zpabi_check__v5_2
   SBC   #$00
   LDA   __zpabi_check__v5_3
   SBC   #$00
   BCS   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v0_0
   AND   __zpabi_check__v0_0
   STA   __local_check__3
   LDA   __zpabi_check__v0_1
   AND   __zpabi_check__v0_1
   STA   __local_check__2
   LDA   __zpabi_check__v0_2
   AND   __zpabi_check__v0_2
   STA   __local_check__1
   LDA   __zpabi_check__v0_3
   AND   __zpabi_check__v0_3
   STA   __local_check__0
   LDA   #$45
   CMP   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   __zpabi_check__v2_3
   BNE   .cmp_true@19
   LDA   __zpabi_check__v2_2
   BNE   .cmp_true@19
   LDA   __zpabi_check__v2_1
   BNE   .cmp_true@19
   LDA   __zpabi_check__v2_0
   CMP   #$01
   BNE   .cmp_true@19
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   EOR   __local_check__1
   CMP   #$01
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

   LDA   #$FF
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   LDA   #$C3
   STA   __zpabi_check__v3_0
   LDA   #$51
   STA   __zpabi_check__v3_1
   LDA   #$0C
   STA   __zpabi_check__v4_0
   LDA   #$01
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$FF
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   LDA   #$C3
   STA   __zpabi_ckd__v3_0
   LDA   #$51
   STA   __zpabi_ckd__v3_1
   LDA   #$0C
   STA   __zpabi_ckd__v4_0
   LDA   #$01
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
