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
__zpabi_check__v2	EQU	$83
__zpabi_ckd__v2	EQU	$83
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd__v3_0	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd__v3_1	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd__v5_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd__v5_1	EQU	$87
__zpabi_check__v5_0	EQU	$88
__zpabi_ckd__v5_2	EQU	$88
__zpabi_check__v5_1	EQU	$89
__zpabi_ckd11__v4_0	EQU	$89
__zpabi_ckd__v4_0	EQU	$89
__zpabi_check__v5_2	EQU	$8A
__zpabi_ckd11__v4_1	EQU	$8A
__zpabi_ckd__v4_1	EQU	$8A
__local_main__2	EQU	$8D
__local_main__3	EQU	$8E
__local_check__fail_1	EQU	$8F
__local_ckd__fail_1	EQU	$8F
__local_check__fail_0	EQU	$90
__local_ckd__fail_0	EQU	$90
__local_check__0	EQU	$91
__local_ckd__0	EQU	$91
__local_check__1	EQU	$92
__local_check__2	EQU	$93
__local_ckd11__0	EQU	$93
__local_check__3	EQU	$94
__local_ckd10__0	EQU	$94
__local_ckd11__v3_1	EQU	$94
__local_ckd8__1	EQU	$94
__local_check__4	EQU	$95
__local_ckd10__1	EQU	$95
__local_ckd11__v3_0	EQU	$95
__local_ckd9__v3_0	EQU	$95
__local_check__5	EQU	$96
__local_ckd10__2	EQU	$96
__local_check__6	EQU	$97
__local_ckd10__3	EQU	$97
__local_ckd11__2	EQU	$97
__local_check__v1	EQU	$98
__local_ckd11__3	EQU	$98
__local_ckd11__r	EQU	$99
__local_ckd10__r	EQU	$9A
__local_ckd8__8	EQU	$9B
__local_ckd8__9	EQU	$9C
__local_ckd8__10	EQU	$9D
__local_ckd8__11	EQU	$9E
__local_ckd8__12	EQU	$9F
__local_ckd8__13	EQU	$A0
__local_ckd8__14	EQU	$A1
__local_ckd8__15	EQU	$A2
__local_ckd8__16	EQU	$A3
__local_ckd8__17	EQU	$A4
__local_ckd8__v3_1	EQU	$A5
__local_ckd8__v3_0	EQU	$A6
__local_ckd8__r	EQU	$A7

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v1 indirect=false in_cycle=false param_regs=,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v2 locals=__local_ckd10__v2,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1 locals=__local_ckd11__0,__local_ckd11__v3_1,__local_ckd11__v3_0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7 indirect=false in_cycle=false param_regs=A,X,,
; def ckd8 params=__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17,__local_ckd8__v3_1,__local_ckd8__v3_0,__local_ckd8__r,__local_ckd8__19,__local_ckd8__20,__local_ckd8__21 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1 locals=__local_ckd9__0,__local_ckd9__v3_1,__local_ckd9__v3_0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r,__local_ckd9__4 indirect=false in_cycle=false param_regs=A,X
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd11:__zpabi_ckd11__v4_0,__zpabi_ckd11__v4_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run1 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run3 section=.text local=true zero=false
; item ckd10@run2 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v3_0
   STX   __local_ckd8__v3_1
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__16
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__17
   LDA   #$EE
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   LDY   #$FF
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd8__v3_0
   STA   HARGS+8
   STX   HARGS+9
   LDA   #$00
   STA   HARGS+10
   INY
   JSR   ckd8@run1
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd8__15
   STA   HARGS
   LDA   HARGS+17
   STA   __local_ckd8__14
   STA   HARGS+1
   LDA   HARGS+18
   STA   __local_ckd8__13
   STA   HARGS+2
   LDA   HARGS+19
   STA   __local_ckd8__12
   STA   HARGS+3
   LDA   HARGS+20
   STA   __local_ckd8__11
   STA   HARGS+4
   LDA   HARGS+21
   STA   __local_ckd8__10
   STA   HARGS+5
   LDA   HARGS+22
   STA   __local_ckd8__9
   STA   HARGS+6
   LDA   HARGS+23
   STA   __local_ckd8__8
   STA   HARGS+7
   LDA   #$EE
   STA   HARGS+8
   LDA   #$FF
   STA   HARGS+9
   LDY   #$FF
   STY   HARGS+10
   JSR   ckd8@run1
   JSR   udivmod64
   LDA   HARGS+23
   BNE   .cmp_true@0
   LDA   HARGS+22
   BNE   .cmp_true@0
   LDA   HARGS+21
   BNE   .cmp_true@0
   LDA   HARGS+20
   BNE   .cmp_true@0
   LDA   HARGS+19
   BNE   .cmp_true@0
   LDA   HARGS+18
   BNE   .cmp_true@0
   LDA   HARGS+17
   CMP   __local_ckd8__v3_1
   BNE   .cmp_true@0
   LDA   HARGS+16
   CMP   __local_ckd8__v3_0
   BNE   .cmp_true@0
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   AND   #$01
   STA   __local_ckd8__1
   LDA   __local_ckd8__15
   LDY   #$00
   STA   (__local_ckd8__16),Y
   LDA   __local_ckd8__14
   INY
   STA   (__local_ckd8__16),Y
   LDA   __local_ckd8__13
   INY
   STA   (__local_ckd8__16),Y
   LDA   __local_ckd8__12
   INY
   STA   (__local_ckd8__16),Y
   LDA   __local_ckd8__15
   CLC
   SBC   #$FF
   LDA   __local_ckd8__14
   SBC   #$FF
   LDA   __local_ckd8__13
   SBC   #$FF
   LDA   __local_ckd8__12
   SBC   #$FF
   LDA   __local_ckd8__11
   SBC   #$00
   LDA   __local_ckd8__10
   SBC   #$00
   LDA   __local_ckd8__9
   SBC   #$00
   LDA   __local_ckd8__8
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   ORA   __local_ckd8__r+1
   ORA   __local_ckd8__r+2
   ORA   __local_ckd8__r+3
   BNE   .or_true@0
   TAX
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd8@run1:
   SUBROUTINE

   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v3_0
   CMP   #$0A
   TXA
   SBC   #$00
   LDA   #$02
   ADC   #$00
   CLC
   ADC   __local_ckd9__v3_0
   STA   __local_ckd9__v3_0
   TXA
   ADC   #$00
   BCS   .or_true@2
   BNE   .or_true@2
   LDA   __local_ckd9__v3_0
   CMP   #$02
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   SEC
   SBC   #$05
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   JSR   ckd10@run2
   CLC
   ADC   #$11
   SEC
   SBC   #$FF
   STA   __local_ckd10__3
   LDA   #$00
   SBC   #$FF
   STA   __local_ckd10__2
   JSR   ckd10@run3
   STA   __local_ckd10__1
   JSR   ckd10@run3
   STA   __local_ckd10__0
   LDA   #$00
   BVC   .ckd_novf@4
   LDA   #$01
