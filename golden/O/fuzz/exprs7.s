SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v4_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v4_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v5	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_ckd11__v3_0	EQU	$83
__zpabi_ckd__v3_0	EQU	$83
__zpabi_check__v3_0	EQU	$84
__zpabi_ckd11__v3_1	EQU	$84
__zpabi_ckd__v3_1	EQU	$84
__zpabi_check__v3_1	EQU	$85
__zpabi_ckd11__v3_2	EQU	$85
__zpabi_ckd__v3_2	EQU	$85
__zpabi_check__v3_2	EQU	$86
__zpabi_ckd11__v3_3	EQU	$86
__zpabi_ckd__v3_3	EQU	$86
__zpabi_check__v3_3	EQU	$87
__zpabi_ckd11__v1_0	EQU	$87
__zpabi_ckd9__v1_0	EQU	$87
__zpabi_ckd__v1_0	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_ckd11__v1_1	EQU	$88
__zpabi_ckd9__v1_1	EQU	$88
__zpabi_ckd__v1_1	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_ckd11__v1_2	EQU	$89
__zpabi_ckd9__v1_2	EQU	$89
__zpabi_ckd__v1_2	EQU	$89
__zpabi_check__v5	EQU	$8A
__zpabi_ckd11__v1_3	EQU	$8A
__zpabi_ckd9__v1_3	EQU	$8A
__zpabi_ckd__v1_3	EQU	$8A
__local_main__2	EQU	$8D
__local_main__3	EQU	$8E
__local_check__fail_1	EQU	$8F
__local_ckd__fail_1	EQU	$8F
__local_check__fail_0	EQU	$90
__local_ckd__fail_0	EQU	$90
__local_check__0	EQU	$91
__local_ckd__v0_1	EQU	$91
__local_check__1	EQU	$92
__local_ckd__v0_0	EQU	$92
__local_check__2	EQU	$93
__local_check__3	EQU	$94
__local_check__4	EQU	$95
__local_ckd11__0	EQU	$95
__local_ckd8__0	EQU	$95
__local_ckd9__v0_1	EQU	$95
__local_check__5	EQU	$96
__local_ckd10__0	EQU	$96
__local_ckd11__1	EQU	$96
__local_ckd8__1	EQU	$96
__local_ckd9__v0_0	EQU	$96
__local_check__6	EQU	$97
__local_ckd11__2	EQU	$97
__local_ckd8__2	EQU	$97
__local_ckd9__0	EQU	$97
__local_ckd11__3	EQU	$98
__local_ckd8__3	EQU	$98
__local_ckd9__1	EQU	$98
__local_check__v2	EQU	$99
__local_ckd11__4	EQU	$99
__local_ckd8__4	EQU	$99
__local_ckd9__2	EQU	$99
__local_check__v0_1	EQU	$9A
__local_ckd11__5	EQU	$9A
__local_ckd8__5	EQU	$9A
__local_ckd9__3	EQU	$9A
__local_check__v0_0	EQU	$9B
__local_ckd11__6	EQU	$9B
__local_ckd8__v0_1	EQU	$9B
__local_ckd9__4	EQU	$9B
__local_ckd11__7	EQU	$9C
__local_ckd8__v0_0	EQU	$9C
__local_ckd11__8	EQU	$9D
__local_ckd8__6	EQU	$9D
__local_ckd9__6	EQU	$9D
__local_ckd11__9	EQU	$9E
__local_ckd8__7	EQU	$9E
__local_ckd9__7	EQU	$9E
__local_ckd11__10	EQU	$9F
__local_ckd8__8	EQU	$9F
__local_ckd9__r	EQU	$9F
__local_ckd11__11	EQU	$A0
__local_ckd8__9	EQU	$A0
__local_ckd11__12	EQU	$A1
__local_ckd8__10	EQU	$A1
__local_ckd8__11	EQU	$A2
__local_ckd11__r	EQU	$A4
__local_ckd8__r	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__v2,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,,, changes=__zpabi_check__v1_0
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v0_1,__local_ckd__v0_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,Y,,,,,,,
; def ckd10 params=__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1 locals=__local_ckd10__v4,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r,__local_ckd10__4 indirect=false in_cycle=false param_regs=A,X
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3,__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__r,__local_ckd11__16 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__v0_1,__local_ckd8__v0_0,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__r,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17 indirect=false in_cycle=false param_regs=A,X
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3 locals=__local_ckd9__v0_1,__local_ckd9__v0_0,__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__r,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15 indirect=false in_cycle=false param_regs=A,X,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 member=ckd9:__zpabi_ckd9__v1_0,__zpabi_ckd9__v1_1,__zpabi_ckd9__v1_2,__zpabi_ckd9__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v0_0
   TXA
   JSR   ckd8@run0
   STA   __local_ckd8__11
   TXA
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   PHA
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __local_ckd8__v0_0
   CLC
   ADC   #$92
   STA   __local_ckd8__10
   TXA
   ADC   #$25
   STA   __local_ckd8__9
   TYA
   ADC   #$48
   STA   __local_ckd8__8
   PLA
   ADC   #$5D
   STA   __local_ckd8__7
   LDA   __local_ckd8__3
   ADC   #$10
   STA   __local_ckd8__6
   LDA   __local_ckd8__2
   ADC   #$13
   STA   __local_ckd8__v0_0
   LDA   __local_ckd8__1
   ADC   #$8C
   STA   __local_ckd8__v0_1
   LDA   __local_ckd8__0
   ADC   #$E6
   STA   __local_ckd8__5
   LDA   #$00
   ROL
   LDX   __local_ckd8__10
   STX   __local_ckd8__r
   LDX   __local_ckd8__9
   STX   __local_ckd8__r+1
   LDX   __local_ckd8__8
   STX   __local_ckd8__r+2
   LDX   __local_ckd8__7
   STX   __local_ckd8__r+3
   SEC
   SBC   __local_ckd8__11
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__4
   TYA
   SEC
   SBC   #$01
   STA   __local_ckd8__3
   BCS   .carry_inc@0
   DEC   __local_ckd8__4
