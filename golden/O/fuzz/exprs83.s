SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v0_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v0_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v0_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v0_3	EQU	$83
__zpabi_check__v0_4	EQU	$84
__zpabi_ckd__v0_4	EQU	$84
__zpabi_check__v0_5	EQU	$85
__zpabi_ckd__v0_5	EQU	$85
__zpabi_check__v0_6	EQU	$86
__zpabi_ckd__v0_6	EQU	$86
__zpabi_check__v0_7	EQU	$87
__zpabi_ckd__v0_7	EQU	$87
__zpabi_check__v1_0	EQU	$88
__zpabi_ckd__v1_0	EQU	$88
__zpabi_check__v1_1	EQU	$89
__zpabi_ckd__v1_1	EQU	$89
__zpabi_check__v2_0	EQU	$8A
__zpabi_ckd__v4	EQU	$8A
__zpabi_check__v2_1	EQU	$8B
__zpabi_ckd__v5_0	EQU	$8B
__zpabi_check__v4	EQU	$8C
__zpabi_ckd__v5_1	EQU	$8C
__zpabi_check__v5_0	EQU	$8D
__zpabi_ckd__v5_2	EQU	$8D
__zpabi_check__v5_1	EQU	$8E
__zpabi_ckd__v5_3	EQU	$8E
__zpabi_check__v5_2	EQU	$8F
__zpabi_ckd__v5_4	EQU	$8F
__zpabi_check__v5_3	EQU	$90
__zpabi_ckd__v5_5	EQU	$90
__zpabi_check__v5_4	EQU	$91
__zpabi_ckd__v5_6	EQU	$91
__zpabi_check__v5_5	EQU	$92
__zpabi_ckd10__v2_0	EQU	$92
__zpabi_ckd__v2_0	EQU	$92
__zpabi_check__v5_6	EQU	$93
__zpabi_ckd10__v2_1	EQU	$93
__zpabi_ckd__v2_1	EQU	$93
__local_main__2	EQU	$96
__local_main__3	EQU	$97
__local_check__fail_1	EQU	$98
__local_ckd__fail_1	EQU	$98
__local_check__fail_0	EQU	$99
__local_ckd__fail_0	EQU	$99
__local_check__0	EQU	$9A
__local_ckd__0	EQU	$9A
__local_check__1	EQU	$9B
__local_check__2	EQU	$9C
__local_ckd8__0	EQU	$9C
__local_ckd9__v2_1	EQU	$9C
__local_check__3	EQU	$9D
__local_ckd8__1	EQU	$9D
__local_ckd9__0	EQU	$9D
__local_ckd10__0	EQU	$9E
__local_ckd8__2	EQU	$9E
__local_ckd9__1	EQU	$9E
__local_ckd11__1	EQU	$9F
__local_ckd8__3	EQU	$9F
__local_ckd9__2	EQU	$9F
__local_ckd8__4	EQU	$A0
__local_ckd9__3	EQU	$A0
__local_check__v3	EQU	$A1
__local_ckd8__5	EQU	$A1
__local_ckd9__4	EQU	$A1
__local_ckd11__r	EQU	$A2
__local_ckd8__6	EQU	$A2
__local_ckd9__r	EQU	$A2
__local_ckd8__7	EQU	$A3
__local_ckd8__v1_1	EQU	$A6
__local_ckd8__v1_0	EQU	$A7
__local_ckd8__r	EQU	$A8

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v0_4,__zpabi_check__v0_5,__zpabi_check__v0_6,__zpabi_check__v0_7,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5,__zpabi_check__v5_6 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v3 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v0_4,__zpabi_ckd__v0_5,__zpabi_ckd__v0_6,__zpabi_ckd__v0_7,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3,__zpabi_ckd__v5_4,__zpabi_ckd__v5_5,__zpabi_ckd__v5_6 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1 locals=__local_ckd10__v1_1,__local_ckd10__v1_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4 indirect=false in_cycle=false param_regs=A,X,,
; def ckd11 params=__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1 locals=__local_ckd11__v2_1,__local_ckd11__v2_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__v1_1,__local_ckd8__v1_0,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 locals=__local_ckd9__v2_1,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1 member=ckd10:__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=23
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v1_0
   STX   __local_ckd8__v1_1
   TXA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__7
   TAY
   TAX
   PHA
   STA   __local_ckd8__0
   CLC
   ADC   #$80
   STA   __local_ckd8__6
   TYA
   ADC   #$FF
   STA   __local_ckd8__5
   TXA
   ADC   #$FF
   STA   __local_ckd8__4
   PLA
   ADC   #$FF
   STA   __local_ckd8__3
   LDA   __local_ckd8__0
   ADC   #$FF
   STA   __local_ckd8__1
   LDA   #$00
   ROL
   LDX   __local_ckd8__v1_0
   STX   __local_ckd8__r
   SEC
   SBC   #$01
   STA   __local_ckd8__2
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$FF
   CMP   __local_ckd8__v1_0
   LDA   #$00
   SBC   __local_ckd8__v1_1
   LDA   #$00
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
   SBC   __local_ckd8__1
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   TYA
   ORA   __local_ckd8__2
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$E0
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

   STA   HARGS
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__3
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__4
   STX   HARGS+1
   LDA   #$F6
   STA   HARGS+4
   LDA   #$2A
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd9__2
   LDA   HARGS+9
   STA   __local_ckd9__1
   LDA   HARGS+10
   STA   __local_ckd9__0
   LDA   HARGS+11
   STA   __local_ckd9__v2_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__2
   CLC
   SBC   #$FF
   LDA   __local_ckd9__1
   SBC   #$7F
   LDA   __local_ckd9__0
   SBC   #$00
   LDA   __local_ckd9__v2_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   CMP   #$01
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
   ADC   #$0C
   CLC
   ADC   __zpabi_ckd10__v2_0
   STA   __local_ckd10__0
   LDA   __zpabi_ckd10__v2_1
   ADC   #$00
   BCS   .or_true@4
   CMP   #$80
   BNE   .or_true@4
   LDA   __local_ckd10__0
   CMP   #$0D
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   SEC
   SBC   #$FF
   STA   __local_ckd11__1
   TXA
   SBC   #$FF
   TAY
   LDA   #$00
   SBC   #$00
   TAX
   LDA   #$00
   SBC   #$00
   PHA
   TYA
   STA   __local_ckd11__r+1
   CMP   #$80
   TXA
   SBC   #$FF
   PLA
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$80
   BNE   .or_true@6
   LDA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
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
   LDX   __zpabi_ckd10__v2_1
   LDA   __zpabi_ckd10__v2_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd10__v2_1
   LDA   __zpabi_ckd10__v2_0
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

   STY   __local_check__v3
   LDA   __zpabi_check__v0_7
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_6
   CMP   #$B6
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_5
   CMP   #$A9
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_4
   CMP   #$C6
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_3
   CMP   #$D8
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_2
   CMP   #$02
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_1
   CMP   #$DB
   BNE   .jcmp_skip@7
   LDA   __zpabi_check__v0_0
   CMP   #$89
   BNE   .jcmp_skip@7
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@15
.jcmp_skip@7:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@15:
   STA   __local_check__fail_1
   CPY   #$D1
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@16:
   LDA   __zpabi_check__v0_7
   BNE   .thread@0
   LDA   __zpabi_check__v0_6
   BNE   .thread@0
   LDA   __zpabi_check__v0_5
   BNE   .thread@0
   LDA   __zpabi_check__v0_4
   BNE   .thread@0
   LDA   __zpabi_check__v0_3
   BNE   .thread@0
   LDA   __zpabi_check__v0_2
   BNE   .thread@0
   LDA   __zpabi_check__v0_1
   BNE   .thread@0
   LDA   __zpabi_check__v0_0
   CMP   #$45
   BEQ   .cmp_true@8