.ckd_novf@4:
   TAY
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__0
   STA   __local_ckd10__r+3
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__3
   CMP   #$12
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run3:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd10@run2:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v3_0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   __zpabi_ckd11__v4_0
   CMP   #$01
   LDA   __zpabi_ckd11__v4_1
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   JSR   ckd10@run2
   CLC
   ADC   #$14
   JSR   ckd11@run0
   LDA   __local_ckd11__v3_0
   STA   HARGS+4
   STX   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd11__v3_0
   LDA   HARGS+10
   STA   __local_ckd11__v3_1
   LDA   HARGS+11
   STA   __local_ckd11__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__v3_0
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__v3_1
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__0
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__r
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   BNE   .or_true@6
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run0:
   SUBROUTINE

   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   RTS

ckd:
   SUBROUTINE

   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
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
   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __zpabi_ckd__v2
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd__v3_1
   LDA   __zpabi_ckd__v3_0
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

   STY   __local_check__v1
   LDA   __zpabi_check__v0_2
   BNE   .jcmp_skip@6
   LDA   __zpabi_check__v0_1
   BNE   .jcmp_skip@6
   LDA   __zpabi_check__v0_0
   CMP   #$01
   BNE   .jcmp_skip@6
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@6:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v0_0
   ASL
   LDA   __zpabi_check__v0_1
   ROL
   STA   __local_check__6
   LDA   __zpabi_check__v0_2
   ROL
   STA   __local_check__5
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   __zpabi_check__v2
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   AND   #$07
   STA   __local_check__3
   LDA   __zpabi_check__v2
   SEC
   SBC   #$02
   STA   __local_check__0
   LDA   __local_check__1
   SBC   #$00
   STA   __local_check__1
   BCS   .carry_inc@0
   DEC   __local_check__3