.carry_inc@0:
   LDA   #$FF
   CMP   __local_ckd8__10
   SBC   __local_ckd8__9
   LDA   #$FF
   SBC   __local_ckd8__8
   LDA   #$7F
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__v0_0
   LDA   #$00
   SBC   __local_ckd8__v0_1
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   ORA   __local_ckd8__3
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   STA   __local_ckd8__2
   SEC
   LDA   __local_ckd8__8
   LDA   __local_ckd8__7
   SBC   #$80
   LDA   __local_ckd8__6
   SBC   #$FF
   LDA   __local_ckd8__v0_0
   SBC   #$FF
   LDA   __local_ckd8__v0_1
   SBC   #$FF
   LDA   __local_ckd8__5
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd8@run0
   EOR   #$01
   STA   __local_ckd8__1
   LDA   __local_ckd8__5
   JSR   ckd8@run0
   AND   __local_ckd8__1
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd8__3
   CMP   #$FF
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   AND   __local_ckd8__1
   ORA   __local_ckd8__2
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$5D
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$48
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$25
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$91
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

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v0_0
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__6
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__7
   TXA
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd9__v0_0
   STA   HARGS
   STX   HARGS+1
   LDA   __zpabi_ckd9__v1_0
   STA   HARGS+8
   LDA   __zpabi_ckd9__v1_1
   STA   HARGS+9
   LDA   __zpabi_ckd9__v1_2
   STA   HARGS+10
   LDA   __zpabi_ckd9__v1_3
   STA   HARGS+11
   LDA   #$00
   STA   HARGS+12
   LDY   #$00
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+17
   STA   __local_ckd9__4
   LDA   HARGS+18
   STA   __local_ckd9__3
   LDA   HARGS+19
   STA   __local_ckd9__2
   LDA   HARGS+20
   STA   __local_ckd9__1
   LDA   HARGS+21
   STA   __local_ckd9__0
   LDA   HARGS+22
   STA   __local_ckd9__v0_0
   LDA   HARGS+23
   STA   __local_ckd9__v0_1
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__4
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__3
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__2
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__v0_0
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__v0_1
   INY
   STA   (__local_ckd9__6),Y
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$FF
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

   CLC
   ADC   #$01
   STA   __local_ckd10__0
   LDA   #$00
   ADC   #$00
   BNE   .or_true@4
   LDA   __local_ckd10__0
   CMP   #$02
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v3_3
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_ckd11__12
   STA   __local_ckd11__11
   STA   __local_ckd11__10
   STA   __local_ckd11__9
   LDA   __zpabi_ckd11__v1_0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_ckd11__6
   STA   __local_ckd11__5
   STA   __local_ckd11__4
   STA   __local_ckd11__3
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   __zpabi_ckd11__v3_0
   CLC
   ADC   __zpabi_ckd11__v1_0
   STA   __local_ckd11__8
   LDA   __zpabi_ckd11__v3_1
   ADC   __local_ckd11__6
   STA   __local_ckd11__7
   LDA   __zpabi_ckd11__v3_2
   ADC   __local_ckd11__5
   STA   __local_ckd11__6
   LDA   __zpabi_ckd11__v3_3
   ADC   __local_ckd11__4
   STA   __local_ckd11__5
   LDA   __local_ckd11__12
   ADC   __local_ckd11__3
   STA   __local_ckd11__4
   LDA   __local_ckd11__11
   ADC   __local_ckd11__2
   STA   __local_ckd11__3
   LDA   __local_ckd11__10
   ADC   __local_ckd11__1
   STA   __local_ckd11__2
   LDA   __local_ckd11__9
   ADC   __local_ckd11__0
   STA   __local_ckd11__0
   LDA   __local_ckd11__8
   STA   __local_ckd11__r
   LDA   __local_ckd11__7
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__0
   JSR   ckd8@run0
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__8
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
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   JSR   ckd8@run0
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$75
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$CD
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0_0
   STX   __local_ckd__v0_1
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
   JSR   ckd9
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __zpabi_ckd__v4_1
   LDA   __zpabi_ckd__v4_0
   JSR   ckd10
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__v0_1
   ORA   __local_ckd__v0_1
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
   STY   __local_check__v2
   ORA   __local_check__v0_1
   BEQ   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_1
   BNE   .jcmp_skip@17
   LDA   __zpabi_check__v1_0
   CMP   #$01
   BEQ   .vthread@1
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_1
   BMI   .sx_neg@18
