SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_ckd11__v5_0	EQU	$82
__zpabi_ckd__v5_0	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_ckd11__v5_1	EQU	$83
__zpabi_ckd__v5_1	EQU	$83
__zpabi_check__v3_2	EQU	$84
__zpabi_ckd11__v5_2	EQU	$84
__zpabi_ckd__v5_2	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_ckd11__v5_3	EQU	$85
__zpabi_ckd__v5_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_ckd10__v4_0	EQU	$86
__zpabi_ckd8__v4_0	EQU	$86
__zpabi_ckd__v4_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd10__v4_1	EQU	$87
__zpabi_ckd8__v4_1	EQU	$87
__zpabi_ckd__v4_1	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd10__v4_2	EQU	$88
__zpabi_ckd8__v4_2	EQU	$88
__zpabi_ckd__v4_2	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd10__v4_3	EQU	$89
__zpabi_ckd8__v4_3	EQU	$89
__zpabi_ckd__v4_3	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_ckd11__v3_0	EQU	$8A
__zpabi_ckd9__v3_0	EQU	$8A
__zpabi_ckd__v3_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_ckd11__v3_1	EQU	$8B
__zpabi_ckd9__v3_1	EQU	$8B
__zpabi_ckd__v3_1	EQU	$8B
__zpabi_check__v5_2	EQU	$8C
__zpabi_ckd11__v3_2	EQU	$8C
__zpabi_ckd9__v3_2	EQU	$8C
__zpabi_ckd__v3_2	EQU	$8C
__zpabi_check__v5_3	EQU	$8D
__zpabi_ckd11__v3_3	EQU	$8D
__zpabi_ckd9__v3_3	EQU	$8D
__zpabi_ckd__v3_3	EQU	$8D
__local_main__2	EQU	$90
__local_main__3	EQU	$91
__local_check__fail_1	EQU	$92
__local_ckd__fail_1	EQU	$92
__local_check__fail_0	EQU	$93
__local_ckd__fail_0	EQU	$93
__local_check__0	EQU	$94
__local_ckd__0	EQU	$94
__local_check__v0_1	EQU	$96
__local_ckd__v0_1	EQU	$96
__local_check__v0_0	EQU	$97
__local_ckd__v0_0	EQU	$97
__local_ckd10__0	EQU	$98
__local_ckd11__0	EQU	$98
__local_ckd8__0	EQU	$98
__local_ckd10__1	EQU	$99
__local_ckd11__1	EQU	$99
__local_ckd8__1	EQU	$99
__local_ckd9__1	EQU	$99
__local_ckd10__2	EQU	$9A
__local_ckd11__2	EQU	$9A
__local_ckd8__2	EQU	$9A
__local_ckd9__2	EQU	$9A
__local_ckd10__3	EQU	$9B
__local_ckd11__3	EQU	$9B
__local_ckd8__3	EQU	$9B
__local_ckd9__3	EQU	$9B
__local_ckd10__4	EQU	$9C
__local_ckd11__4	EQU	$9C
__local_ckd8__v0_1	EQU	$9C
__local_ckd9__4	EQU	$9C
__local_ckd10__5	EQU	$9D
__local_ckd11__5	EQU	$9D
__local_ckd8__v0_0	EQU	$9D
__local_ckd10__v0_1	EQU	$9E
__local_ckd11__6	EQU	$9E
__local_ckd8__4	EQU	$9E
__local_ckd10__v0_0	EQU	$9F
__local_ckd8__5	EQU	$9F
__local_ckd9__r	EQU	$9F
__local_ckd10__6	EQU	$A0
__local_ckd11__8	EQU	$A0
__local_ckd8__6	EQU	$A0
__local_ckd10__7	EQU	$A1
__local_ckd11__9	EQU	$A1
__local_ckd10__8	EQU	$A2
__local_ckd11__r	EQU	$A2
__local_ckd10__9	EQU	$A3
__local_ckd8__r	EQU	$A3
__local_ckd10__10	EQU	$A4
__local_ckd10__r	EQU	$A7

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__v0_1,__local_check__v0_0,__local_check__2 indirect=false in_cycle=false param_regs=A,X,,,Y,,,,,,,,,,,, changes=__zpabi_check__v3_2,__zpabi_check__v3_3
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,,,Y,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__v0_1,__local_ckd10__v0_0,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd11 params=__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1,__zpabi_ckd11__v5_2,__zpabi_ckd11__v5_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__v0_1,__local_ckd8__v0_0,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__r indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd9 params=__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__r,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd11:__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v3_2,__zpabi_ckd11__v3_3 member=ckd9:__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1,__zpabi_ckd11__v5_2,__zpabi_ckd11__v5_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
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

   STA   __local_ckd8__v0_0
   LDA   __zpabi_ckd8__v4_3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __local_ckd8__v0_0
   SEC
   SBC   __zpabi_ckd8__v4_0
   STA   __local_ckd8__6
   TXA
   SBC   __zpabi_ckd8__v4_1
   STA   __local_ckd8__5
   LDA   #$00
   SBC   __zpabi_ckd8__v4_2
   STA   __local_ckd8__4
   LDA   #$00
   SBC   __zpabi_ckd8__v4_3
   STA   __local_ckd8__v0_0
   LDA   #$00
   SBC   __local_ckd8__3
   STA   __local_ckd8__v0_1
   LDA   #$00
   SBC   __local_ckd8__2
   STA   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__1
   STA   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   STA   __local_ckd8__0
   LDA   __local_ckd8__6
   STA   __local_ckd8__r
   CMP   #$80
   LDA   __local_ckd8__5
   SBC   #$FF
   LDA   __local_ckd8__4
   SBC   #$FF
   LDA   __local_ckd8__v0_0
   SBC   #$FF
   LDA   __local_ckd8__v0_1
   SBC   #$FF
   LDA   __local_ckd8__3
   SBC   #$FF
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__0
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$7F
   CMP   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__v0_0
   LDA   #$00
   SBC   __local_ckd8__v0_1
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$70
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

   LDA   #$0A
   CLC
   ADC   __zpabi_ckd9__v3_0
   STA   __local_ckd9__4
   LDA   #$00
   ADC   __zpabi_ckd9__v3_1
   STA   __local_ckd9__3
   LDA   #$00
   ADC   __zpabi_ckd9__v3_2
   STA   __local_ckd9__2
   LDA   #$00
   ADC   __zpabi_ckd9__v3_3
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@4
   LDA   #$01
