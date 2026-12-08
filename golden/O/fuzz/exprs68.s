SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_ckd__v4_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_ckd__v4_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_ckd__v4_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_ckd__v4_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_ckd11__v1_0	EQU	$84
__zpabi_ckd__v1_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_ckd11__v1_1	EQU	$85
__zpabi_ckd__v1_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_ckd11__v1_2	EQU	$86
__zpabi_ckd__v1_2	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_ckd11__v1_3	EQU	$87
__zpabi_ckd__v1_3	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd11__v5_0	EQU	$88
__zpabi_ckd__v5_0	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd11__v5_1	EQU	$89
__zpabi_ckd__v5_1	EQU	$89
__zpabi_check__v4_0	EQU	$8A
__zpabi_ckd8__v3_0	EQU	$8A
__zpabi_ckd__v3_0	EQU	$8A
__zpabi_check__v4_1	EQU	$8B
__zpabi_ckd8__v3_1	EQU	$8B
__zpabi_ckd__v3_1	EQU	$8B
__zpabi_check__v4_2	EQU	$8C
__zpabi_ckd10__v0_0	EQU	$8C
__zpabi_ckd9__v0_0	EQU	$8C
__zpabi_ckd__v0_0	EQU	$8C
__zpabi_check__v4_3	EQU	$8D
__zpabi_ckd10__v0_1	EQU	$8D
__zpabi_ckd9__v0_1	EQU	$8D
__zpabi_ckd__v0_1	EQU	$8D
__zpabi_check__v5_0	EQU	$8E
__zpabi_ckd10__v0_2	EQU	$8E
__zpabi_ckd9__v0_2	EQU	$8E
__zpabi_ckd__v0_2	EQU	$8E
__zpabi_check__v5_1	EQU	$8F
__zpabi_ckd10__v0_3	EQU	$8F
__zpabi_ckd9__v0_3	EQU	$8F
__zpabi_ckd__v0_3	EQU	$8F
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_check__fail_1	EQU	$94
__local_ckd__fail_1	EQU	$94
__local_check__fail_0	EQU	$95
__local_ckd__fail_0	EQU	$95
__local_ckd__0	EQU	$96
__local_check__v2	EQU	$97
__local_check__1	EQU	$98
__local_ckd__v2	EQU	$98
__local_ckd10__0	EQU	$99
__local_ckd8__0	EQU	$99
__local_ckd9__v2	EQU	$99
__local_ckd10__v2	EQU	$9A
__local_ckd11__1	EQU	$9A
__local_ckd8__v2	EQU	$9A
__local_ckd9__0	EQU	$9A
__local_ckd8__1	EQU	$9B
__local_ckd9__1	EQU	$9B
__local_ckd9__2	EQU	$9C
__local_ckd9__3	EQU	$9D
__local_ckd9__4	EQU	$9E
__local_ckd9__5	EQU	$9F
__local_ckd9__6	EQU	$A0
__local_ckd9__7	EQU	$A1
__local_ckd9__8	EQU	$A2
__local_ckd9__9	EQU	$A3
__local_ckd9__r	EQU	$A4

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__v2,__local_check__1 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v0_2,__zpabi_ckd10__v0_3,__zpabi_ckd10__v2 locals=__local_ckd10__0,__local_ckd10__v2,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false param_regs=,,,,Y
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v2,__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1 locals=__local_ckd8__0,__local_ckd8__v2,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false param_regs=A,,
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3,__zpabi_ckd9__v2 locals=__local_ckd9__v2,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v0_2,__zpabi_ckd__v0_3 member=ckd10:__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v0_2,__zpabi_ckd10__v0_3 member=ckd9:__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v0_2,__zpabi_ckd9__v0_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1 member=ckd8:__zpabi_ckd8__v3_0,__zpabi_ckd8__v3_1 forward=ckd>ckd8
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

   STA   __local_ckd8__v2
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v3_0
   CLC
   ADC   __local_ckd8__v2
   STA   __local_ckd8__1
   LDA   __zpabi_ckd8__v3_1
   ADC   __local_ckd8__0
   BCS   .or_true@0
   BNE   .or_true@0
   LDA   __local_ckd8__1
   CMP   #$09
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

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__9
   TYA
   SEC
   SBC   #$0B
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$02
   STA   __local_ckd9__v2
   LDA   __zpabi_ckd9__v0_3
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd9__v0_0
   STA   HARGS
   LDA   __zpabi_ckd9__v0_1
   STA   HARGS+1
   LDA   __zpabi_ckd9__v0_2
   STA   HARGS+2
   LDA   __zpabi_ckd9__v0_3
   STA   HARGS+3
   LDA   __local_ckd9__v2
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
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
   STA   __local_ckd9__v2
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__6
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__4
   INY
   STA   (__local_ckd9__8),Y
   SEC
   LDA   __local_ckd9__5
   LDA   __local_ckd9__4
   SBC   #$80
   LDA   __local_ckd9__3
   SBC   #$FF
   LDA   __local_ckd9__2
   SBC   #$FF
   LDA   __local_ckd9__1
   SBC   #$FF
   LDA   __local_ckd9__v2
   SBC   #$FF
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__0
   LDA   #$FF
   CMP   __local_ckd9__7
   SBC   __local_ckd9__6
   LDA   #$FF
   SBC   __local_ckd9__5
   LDA   #$7F
   SBC   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   SBC   __local_ckd9__v2
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd9__0
   BNE   .or_true@2
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   ORA   __local_ckd9__r+2
   ORA   __local_ckd9__r+3
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v0_0
   CMP   #$12
   LDA   __zpabi_ckd10__v0_1
   SBC   #$00
   LDA   __zpabi_ckd10__v0_2
   SBC   #$00
   LDA   __zpabi_ckd10__v0_3
   SBC   #$00
   LDA   #$06
   ADC   #$00
   STA   __local_ckd10__0
   TYA
   SEC
   SBC   __local_ckd10__0
   STA   __local_ckd10__v2
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd10__v2
   CMP   #$03
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v5_0
   CMP   #$0C
   LDA   __zpabi_ckd11__v5_1
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0A
   SEC
   SBC   __zpabi_ckd11__v1_0
   STA   __local_ckd11__1
   LDA   #$00
   SBC   __zpabi_ckd11__v1_1
   LDA   #$00
   SBC   __zpabi_ckd11__v1_2
   LDA   #$00
   SBC   __zpabi_ckd11__v1_3
   JSR   ckd11@run0
   JSR   ckd11@run0
   BMI   .or_true@6
   LDA   __local_ckd11__1
   CMP   #$09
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
   LDA   #$00
   SBC   #$00
   RTS

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
   TYA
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
   LDY   __local_ckd__v2
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDY   __local_ckd__v2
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
   LDA   __local_ckd__fail_0
   RTS

