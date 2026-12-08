SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_ckd__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_ckd__v1_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_ckd__v1_2	EQU	$82
__zpabi_check__v2_0	EQU	$83
__zpabi_ckd__v3_0	EQU	$83
__zpabi_check__v2_1	EQU	$84
__zpabi_ckd__v3_1	EQU	$84
__zpabi_check__v2_2	EQU	$85
__zpabi_ckd__v3_2	EQU	$85
__zpabi_check__v2_3	EQU	$86
__zpabi_ckd__v3_3	EQU	$86
__zpabi_check__v3_0	EQU	$87
__zpabi_ckd__v5_0	EQU	$87
__zpabi_check__v3_1	EQU	$88
__zpabi_ckd__v5_1	EQU	$88
__zpabi_check__v3_2	EQU	$89
__zpabi_ckd__v5_2	EQU	$89
__zpabi_check__v3_3	EQU	$8A
__zpabi_ckd__v5_3	EQU	$8A
__zpabi_check__v5_0	EQU	$8B
__zpabi_ckd10__v2_0	EQU	$8B
__zpabi_ckd9__v2_0	EQU	$8B
__zpabi_ckd__v2_0	EQU	$8B
__zpabi_check__v5_1	EQU	$8C
__zpabi_ckd10__v2_1	EQU	$8C
__zpabi_ckd9__v2_1	EQU	$8C
__zpabi_ckd__v2_1	EQU	$8C
__zpabi_check__v5_2	EQU	$8D
__zpabi_ckd10__v2_2	EQU	$8D
__zpabi_ckd9__v2_2	EQU	$8D
__zpabi_ckd__v2_2	EQU	$8D
__zpabi_check__v5_3	EQU	$8E
__zpabi_ckd10__v2_3	EQU	$8E
__zpabi_ckd9__v2_3	EQU	$8E
__zpabi_ckd__v2_3	EQU	$8E
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_check__fail_1	EQU	$93
__local_ckd__fail_1	EQU	$93
__local_check__fail_0	EQU	$94
__local_check__0	EQU	$95
__local_ckd__0	EQU	$95
__local_check__1	EQU	$96
__local_check__2	EQU	$97
__local_ckd__v0	EQU	$97
__local_check__3	EQU	$98
__local_check__4	EQU	$99
__local_ckd10__v0	EQU	$99
__local_ckd8__v0	EQU	$99
__local_check__5	EQU	$9A
__local_ckd8__1	EQU	$9A
__local_check__6	EQU	$9B
__local_ckd8__2	EQU	$9B
__local_check__v4	EQU	$9C
__local_ckd8__3	EQU	$9C
__local_check__v0	EQU	$9D
__local_ckd8__4	EQU	$9D
__local_ckd8__5	EQU	$9E
__local_ckd9__r	EQU	$9E
__local_ckd8__6	EQU	$9F
__local_ckd8__7	EQU	$A0
__local_ckd8__r	EQU	$A3

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__v4,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,Y,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1_0,__zpabi_ckd__v1_1,__zpabi_ckd__v1_2,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1,__zpabi_ckd__v5_2,__zpabi_ckd__v5_3 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,Y,,,,
; def ckd10 params=__zpabi_ckd10__v0,__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1,__zpabi_ckd10__v2_2,__zpabi_ckd10__v2_3 locals=__local_ckd10__0,__local_ckd10__v0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__r indirect=false in_cycle=false param_regs=A,,,,
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params=__zpabi_ckd8__v0 locals=__local_ckd8__0,__local_ckd8__v0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v2_2,__zpabi_ckd__v2_3 member=ckd10:__zpabi_ckd10__v2_0,__zpabi_ckd10__v2_1,__zpabi_ckd10__v2_2,__zpabi_ckd10__v2_3 member=ckd9:__zpabi_ckd9__v2_0,__zpabi_ckd9__v2_1,__zpabi_ckd9__v2_2,__zpabi_ckd9__v2_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v0
   CMP   #$01
   LDA   #$0C
   ADC   #$00
   SEC
   SBC   __local_ckd8__v0
   STA   __local_ckd8__7
   JSR   ckd8@run0
   STA   __local_ckd8__6
   JSR   ckd8@run0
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
   STA   __local_ckd8__v0
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd8__6
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__5
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+4
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+5
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+6
   LDA   __local_ckd8__v0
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
   LDA   __local_ckd8__7
   CMP   #$0C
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
   SBC   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   __zpabi_ckd9__v2_3
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAY
   LDA   __zpabi_ckd9__v2_1
   STA   __local_ckd9__r+1
   LDA   __zpabi_ckd9__v2_2
   STA   __local_ckd9__r+2
   LDA   __zpabi_ckd9__v2_3
   STA   __local_ckd9__r+3
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$4A
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$80
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$06
   BNE   .or_true@2
   LDA   __zpabi_ckd9__v2_0
   CMP   #$46
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   STA   __local_ckd10__v0
   LDA   __zpabi_ckd10__v2_0
   CMP   #$0F
   LDA   __zpabi_ckd10__v2_1
   SBC   #$00
   LDA   __zpabi_ckd10__v2_2
   SBC   #$00
   LDA   __zpabi_ckd10__v2_3
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$13
   CLC
   ADC   __local_ckd10__v0
   BCS   .or_true@4
   CMP   #$14
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$08
   CMP   #$08
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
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
   LDA   __local_ckd__v0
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
   LDA   #$00
   RTS

