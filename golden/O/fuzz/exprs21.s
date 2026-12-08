SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v4	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd10__v5_0	EQU	$83
__zpabi_ckd8__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd10__v5_1	EQU	$84
__zpabi_ckd8__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd10__v1_0	EQU	$85
__zpabi_ckd9__v1_0	EQU	$85
__zpabi_ckd__v1_0	EQU	$85
__zpabi_check__v4	EQU	$86
__zpabi_ckd10__v1_1	EQU	$86
__zpabi_ckd9__v1_1	EQU	$86
__zpabi_ckd__v1_1	EQU	$86
__zpabi_check__v5_0	EQU	$87
__zpabi_ckd10__v1_2	EQU	$87
__zpabi_ckd9__v1_2	EQU	$87
__zpabi_ckd__v1_2	EQU	$87
__zpabi_check__v5_1	EQU	$88
__zpabi_ckd10__v1_3	EQU	$88
__zpabi_ckd9__v1_3	EQU	$88
__zpabi_ckd__v1_3	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_ckd__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__v3	EQU	$8F
__local_check__1	EQU	$90
__local_check__2	EQU	$91
__local_ckd__v0	EQU	$91
__local_check__v3	EQU	$92
__local_ckd10__0	EQU	$93
__local_ckd11__v0	EQU	$93
__local_ckd8__0	EQU	$93
__local_ckd9__v3	EQU	$93
__local_ckd10__1	EQU	$94
__local_ckd11__0	EQU	$94
__local_ckd8__1	EQU	$94
__local_ckd9__0	EQU	$94
__local_ckd10__2	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__v4	EQU	$95
__local_ckd9__1	EQU	$95
__local_ckd10__3	EQU	$96
__local_ckd11__2	EQU	$96
__local_ckd9__2	EQU	$96
__local_ckd10__4	EQU	$97
__local_ckd11__3	EQU	$97
__local_ckd9__3	EQU	$97
__local_ckd8__r	EQU	$98
__local_ckd9__4	EQU	$98
__local_ckd9__5	EQU	$99
__local_ckd10__r	EQU	$9A
__local_ckd11__7	EQU	$9B
__local_ckd9__7	EQU	$9B
__local_ckd9__8	EQU	$9C
__local_ckd9__r	EQU	$9D
__local_ckd11__r	EQU	$9E

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__v3 indirect=false in_cycle=false param_regs=A,,,,,,,Y,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v3,__local_ckd__0,__local_ckd__v0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,,,,,Y,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3,__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v0 locals=__local_ckd11__v0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v4,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__v4,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A,,
; def ckd9 params=__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3,__zpabi_ckd9__v3 locals=__local_ckd9__v3,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__r,__local_ckd9__10 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 member=ckd9:__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd10:__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v4
   LDA   __zpabi_ckd8__v5_0
   CMP   #$11
   LDA   __zpabi_ckd8__v5_1
   SBC   #$00
   LDA   #$12
   ADC   #$00
   STA   __local_ckd8__1
   LDA   __local_ckd8__v4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__0
   LDA   __local_ckd8__1
   CLC
   ADC   __local_ckd8__v4
   STA   __local_ckd8__v4
   LDA   #$00
   ADC   __local_ckd8__0
   STA   __local_ckd8__1
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+1
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__v4
   CMP   #$13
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

   STY   __local_ckd9__v3
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__7
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__8
   LDA   __zpabi_ckd9__v1_0
   STA   HARGS
   LDA   __zpabi_ckd9__v1_1
   STA   HARGS+1
   LDA   __zpabi_ckd9__v1_2
   STA   HARGS+2
   LDA   __zpabi_ckd9__v1_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+9
   STA   HARGS+10
   LDA   __local_ckd9__v3
   STA   HARGS+8
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STY   HARGS+15
   JSR   mul64
   LDA   HARGS+17
   STA   __local_ckd9__5
   LDA   HARGS+18
   STA   __local_ckd9__4
   LDA   HARGS+19
   STA   __local_ckd9__3
   LDA   HARGS+20
   STA   __local_ckd9__2
   LDA   HARGS+21
   STA   __local_ckd9__1
   LDA   HARGS+22
   STA   __local_ckd9__0
   LDA   HARGS+23
   STA   __local_ckd9__v3
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__7),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__7),Y
   CMP   #$80
   LDA   __local_ckd9__4
   SBC   #$00
   LDA   __local_ckd9__3
   SBC   #$00
   LDA   __local_ckd9__2
   SBC   #$00
   LDA   __local_ckd9__1
   SBC   #$00
   LDA   __local_ckd9__0
   SBC   #$00
   LDA   __local_ckd9__v3
   SBC   #$00
   BCS   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$38
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v5_0
   CMP   #$04
   LDA   __zpabi_ckd10__v5_1
   SBC   #$00
   LDA   #$08
   ADC   #$00
   STA   __local_ckd10__0
   LDA   __zpabi_ckd10__v1_1
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   STA   __local_ckd10__3
   LDA   __zpabi_ckd10__v1_0
   SEC
   SBC   __local_ckd10__0
   STA   __local_ckd10__2
   LDA   __zpabi_ckd10__v1_1
   SBC   #$00
   STA   __local_ckd10__0
   TYA
   SBC   #$00
   STA   __local_ckd10__4
   BCS   .carry_inc@0
   DEC   __local_ckd10__3
