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
__zpabi_ckd__v4_4	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_ckd__v4_5	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_ckd__v4_6	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_ckd__v4_7	EQU	$89
__zpabi_check__v4_4	EQU	$8A
__zpabi_ckd__v5_0	EQU	$8A
__zpabi_check__v4_5	EQU	$8B
__zpabi_ckd__v5_1	EQU	$8B
__zpabi_check__v4_6	EQU	$8C
__zpabi_ckd__v5_2	EQU	$8C
__zpabi_check__v4_7	EQU	$8D
__zpabi_ckd__v5_3	EQU	$8D
__zpabi_check__v5_0	EQU	$8E
__zpabi_ckd__v5_4	EQU	$8E
__zpabi_check__v5_1	EQU	$8F
__zpabi_ckd__v5_5	EQU	$8F
__zpabi_check__v5_2	EQU	$90
__zpabi_ckd__v5_6	EQU	$90
__zpabi_check__v5_3	EQU	$91
__zpabi_ckd__v5_7	EQU	$91
__zpabi_check__v5_4	EQU	$92
__zpabi_ckd10__v1_0	EQU	$92
__zpabi_ckd11__v1_0	EQU	$92
__zpabi_ckd8__v1_0	EQU	$92
__zpabi_ckd__v1_0	EQU	$92
__zpabi_check__v5_5	EQU	$93
__zpabi_ckd10__v1_1	EQU	$93
__zpabi_ckd11__v1_1	EQU	$93
__zpabi_ckd8__v1_1	EQU	$93
__zpabi_ckd__v1_1	EQU	$93
__zpabi_check__v5_6	EQU	$94
__zpabi_ckd10__v1_2	EQU	$94
__zpabi_ckd11__v1_2	EQU	$94
__zpabi_ckd8__v1_2	EQU	$94
__zpabi_ckd__v1_2	EQU	$94
__zpabi_check__v5_7	EQU	$95
__zpabi_ckd10__v1_3	EQU	$95
__zpabi_ckd11__v1_3	EQU	$95
__zpabi_ckd8__v1_3	EQU	$95
__zpabi_ckd__v1_3	EQU	$95
__local_main__2	EQU	$98
__local_main__3	EQU	$99
__local_check__fail_1	EQU	$9A
__local_ckd__fail_1	EQU	$9A
__local_check__fail_0	EQU	$9B
__local_ckd__fail_0	EQU	$9B
__local_check__0	EQU	$9C
__local_ckd__v3	EQU	$9C
__local_check__1	EQU	$9D
__local_check__2	EQU	$9E
__local_check__3	EQU	$9F
__local_ckd11__0	EQU	$9F
__local_check__4	EQU	$A0
__local_ckd10__1	EQU	$A0
__local_ckd11__1	EQU	$A0
__local_ckd8__1	EQU	$A0
__local_ckd9__1	EQU	$A0
__local_check__5	EQU	$A1
__local_ckd10__2	EQU	$A1
__local_ckd11__2	EQU	$A1
__local_ckd8__2	EQU	$A1
__local_ckd9__2	EQU	$A1
__local_check__6	EQU	$A2
__local_ckd10__3	EQU	$A2
__local_ckd11__3	EQU	$A2
__local_ckd8__3	EQU	$A2
__local_ckd9__3	EQU	$A2
__local_check__7	EQU	$A3
__local_ckd10__4	EQU	$A3
__local_ckd8__4	EQU	$A3
__local_ckd9__v3	EQU	$A3
__local_check__8	EQU	$A4
__local_ckd9__r	EQU	$A4
__local_check__9	EQU	$A5
__local_check__10	EQU	$A6
__local_ckd10__r	EQU	$A6
__local_ckd11__7	EQU	$A6
__local_ckd8__r	EQU	$A6
__local_check__11	EQU	$A7
__local_check__12	EQU	$A8
__local_check__13	EQU	$A9
__local_ckd11__r	EQU	$A9
__local_check__14	EQU	$AA
__local_check__15	EQU	$AB
__local_check__16	EQU	$AC
__local_check__v3	EQU	$AD
__local_check__v0_1	EQU	$AE
__local_check__v0_0	EQU	$AF

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v4_4,__zpabi_check__v4_5,__zpabi_check__v4_6,__zpabi_check__v4_7,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5,__zpabi_check__v5_6,__zpabi_check__v5_7 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__15,__local_check__16,__local_check__v3,__local_check__v0_1,__local_check__v0_0,__local_check__17,__local_check__18,__local_check__19,__local_check__20,__local_check__21,__local_check__22,__local_check__23,__local_check__24 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,,,,,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v4_4,__zpabi_ckd__v4_5,__zpabi_ckd__v4_6,__zpabi_ckd__v4_7,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3,__zpabi_ckd__v5_4,__zpabi_ckd__v5_5,__zpabi_ckd__v5_6,__zpabi_ckd__v5_7 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v3,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,,,,,,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10 indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11 indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params=__zpabi_ckd9__v3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__v3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v1_3 member=ckd10:__zpabi_ckd10__v1_0,__zpabi_ckd10__v1_1,__zpabi_ckd10__v1_2,__zpabi_ckd10__v1_3 member=ckd11:__zpabi_ckd11__v1_0,__zpabi_ckd11__v1_1,__zpabi_ckd11__v1_2,__zpabi_ckd11__v1_3 member=ckd8:__zpabi_ckd8__v1_0,__zpabi_ckd8__v1_1,__zpabi_ckd8__v1_2,__zpabi_ckd8__v1_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd11 forward=ckd>ckd8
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

   LDA   __zpabi_ckd8__v1_0
   SEC
   SBC   #$AC
   STA   __local_ckd8__4
   LDA   __zpabi_ckd8__v1_1
   SBC   #$C0
   STA   __local_ckd8__3
   LDA   __zpabi_ckd8__v1_2
   SBC   #$FF
   STA   __local_ckd8__2
   LDA   __zpabi_ckd8__v1_3
   SBC   #$FF
   STA   __local_ckd8__1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+3
   TYA
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$3F
   BNE   .or_true@0
   LDA   __local_ckd8__4
   CMP   #$54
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

   STA   __local_ckd9__v3
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   __local_ckd9__v3
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__1
   LDA   __local_ckd9__v3
   SEC
   SBC   #$11
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$07
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __local_ckd9__v3
   STA   HARGS+2
   LDA   __local_ckd9__1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+4
   DEY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   __zpabi_ckd10__v1_0
   SEC
   SBC   #$EE
   STA   __local_ckd10__4
   LDA   __zpabi_ckd10__v1_1
   SBC   #$00
   STA   __local_ckd10__3
   LDA   __zpabi_ckd10__v1_2
   SBC   #$00
   STA   __local_ckd10__2
   LDA   __zpabi_ckd10__v1_3
   SBC   #$00
   STA   __local_ckd10__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd10__3
   STX   __local_ckd10__r+1
   LDX   __local_ckd10__2
   STX   __local_ckd10__r+2
   LDX   __local_ckd10__1
   STX   __local_ckd10__r+3
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__4
   CMP   #$12
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   __zpabi_ckd11__v1_0
   CMP   #$0F
   LDA   __zpabi_ckd11__v1_1
   SBC   #$00
   LDA   __zpabi_ckd11__v1_2
   SBC   #$00
   LDA   __zpabi_ckd11__v1_3
   SBC   #$00
   LDA   #$11
   ADC   #$00
   CLC
   ADC   __zpabi_ckd11__v1_0
   STA   __local_ckd11__7
   LDA   __zpabi_ckd11__v1_1
   ADC   #$00
   TAY
   LDA   __zpabi_ckd11__v1_2
   ADC   #$00
   TAX
   LDA   __zpabi_ckd11__v1_3
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__0
   TYA
   STA   __local_ckd11__r+1
   SEC
   TXA
   SBC   #$01
   PLA
   SBC   #$00
   LDA   __local_ckd11__3
   SBC   #$00
   LDA   __local_ckd11__2
   SBC   #$00
   LDA   __local_ckd11__1
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   BCS   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$11
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v3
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
   LDA   __local_ckd__v3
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

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   LDA   #$00
   CMP   __zpabi_check__v4_7
   BNE   .cmp_true@4
   CMP   __zpabi_check__v4_6
   BNE   .cmp_true@4
   CMP   __zpabi_check__v4_5
   BNE   .cmp_true@4
   CMP   __zpabi_check__v4_4
   BNE   .cmp_true@4
   CMP   __zpabi_check__v4_3
   BNE   .cmp_true@4
   CMP   __zpabi_check__v4_2
   BNE   .cmp_true@4
   LDA   __zpabi_check__v2_1
   CMP   __zpabi_check__v4_1
   BNE   .cmp_true@4
   LDA   __zpabi_check__v2_0
   LDX   #$00
   CMP   __zpabi_check__v4_0
   BEQ   .cmp_end@5
