SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_ckd__v4_0	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_ckd__v4_1	EQU	$83
__zpabi_check__v2_2	EQU	$84
__zpabi_ckd__v4_2	EQU	$84
__zpabi_check__v2_3	EQU	$85
__zpabi_ckd__v4_3	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_ckd10__v3_0	EQU	$86
__zpabi_ckd8__v3_0	EQU	$86
__zpabi_ckd__v3_0	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_ckd10__v3_1	EQU	$87
__zpabi_ckd8__v3_1	EQU	$87
__zpabi_ckd__v3_1	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_ckd9__v2_0	EQU	$88
__zpabi_ckd__v2_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_ckd9__v2_1	EQU	$89
__zpabi_ckd__v2_1	EQU	$89
__zpabi_check__v4_2	EQU	$8A
__zpabi_ckd9__v2_2	EQU	$8A
__zpabi_ckd__v2_2	EQU	$8A
__zpabi_check__v4_3	EQU	$8B
__zpabi_ckd9__v2_3	EQU	$8B
__zpabi_ckd__v2_3	EQU	$8B
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_check__fail	EQU	$90
__local_ckd__fail_1	EQU	$90
__local_check__0	EQU	$91
__local_ckd__fail_0	EQU	$91
__local_check__1	EQU	$92
__local_ckd__v5	EQU	$92
__local_check__2	EQU	$93
__local_check__3	EQU	$94
__local_ckd__v0	EQU	$94
__local_check__4	EQU	$95
__local_check__5	EQU	$96
__local_ckd8__v1	EQU	$96
__local_ckd9__v5	EQU	$96
__local_check__6	EQU	$97
__local_ckd10__0	EQU	$97
__local_ckd11__0	EQU	$97
__local_ckd8__0	EQU	$97
__local_ckd9__0	EQU	$97
__local_check__7	EQU	$98
__local_ckd10__1	EQU	$98
__local_ckd11__1	EQU	$98
__local_ckd8__1	EQU	$98
__local_ckd9__1	EQU	$98
__local_ckd11__2	EQU	$99
__local_ckd9__2	EQU	$99
__local_ckd11__3	EQU	$9A
__local_ckd9__3	EQU	$9A
__local_ckd10__r	EQU	$9B
__local_ckd9__4	EQU	$9B
__local_ckd8__r	EQU	$9C
__local_ckd9__5	EQU	$9C
__local_ckd11__r	EQU	$9D
__local_ckd9__6	EQU	$9D
__local_ckd9__7	EQU	$9E
__local_ckd9__8	EQU	$9F
__local_check__15	EQU	$A0
__local_ckd9__9	EQU	$A0
__local_check__16	EQU	$A1
__local_ckd9__r	EQU	$A1
__local_check__v5	EQU	$A2
__local_check__v0	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__15,__local_check__16,__local_check__v5,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,,Y
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v5,__local_ckd__0,__local_ckd__v0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,,Y
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1 locals=__local_ckd10__v0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5 indirect=false in_cycle=false param_regs=A,,
; def ckd11 params=__zpabi_ckd11__v0 locals=__local_ckd11__v0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1 locals=__local_ckd8__v1,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false param_regs=A,X,,
; def ckd9 params=__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3,__zpabi_ckd9__v5 locals=__local_ckd9__v5,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1 member=ckd8:__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3 live=ckd:ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v1
   LDA   __zpabi_ckd8__v3_1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   STA   __local_ckd8__1
   LDA   __zpabi_ckd8__v3_0
   SEC
   SBC   __local_ckd8__v1
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v3_1
   SBC   #$00
   STA   __local_ckd8__v1
   TYA
   SBC   #$00
   BCS   .carry_inc@0
   DEC   __local_ckd8__1
.carry_inc@0:
   LDA   __local_ckd8__v1
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__0
   CMP   #$FF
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

   STY   __local_ckd9__v5
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__9
   TYA
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   __zpabi_ckd9__v2_0
   STA   HARGS
   LDA   __zpabi_ckd9__v2_1
   STA   HARGS+1
   LDA   __zpabi_ckd9__v2_2
   STA   HARGS+2
   LDA   __zpabi_ckd9__v2_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd9__v5
   STA   HARGS+8
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd9__7
   LDA   HARGS+17
   STA   __local_ckd9__6
   LDA   HARGS+18
   STA   __local_ckd9__5
   LDA   HARGS+19
   STA   __local_ckd9__4
   LDA   HARGS+20
   STA   __local_ckd9__3
   LDA   HARGS+21
   STA   __local_ckd9__2
   LDA   HARGS+22
   STA   __local_ckd9__1
   LDA   HARGS+23
   STA   __local_ckd9__v5
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__8),Y
   CMP   #$80
   LDA   __local_ckd9__6
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   LDA   __local_ckd9__4
   SBC   #$FF
   LDA   __local_ckd9__3
   SBC   #$FF
   LDA   __local_ckd9__2
   SBC   #$FF
   LDA   __local_ckd9__1
   SBC   #$FF
   LDA   __local_ckd9__v5
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__0
   LDA   #$7F
   CMP   __local_ckd9__7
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
   SBC   __local_ckd9__v5
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__0
   BNE   .or_true@2
   LDA   __local_ckd9__r
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   SEC
   SBC   __zpabi_ckd10__v3_0
   STA   __local_ckd10__1
   LDA   #$00
   SBC   __zpabi_ckd10__v3_1
   STA   __local_ckd10__0
   LDA   #$00
   BVC   .ckd_novf@6
   LDA   #$01