.thread@0:
.cmp_true@8:
   LDA   #$00
   LDY   #$00
   STA   HARGS
   STA   HARGS+1
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STA   HARGS+6
   LDA   __zpabi_check__v5_0
   STA   HARGS+8
   LDA   __zpabi_check__v5_1
   STA   HARGS+9
   LDA   __zpabi_check__v5_2
   STA   HARGS+10
   LDA   __zpabi_check__v5_3
   STA   HARGS+11
   LDA   __zpabi_check__v5_4
   STA   HARGS+12
   LDA   __zpabi_check__v5_5
   STA   HARGS+13
   LDA   __zpabi_check__v5_6
   STA   HARGS+14
   TYA
   STA   HARGS+7
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+22
   AND   #$07
   STA   __local_check__0
   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
   ORA   HARGS+20
   ORA   HARGS+21
   ORA   __local_check__0
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v4
   LDA   #$00
   ROL
   STA   __local_check__2
   LDA   __zpabi_check__v1_1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@14
   CMP   __local_check__1
   BNE   .cmp_end@14
   CMP   __zpabi_check__v1_1
   BNE   .cmp_end@14
   LDA   #$07
   CMP   __zpabi_check__v1_0
   BEQ   .cmp_true@13
   LDA   #$00
   BEQ   .cmp_end@14
