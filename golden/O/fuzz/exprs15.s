SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2	EQU	$80
__zpabi_ckd__v2	EQU	$80
__zpabi_check__v3_0	EQU	$81
__zpabi_ckd10__v3_0	EQU	$81
__zpabi_ckd__v3_0	EQU	$81
__zpabi_check__v3_1	EQU	$82
__zpabi_ckd10__v3_1	EQU	$82
__zpabi_ckd__v3_1	EQU	$82
__zpabi_check__v4_0	EQU	$83
__zpabi_ckd11__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v4_1	EQU	$84
__zpabi_ckd11__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v5_0	EQU	$85
__zpabi_ckd11__v5_2	EQU	$85
__zpabi_ckd__v5_2	EQU	$85
__zpabi_check__v5_1	EQU	$86
__zpabi_ckd11__v5_3	EQU	$86
__zpabi_ckd__v5_3	EQU	$86
__zpabi_check__v5_2	EQU	$87
__zpabi_ckd8__v4_0	EQU	$87
__zpabi_ckd__v4_0	EQU	$87
__zpabi_check__v5_3	EQU	$88
__zpabi_ckd8__v4_1	EQU	$88
__zpabi_ckd__v4_1	EQU	$88
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_check__fail_1	EQU	$8D
__local_ckd__fail_1	EQU	$8D
__local_check__fail_0	EQU	$8E
__local_ckd__fail_0	EQU	$8E
__local_check__0	EQU	$8F
__local_ckd__0	EQU	$8F
__local_check__1	EQU	$90
__local_check__2	EQU	$91
__local_ckd__v1	EQU	$91
__local_check__3	EQU	$92
__local_ckd10__0	EQU	$92
__local_ckd11__v3_1	EQU	$92
__local_ckd9__0	EQU	$92
__local_check__4	EQU	$93
__local_ckd10__1	EQU	$93
__local_ckd11__v3_0	EQU	$93
__local_ckd8__v0_1	EQU	$93
__local_ckd9__v2	EQU	$93
__local_check__5	EQU	$94
__local_ckd10__2	EQU	$94
__local_ckd11__0	EQU	$94
__local_ckd8__v0_0	EQU	$94
__local_ckd9__1	EQU	$94
__local_check__6	EQU	$95
__local_ckd10__v1	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__1	EQU	$95
__local_check__v0_1	EQU	$96
__local_ckd10__3	EQU	$96
__local_ckd11__2	EQU	$96
__local_ckd8__2	EQU	$96
__local_check__v0_0	EQU	$97
__local_ckd10__4	EQU	$97
__local_ckd11__3	EQU	$97
__local_ckd8__3	EQU	$97
__local_ckd9__r	EQU	$97
__local_check__v1	EQU	$98
__local_ckd11__4	EQU	$98
__local_ckd8__4	EQU	$98
__local_ckd11__5	EQU	$99
__local_ckd8__5	EQU	$99
__local_ckd10__r	EQU	$9A
__local_ckd11__6	EQU	$9A
__local_ckd8__6	EQU	$9A
__local_ckd11__7	EQU	$9B
__local_ckd11__8	EQU	$9C
__local_ckd11__r	EQU	$9D
__local_ckd8__r	EQU	$9D

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v0_1,__local_check__v0_0,__local_check__v1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v1,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1 locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__v1,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10 indirect=false in_cycle=false param_regs=A,,
; def ckd11 params=__zpabi_ckd11__v3_0,__zpabi_ckd11__v3_1,__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1,__zpabi_ckd11__v5_2,__zpabi_ckd11__v5_3 locals=__local_ckd11__v3_1,__local_ckd11__v3_0,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__r,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12 indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd8 params=__zpabi_ckd8__v0_0,__zpabi_ckd8__v0_1,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 locals=__local_ckd8__0,__local_ckd8__v0_1,__local_ckd8__v0_0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__r,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16 indirect=false in_cycle=false param_regs=A,X,,
; def ckd9 params=__zpabi_ckd9__v2 locals=__local_ckd9__0,__local_ckd9__v2,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd10
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 member=ckd11:__zpabi_ckd11__v5_0,__zpabi_ckd11__v5_1,__zpabi_ckd11__v5_2,__zpabi_ckd11__v5_3 live=ckd:ckd10,ckd8,ckd9 forward=ckd>ckd11
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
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

   STA   __local_ckd8__v0_0
   LDA   __zpabi_ckd8__v4_0
   CMP   #$0E
   LDA   __zpabi_ckd8__v4_1
   SBC   #$00
   LDA   #$13
   ADC   #$00
   CLC
   ADC   __local_ckd8__v0_0
   STA   __local_ckd8__6
   TXA
   ADC   #$00
   STA   __local_ckd8__5
   JSR   ckd8@run0
   STA   __local_ckd8__4
   JSR   ckd8@run0
   STA   __local_ckd8__3
   JSR   ckd8@run0
   STA   __local_ckd8__2
   JSR   ckd8@run0
   STA   __local_ckd8__1
   JSR   ckd8@run0
   STA   __local_ckd8__v0_0
   JSR   ckd8@run0
   STA   __local_ckd8__v0_1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd8__5
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+4
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+5
   LDA   __local_ckd8__v0_0
   STA   __local_ckd8__r+6
   LDA   __local_ckd8__v0_1
   STA   __local_ckd8__r+7
   TYA
   BNE   .or_true@0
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
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__6
   CMP   #$14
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

   LDA   #$00
   ADC   #$00
   RTS