.vthread@1:
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   TAY
   LDA   __zpabi_check__v1_1
   ORA   #$80
   STA   __local_check__6
   TYA
   STA   __local_check__5
   STA   __local_check__4
   TXA
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$7F
   STA   HARGS
   LDA   #$00
   JSR   check@run1
   LDA   __local_check__v0_0
   STA   HARGS+4
   STX   HARGS+5
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .and_false@14
   LDA   #$01
.and_false@14:
.and_end@15:
   STA   __local_check__1
   LDA   __zpabi_check__v1_0
   CMP   __local_check__1
   LDA   __local_check__6
   SBC   #$00
   LDA   __local_check__5
   SBC   #$00
   LDA   __local_check__4
   SBC   #$00
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   JSR   ckd8@run0
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v3_3
   CMP   #$36
   BNE   .jcmp_skip@23
   LDA   __zpabi_check__v3_2
   CMP   #$F6
   BNE   .jcmp_skip@23
   LDA   __zpabi_check__v3_1
   CMP   #$75
   BNE   .jcmp_skip@23
   LDA   __zpabi_check__v3_0
   CMP   #$CC
   BEQ   .if_end@17
.jcmp_skip@23:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v2
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__1
   LDA   __local_check__v0_0
   STA   HARGS
   LDA   __local_check__v0_1
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .thread@1
   LDA   HARGS+4
   CMP   #$FF
   BEQ   .cmp_true@26
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   TAX
   LDA   __local_check__v2
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@30
.shift_loop@29:
   LDA   __local_check__1
   ASL
   ROR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@29
.shift_done@30:
   LDA   __local_check__1
   BNE   .jcmp_skip@31
   LDA   __local_check__0
   CMP   #$5D
   BEQ   .if_end@18