check:
   SUBROUTINE

   TYA
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   TAX
   PHA
   STA   __local_check__fail_1
   TYA
   CLC
   ADC   __zpabi_check__v0_0
   STA   __local_check__1
   TXA
   ADC   __zpabi_check__v0_1
   STA   __local_check__v2
   PLA
   ADC   __zpabi_check__v0_2
   TAY
   LDA   __local_check__fail_1
   ADC   __zpabi_check__v0_3
   TAX
   LDA   __zpabi_check__v3_0
   CMP   #$01
   LDA   __zpabi_check__v3_1
   SBC   #$00
   JSR   ckd11@run0
   LDA   #$00
   ROL
   STA   __local_check__fail_1
   LDA   __local_check__1
   CMP   __local_check__fail_1
   LDA   __local_check__v2
   SBC   #$00
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   LDA   #$00
   ROL
   SEC
   SBC   #$FF
   STA   __local_check__fail_0
   LDA   #$00
   SBC   #$FF
   BNE   .jcmp_skip@11
   LDA   __local_check__fail_0
   CMP   #$02
   BNE   .jcmp_skip@11
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.jcmp_skip@11:
   LDA   #$04
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v3_0
   STA   __local_check__v2
   LDA   __zpabi_check__v3_1
   STA   __local_check__1
   LDX   __zpabi_check__v5_0
   BEQ   .shift_done@13
.shift_loop@12:
   LSR   __local_check__1
   ROR   __local_check__v2
   DEX
   BNE   .shift_loop@12
.shift_done@13:
   LDA   #$00
   CMP   __zpabi_check__v4_0
   LDA   #$01
   SBC   __zpabi_check__v4_1
   LDA   #$00
   SBC   __zpabi_check__v4_2
   LDA   #$00
   SBC   __zpabi_check__v4_3
   LDA   __local_check__v2
   ADC   #$00
   CMP   #$01
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@16:
   LDA   __zpabi_check__v1_3
   BNE   .jcmp_skip@14
   LDA   __zpabi_check__v1_2
   BNE   .jcmp_skip@14
   LDA   __zpabi_check__v1_1
   BNE   .jcmp_skip@14
   LDA   __zpabi_check__v1_0
   CMP   #$01
   BEQ   .if_end@17
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v3_1
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   __zpabi_check__v3_0
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   HARGS+3
   LDA   #$45
   STA   HARGS
   LDA   #$23
   STA   HARGS+1
   LDA   __zpabi_check__v3_0
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+4
   ORA   HARGS+5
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

   LDA   #$01
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDY   #$09
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v0_0
   STA   __zpabi_ckd__v0_1
   STA   __zpabi_ckd__v0_2
   STA   __zpabi_ckd__v0_3
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDY   #$09
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
