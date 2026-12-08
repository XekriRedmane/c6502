SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v3_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v3_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v3_2	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd__v3_3	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_ckd11__v2_0	EQU	$84
__zpabi_ckd__v2_0	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_ckd11__v2_1	EQU	$85
__zpabi_ckd__v2_1	EQU	$85
__zpabi_check__v2_2	EQU	$86
__zpabi_ckd11__v2_2	EQU	$86
__zpabi_ckd__v2_2	EQU	$86
__zpabi_check__v2_3	EQU	$87
__zpabi_ckd11__v2_3	EQU	$87
__zpabi_ckd__v2_3	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_ckd11__v1_0	EQU	$88
__zpabi_ckd8__v1_0	EQU	$88
__zpabi_ckd__v1_0	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_ckd11__v1_1	EQU	$89
__zpabi_ckd8__v1_1	EQU	$89
__zpabi_ckd__v1_1	EQU	$89
__zpabi_check__v3_2	EQU	$8A
__zpabi_ckd11__v1_2	EQU	$8A
__zpabi_ckd8__v1_2	EQU	$8A
__zpabi_ckd__v1_2	EQU	$8A
__zpabi_check__v3_3	EQU	$8B
__zpabi_ckd11__v1_3	EQU	$8B
__zpabi_ckd8__v1_3	EQU	$8B
__zpabi_ckd__v1_3	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_ckd8__v5_0	EQU	$8C
__zpabi_ckd9__v5_0	EQU	$8C
__zpabi_ckd__v5_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__zpabi_ckd8__v5_1	EQU	$8D
__zpabi_ckd9__v5_1	EQU	$8D
__zpabi_ckd__v5_1	EQU	$8D
__zpabi_check__v5_2	EQU	$8E
__zpabi_ckd8__v5_2	EQU	$8E
__zpabi_ckd9__v5_2	EQU	$8E
__zpabi_ckd__v5_2	EQU	$8E
__zpabi_check__v5_3	EQU	$8F
__zpabi_ckd8__v5_3	EQU	$8F
__zpabi_ckd9__v5_3	EQU	$8F
__zpabi_ckd__v5_3	EQU	$8F
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_check__fail_1	EQU	$94
__local_ckd__fail_1	EQU	$94
__local_check__fail_0	EQU	$95
__local_ckd__fail_0	EQU	$95
__local_check__0	EQU	$96
__local_ckd__0	EQU	$96
__local_check__1	EQU	$97
__local_check__2	EQU	$98
__local_ckd__v4	EQU	$98
__local_check__3	EQU	$99
__local_ckd11__0	EQU	$99
__local_ckd8__0	EQU	$99
__local_check__4	EQU	$9A
__local_ckd11__1	EQU	$9A
__local_ckd9__1	EQU	$9A
__local_check__5	EQU	$9B
__local_ckd11__2	EQU	$9B
__local_check__6	EQU	$9C
__local_ckd11__3	EQU	$9C
__local_check__7	EQU	$9D
__local_ckd11__4	EQU	$9D
__local_ckd8__4	EQU	$9D
__local_check__v4	EQU	$9E
__local_ckd11__5	EQU	$9E
__local_ckd8__5	EQU	$9E
__local_check__v0	EQU	$9F
__local_ckd11__6	EQU	$9F
__local_ckd8__6	EQU	$9F
__local_ckd11__7	EQU	$A0
__local_ckd8__7	EQU	$A0
__local_ckd11__8	EQU	$A1
__local_ckd11__9	EQU	$A2
__local_ckd11__10	EQU	$A3
__local_ckd8__r	EQU	$A3
__local_ckd11__r	EQU	$A4

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v4,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,,Y,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v4 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v4 locals=__local_ckd10__v4,__local_ckd10__0,__local_ckd10__1,__local_ckd10__r indirect=false in_cycle=false param_regs=A
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3,__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__r,__local_ckd11__12 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd11:__zpabi_ckd11__v2_0,__zpabi_ckd11__v2_1,__zpabi_ckd11__v2_2,__zpabi_ckd11__v2_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1,__zpabi_ckd8__v5_2,__zpabi_ckd8__v5_3 member=ckd9:__zpabi_ckd9__v5_0,__zpabi_ckd9__v5_1,__zpabi_ckd9__v5_2,__zpabi_ckd9__v5_3 live=ckd:ckd8 forward=ckd>ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   __zpabi_ckd8__v5_0
   CMP   #$13
   LDA   __zpabi_ckd8__v5_1
   SBC   #$00
   LDA   __zpabi_ckd8__v5_2
   SBC   #$00
   LDA   __zpabi_ckd8__v5_3
   SBC   #$00
   LDA   #$09
   ADC   #$00
   STA   __local_ckd8__0
   LDA   __zpabi_ckd8__v1_1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__7
   STA   __local_ckd8__6
   LDA   __zpabi_ckd8__v1_0
   CLC
   ADC   __local_ckd8__0
   STA   __local_ckd8__5
   LDA   __zpabi_ckd8__v1_1
   ADC   #$00
   STA   __local_ckd8__4
   BCC   .carry_inc@0
   INC   __local_ckd8__7
   BNE   .carry_inc@0
   INC   __local_ckd8__6
