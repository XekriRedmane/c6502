SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v3_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v3_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v5_0	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v5_1	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd10__v4_0	EQU	$84
__zpabi_ckd__v4_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd10__v4_1	EQU	$85
__zpabi_ckd__v4_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd8__v1_0	EQU	$86
__zpabi_ckd__v1_0	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd8__v1_1	EQU	$87
__zpabi_ckd__v1_1	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd8__v1_2	EQU	$88
__zpabi_ckd__v1_2	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd8__v1_3	EQU	$89
__zpabi_ckd__v1_3	EQU	$89
__zpabi_check__v4_0	EQU	$8A
__zpabi_ckd8__v0_0	EQU	$8A
__zpabi_ckd9__v0_0	EQU	$8A
__zpabi_ckd__v0_0	EQU	$8A
__zpabi_check__v4_1	EQU	$8B
__zpabi_ckd8__v0_1	EQU	$8B
__zpabi_ckd9__v0_1	EQU	$8B
__zpabi_ckd__v0_1	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd8__v0_2	EQU	$8C
__zpabi_ckd9__v0_2	EQU	$8C
__zpabi_ckd__v0_2	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd8__v0_3	EQU	$8D
__zpabi_ckd9__v0_3	EQU	$8D
__zpabi_ckd__v0_3	EQU	$8D
__local_main__2	EQU	$90
__local_main__3	EQU	$91
__local_check__fail	EQU	$92
__local_ckd__fail_1	EQU	$92
__local_check__0	EQU	$93
__local_check__1	EQU	$94
__local_ckd__v2	EQU	$94
__local_check__2	EQU	$95
__local_check__3	EQU	$96
__local_check__4	EQU	$97
__local_ckd10__0	EQU	$97
__local_ckd8__0	EQU	$97
__local_ckd9__0	EQU	$97
__local_check__5	EQU	$98
__local_ckd8__1	EQU	$98
__local_ckd9__1	EQU	$98
__local_check__v2	EQU	$99
__local_ckd10__1	EQU	$99
__local_ckd8__2	EQU	$99
__local_ckd9__2	EQU	$99
__local_ckd8__3	EQU	$9A
__local_ckd9__3	EQU	$9A
__local_ckd8__4	EQU	$9B
__local_ckd9__4	EQU	$9B
__local_ckd8__5	EQU	$9C
__local_ckd9__5	EQU	$9C
__local_ckd10__r	EQU	$9D
__local_ckd8__6	EQU	$9D
__local_ckd9__6	EQU	$9D
__local_ckd8__7	EQU	$9E
__local_ckd9__7	EQU	$9E
__local_ckd8__8	EQU	$9F
__local_ckd9__v2	EQU	$9F
__local_ckd9__8	EQU	$A0
__local_ckd9__9	EQU	$A1
__local_ckd8__r	EQU	$A2
__local_ckd9__10	EQU	$A2
__local_ckd9__r	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v2 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v2,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,
; def ckd10 params=__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__0,__local_ckd10__v3_1,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__v3_0,__local_ckd10__r,__local_ckd10__5 indirect=false in_cycle=false param_regs=A,X,,
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v0_2,__zpabi_ckd8__v0_3,__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__r,__local_ckd8__12 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3,__zpabi_ckd9__v2 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__v2,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__r,__local_ckd9__14 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd8:__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v0_2,__zpabi_ckd8__v0_3 member=ckd9:__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 live=ckd:ckd8 forward=ckd>ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   __zpabi_ckd8__v0_0
   CMP   #$0D
   LDA   __zpabi_ckd8__v0_1
   SBC   #$00
   LDA   __zpabi_ckd8__v0_2
   SBC   #$00
   LDA   __zpabi_ckd8__v0_3
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$10
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v1_3
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd8__8
   STA   __local_ckd8__7
   STA   __local_ckd8__6
   STA   __local_ckd8__5
   LDA   __zpabi_ckd8__v1_0
   CLC
   ADC   __local_ckd8__0
   STA   __local_ckd8__4
   LDA   __zpabi_ckd8__v1_1
   ADC   #$00
   STA   __local_ckd8__3
   LDA   __zpabi_ckd8__v1_2
   ADC   #$00
   STA   __local_ckd8__2
   LDA   __zpabi_ckd8__v1_3
   ADC   #$00
   STA   __local_ckd8__0
   BCC   .carry_inc@0
   INC   __local_ckd8__8
   BNE   .carry_inc@0
   INC   __local_ckd8__7
   BNE   .carry_inc@0
   INC   __local_ckd8__6
   BNE   .carry_inc@0
   INC   __local_ckd8__5
.carry_inc@0:
   LDA   __local_ckd8__4
   STA   __local_ckd8__r
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__5
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__4
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   LDA   #$00
   SBC   __local_ckd8__8
   LDA   #$00
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$1F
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

   TYA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd9__7
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__10
   STA   __local_ckd9__9
   STA   __local_ckd9__8
   LDA   __zpabi_ckd9__v0_3
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   TYA
   CLC
   ADC   __zpabi_ckd9__v0_0
   STA   __local_ckd9__v2
   LDA   __local_ckd9__7
   ADC   __zpabi_ckd9__v0_1
   STA   __local_ckd9__7
   LDA   __local_ckd9__6
   ADC   __zpabi_ckd9__v0_2
   STA   __local_ckd9__6
   LDA   __local_ckd9__5
   ADC   __zpabi_ckd9__v0_3
   STA   __local_ckd9__5
   LDA   __local_ckd9__4
   ADC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   __local_ckd9__10
   ADC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   __local_ckd9__9
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   __local_ckd9__8
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   ROL
   TAY
   LDA   __local_ckd9__v2
   STA   __local_ckd9__r
   LDA   __local_ckd9__7
   STA   __local_ckd9__r+1
   LDA   #$FF
   CMP   __local_ckd9__v2
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   TYA
   BEQ   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@9:
   LDA   #$01