ckd9:
   SUBROUTINE

   STA   __local_ckd9__v2
   ORA   #$00
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__0
   LDA   #$C8
   CLC
   ADC   __local_ckd9__v2
   STA   __local_ckd9__1
   LDA   #$A6
   ADC   __local_ckd9__0
   STA   __local_ckd9__v2
   LDA   #$00
   BVC   .ckd_novf@3
   LDA   #$01
.ckd_novf@3:
   TAY
   LDA   __local_ckd9__v2
   STA   __local_ckd9__r+1
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$A6
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$C8
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v1
   ORA   #$00
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd10__2
   STA   __local_ckd10__4
   STA   __local_ckd10__3
   LDA   __zpabi_ckd10__v3_1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   __local_ckd10__v1
   SEC
   SBC   __zpabi_ckd10__v3_0
   STA   __local_ckd10__v1
   LDA   __local_ckd10__2
   SBC   __zpabi_ckd10__v3_1
   TAY
   LDA   __local_ckd10__4
   SBC   __local_ckd10__1
   TAX
   LDA   __local_ckd10__3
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
   LDA   __local_ckd10__v1
   CMP   #$0E
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v3_0
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__7
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__8
   TXA
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd11__v3_0
   STA   HARGS
   STX   HARGS+1
   LDA   __zpabi_ckd11__v5_0
   STA   HARGS+8
   LDA   __zpabi_ckd11__v5_1
   STA   HARGS+9
   LDA   __zpabi_ckd11__v5_2
   STA   HARGS+10
   LDA   __zpabi_ckd11__v5_3
   STA   HARGS+11
   LDA   #$00
   STA   HARGS+12
   LDY   #$00
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd11__6
   LDA   HARGS+17
   STA   __local_ckd11__5
   LDA   HARGS+18
   STA   __local_ckd11__4
   LDA   HARGS+19
   STA   __local_ckd11__3
   LDA   HARGS+20
   STA   __local_ckd11__2
   LDA   HARGS+21
   STA   __local_ckd11__1
   LDA   HARGS+22
   STA   __local_ckd11__0
   LDA   HARGS+23
   STA   __local_ckd11__v3_1
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__5
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__4
   INY
   STA   (__local_ckd11__7),Y
   LDA   __local_ckd11__3
   INY
   STA   (__local_ckd11__7),Y
   SEC
   LDA   __local_ckd11__4
   LDA   __local_ckd11__3
   SBC   #$80
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__1
   SBC   #$FF
   LDA   __local_ckd11__0
   SBC   #$FF
   LDA   __local_ckd11__v3_1
   SBC   #$FF
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__v3_0
   LDA   #$FF
   CMP   __local_ckd11__6
   SBC   __local_ckd11__5
   LDA   #$FF
   SBC   __local_ckd11__4
   LDA   #$7F
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__1
   LDA   #$00
   SBC   __local_ckd11__0
   LDA   #$00
   SBC   __local_ckd11__v3_1
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__v3_0
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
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

   STY   __local_ckd__v1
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
   LDA   __zpabi_ckd__v2
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   LDA   __local_ckd__v1
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDX   __zpabi_ckd10__v3_1
   LDA   __zpabi_ckd10__v3_0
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
   STY   __local_check__v1
   LDA   __zpabi_check__v2
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__6
   BPL   .check@asm_ssa_block@3