.cmp_true@4:
   LDX   #$01
.cmp_end@5:
   STX   __local_check__fail_0
   TYA
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__16
   TYA
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_check__10
   STA   __local_check__9
   STA   __local_check__8
   TYA
   CLC
   SBC   #$FF
   LDA   __local_check__10
   SBC   #$00
   LDA   __local_check__9
   SBC   #$00
   LDA   __local_check__8
   SBC   #$00
   LDA   #$00
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__fail_0
   STA   __local_check__7
   LDA   #$00
   SBC   #$00
   STA   __local_check__6
   LDA   __zpabi_check__v4_0
   ORA   __zpabi_check__v4_1
   ORA   __zpabi_check__v4_2
   ORA   __zpabi_check__v4_3
   ORA   __zpabi_check__v4_4
   ORA   __zpabi_check__v4_5
   ORA   __zpabi_check__v4_6
   ORA   __zpabi_check__v4_7
   BEQ   .and_false@13
   JSR   check@run0
   BEQ   .and_false@13
   LDA   #$01
.and_false@13:
.and_end@14:
   LDY   #$00
   EOR   #$FF
   CLC
   ADC   __zpabi_check__v4_0
   LDA   __zpabi_check__v4_1
   SBC   #$00
   LDA   __zpabi_check__v4_2
   SBC   #$00
   LDA   __zpabi_check__v4_3
   SBC   #$00
   LDA   __zpabi_check__v4_4
   SBC   #$00
   LDA   __zpabi_check__v4_5
   SBC   #$00
   LDA   __zpabi_check__v4_6
   SBC   #$00
   LDA   __zpabi_check__v4_7
   SBC   #$00
   TYA
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__7
   BCS   .carry_inc@0
   DEC   __local_check__6