.carry_inc@0:
   LDA   __local_ckd8__6
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   LDX   __local_ckd8__4
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__7
   STX   __local_ckd8__r+2
   LDX   __local_ckd8__6
   STX   __local_ckd8__r+3
   STA   __local_ckd8__r+7
   LDA   __local_ckd8__6
   BMI   .or_true@0
   LDA   __local_ckd8__r+7
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__5
   CMP   #$18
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

   LDA   #$FF
   CLC
   ADC   __zpabi_ckd9__v5_0
   STA   __local_ckd9__1
   LDA   #$FF
   ADC   __zpabi_ckd9__v5_1
   CMP   #$3B
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$0E
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   SEC
   SBC   #$40
   CMP   #$40
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__9
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__10
   LDA   __zpabi_ckd11__v1_3
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   __zpabi_ckd11__v2_0
   STA   HARGS
   LDA   __zpabi_ckd11__v2_1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v1_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v1_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v1_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v1_3
   STA   HARGS+11
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__8
   LDA   HARGS+17
   STA   __local_ckd11__7
   LDA   HARGS+18
   STA   __local_ckd11__6
   LDA   HARGS+19
   STA   __local_ckd11__5
   LDA   HARGS+20
   STA   __local_ckd11__4
   LDA   HARGS+21
   STA   __local_ckd11__3
   LDA   HARGS+22
   STA   __local_ckd11__2
   LDA   HARGS+23
   STA   __local_ckd11__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__9),Y
   LDA   __local_ckd11__7
   INY
   STA   (__local_ckd11__9),Y
   CMP   #$80
   LDA   __local_ckd11__6
   SBC   #$FF
   LDA   __local_ckd11__5
   SBC   #$FF
   LDA   __local_ckd11__4
   SBC   #$FF
   LDA   __local_ckd11__3
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__0
   SBC   #$FF
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__8
   LDA   #$7F
   SBC   __local_ckd11__7
   LDA   #$00
   SBC   __local_ckd11__6
   LDA   #$00
   SBC   __local_ckd11__5
   LDA   #$00
   SBC   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$0E
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v4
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
   LDA   __local_ckd__v4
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

   STA   __local_check__v0
   STY   __local_check__v4
   ORA   #$00
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__3
   TYA
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_check__7
   STA   __local_check__6
   STA   __local_check__5
   LDA   __zpabi_check__v3_3
   CMP   __local_check__5
   BNE   .thread@0
   LDA   __zpabi_check__v3_2
   CMP   __local_check__6
   BNE   .thread@0
   LDA   __zpabi_check__v3_1
   CMP   __local_check__7
   BNE   .thread@0
   LDA   __zpabi_check__v3_0
   CMP   __local_check__v4
   BEQ   .cmp_true@12
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   TAX
   LDA   __local_check__v0
   CPX   #$00
   BEQ   .shift_done@16
.shift_loop@15:
   ASL
   DEX
   BNE   .shift_loop@15
