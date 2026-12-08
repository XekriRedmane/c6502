SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v4	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd10__v5_0	EQU	$83
__zpabi_ckd8__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v4	EQU	$84
__zpabi_ckd10__v5_1	EQU	$84
__zpabi_ckd8__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd10__v5_2	EQU	$85
__zpabi_ckd8__v5_2	EQU	$85
__zpabi_ckd__v5_2	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd10__v5_3	EQU	$86
__zpabi_ckd8__v5_3	EQU	$86
__zpabi_ckd__v5_3	EQU	$86
__zpabi_check__v5_2	EQU	$87
__zpabi_ckd11__v2_0	EQU	$87
__zpabi_ckd9__v2_0	EQU	$87
__zpabi_ckd__v2_0	EQU	$87
__zpabi_check__v5_3	EQU	$88
__zpabi_ckd11__v2_1	EQU	$88
__zpabi_ckd9__v2_1	EQU	$88
__zpabi_ckd__v2_1	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_ckd__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__0	EQU	$8F
__local_check__1	EQU	$90
__local_ckd11__0	EQU	$91
__local_ckd8__0	EQU	$91
__local_check__3	EQU	$92
__local_ckd11__1	EQU	$92
__local_ckd8__v2_1	EQU	$92
__local_ckd9__1	EQU	$92
__local_check__4	EQU	$93
__local_ckd10__2	EQU	$93
__local_ckd11__2	EQU	$93
__local_ckd8__1	EQU	$93
__local_ckd9__v1_1	EQU	$93
__local_check__v3	EQU	$94
__local_ckd10__3	EQU	$94
__local_ckd11__3	EQU	$94
__local_check__v0_1	EQU	$95
__local_ckd10__r	EQU	$95
__local_ckd11__4	EQU	$95
__local_ckd8__3	EQU	$95
__local_check__v0_0	EQU	$96
__local_ckd11__5	EQU	$96
__local_ckd8__4	EQU	$96
__local_ckd11__v1_1	EQU	$97
__local_ckd8__r	EQU	$97
__local_ckd9__r	EQU	$97
__local_ckd11__v1_0	EQU	$98
__local_ckd11__6	EQU	$99
__local_ckd11__r	EQU	$9C

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,
; def ckd10 params=__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__v1_1,__local_ckd11__v1_0,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__r,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16 indirect=false in_cycle=false param_regs=A,X,,
; def ckd8 params=__zpabi_ckd8__v2_0,__zpabi_ckd8__v2_1,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__0,__local_ckd8__v2_1,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd9 params=__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__v1_1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__v1_0,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A,X,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd10:__zpabi_ckd10__v5_0,__zpabi_ckd10__v5_1,__zpabi_ckd10__v5_2,__zpabi_ckd10__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1 member=ckd11:__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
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

   STA   HARGS+4
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__3
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__4
   LDA   __zpabi_ckd8__v5_0
   CMP   #$0E
   LDA   __zpabi_ckd8__v5_1
   SBC   #$00
   LDA   __zpabi_ckd8__v5_2
   SBC   #$00
   LDA   __zpabi_ckd8__v5_3
   SBC   #$00
   LDA   #$0D
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+6
   STA   HARGS+7
   STX   HARGS+5
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd8__1
   LDA   HARGS+10
   STA   __local_ckd8__v2_1
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__3),Y
   LDA   __local_ckd8__1
   INY
   STA   (__local_ckd8__3),Y
   LDA   __local_ckd8__v2_1
   INY
   STA   (__local_ckd8__3),Y
   LDA   __local_ckd8__0
   INY
   STA   (__local_ckd8__3),Y
   LDA   #$00
   INY
   STA   (__local_ckd8__3),Y
   INY
   STA   (__local_ckd8__3),Y
   INY
   STA   (__local_ckd8__3),Y
   INY
   STA   (__local_ckd8__3),Y
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+6
   BNE   .or_true@0
   LDA   __local_ckd8__r+5
   BNE   .or_true@0
   LDA   __local_ckd8__r+4
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$0C
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$64
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$C0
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
   LDA   __zpabi_ckd9__v2_0
   CMP   #$13
   LDA   __zpabi_ckd9__v2_1
   SBC   #$00
   LDA   #$05
   ADC   #$00
   STA   __local_ckd9__1
   TYA
   CMP   #$0F
   TXA
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$09
   EOR   #$FF
   SEC
   ADC   __local_ckd9__1
   STA   __local_ckd9__v1_1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd9__1
   STX   __local_ckd9__r+1
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__v1_1
   CMP   #$FD
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__2
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__3
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   LDA   __zpabi_ckd10__v5_0
   STA   HARGS+2
   LDA   __zpabi_ckd10__v5_1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   LDY   #$01
   STA   (__local_ckd10__2),Y
   LDA   HARGS+4
   DEY
   STA   (__local_ckd10__2),Y
   LDA   __local_ckd10__r
   ORA   __local_ckd10__r+1
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v1_0
   STX   __local_ckd11__v1_1
   TXA
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd11__5
   STA   __local_ckd11__4
   STA   __local_ckd11__3
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   __zpabi_ckd11__v2_0
   CLC
   ADC   __local_ckd11__v1_0
   STA   __local_ckd11__6
   LDA   __zpabi_ckd11__v2_1
   ADC   __local_ckd11__v1_1
   STA   __local_ckd11__v1_0
   LDA   #$00
   ADC   __local_ckd11__5
   STA   __local_ckd11__v1_1
   LDA   #$00
   ADC   __local_ckd11__4
   STA   __local_ckd11__5
   LDA   #$00
   ADC   __local_ckd11__3
   STA   __local_ckd11__4
   LDA   #$00
   ADC   __local_ckd11__2
   STA   __local_ckd11__3
   LDA   #$00
   ADC   __local_ckd11__1
   STA   __local_ckd11__2
   LDA   #$00
   ADC   __local_ckd11__0
   STA   __local_ckd11__1
   LDA   #$00
   ROL
   LDX   __local_ckd11__v1_0
   STX   __local_ckd11__r+1
   LDX   __local_ckd11__v1_1
   STX   __local_ckd11__r+2
   LDX   __local_ckd11__5
   STX   __local_ckd11__r+3
   LDX   __local_ckd11__4
   STX   __local_ckd11__r+4
   LDX   __local_ckd11__3
   STX   __local_ckd11__r+5
   LDX   __local_ckd11__2
   STX   __local_ckd11__r+6
   LDX   __local_ckd11__1
   STX   __local_ckd11__r+7
   CMP   #$01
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
   CMP   #$E2
   BNE   .or_true@6
   LDA   __local_ckd11__6
   CMP   #$9F
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd11__v2_1
   LDA   __zpabi_ckd11__v2_0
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
   LDX   __zpabi_ckd__v1_1
   LDA   __zpabi_ckd__v1_0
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __zpabi_check__v4
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   SBC   #$00
   STA   __local_check__0
   LDA   __zpabi_check__v5_2
   SBC   #$00
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5_3
   SBC   #$00
   CMP   #$CB
   BNE   .jcmp_skip@3
   LDA   __local_check__fail_0
   CMP   #$0A
   BNE   .jcmp_skip@3
   LDA   __local_check__0
   CMP   #$7C
   BNE   .jcmp_skip@3
   LDA   __local_check__1
   CMP   #$F9
   BNE   .jcmp_skip@3
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v1_0
   STA   HARGS+2
   LDA   __zpabi_check__v1_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+7
   CMP   #$E2
   BNE   .jcmp_skip@4
   LDA   HARGS+6
   CMP   #$A0
   BEQ   .if_end@13