.carry_inc@0:
   ORA   __local_check__6
   BNE   .check@ssa_block@4
   STA   __local_check__fail_0
   BEQ   .if_end@15
.check@ssa_block@4:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@15:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v1_3
   BNE   .if_end@16
   LDA   __zpabi_check__v1_2
   BNE   .if_end@16
   LDA   __zpabi_check__v1_1
   CMP   __local_check__v0_1
   BNE   .if_end@16
   LDA   __zpabi_check__v1_0
   CMP   __local_check__v0_0
   BNE   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   STY   __local_check__fail_1
.if_end@16:
   LDA   __zpabi_check__v2_0
   SEC
   SBC   #$07
   STA   __local_check__2
   LDA   __zpabi_check__v2_1
   SBC   #$00
   STA   __local_check__3
   LDA   __local_check__8
   LSR
   LDA   __local_check__9
   ROR
   LDA   __local_check__10
   ROR
   LDA   __local_check__v3
   ROR
   TYA
   ROR
   TAX
   BEQ   .shift_done@15
.shift_loop@14:
   LDA   __local_check__3
   ASL
   ROR   __local_check__3
   ROR   __local_check__2
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   LDA   __zpabi_check__v5_0
   SEC
   SBC   #$7F
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   SBC   #$00
   STA   __local_check__0
   LDA   __local_check__3
   CMP   __local_check__0
   BNE   .if_end@17
   LDA   __local_check__2
   CMP   __local_check__1
   BNE   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   JSR   check@run0
   BEQ   .and_false@18
   LDA   #$01
   BNE   .and_end@19