.cmp_true@13:
   LDA   #$01
.cmp_end@14:
   CLC
   ADC   #$01
   STA   __local_check__1
   LDA   __local_check__v3
   CMP   __local_check__2
   LDA   #$00
   ROL
   AND   __local_check__1
   CMP   #$01
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v1_1
   CMP   #$60
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v1_0
   CMP   #$E0
   BEQ   .if_end@20
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_0
   STA   __local_check__3
   LDA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_1
   STA   __local_check__2
   LDA   __zpabi_check__v5_2
   ORA   __zpabi_check__v5_2
   STA   __local_check__1
   LDA   __zpabi_check__v5_3
   ORA   __zpabi_check__v5_3
   STA   __local_check__0
   LDA   __zpabi_check__v2_0
   AND   __local_check__3
   TAY
   LDA   __zpabi_check__v2_1
   AND   __local_check__2
   STA   __local_check__2
   LDA   #$00
   AND   __local_check__1
   STA   __local_check__1
   LDA   #$00
   AND   __local_check__0
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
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

   LDA   #$89
   STA   __zpabi_check__v0_0
   LDA   #$DB
   STA   __zpabi_check__v0_1
   LDA   #$02
   STA   __zpabi_check__v0_2
   LDA   #$D8
   STA   __zpabi_check__v0_3
   LDA   #$C6
   STA   __zpabi_check__v0_4
   LDA   #$A9
   STA   __zpabi_check__v0_5
   LDA   #$B6
   STA   __zpabi_check__v0_6
   LDA   #$FF
   STA   __zpabi_check__v0_7
   LDA   #$E0
   STA   __zpabi_check__v1_0
   LDA   #$60
   STA   __zpabi_check__v1_1
   LDA   #$80
   STA   __zpabi_check__v2_1
   LDA   #$40
   STA   __zpabi_check__v4
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   STA   __zpabi_check__v5_4
   STA   __zpabi_check__v5_5
   STA   __zpabi_check__v5_6
   LDY   #$D1
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$89
   STA   __zpabi_ckd__v0_0
   LDA   #$DB
   STA   __zpabi_ckd__v0_1
   LDA   #$02
   STA   __zpabi_ckd__v0_2
   LDA   #$D8
   STA   __zpabi_ckd__v0_3
   LDA   #$C6
   STA   __zpabi_ckd__v0_4
   LDA   #$A9
   STA   __zpabi_ckd__v0_5
   LDA   #$B6
   STA   __zpabi_ckd__v0_6
   LDA   #$FF
   STA   __zpabi_ckd__v0_7
   LDA   #$E0
   STA   __zpabi_ckd__v1_0
   LDA   #$60
   STA   __zpabi_ckd__v1_1
   LDA   #$80
   STA   __zpabi_ckd__v2_1
   LDA   #$40
   STA   __zpabi_ckd__v4
   LDA   #$00
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   STA   __zpabi_ckd__v5_4
   STA   __zpabi_ckd__v5_5
   STA   __zpabi_ckd__v5_6
   LDY   #$D1
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