.vthread@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@asm_ssa_block@3:
   BNE   .vthread@0
   LDA   __zpabi_check__v2
   CMP   #$07
   BNE   .vthread@0
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   #$FF
   CLC
   SBC   __zpabi_check__v4_0
   LDA   #$00
   SBC   __zpabi_check__v4_1
   LDA   #$00
   SBC   #$00
   LDA   #$00
   ROL
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__1
   LDA   #$00
   SBC   #$00
   ORA   __local_check__1
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   __zpabi_check__v5_3
   CMP   #$80
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_2
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@16
   LDA   __zpabi_check__v5_0
   BEQ   .if_end@14
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v3_1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__1
   STA   __local_check__0
   LDA   #$02
   CLC
   ADC   __zpabi_check__v3_0
   STA   __local_check__5
   LDA   #$00
   ADC   __zpabi_check__v3_1
   STA   __local_check__4
   LDA   #$00
   ADC   __local_check__1
   STA   __local_check__3
   LDA   #$00
   ADC   __local_check__0
   STA   __local_check__2
   CPX   #$01
   BNE   .cmp_true@19
   LDA   __local_check__v0_0
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   __local_check__0
   LDA   __zpabi_check__v3_1
   CMP   #$FF
   BNE   .thread@0
   LDA   __zpabi_check__v3_0
   CMP   #$FF
   BEQ   .cmp_true@22
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   TAX
   LDA   #$00
   STA   __local_check__1
   CPX   #$00
   BEQ   .shift_done@26
.shift_loop@25:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@25
.shift_done@26:
   LDA   __local_check__1
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_check__5
   STA   HARGS
   LDA   __local_check__4
   STA   HARGS+1
   LDA   __local_check__3
   STA   HARGS+2
   LDA   __local_check__2
   STA   HARGS+3
   LDA   __local_check__0
   STA   HARGS+4
   LDA   __local_check__1
   STA   HARGS+5
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@29
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@29
   LDA   HARGS+9
   CMP   #$80
   BNE   .jcmp_skip@29
   LDA   HARGS+8
   CMP   #$02
   BEQ   .if_end@15
.jcmp_skip@29:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __zpabi_check__v2
   TAY
   LDA   __zpabi_check__v4_1
   ADC   __local_check__6
   TAX
   LDA   #$01
   CMP   __local_check__v0_0
   LDA   #$00
   SBC   __local_check__v0_1
   LDA   #$00
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__0
   TYA
   CMP   __local_check__0
   TXA
   SBC   #$00
   BCS   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __local_check__v1
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__v0_0
   LDA   __zpabi_check__v4_1
   CMP   __local_check__v0_0
   BNE   .thread@1
   LDA   __zpabi_check__v4_0
   CMP   __local_check__v1
   BEQ   .cmp_true@32
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@33
.cmp_true@32:
   LDA   #$01
.cmp_end@33:
   STA   __local_check__1
   LDA   __zpabi_check__v4_0
   CLC
   SBC   __zpabi_check__v2
   LDA   __zpabi_check__v4_1
   SBC   __local_check__6
   LDA   #$00
   ROL
   CMP   __local_check__1
   LDA   #$00
   ROL
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __zpabi_check__v4_0
   STA   HARGS+2
   LDA   __zpabi_check__v4_1
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+4
   ORA   HARGS+5
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$FF
   CLC
   SBC   __zpabi_check__v4_0
   LDA   #$FF
   SBC   __zpabi_check__v4_1
   LDA   #$00
   ROL
   SEC
   SBC   __local_check__v1
   STA   __local_check__v0_1
   LDA   #$00
   SBC   __local_check__v0_0
   STA   __local_check__6
   LDA   __zpabi_check__v2
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v2
   STA   HARGS
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   LDA   __zpabi_check__v5_3
   STA   HARGS+7
   JSR   mul32
   LDA   __local_check__v1
   SEC
   SBC   __zpabi_check__v4_0
   STA   __local_check__1
   LDA   __local_check__v0_0
   SBC   __zpabi_check__v4_1
   STA   __local_check__0
   LDA   HARGS+8
   CLC
   SBC   __local_check__1
   LDA   HARGS+9
   SBC   __local_check__0
   LDA   HARGS+10
   SBC   #$00
   LDA   HARGS+11
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__0
   LDA   __local_check__v0_1
   CMP   __local_check__0
   LDA   __local_check__6
   SBC   #$00
   BVC   .jcmp_novf@37
   EOR   #$80
.jcmp_novf@37:
   BMI   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v2
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   LDA   #$80
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v5_3
   LDX   #$00
   LDY   #$0E
   TXA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v2
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   LDA   #$80
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v5_3
   LDX   #$00
   LDY   #$0E
   TXA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