check:
   SUBROUTINE

   STA   __local_check__v0
   STY   __local_check__v4
   TYA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_check__0
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5_0
   CLC
   ADC   __local_check__v4
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   ADC   __local_check__0
   STA   __local_check__0
   LDA   __zpabi_check__v5_2
   ADC   __local_check__fail_0
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5_3
   ADC   __local_check__fail_1
   STA   __local_check__fail_1
   LDA   __zpabi_check__v3_0
   CMP   __local_check__1
   LDA   __zpabi_check__v3_1
   SBC   __local_check__0
   LDA   __zpabi_check__v3_2
   SBC   __local_check__fail_0
   LDA   __zpabi_check__v3_3
   SBC   __local_check__fail_1
   BCS   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v5_0
   STA   HARGS
   LDA   __zpabi_check__v5_1
   STA   HARGS+1
   LDA   __zpabi_check__v5_2
   STA   HARGS+2
   LDA   __zpabi_check__v5_3
   STA   HARGS+3
   LDA   __zpabi_check__v1_0
   STA   HARGS+4
   LDA   __zpabi_check__v1_1
   STA   HARGS+5
   LDA   __zpabi_check__v1_2
   STA   HARGS+6
   LDA   #$00
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   PHA
   LDA   HARGS+9
   STA   __local_check__5
   LDA   HARGS+10
   STA   __local_check__4
   LDA   HARGS+11
   STA   __local_check__3
   LDA   #$01
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__v0
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+7
   AND   #$3F
   TAY
   LDA   HARGS+5
   EOR   #$FF
   STA   __local_check__2
   LDA   HARGS+6
   EOR   #$FF
   STA   __local_check__1
   TYA
   EOR   #$FF
   LDX   __local_check__2
   STX   HARGS+4
   LDX   __local_check__1
   STX   HARGS+5
   AND   #$3F
   STA   HARGS+6
   PLA
   STA   HARGS
   LDA   __local_check__5
   STA   HARGS+1
   LDA   __local_check__4
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+11
   BNE   .jcmp_skip@6
   LDA   HARGS+10
   BNE   .jcmp_skip@6
   LDA   HARGS+9
   CMP   #$04
   BNE   .jcmp_skip@6
   LDA   HARGS+8
   BEQ   .if_end@13