.jcmp_skip@4:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __local_check__v3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_check__4
   LDA   __local_check__v3
   EOR   #$FF
   TAY
   LDA   __local_check__4
   EOR   #$FF
   TAX
   TYA
   EOR   #$FF
   TAY
   TXA
   EOR   #$FF
   TAX
   TYA
   SEC
   SBC   __local_check__v0_0
   STA   __local_check__1
   TXA
   SBC   __local_check__v0_1
   BNE   .jcmp_skip@7
   LDA   __local_check__1
   CMP   #$04
   BEQ   .if_end@14
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v5_0
   AND   __local_check__v0_0
   STA   __local_check__3
   LDA   __zpabi_check__v5_1
   AND   __local_check__v0_1
   BMI   .jcmp_skip@10
   BNE   .jcmp_skip@10
   LDA   __local_check__3
   CMP   #$09
   BEQ   .if_end@17
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v5_0
   LSR
   STA   __local_check__1
   LDA   #$00
   ROR
   ORA   __local_check__1
   BEQ   .check@ssa_block@9
   LDA   __local_check__v0_1
   CMP   __local_check__4
   BNE   .cmp_true@11
   LDA   __local_check__v0_0
   CMP   __local_check__v3
   BNE   .cmp_true@11
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   ORA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_2
   ORA   __zpabi_check__v5_3
   BNE   .if_end@20
.check@ssa_block@9:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$FF
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   LDA   #$A0
   STA   __zpabi_check__v2_0
   LDA   #$E2
   STA   __zpabi_check__v2_1
   LDA   #$00
   STA   __zpabi_check__v4
   LDA   #$F9
   STA   __zpabi_check__v5_0
   LDA   #$7C
   STA   __zpabi_check__v5_1
   LDA   #$0A
   STA   __zpabi_check__v5_2
   LDA   #$CB
   STA   __zpabi_check__v5_3
   LDX   #$00
   LDY   #$0D
   LDA   #$09
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$FF
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   LDA   #$A0
   STA   __zpabi_ckd__v2_0
   LDA   #$E2
   STA   __zpabi_ckd__v2_1
   LDA   #$00
   STA   __zpabi_ckd__v4
   LDA   #$F9
   STA   __zpabi_ckd__v5_0
   LDA   #$7C
   STA   __zpabi_ckd__v5_1
   LDA   #$0A
   STA   __zpabi_ckd__v5_2
   LDA   #$CB
   STA   __zpabi_ckd__v5_3
   LDX   #$00
   LDY   #$0D
   LDA   #$09
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