.ckd_novf@6:
   TAY
   LDA   __local_ckd10__0
   STA   __local_ckd10__r+1
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__1
   ORA   __local_ckd10__r+1
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_ckd11__3
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__0
   LDA   #$00
   BVC   .ckd_novf@7
   LDA   #$01
.ckd_novf@7:
   TAY
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+3
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__3
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   STY   __local_ckd__v5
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
   LDY   __local_ckd__v5
   JSR   ckd9
   STX   __local_ckd__v5
   ORA   __local_ckd__v5
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v0
   JSR   ckd10
   STX   __local_ckd__v5
   ORA   __local_ckd__v5
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __local_ckd__v0
   JSR   ckd11
   STX   __local_ckd__v5
   ORA   __local_ckd__v5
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
   STY   __local_check__v5
   LDA   __zpabi_check__v4_3
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v4_2
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v4_1
   BNE   .jcmp_skip@8
   LDA   __zpabi_check__v4_0
   LDX   #$00
   CMP   #$06
   BEQ   .if_end@12
.jcmp_skip@8:
   LDX   #$01
.if_end@12:
   STX   __local_check__fail
   LDY   #$00
   LDA   __zpabi_check__v1_1
   AND   __zpabi_check__v3_1
   ASL
   TYA
   ROL
   EOR   #$01
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@10
.shift_loop@9:
   LSR
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   ORA   #$00
   BEQ   .if_end@13
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@13:
   LDA   __local_check__v0
   BEQ   .if_end@14
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@14:
   LDA   __local_check__v5
   BMI   .sx_neg@11
   TYA
   JMP   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__16
   LDA   __local_check__v5
   BMI   .sx_neg@13
   TYA
   JMP   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v2_0
   CLC
   SBC   __local_check__v5
   LDA   __zpabi_check__v2_1
   SBC   __local_check__2
   LDA   __zpabi_check__v2_2
   SBC   __local_check__1
   LDA   __zpabi_check__v2_3
   SBC   __local_check__0
   TYA
   ROL
   EOR   #$FE
   STA   __local_check__15
   LDX   #$FF
   LDA   #$01
   CLC
   ADC   __local_check__v5
   STA   __local_check__1
   TYA
   ADC   __local_check__16
   STA   __local_check__0
   SEC
   TYA
   SBC   __local_check__1
   STA   __local_check__7
   TYA
   SBC   __local_check__0
   STA   __local_check__6
   BMI   .sx_neg@15
   TYA
   JMP   .sx_done@16
.sx_neg@15:
   TXA
.sx_done@16:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   AND   #$3F
   STA   __local_check__0
   LDA   #$3F
   CMP   __local_check__0
   BNE   .if_end@15
   TXA
   CMP   __local_check__1
   BNE   .if_end@15
   CMP   __local_check__2
   BNE   .if_end@15
   CMP   __local_check__3
   BNE   .if_end@15
   CMP   __local_check__4
   BNE   .if_end@15
   CMP   __local_check__5
   BNE   .if_end@15
   CMP   __local_check__6
   BNE   .if_end@15
   LDA   __local_check__15
   CMP   __local_check__7
   BNE   .if_end@15
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@15:
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   BEQ   .if_end@16
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@16:
   LDA   __local_check__v0
   CMP   #$80
   BEQ   .cmp_true@20
   TYA
   JMP   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   STA   __local_check__2
   LDA   __zpabi_check__v1_0
   CMP   __local_check__v0
   LDA   __zpabi_check__v1_1
   SBC   #$00
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   TYA
   ROL
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_0
   BEQ   .cmp_end@23
   LDA   #$01
.cmp_end@23:
   AND   __local_check__1
   STA   HARGS
   LDA   __local_check__2
   CLC
   SBC   #$00
   TYA
   ROL
   JSR   umul8x8
   ORA   HARGS+1
   BEQ   .if_end@18
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@18:
   LDA   __local_check__v0
   BEQ   .if_end@19
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@19:
   TYA
   TAX
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   LDA   #$06
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDY   #$0C
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   LDA   #$06
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDY   #$0C
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
