SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v4_0	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd__v4_1	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd__v4_2	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd__v4_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd__v5_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd__v5_1	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd10__v1_0	EQU	$88
__zpabi_ckd9__v1_0	EQU	$88
__zpabi_ckd__v1_0	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd10__v1_1	EQU	$89
__zpabi_ckd9__v1_1	EQU	$89
__zpabi_ckd__v1_1	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_ckd10__v1_2	EQU	$8A
__zpabi_ckd9__v1_2	EQU	$8A
__zpabi_ckd__v1_2	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_ckd10__v1_3	EQU	$8B
__zpabi_ckd9__v1_3	EQU	$8B
__zpabi_ckd__v1_3	EQU	$8B
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_check__fail_1	EQU	$90
__local_ckd__fail_1	EQU	$90
__local_check__fail_0	EQU	$91
__local_check__0	EQU	$92
__local_ckd__v3	EQU	$92
__local_check__1	EQU	$93
__local_ckd__v0_1	EQU	$94
__local_ckd__v0_0	EQU	$95
__local_check__5	EQU	$97
__local_ckd10__0	EQU	$97
__local_ckd9__0	EQU	$97
__local_check__6	EQU	$98
__local_ckd10__1	EQU	$98
__local_ckd8__0	EQU	$98
__local_ckd9__v3	EQU	$98
__local_check__7	EQU	$99
__local_check__8	EQU	$9A
__local_ckd10__v0_0	EQU	$9A
__local_check__v3	EQU	$9B
__local_ckd9__r	EQU	$9B
__local_check__v0_1	EQU	$9C
__local_ckd8__v0_0	EQU	$9C
__local_check__v0_0	EQU	$9D
__local_ckd10__r	EQU	$9D

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v3,__local_ckd__0,__local_ckd__v0_1,__local_ckd__v0_0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__v0_1,__local_ckd10__v0_0,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd11 params=__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1 locals=__local_ckd11__v2_1,__local_ckd11__v2_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__r indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v3 locals=__local_ckd8__v3,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__v0_1,__local_ckd8__v0_0,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X,Y
; def ckd9 params=__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3,__zpabi_ckd9__v3 locals=__local_ckd9__0,__local_ckd9__v3,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 member=ckd9:__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false
; item ckd9 section=.text local=false zero=false into=ckd9@tail0
; item ckd9@tail0 section=.text local=true zero=false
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
   TYA
   SEC
   SBC   #$09
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$13
   STA   __local_ckd8__0
   LDA   __local_ckd8__v0_0
   CMP   #$14
   TXA
   SBC   #$00
   LDA   #$0F
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __local_ckd8__0
   STA   __local_ckd8__0
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd8__0
   CMP   #$03
   BNE   .or_true@0
   LDA   #$00
   TAX
   RTS
.or_true@0:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   STY   __local_ckd9__v3
   TYA
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd9__0
   LDA   __zpabi_ckd9__v1_0
   SEC
   SBC   __local_ckd9__v3
   STA   __local_ckd9__v3
   LDA   #$00
   SBC   __local_ckd9__0
   STA   __local_ckd9__r+1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__v3
   CMP   #$FB
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:

ckd9@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0_0
   LDA   __zpabi_ckd10__v1_1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   __local_ckd10__v0_0
   SEC
   SBC   __zpabi_ckd10__v1_0
   STA   __local_ckd10__v0_0
   TXA
   SBC   __zpabi_ckd10__v1_1
   TAY
   LDA   #$00
   SBC   __local_ckd10__1
   TAX
   LDA   #$00
   SBC   __local_ckd10__0
   PHA
   TYA
   STA   __local_ckd10__r+1
   TXA
   STA   __local_ckd10__r+2
   PLA
   BMI   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$80
   BNE   .or_true@4
   LDA   __local_ckd10__v0_0
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd9@tail0