.carry_inc@0:
   LDA   __local_ckd10__2
   STA   __local_ckd10__r
   LDA   __local_ckd10__3
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$FF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   SEC
   SBC   #$01
   STA   __local_ckd11__7
   JSR   ckd11@run0
   TAY
   JSR   ckd11@run0
   TAX
   JSR   ckd11@run0
   PHA
   JSR   ckd11@run0
   STA   __local_ckd11__3
   JSR   ckd11@run0
   STA   __local_ckd11__2
   JSR   ckd11@run0
   STA   __local_ckd11__1
   JSR   ckd11@run0
   STA   __local_ckd11__0
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd11__v0
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__3
   STA   __local_ckd11__r+4
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+5
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+6
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+7
   LDA   __local_ckd11__v0
   BNE   .or_true@6
   LDA   __local_ckd11__r+7
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$FE
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v3
   LDA   __zpabi_ckd__v4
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
   LDY   __local_ckd__v3
   JSR   ckd9
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v0
   JSR   ckd11
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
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
   LDA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_0
   STA   HARGS+2
   LDA   __zpabi_check__v5_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   __zpabi_check__v5_0
   CLC
   ADC   #$CF
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5_1
   ADC   #$FF
   STA   __local_check__fail_1
   LDA   HARGS+5
   CMP   __local_check__fail_1
   BNE   .thread@0
   LDA   HARGS+4
   CMP   __local_check__fail_0
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   AND   #$02
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BEQ   .if_end@15
   LDA   __zpabi_check__v2_0
   CMP   #$80
   LDA   __zpabi_check__v2_1
   SBC   #$00
   JSR   ckd11@run0
   JSR   ckd11@run0
   BCC   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDA   __zpabi_check__v1_3
   BNE   .if_end@17
   LDA   __zpabi_check__v1_2
   BNE   .if_end@17
   LDA   __zpabi_check__v1_1
   BNE   .if_end@17
   LDA   __zpabi_check__v1_0
   CMP   #$01
   BNE   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v2_1
   BNE   .jcmp_skip@12
   LDA   __zpabi_check__v2_0
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   __zpabi_check__v2_1
   BNE   .jcmp_skip@13
   LDA   __zpabi_check__v2_0
   CMP   #$01
   BEQ   .if_end@19
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v4
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   TAY
   TAX
   PHA
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v1_0
   TYA
   SBC   __zpabi_check__v1_1
   TXA
   SBC   __zpabi_check__v1_2
   PLA
   SBC   __zpabi_check__v1_3
   LDA   #$00
   ROL
   STA   __local_check__2
   SEC
   LDA   #$00
   SBC   __local_check__v3
   STA   __local_check__1
   JSR   ckd11@run0
   STA   __local_check__0
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__1
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __zpabi_check__v1_0
   STA   HARGS+4
   LDA   __zpabi_check__v1_1
   STA   HARGS+5
   LDA   __zpabi_check__v1_2
   STA   HARGS+6
   LDA   __zpabi_check__v1_3
   STA   HARGS+7
   JSR   mul32
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   LDA   __local_check__2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$07
   STA   __zpabi_check__v1_0
   LDA   #$01
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v4
   LDA   #$02
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v5_1
   LDY   #$08
   LDA   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$07
   STA   __zpabi_ckd__v1_0
   LDA   #$01
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v4
   LDA   #$02
   STA   __zpabi_ckd__v5_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v5_1
   LDY   #$08
   LDA   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