.ckd_novf@4:
   TAY
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+3
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$B5
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$DC
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$45
   BNE   .or_true@2
   LDA   __local_ckd9__4
   CMP   #$DF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0_0
   STX   __local_ckd10__v0_1
   LDA   __zpabi_ckd10__v4_3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd10__10
   STA   __local_ckd10__9
   STA   __local_ckd10__8
   STA   __local_ckd10__7
   TXA
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_ckd10__5
   STA   __local_ckd10__4
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   __zpabi_ckd10__v4_0
   SEC
   SBC   __local_ckd10__v0_0
   STA   __local_ckd10__6
   LDA   __zpabi_ckd10__v4_1
   SBC   __local_ckd10__v0_1
   STA   __local_ckd10__v0_0
   LDA   __zpabi_ckd10__v4_2
   SBC   __local_ckd10__5
   STA   __local_ckd10__v0_1
   LDA   __zpabi_ckd10__v4_3
   SBC   __local_ckd10__4
   STA   __local_ckd10__5
   LDA   __local_ckd10__10
   SBC   __local_ckd10__3
   STA   __local_ckd10__4
   LDA   __local_ckd10__9
   SBC   __local_ckd10__2
   STA   __local_ckd10__3
   LDA   __local_ckd10__8
   SBC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   __local_ckd10__7
   SBC   __local_ckd10__0
   STA   __local_ckd10__0
   LDA   __local_ckd10__6
   STA   __local_ckd10__r
   LDA   __local_ckd10__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__6
   LDA   #$00
   SBC   __local_ckd10__v0_0
   LDA   #$00
   SBC   __local_ckd10__v0_1
   LDA   #$00
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$90
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__8
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__9
   LDA   __zpabi_ckd11__v5_0
   STA   HARGS
   LDA   __zpabi_ckd11__v5_1
   STA   HARGS+1
   LDA   __zpabi_ckd11__v5_2
   STA   HARGS+2
   LDA   __zpabi_ckd11__v5_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_ckd11__v3_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v3_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v3_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v3_3
   STA   HARGS+11
   TYA
   STA   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+17
   STA   __local_ckd11__6
   LDA   HARGS+18
   STA   __local_ckd11__5
   LDA   HARGS+19
   STA   __local_ckd11__4
   LDA   HARGS+20
   STA   __local_ckd11__3
   LDA   HARGS+21
   STA   __local_ckd11__2
   LDA   HARGS+22
   STA   __local_ckd11__1
   LDA   HARGS+23
   STA   __local_ckd11__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__8),Y
   CLC
   SBC   #$FF
   LDA   __local_ckd11__6
   SBC   #$00
   LDA   __local_ckd11__5
   SBC   #$00
   LDA   __local_ckd11__4
   SBC   #$00
   LDA   __local_ckd11__3
   SBC   #$00
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$2B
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
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   TXA
   BNE   .cmp_true@10
   LDA   __local_check__v0_0
   LDX   #$00
   CMP   #$07
   BEQ   .cmp_end@11