.cmp_end@8:
   AND   __local_ckd9__1
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   TAY
   LDA   __zpabi_ckd10__v4_0
   CMP   #$14
   LDA   __zpabi_ckd10__v4_1
   SBC   #$00
   LDA   #$0C
   ADC   #$00
   STA   __local_ckd10__1
   TYA
   CMP   #$13
   TXA
   SBC   #$00
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0B
   STA   __local_ckd10__0
   CLC
   ADC   __local_ckd10__1
   LDA   #$00
   ADC   #$00
   LDA   #$00
   BVC   .ckd_novf@13
   LDA   #$01
.ckd_novf@13:
   TAY
   LDA   __local_ckd10__1
   CLC
   ADC   __local_ckd10__0
   STA   __local_ckd10__r
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$18
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$BE
   CMP   #$BE
   BNE   .or_true@6
   LDA   #$D6
   CMP   #$D6
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDY   __local_ckd__v2
   JSR   ckd9
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
   JSR   ckd10
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__v2
   ORA   __local_ckd__v2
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

   STY   __local_check__v2
   LDA   __zpabi_check__v0_0
   ORA   __zpabi_check__v0_1
   ORA   __zpabi_check__v0_2
   ORA   __zpabi_check__v0_3
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
.if_end@12:
   STA   __local_check__fail
   LDY   #$00
   LDA   __local_check__v2
   BMI   .sx_neg@14
   TYA
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__5
   LDA   __local_check__v2
   BMI   .sx_neg@16
   TYA
   JMP   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAX
   PHA
   LSR
   PLA
   ROR
   STA   __local_check__4
   TXA
   ROR
   STA   __local_check__3
   LDA   __local_check__v2
   ROR
   STA   __local_check__2
   TYA
   ROR
   STA   __local_check__1
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   BEQ   .lnot_true@18
   TYA
   JMP   .lnot_end@19
.lnot_true@18:
   LDA   #$01
.lnot_end@19:
   CMP   __local_check__1
   TYA
   SBC   __local_check__2
   TYA
   SBC   __local_check__3
   TYA
   SBC   __local_check__4
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   ASL
   TYA
   ROL
   STA   __local_check__4
   LDA   __zpabi_check__v5_1
   BMI   .sx_neg@21
   TYA
   JMP   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   TAX
   PHA
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __zpabi_check__v0_0
   STA   __local_check__3
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v0_1
   STA   __local_check__2
   TXA
   SBC   __zpabi_check__v0_2
   STA   __local_check__1
   PLA
   SBC   __zpabi_check__v0_3
   TAX
   LDA   __local_check__3
   CMP   #$FF
   LDA   __local_check__2
   SBC   #$FF
   LDA   __local_check__1
   SBC   #$FF
   TXA
   SBC   #$FF
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   TYA
   ROL
   EOR   #$01
   CMP   __local_check__4
   BCS   .if_end@13
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@13:
   LDA   __zpabi_check__v3_1
   CMP   #$80
   BNE   .jcmp_skip@24
   LDA   __zpabi_check__v3_0
   BEQ   .sx_neg@25
.jcmp_skip@24:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
   LDA   __zpabi_check__v3_1
   BPL   .sx_done@26
.sx_neg@25:
.sx_done@26:
   LDA   #$07
   CMP   __zpabi_check__v3_0
   LDX   #$00
   LDA   __zpabi_check__v4_0
   CMP   __local_check__v2
   LDA   __zpabi_check__v4_1
   SBC   __local_check__5
   TYA
   ROL
   CPX   #$00
   BEQ   .shift_done@28
.shift_loop@27:
   LSR
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@17:
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __zpabi_check__v1_0
   STA   __local_check__5
   LDA   __zpabi_check__v4_1
   ADC   __zpabi_check__v1_1
   STA   __local_check__4
   TYA
   ADC   __zpabi_check__v1_2
   STA   __local_check__3
   TYA
   ADC   __zpabi_check__v1_3
   STA   __local_check__2
   LDA   __zpabi_check__v5_0
   CLC
   ADC   #$02
   TAX
   LDA   __zpabi_check__v5_1
   ADC   #$00
   PHA
   TXA
   CMP   #$FF
   PLA
   SBC   #$00
   BVC   .cmp_novf@29
   EOR   #$80
.cmp_novf@29:
   ASL
   TYA
   ROL
   EOR   #$01
   STA   __local_check__0
   LDA   __local_check__2
   BNE   .if_end@18
   LDA   __local_check__3
   BNE   .if_end@18
   LDA   __local_check__4
   BNE   .if_end@18
   LDA   __local_check__5
   CMP   __local_check__0
   BNE   .if_end@18
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@18:
   TYA
   TAX
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_0
   LDA   #$0F
   STA   __zpabi_check__v1_0
   LDA   #$80
   STA   __zpabi_check__v3_1
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   LDA   #$30
   STA   __zpabi_check__v5_0
   LDA   #$DF
   STA   __zpabi_check__v5_1
   LDY   #$FF
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v3_0
   LDA   #$0F
   STA   __zpabi_ckd__v1_0
   LDA   #$80
   STA   __zpabi_ckd__v3_1
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   LDA   #$30
   STA   __zpabi_ckd__v5_0
   LDA   #$DF
   STA   __zpabi_ckd__v5_1
   LDY   #$FF
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