.jcmp_skip@6:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   __zpabi_check__v3_0
   STA   HARGS
   LDA   __zpabi_check__v3_1
   STA   HARGS+1
   LDA   __zpabi_check__v3_2
   STA   HARGS+2
   LDA   __zpabi_check__v3_3
   STA   HARGS+3
   LDA   __local_check__v0
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   EOR   #$FF
   STA   __local_check__6
   LDA   HARGS+6
   EOR   #$FF
   STA   __local_check__5
   LDA   HARGS+7
   EOR   #$FF
   STA   __local_check__4
   LDA   HARGS+8
   EOR   #$FF
   STA   __local_check__3
   LDA   #$00
   CMP   __zpabi_check__v3_0
   SBC   __zpabi_check__v3_1
   LDA   #$00
   SBC   __zpabi_check__v3_2
   LDA   #$80
   SBC   __zpabi_check__v3_3
   LDA   #$00
   ROL
   STA   __local_check__2
   LDA   __local_check__v4
   LDX   __zpabi_check__v3_0
   BEQ   .shift_done@8
.shift_loop@7:
   ASL
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   AND   #$1F
   EOR   #$10
   SEC
   SBC   #$10
   STA   __local_check__1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   TAY
   LDA   __local_check__1
   CMP   __local_check__2
   TYA
   SBC   #$00
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   STA   HARGS+4
   LDA   __local_check__6
   STA   HARGS
   LDA   __local_check__5
   STA   HARGS+1
   LDA   __local_check__4
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS+3
   JSR   lsr32
   LDA   HARGS+8
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   HARGS+7
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   HARGS+6
   CMP   #$FF
   BNE   .jcmp_skip@12
   LDA   HARGS+5
   CMP   #$FF
   BEQ   .vthread@0
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.vthread@0:
   LDA   #$FF
   BMI   .sx_neg@15
   LDA   #$00
.sx_neg@15:
   TAY
   STA   __local_check__0
   LDA   #$FF
   EOR   #$FF
   STA   __local_check__3
   LDA   #$FF
   EOR   #$7F
   STA   __local_check__2
   TYA
   EOR   #$3F
   STA   __local_check__1
   LDA   __zpabi_check__v5_0
   CMP   __local_check__3
   LDA   __zpabi_check__v5_1
   SBC   __local_check__2
   LDA   __zpabi_check__v5_2
   SBC   __local_check__1
   LDA   __zpabi_check__v5_3
   SBC   __local_check__0
   BCC   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   __zpabi_check__v5_2
   AND   #$3F
   TAY
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __local_check__v0
   STA   __local_check__2
   LDA   __zpabi_check__v5_1
   SBC   #$00
   STA   __local_check__1
   TYA
   SBC   #$00
   LDX   __local_check__2
   STX   __local_check__4
   LDX   __local_check__1
   STX   __local_check__3
   AND   #$3F
   STA   __local_check__2
   LDA   __local_check__v4
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   HARGS+5
   LDX   __local_check__v4
   STX   HARGS+4
   AND   #$3F
   STA   HARGS+6
   LDA   __local_check__4
   STA   HARGS
   LDA   __local_check__3
   STA   HARGS+1
   LDA   __local_check__2
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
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

   LDA   #$00
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   LDA   #$20
   STA   __zpabi_check__v1_2
   LDA   #$46
   STA   __zpabi_check__v2_0
   LDA   #$06
   STA   __zpabi_check__v2_1
   LDA   #$4A
   STA   __zpabi_check__v2_3
   LDA   #$80
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v5_3
   LDY   #$0C
   LDA   #$00
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v1_0
   STA   __zpabi_ckd__v1_1
   STA   __zpabi_ckd__v3_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   STA   __zpabi_ckd__v5_2
   LDA   #$20
   STA   __zpabi_ckd__v1_2
   LDA   #$46
   STA   __zpabi_ckd__v2_0
   LDA   #$06
   STA   __zpabi_ckd__v2_1
   LDA   #$4A
   STA   __zpabi_ckd__v2_3
   LDA   #$80
   STA   __zpabi_ckd__v2_2
   STA   __zpabi_ckd__v5_3
   LDY   #$0C
   LDA   #$00
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