.and_false@18:
   TYA
.and_end@19:
   STA   __local_check__15
   LDA   __zpabi_check__v4_0
   EOR   __zpabi_check__v4_0
   TAX
   LDA   __zpabi_check__v4_1
   EOR   __zpabi_check__v4_1
   PHA
   LDA   __zpabi_check__v4_2
   EOR   __zpabi_check__v4_2
   STA   __local_check__5
   LDA   __zpabi_check__v4_3
   EOR   __zpabi_check__v4_3
   STA   __local_check__4
   LDA   __zpabi_check__v4_4
   EOR   __zpabi_check__v4_4
   STA   __local_check__3
   LDA   __zpabi_check__v4_5
   EOR   __zpabi_check__v4_5
   STA   __local_check__2
   LDA   __zpabi_check__v4_6
   EOR   __zpabi_check__v4_6
   STA   __local_check__1
   LDA   __zpabi_check__v4_7
   EOR   __zpabi_check__v4_7
   STA   __local_check__0
   TXA
   CLC
   SBC   __local_check__15
   PLA
   SBC   #$00
   LDA   __local_check__5
   SBC   #$00
   LDA   __local_check__4
   SBC   #$00
   LDA   __local_check__3
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   LDA   __local_check__1
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   TYA
   ROL
   EOR   #$FF
   CLC
   ADC   __zpabi_check__v5_0
   LDA   __zpabi_check__v5_1
   SBC   #$00
   LDA   __zpabi_check__v5_2
   SBC   #$00
   LDA   __zpabi_check__v5_3
   SBC   #$00
   LDA   __zpabi_check__v5_4
   SBC   #$00
   LDA   __zpabi_check__v5_5
   SBC   #$00
   LDA   __zpabi_check__v5_6
   SBC   #$00
   LDA   __zpabi_check__v5_7
   SBC   #$00
   TYA
   ROL
   CMP   #$01
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@20:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   ORA   __zpabi_check__v5_2
   ORA   __zpabi_check__v5_3
   ORA   __zpabi_check__v5_4
   ORA   __zpabi_check__v5_5
   ORA   __zpabi_check__v5_6
   ORA   __zpabi_check__v5_7
   BNE   .or_true@22
   SEC
   TYA
   SBC   __zpabi_check__v4_0
   TAX
   TYA
   SBC   __zpabi_check__v4_1
   STA   __local_check__6
   TYA
   SBC   __zpabi_check__v4_2
   STA   __local_check__5
   TYA
   SBC   __zpabi_check__v4_3
   STA   __local_check__4
   TYA
   SBC   __zpabi_check__v4_4
   STA   __local_check__3
   TYA
   SBC   __zpabi_check__v4_5
   STA   __local_check__2
   TYA
   SBC   __zpabi_check__v4_6
   STA   __local_check__1
   TYA
   SBC   __zpabi_check__v4_7
   AND   #$07
   STA   __local_check__0
   TXA
   ORA   __local_check__6
   ORA   __local_check__5
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BNE   .or_true@22
   TYA
   JMP   .or_end@23
.or_true@22:
   LDA   #$01