.jcmp_skip@31:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$07
   CMP   __zpabi_check__v1_0
   LDA   #$00
   SBC   __zpabi_check__v1_1
   LDA   #$00
   SBC   __zpabi_check__v1_2
   LDA   #$00
   SBC   __zpabi_check__v1_3
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   __local_check__v2
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_check__v3_0
   STA   HARGS
   LDA   __zpabi_check__v3_1
   STA   HARGS+1
   LDA   __zpabi_check__v3_2
   STA   HARGS+2
   LDA   __zpabi_check__v3_3
   STA   HARGS+3
   LDA   __local_check__v2
   STA   HARGS+4
   JSR   sdivmod32
   LDA   __local_check__4
   CMP   HARGS+12
   LDA   #$00
   SBC   HARGS+13
   LDA   #$00
   SBC   HARGS+14
   LDA   #$00
   SBC   HARGS+15
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   JSR   ckd8@run0
   EOR   #$01
   STA   HARGS
   LDA   #$01
   EOR   __zpabi_check__v1_0
   TAY
   LDA   #$00
   EOR   __zpabi_check__v1_1
   TAX
   LDA   #$00
   EOR   __zpabi_check__v1_2
   PHA
   LDA   #$00
   EOR   __zpabi_check__v1_3
   STA   __local_check__0
   TYA
   CLC
   ADC   #$7F
   STA   HARGS+4
   TXA
   ADC   #$00
   STA   HARGS+5
   PLA
   ADC   #$00
   STA   HARGS+6
   LDA   __local_check__0
   ADC   #$00
   STA   HARGS+7
   LDA   #$00
   JSR   check@run1
   JSR   udivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v5
   BNE   .or_true@20
   STA   __local_check__3
   STA   __local_check__2
   BEQ   .sx_done@36
.or_true@20:
   LDA   #$01
   STA   __local_check__3
   LDA   #$00
   STA   __local_check__2
   LDA   __zpabi_check__v5
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   JSR   check@run1
   LDA   __zpabi_check__v5
   STA   HARGS
   LDA   __zpabi_check__v1_0
   STA   HARGS+4
   LDA   __zpabi_check__v1_1
   STA   HARGS+5
   LDA   __zpabi_check__v1_2
   STA   HARGS+6
   LDA   __zpabi_check__v1_3
   STA   HARGS+7
   JSR   mul32
   LDA   __local_check__3
   ORA   HARGS+8
   STA   __local_check__3
   LDA   __local_check__2
   ORA   HARGS+9
   STA   __local_check__4
   LDA   __zpabi_check__v4_0
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __local_check__3
   CLC
   ADC   __zpabi_check__v4_0
   STA   __local_check__3
   LDA   __local_check__4
   ADC   __local_check__2
   STA   __local_check__2
   LDA   HARGS+10
   ADC   __local_check__1
   STA   __local_check__1
   LDA   HARGS+11
   ADC   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@39
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@39
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@39
   LDA   __local_check__3
   CMP   #$8E
   BEQ   .if_end@22
.jcmp_skip@39:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   __zpabi_check__v3_3
   CMP   #$36
   BNE   .jcmp_skip@40
   LDA   __zpabi_check__v3_2
   CMP   #$F6
   BNE   .jcmp_skip@40
   LDA   __zpabi_check__v3_1
   CMP   #$75
   BNE   .jcmp_skip@40
   LDA   __zpabi_check__v3_0
   CMP   #$CC
   BEQ   .if_end@23
.jcmp_skip@40:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v4_1
   LDA   #$CC
   STA   __zpabi_check__v3_0
   LDA   #$75
   STA   __zpabi_check__v3_1
   LDA   #$F6
   STA   __zpabi_check__v3_2
   LDA   #$36
   STA   __zpabi_check__v3_3
   LDA   #$8D
   STA   __zpabi_check__v5
   LDX   #$FF
   LDY   #$5D
   TXA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$01
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v4_0
   LDA   #$00
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v4_1
   LDA   #$CC
   STA   __zpabi_ckd__v3_0
   LDA   #$75
   STA   __zpabi_ckd__v3_1
   LDA   #$F6
   STA   __zpabi_ckd__v3_2
   LDA   #$36
   STA   __zpabi_ckd__v3_3
   LDA   #$8D
   STA   __zpabi_ckd__v5
   LDX   #$FF
   LDY   #$5D
   TXA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
