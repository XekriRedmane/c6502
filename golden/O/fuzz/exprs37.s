SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v2_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v2_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd__v3_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd__v3_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd__v4_0	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd__v4_1	EQU	$87
__zpabi_check__v2_0	EQU	$88
__zpabi_ckd__v4_2	EQU	$88
__zpabi_check__v2_1	EQU	$89
__zpabi_ckd__v4_3	EQU	$89
__zpabi_check__v2_2	EQU	$8A
__zpabi_ckd11__v0_0	EQU	$8A
__zpabi_ckd__v0_0	EQU	$8A
__zpabi_check__v2_3	EQU	$8B
__zpabi_ckd11__v0_1	EQU	$8B
__zpabi_ckd__v0_1	EQU	$8B
__zpabi_check__v3_0	EQU	$8C
__zpabi_ckd11__v0_2	EQU	$8C
__zpabi_ckd__v0_2	EQU	$8C
__zpabi_check__v3_1	EQU	$8D
__zpabi_ckd11__v0_3	EQU	$8D
__zpabi_ckd__v0_3	EQU	$8D
__zpabi_check__v4_0	EQU	$8E
__zpabi_ckd11__v5_0	EQU	$8E
__zpabi_ckd__v5_0	EQU	$8E
__zpabi_check__v4_1	EQU	$8F
__zpabi_ckd11__v5_1	EQU	$8F
__zpabi_ckd__v5_1	EQU	$8F
__zpabi_check__v4_2	EQU	$90
__zpabi_ckd8__v1_0	EQU	$90
__zpabi_ckd__v1_0	EQU	$90
__zpabi_check__v4_3	EQU	$91
__zpabi_ckd8__v1_1	EQU	$91
__zpabi_ckd__v1_1	EQU	$91
__zpabi_check__v5_0	EQU	$92
__zpabi_ckd8__v1_2	EQU	$92
__zpabi_ckd__v1_2	EQU	$92
__zpabi_check__v5_1	EQU	$93
__zpabi_ckd8__v1_3	EQU	$93
__zpabi_ckd__v1_3	EQU	$93
__local_main__2	EQU	$96
__local_main__3	EQU	$97
__local_check__fail_1	EQU	$98
__local_ckd__fail_1	EQU	$98
__local_check__fail_0	EQU	$99
__local_check__0	EQU	$9A
__local_ckd__0	EQU	$9A
__local_check__1	EQU	$9B
__local_check__2	EQU	$9C
__local_ckd11__0	EQU	$9C
__local_check__3	EQU	$9D
__local_ckd10__v5_0	EQU	$9D
__local_ckd11__1	EQU	$9D
__local_ckd8__1	EQU	$9D
__local_ckd10__0	EQU	$9E
__local_ckd11__2	EQU	$9E
__local_ckd8__2	EQU	$9E
__local_ckd10__1	EQU	$9F
__local_ckd11__3	EQU	$9F
__local_ckd8__3	EQU	$9F
__local_ckd10__2	EQU	$A0
__local_ckd11__4	EQU	$A0
__local_ckd10__3	EQU	$A1
__local_ckd10__4	EQU	$A2
__local_ckd8__r	EQU	$A2
__local_ckd10__5	EQU	$A3
__local_ckd11__r	EQU	$A3
__local_ckd10__6	EQU	$A4
__local_ckd10__7	EQU	$A5
__local_ckd10__r	EQU	$A7

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params=__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 locals=__local_ckd10__v5_1,__local_ckd10__v5_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__r,__local_ckd10__10 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r,__local_ckd9__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd11:__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1,__zpabi_ckd11__v0_2,__zpabi_ckd11__v0_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 forward=ckd>ckd8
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

   LDA   #$FE
   CLC
   ADC   __zpabi_ckd8__v1_0
   STA   __local_ckd8__3
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd8__2
   LDA   #$FF
   ADC   #$00
   STA   __local_ckd8__1
   LDA   #$FF
   ADC   #$00
   LDX   __local_ckd8__2
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__1
   STX   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__3
   CMP   #$FE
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

   LDA   #$2F
   CMP   #$2F
   BNE   .or_true@2
   LDA   #$C7
   CMP   #$C7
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
   LDA   #$0B
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   #$3E
   TAY
   LDA   #$68
   SBC   #$00
   STA   __local_ckd10__7
   LDA   #$FF
   SBC   #$00
   STA   __local_ckd10__6
   LDA   #$AD
   SBC   #$00
   STA   __local_ckd10__5
   LDA   #$E0
   SBC   #$00
   STA   __local_ckd10__4
   LDA   #$B9
   SBC   #$00
   STA   __local_ckd10__3
   LDA   #$2C
   SBC   #$00
   STA   __local_ckd10__v5_0
   LDA   #$D9
   SBC   #$00
   STA   __local_ckd10__2
   TYA
   STA   __local_ckd10__r
   LDA   __local_ckd10__7
   STA   __local_ckd10__r+1
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__1
   TYA
   SEC
   SBC   #$01
   STA   __local_ckd10__0
   BCS   .carry_inc@0
   DEC   __local_ckd10__1
   SEC