.or_end@23:
   STA   __local_check__15
   TYA
   STA   __local_check__14
   STY   __local_check__13
   STY   __local_check__12
   STY   __local_check__11
   STY   __local_check__10
   STY   __local_check__9
   STA   __local_check__8
   LDA   __local_check__v3
   EOR   #$FF
   STA   __local_check__7
   LDA   __local_check__16
   EOR   #$FF
   STA   __local_check__6
   BMI   .sx_neg@19
   TYA
   JMP   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   LDX   __local_check__7
   STX   HARGS
   LDX   __local_check__6
   STX   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   AND   #$07
   STA   HARGS+7
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __local_check__v0_0
   STA   __local_check__7
   LDA   __zpabi_check__v4_1
   ADC   __local_check__v0_1
   STA   __local_check__6
   LDA   __zpabi_check__v4_2
   ADC   #$00
   STA   __local_check__5
   LDA   __zpabi_check__v4_3
   ADC   #$00
   STA   __local_check__4
   LDA   __zpabi_check__v4_4
   ADC   #$00
   STA   __local_check__3
   LDA   __zpabi_check__v4_5
   ADC   #$00
   STA   __local_check__2
   LDA   __zpabi_check__v4_6
   ADC   #$00
   STA   __local_check__1
   LDA   __zpabi_check__v4_7
   ADC   #$00
   LDX   __local_check__7
   STX   HARGS+8
   LDX   __local_check__6
   STX   HARGS+9
   LDX   __local_check__5
   STX   HARGS+10
   LDX   __local_check__4
   STX   HARGS+11
   LDX   __local_check__3
   STX   HARGS+12
   LDX   __local_check__2
   STX   HARGS+13
   LDX   __local_check__1
   STX   HARGS+14
   AND   #$07
   STA   HARGS+15
   JSR   udivmod64
   LDA   __local_check__8
   CMP   HARGS+23
   BNE   .jcmp_skip@21
   LDA   __local_check__9
   CMP   HARGS+22
   BNE   .jcmp_skip@21
   LDA   __local_check__10
   CMP   HARGS+21
   BNE   .jcmp_skip@21
   LDA   __local_check__11
   CMP   HARGS+20
   BNE   .jcmp_skip@21
   LDA   __local_check__12
   CMP   HARGS+19
   BNE   .jcmp_skip@21
   LDA   __local_check__13
   CMP   HARGS+18
   BNE   .jcmp_skip@21
   LDA   __local_check__14
   CMP   HARGS+17
   BNE   .jcmp_skip@21
   LDA   __local_check__15
   CMP   HARGS+16
   BEQ   .if_end@24
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   STA   __zpabi_check__v4_4
   STA   __zpabi_check__v4_5
   STA   __zpabi_check__v4_6
   LDA   #$54
   STA   __zpabi_check__v2_0
   LDA   #$2A
   STA   __zpabi_check__v2_1
   LDA   #$04
   STA   __zpabi_check__v4_7
   LDA   #$E2
   STA   __zpabi_check__v5_0
   LDA   #$E9
   STA   __zpabi_check__v5_1
   LDA   #$35
   STA   __zpabi_check__v5_2
   LDA   #$23
   STA   __zpabi_check__v5_3
   LDA   #$C8
   STA   __zpabi_check__v5_4
   LDA   #$D1
   STA   __zpabi_check__v5_5
   LDA   #$FC
   STA   __zpabi_check__v5_6
   LDA   #$07
   STA   __zpabi_check__v5_7
   LDX   #$20
   LDY   #$00
   TYA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v1_2
   STA   __zpabi_ckd__v1_3
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   STA   __zpabi_ckd__v4_4
   STA   __zpabi_ckd__v4_5
   STA   __zpabi_ckd__v4_6
   LDA   #$54
   STA   __zpabi_ckd__v2_0
   LDA   #$2A
   STA   __zpabi_ckd__v2_1
   LDA   #$04
   STA   __zpabi_ckd__v4_7
   LDA   #$E2
   STA   __zpabi_ckd__v5_0
   LDA   #$E9
   STA   __zpabi_ckd__v5_1
   LDA   #$35
   STA   __zpabi_ckd__v5_2
   LDA   #$23
   STA   __zpabi_ckd__v5_3
   LDA   #$C8
   STA   __zpabi_ckd__v5_4
   LDA   #$D1
   STA   __zpabi_ckd__v5_5
   LDA   #$FC
   STA   __zpabi_ckd__v5_6
   LDA   #$07
   STA   __zpabi_ckd__v5_7
   LDX   #$20
   LDY   #$00
   TYA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