.cmp_true@10:
   LDX   #$01
.cmp_end@11:
   STX   __local_check__fail_0
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .and_false@12
   LDA   #$01
.and_false@12:
.and_end@13:
   STA   __local_check__fail_1
   LDA   __local_check__fail_0
   CMP   __local_check__fail_1
   LDA   #$00
   ROL
   STA   HARGS+4
   LDA   __zpabi_check__v4_0
   STA   HARGS
   LDA   __zpabi_check__v4_1
   STA   HARGS+1
   LDA   __zpabi_check__v4_2
   STA   HARGS+2
   LDA   __zpabi_check__v4_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+11
   CMP   #$AC
   BNE   .jcmp_skip@13
   LDA   HARGS+10
   CMP   #$BF
   BNE   .jcmp_skip@13
   LDA   HARGS+9
   CMP   #$57
   BNE   .jcmp_skip@13
   LDA   HARGS+8
   CMP   #$09
   BNE   .jcmp_skip@13
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.jcmp_skip@13:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   #$FF
   CMP   __zpabi_check__v5_0
   LDA   #$7F
   SBC   __zpabi_check__v5_1
   LDA   #$00
   SBC   __zpabi_check__v5_2
   LDA   #$00
   SBC   __zpabi_check__v5_3
   JSR   check@run0
   BVC   .jcmp_novf@14
   EOR   #$80
.jcmp_novf@14:
   BMI   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@16:
   LDA   __zpabi_check__v4_3
   CMP   #$AC
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v4_2
   CMP   #$BF
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v4_1
   CMP   #$57
   BNE   .jcmp_skip@15
   LDA   __zpabi_check__v4_0
   CMP   #$09
   BEQ   .if_end@17
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   __local_check__v0_1
   CMP   #$42
   BNE   .jcmp_skip@16
   LDA   __local_check__v0_0
   CMP   #$79
   BEQ   .if_end@19
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   __zpabi_check__v3_0
   ORA   __zpabi_check__v1_0
   STA   __local_check__v0_0
   LDA   __zpabi_check__v3_1
   ORA   __zpabi_check__v1_1
   STA   __local_check__v0_1
   LDA   __zpabi_check__v4_3
   BNE   .cmp_true@17
   LDA   __zpabi_check__v4_2
   BNE   .cmp_true@17
   LDA   __zpabi_check__v4_1
   BNE   .cmp_true@17
   LDA   __zpabi_check__v4_0
   BEQ   .cmp_end@18
.cmp_true@17:
   LDA   #$01
.cmp_end@18:
   EOR   __local_check__v0_0
   CLC
   SBC   #$00
   LDA   __local_check__v0_1
   SBC   #$00
   LDA   __zpabi_check__v3_2
   SBC   #$00
   LDA   __zpabi_check__v3_3
   SBC   #$00
   JSR   check@run0
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   #$FF
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   LDA   __zpabi_check__v5_3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@21
.shift_loop@20:
   LSR
   DEX
   BNE   .shift_loop@20
.shift_done@21:
   STA   __local_check__0
   LDA   #$02
   CMP   __local_check__0
   JSR   check@run0
   JSR   check@run0
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BPL   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   LDA   #$D5
   STA   __zpabi_check__v3_0
   LDA   #$45
   STA   __zpabi_check__v3_1
   LDA   #$DC
   STA   __zpabi_check__v3_2
   LDA   #$B5
   STA   __zpabi_check__v3_3
   LDA   #$09
   STA   __zpabi_check__v4_0
   LDA   #$57
   STA   __zpabi_check__v4_1
   LDA   #$BF
   STA   __zpabi_check__v4_2
   LDA   #$AC
   STA   __zpabi_check__v4_3
   LDA   #$FF
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDX   #$42
   LDY   #$80
   LDA   #$79
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   LDA   #$D5
   STA   __zpabi_ckd__v3_0
   LDA   #$45
   STA   __zpabi_ckd__v3_1
   LDA   #$DC
   STA   __zpabi_ckd__v3_2
   LDA   #$B5
   STA   __zpabi_ckd__v3_3
   LDA   #$09
   STA   __zpabi_ckd__v4_0
   LDA   #$57
   STA   __zpabi_ckd__v4_1
   LDA   #$BF
   STA   __zpabi_ckd__v4_2
   LDA   #$AC
   STA   __zpabi_ckd__v4_3
   LDA   #$FF
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   STA   __zpabi_ckd__v5_3
   LDX   #$42
   LDY   #$80
   LDA   #$79
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