ckd11:
   SUBROUTINE

   CMP   #$04
   TXA
   SBC   #$00
   LDA   #$06
   ADC   #$00
   CLC
   ADC   #$01
   BCS   .or_true@6
   CMP   #$08
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd9@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
   STY   __local_ckd__v3
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
   JSR   ckd10
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v2_1
   LDA   __zpabi_ckd__v2_0
   JSR   ckd11
   STX   __local_ckd__v3
   ORA   __local_ckd__v3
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   CMP   __zpabi_check__v2_0
   TXA
   SBC   __zpabi_check__v2_1
   LDA   #$00
   ROL
   STA   __local_check__fail_1
   TYA
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__8
   LDA   __local_check__fail_1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STY   HARGS+2
   LDA   __local_check__8
   STA   HARGS+3
   JSR   sdivmod16
   SEC
   LDA   #$00
   SBC   HARGS+4
   STA   __local_check__fail_0
   LDA   #$00
   SBC   HARGS+5
   ORA   __local_check__fail_0
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __local_check__v3
   STA   HARGS
   LDA   __local_check__8
   STA   HARGS+1
   LDA   __zpabi_check__v5_0
   STA   HARGS+2
   LDA   __zpabi_check__v5_1
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   STA   __local_check__7
   LDA   HARGS+5
   STA   __local_check__6
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__5
   PHA
   LDA   #$4A
   STA   HARGS
   LDA   #$6D
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v4_0
   STA   HARGS+4
   LDA   __zpabi_check__v4_1
   STA   HARGS+5
   LDA   __zpabi_check__v4_2
   STA   HARGS+6
   LDA   __zpabi_check__v4_3
   STA   HARGS+7
   JSR   udivmod32
   PLA
   CMP   HARGS+15
   BNE   .cmp_true@10
   LDA   __local_check__5
   CMP   HARGS+14
   BNE   .cmp_true@10
   LDA   __local_check__6
   CMP   HARGS+13
   BNE   .cmp_true@10
   LDA   __local_check__7
   CMP   HARGS+12
   BNE   .cmp_true@10
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   TAY
   LDA   __zpabi_check__v4_0
   CMP   __zpabi_check__v4_0
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v4_1
   LDA   __zpabi_check__v4_2
   SBC   __zpabi_check__v4_2
   LDA   __zpabi_check__v4_3
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   STA   __local_check__0
   TYA
   CMP   __local_check__0
   BNE   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   #$00
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@16
.shift_loop@15:
   LSR
   DEX
   BNE   .shift_loop@15
.shift_done@16:
   ORA   #$00
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v5_1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   TAY
   TAX
   LDA   __zpabi_check__v5_0
   CLC
   SBC   __zpabi_check__v4_0
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v4_1
   TYA
   SBC   __zpabi_check__v4_2
   TXA
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   __local_check__v0_0
   CLC
   SBC   __local_check__v3
   LDA   __local_check__v0_1
   SBC   __local_check__8
   LDA   #$00
   ROL
   CMP   __local_check__1
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   #$07
   EOR   __zpabi_check__v1_0
   TAY
   LDA   __zpabi_check__v2_0
   CMP   #$07
   LDA   __zpabi_check__v2_1
   SBC   #$00
   TYA
   ADC   #$00
   TAX
   LDA   __zpabi_check__v5_0
   STA   __local_check__0
   LDA   __zpabi_check__v5_1
   STA   __local_check__1
   CPX   #$00
   BEQ   .shift_done@20
.shift_loop@19:
   LSR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@19
.shift_done@20:
   LDA   __local_check__1
   BNE   .jcmp_skip@21
   LDA   __local_check__0
   CMP   #$80
   BEQ   .if_end@16
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v0_0
   CLC
   ADC   #$07
   STA   __local_check__0
   BCC   .carry_inc@0
   INC   __local_check__v0_1
.carry_inc@0:
   LDA   __local_check__v0_1
   CMP   #$80
   BNE   .jcmp_skip@22
   LDA   __local_check__0
   CMP   #$07
   BEQ   .if_end@18
.jcmp_skip@22:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   STA   __zpabi_check__v5_0
   LDA   #$01
   STA   __zpabi_check__v4_0
   LDA   #$80
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v5_1
   TAX
   LDY   #$05
   LDA   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   STA   __zpabi_ckd__v5_0
   LDA   #$01
   STA   __zpabi_ckd__v4_0
   LDA   #$80
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v5_1
   TAX
   LDY   #$05
   LDA   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