.carry_inc@0:
   LDA   __local_ckd10__7
   SBC   #$80
   LDA   __local_ckd10__6
   SBC   #$FF
   LDA   __local_ckd10__5
   SBC   #$FF
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   LDA   __local_ckd10__v5_0
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd10__v5_0
   LDA   __local_ckd10__2
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd10__v5_0
   STA   __local_ckd10__v5_0
   LDA   __local_ckd10__1
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd10__0
   CMP   #$FF
   BEQ   .cmp_true@1
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@1:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd10__v5_0
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$68
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$32
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v0_0
   CMP   #$09
   LDA   __zpabi_ckd11__v0_1
   SBC   #$00
   LDA   __zpabi_ckd11__v0_2
   SBC   #$00
   LDA   __zpabi_ckd11__v0_3
   SBC   #$00
   LDA   #$07
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __zpabi_ckd11__v5_0
   STA   __local_ckd11__4
   LDA   __zpabi_ckd11__v5_1
   SBC   #$00
   STA   __local_ckd11__3
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__0
   LDA   __local_ckd11__4
   STA   __local_ckd11__r
   LDA   __local_ckd11__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$F8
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
   LDX   __zpabi_ckd11__v5_1
   LDA   __zpabi_ckd11__v5_0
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

   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   BEQ   .check@ssa_block@5
   LDA   __zpabi_check__v4_0
   SEC
   SBC   __zpabi_check__v5_0
   TAY
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v5_1
   STA   __local_check__0
   LDA   __zpabi_check__v4_2
   SBC   #$00
   STA   __local_check__fail_0
   LDA   __zpabi_check__v4_3
   SBC   #$00
   STA   __local_check__fail_1
   TYA
   ORA   __local_check__0
   ORA   __local_check__fail_0
   ORA   __local_check__fail_1
   BEQ   .check@ssa_block@5
   LDA   __zpabi_check__v0_1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   TAY
   TAX
   LDA   __zpabi_check__v0_0
   CMP   __zpabi_check__v4_0
   LDA   __zpabi_check__v0_1
   SBC   __zpabi_check__v4_1
   TYA
   SBC   __zpabi_check__v4_2
   TXA
   SBC   __zpabi_check__v4_3
   BCS   .check@ssa_block@5
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@16
.check@ssa_block@5:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@16:
   STA   __local_check__fail_1
   SEC
   SBC   __zpabi_check__v0_0
   STA   HARGS+4
   LDA   #$00
   SBC   __zpabi_check__v0_1
   STA   HARGS+5
   LDA   #$00
   SBC   __zpabi_check__v0_2
   STA   HARGS+6
   LDA   #$00
   SBC   __zpabi_check__v0_3
   STA   HARGS+7
   LDA   __zpabi_check__v0_0
   STA   HARGS
   LDA   __zpabi_check__v0_1
   STA   HARGS+1
   LDA   __zpabi_check__v0_2
   STA   HARGS+2
   LDA   __zpabi_check__v0_3
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   HARGS+8
   CMP   #$FF
   BEQ   .if_end@18
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v2_0
   CMP   __zpabi_check__v1_0
   LDA   __zpabi_check__v2_1
   SBC   __zpabi_check__v1_1
   LDA   __zpabi_check__v2_2
   SBC   __zpabi_check__v1_2
   LDA   __zpabi_check__v2_3
   SBC   __zpabi_check__v1_3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v4_0
   SEC
   SBC   #$80
   STA   __local_check__3
   LDA   __zpabi_check__v4_1
   SBC   #$00
   STA   __local_check__2
   LDA   __zpabi_check__v4_2
   SBC   #$00
   STA   __local_check__1
   LDA   __zpabi_check__v4_3
   SBC   #$00
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_true@10
   CMP   __local_check__1
   BNE   .cmp_true@10
   CMP   __local_check__2
   BNE   .cmp_true@10
   LDA   #$01
   CMP   __local_check__3
   BNE   .cmp_end@11
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   EOR   #$FF
   CLC
   ADC   __zpabi_check__v5_0
   LDA   __zpabi_check__v5_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   __zpabi_check__v4_3
   CMP   #$80
   BNE   .jcmp_skip@13
   LDA   __zpabi_check__v4_2
   BNE   .jcmp_skip@13
   LDA   __zpabi_check__v4_1
   BNE   .jcmp_skip@13
   LDA   __zpabi_check__v4_0
   BEQ   .if_end@22
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v0_0
   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   LDA   #$80
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v4_3
   LDA   #$2C
   STA   __zpabi_check__v3_0
   LDA   #$87
   STA   __zpabi_check__v3_1
   LDA   #$FF
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v0_0
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   LDA   #$80
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v4_3
   LDA   #$2C
   STA   __zpabi_ckd__v3_0
   LDA   #$87
   STA   __zpabi_ckd__v3_1
   LDA   #$FF
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