.carry_inc@0:
   LDA   __local_check__0
   STA   __local_check__2
   LDA   __local_check__3
   AND   #$07
   STA   __local_check__0
   LDA   __local_check__6
   CLC
   ADC   __local_check__2
   STA   __local_check__2
   LDA   __local_check__5
   ADC   __local_check__1
   STA   __local_check__1
   LDA   __local_check__4
   ADC   __local_check__0
   AND   #$07
   STA   __local_check__0
   SEC
   LDA   #$00
   SBC   __local_check__2
   STA   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   AND   #$07
   BNE   .jcmp_skip@11
   LDA   __local_check__1
   BNE   .jcmp_skip@11
   LDA   __local_check__2
   CMP   #$82
   BEQ   .if_end@13
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   LDY   #$00
   STY   HARGS+4
   STY   HARGS+5
   STA   HARGS+6
   LDA   #$80
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   #$45
   JSR   ckd11@run0
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   STY   HARGS+7
   JSR   udivmod32
   LDA   #$80
   CLC
   ADC   __zpabi_check__v5_0
   STA   __local_check__3
   LDA   #$00
   ADC   __zpabi_check__v5_1
   STA   __local_check__2
   LDA   #$00
   ADC   __zpabi_check__v5_2
   STA   __local_check__5
   LDA   #$00
   ADC   #$00
   STA   __local_check__4
   LDA   __local_check__v1
   BEQ   .and_false@18
   LDA   #$01
.and_false@18:
.and_end@19:
   EOR   __local_check__3
   STA   __local_check__3
   LDA   #$00
   CMP   __local_check__4
   BNE   .if_end@20
   CMP   __local_check__5
   BNE   .if_end@20
   CMP   __local_check__2
   BNE   .if_end@20
   LDA   HARGS+12
   CMP   __local_check__3
   BNE   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   #$01
   CMP   __zpabi_check__v2
   BEQ   .and_false@21
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_2
   BEQ   .and_false@21
   LDA   #$01
   BNE   .and_end@22
.and_false@21:
   LDA   #$00
.and_end@22:
   STA   __local_check__1
   LDA   #$FF
   CMP   __local_check__1
   JSR   ckd10@run3
   JSR   ckd10@run3
   JSR   ckd10@run3
   JSR   ckd10@run3
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   JSR   ckd10@run2
   CMP   #$01
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@23:
   LDA   __zpabi_check__v5_2
   CMP   #$01
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_1
   CMP   #$96
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_0
   CMP   #$09
   BEQ   .if_end@24
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   __zpabi_check__v4_1
   CMP   #$FF
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v4_0
   CMP   #$FF
   BEQ   .if_end@25
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   LDA   #$80
   STA   __zpabi_check__v2
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   LDA   #$09
   STA   __zpabi_check__v5_0
   LDA   #$96
   STA   __zpabi_check__v5_1
   LDA   #$01
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v5_2
   LDY   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   LDA   #$80
   STA   __zpabi_ckd__v2
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   LDA   #$09
   STA   __zpabi_ckd__v5_0
   LDA   #$96
   STA   __zpabi_ckd__v5_1
   LDA   #$01
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v5_2
   LDY   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