.shift_done@16:
   CMP   #$01
   BNE   .check@ssa_block@2
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@13
.check@ssa_block@2:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@13:
   STA   __local_check__fail_1
   LDA   __local_check__v0
   CMP   #$01
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@14:
   LDA   __zpabi_check__v5_0
   CLC
   SBC   #$01
   LDA   __zpabi_check__v5_1
   SBC   #$00
   LDA   __zpabi_check__v5_2
   SBC   #$00
   LDA   __zpabi_check__v5_3
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v5_3
   CMP   #$D3
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v5_2
   CMP   #$39
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v5_1
   CMP   #$3B
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v5_0
   CMP   #$0F
   BEQ   .if_end@18
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v0
   ASL
   STA   __local_check__0
   LDA   __local_check__3
   ROL
   ASL   __local_check__0
   ROL
   ASL   __local_check__0
   ROL
   TAY
   LDA   __local_check__0
   SEC
   SBC   __local_check__v0
   STA   __local_check__2
   TYA
   SBC   __local_check__3
   STA   __local_check__1
   LDA   __zpabi_check__v3_3
   CMP   __zpabi_check__v2_3
   BNE   .cmp_true@18
   LDA   __zpabi_check__v3_2
   CMP   __zpabi_check__v2_2
   BNE   .cmp_true@18
   LDA   __zpabi_check__v3_1
   CMP   __zpabi_check__v2_1
   BNE   .cmp_true@18
   LDA   __zpabi_check__v3_0
   CMP   __zpabi_check__v2_0
   BNE   .cmp_true@18
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   CMP   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   check@run0
   STA   __local_check__4
   LDA   __local_check__v0
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__v0
   STA   HARGS
   LDA   __zpabi_check__v1_0
   STA   HARGS+4
   LDA   __zpabi_check__v1_1
   STA   HARGS+5
   LDA   __zpabi_check__v1_2
   STA   HARGS+6
   LDA   __zpabi_check__v1_3
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   EOR   #$FF
   STA   __local_check__3
   LDA   HARGS+9
   EOR   #$FF
   STA   __local_check__2
   LDA   HARGS+10
   EOR   #$FF
   STA   __local_check__1
   LDA   HARGS+11
   EOR   #$FF
   STA   __local_check__0
   LDA   __local_check__4
   CMP   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   BVC   .jcmp_novf@24
   EOR   #$80
.jcmp_novf@24:
   BPL   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v3_0
   SEC
   SBC   __local_check__v4
   STA   __local_check__3
   LDA   __zpabi_check__v3_1
   SBC   __local_check__7
   STA   __local_check__2
   LDA   __zpabi_check__v3_2
   SBC   __local_check__6
   STA   __local_check__1
   LDA   __zpabi_check__v3_3
   SBC   __local_check__5
   STA   __local_check__0
   LDA   #$96
   CMP   __local_check__3
   LDA   #$E9
   SBC   __local_check__2
   LDA   #$FF
   SBC   __local_check__1
   LDA   #$FF
   SBC   __local_check__0
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   JSR   check@run0
   STA   __local_check__1
   LDA   __local_check__v0
   SEC
   SBC   #$FF
   BVC   .cmp_novf@26
   EOR   #$80
.cmp_novf@26:
   JSR   check@run0
   CLC
   ADC   __local_check__1
   CMP   #$02
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

main:
   SUBROUTINE

   LDA   #$0E
   STA   __zpabi_check__v1_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   LDA   #$01
   STA   __zpabi_check__v2_0
   LDA   #$F9
   STA   __zpabi_check__v3_0
   LDA   #$AA
   STA   __zpabi_check__v3_1
   LDA   #$7B
   STA   __zpabi_check__v3_2
   LDA   #$F2
   STA   __zpabi_check__v3_3
   LDA   #$0F
   STA   __zpabi_check__v5_0
   LDA   #$3B
   STA   __zpabi_check__v5_1
   LDA   #$39
   STA   __zpabi_check__v5_2
   LDA   #$D3
   STA   __zpabi_check__v5_3
   LDY   #$80
   LDA   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$0E
   STA   __zpabi_ckd__v1_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v2_1
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v2_3
   LDA   #$01
   STA   __zpabi_ckd__v2_0
   LDA   #$F9
   STA   __zpabi_ckd__v3_0
   LDA   #$AA
   STA   __zpabi_ckd__v3_1
   LDA   #$7B
   STA   __zpabi_ckd__v3_2
   LDA   #$F2
   STA   __zpabi_ckd__v3_3
   LDA   #$0F
   STA   __zpabi_ckd__v5_0
   LDA   #$3B
   STA   __zpabi_ckd__v5_1
   LDA   #$39
   STA   __zpabi_ckd__v5_2
   LDA   #$D3
   STA   __zpabi_ckd__v5_3
   LDY   #$80
   LDA   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
