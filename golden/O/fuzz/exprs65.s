SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_ckd__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_ckd__v2_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_ckd__v4	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_ckd8__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v3_2	EQU	$84
__zpabi_ckd8__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_ckd10__v3_0	EQU	$85
__zpabi_ckd9__v3_0	EQU	$85
__zpabi_ckd__v3_0	EQU	$85
__zpabi_check__v4	EQU	$86
__zpabi_ckd10__v3_1	EQU	$86
__zpabi_ckd9__v3_1	EQU	$86
__zpabi_ckd__v3_1	EQU	$86
__zpabi_check__v5_0	EQU	$87
__zpabi_ckd10__v3_2	EQU	$87
__zpabi_ckd9__v3_2	EQU	$87
__zpabi_ckd__v3_2	EQU	$87
__zpabi_check__v5_1	EQU	$88
__zpabi_ckd10__v3_3	EQU	$88
__zpabi_ckd9__v3_3	EQU	$88
__zpabi_ckd__v3_3	EQU	$88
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
__local_ckd__v0_1	EQU	$91
__local_check__3	EQU	$92
__local_ckd__v0_0	EQU	$92
__local_check__v0_1	EQU	$93
__local_ckd10__v0_1	EQU	$93
__local_ckd11__v0_1	EQU	$93
__local_ckd8__v4	EQU	$93
__local_ckd9__0	EQU	$93
__local_check__v0_0	EQU	$94
__local_ckd10__v0_0	EQU	$94
__local_ckd11__0	EQU	$94
__local_ckd8__0	EQU	$94
__local_ckd9__v0_1	EQU	$94
__local_ckd10__0	EQU	$95
__local_ckd11__1	EQU	$95
__local_ckd8__1	EQU	$95
__local_ckd9__1	EQU	$95
__local_ckd10__1	EQU	$96
__local_ckd8__2	EQU	$96
__local_ckd10__2	EQU	$97
__local_ckd11__3	EQU	$97
__local_ckd8__3	EQU	$97
__local_ckd9__3	EQU	$97
__local_ckd10__3	EQU	$98
__local_ckd11__4	EQU	$98
__local_ckd8__4	EQU	$98
__local_ckd9__4	EQU	$98
__local_ckd10__4	EQU	$99
__local_ckd11__r	EQU	$99
__local_ckd8__5	EQU	$99
__local_ckd9__r	EQU	$99
__local_ckd10__r	EQU	$9A
__local_ckd8__r	EQU	$9A

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,
; def ckd params=__zpabi_ckd__v0_0,__zpabi_ckd__v0_1,__zpabi_ckd__v1,__zpabi_ckd__v2_0,__zpabi_ckd__v2_1,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3,__zpabi_ckd__v4,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v0_1,__local_ckd__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,
; def ckd10 params=__zpabi_ckd10__v0_0,__zpabi_ckd10__v0_1,__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 locals=__local_ckd10__v0_1,__local_ckd10__v0_0,__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r indirect=false in_cycle=false param_regs=A,X,,,,
; def ckd11 params=__zpabi_ckd11__v0_0,__zpabi_ckd11__v0_1 locals=__local_ckd11__v0_1,__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false param_regs=A,X
; def ckd8 params=__zpabi_ckd8__v4,__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 locals=__local_ckd8__v4,__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7 indirect=false in_cycle=false param_regs=A,,
; def ckd9 params=__zpabi_ckd9__v0_0,__zpabi_ckd9__v0_1,__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 locals=__local_ckd9__0,__local_ckd9__v0_1,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12 indirect=false in_cycle=false param_regs=A,X,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v3_2,__zpabi_ckd__v3_3 member=ckd10:__zpabi_ckd10__v3_0,__zpabi_ckd10__v3_1,__zpabi_ckd10__v3_2,__zpabi_ckd10__v3_3 member=ckd9:__zpabi_ckd9__v3_0,__zpabi_ckd9__v3_1,__zpabi_ckd9__v3_2,__zpabi_ckd9__v3_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd9
; share member=ckd:__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 member=ckd8:__zpabi_ckd8__v5_0,__zpabi_ckd8__v5_1 forward=ckd>ckd8
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd8@run0@run1 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDX   #<__local_ckd8__r
   STX   __local_ckd8__4
   LDX   #>__local_ckd8__r
   STX   __local_ckd8__5
   SEC
   SBC   #$0E
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$09
   STA   __local_ckd8__v4
   LDA   __zpabi_ckd8__v5_1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_ckd8__v5_0
   STA   HARGS
   LDA   __zpabi_ckd8__v5_1
   STA   HARGS+1
   LDA   __local_ckd8__v4
   JSR   ckd8@run0
   STA   __local_ckd8__3
   LDA   HARGS+9
   STA   __local_ckd8__2
   LDA   HARGS+10
   STA   __local_ckd8__1
   LDA   HARGS+11
   STA   __local_ckd8__v4
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__2
   INY
   STA   (__local_ckd8__4),Y
   CMP   #$80
   LDA   __local_ckd8__1
   SBC   #$FF
   LDA   __local_ckd8__v4
   SBC   #$FF
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__0
   LDA   #$FF
   CMP   __local_ckd8__3
   LDA   #$7F
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__1
   LDA   #$00
   SBC   __local_ckd8__v4
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__0
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$F7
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

   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   JSR   ckd8@run0@run1
   LDA   HARGS+8
   RTS

ckd8@run0@run1:
   SUBROUTINE

   STA   HARGS+6
   STA   HARGS+7
   JMP   mul32

ckd9:
   SUBROUTINE

   STA   HARGS+4
   LDA   #<__local_ckd9__r
   STA   __local_ckd9__3
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__4
   LDA   __zpabi_ckd9__v3_0
   CMP   #$02
   LDA   __zpabi_ckd9__v3_1
   SBC   #$00
   LDA   __zpabi_ckd9__v3_2
   SBC   #$00
   LDA   __zpabi_ckd9__v3_3
   SBC   #$00
   LDA   #$0D
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+6
   STA   HARGS+7
   STX   HARGS+5
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd9__1
   LDA   HARGS+10
   STA   __local_ckd9__v0_1
   LDA   HARGS+11
   STA   __local_ckd9__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__v0_1
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__3),Y
   LDA   #$00
   INY
   STA   (__local_ckd9__3),Y
   INY
   STA   (__local_ckd9__3),Y
   INY
   STA   (__local_ckd9__3),Y
   INY
   STA   (__local_ckd9__3),Y
   LDA   __local_ckd9__r+7
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$0E
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDY   #<__local_ckd10__r
   STY   __local_ckd10__3
   LDY   #>__local_ckd10__r
   STY   __local_ckd10__4
   CMP   #$0D
   TXA
   SBC   #$00
   LDA   #$13
   ADC   #$00
   STA   __local_ckd10__v0_1
   LDA   __zpabi_ckd10__v3_1
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_ckd10__v3_0
   STA   HARGS
   LDA   __zpabi_ckd10__v3_1
   STA   HARGS+1
   LDA   __local_ckd10__v0_1
   JSR   ckd8@run0
   STA   __local_ckd10__2
   LDA   HARGS+9
   STA   __local_ckd10__1
   LDA   HARGS+10
   STA   __local_ckd10__0
   LDA   HARGS+11
   STA   __local_ckd10__v0_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__3),Y
   CMP   #$80
   LDA   __local_ckd10__1
   SBC   #$FF
   LDA   __local_ckd10__0
   SBC   #$FF
   LDA   __local_ckd10__v0_1
   SBC   #$FF
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__v0_0
   LDA   #$7F
   CMP   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__1
   LDA   #$00
   SBC   __local_ckd10__0
   LDA   #$00
   SBC   __local_ckd10__v0_1
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__v0_0
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$0A
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   STA   HARGS+4
   LDA   #<__local_ckd11__r
   STA   __local_ckd11__3
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #$01
   STA   HARGS
   LDA   #$80
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   STA   HARGS+3
   STX   HARGS+5
   LDA   #$00
   JSR   ckd8@run0@run1
   LDA   HARGS+9
   STA   __local_ckd11__1
   LDA   HARGS+10
   STA   __local_ckd11__0
   LDA   HARGS+11
   STA   __local_ckd11__v0_1
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__3),Y
   LDA   __local_ckd11__1
   INY
   STA   (__local_ckd11__3),Y
   CMP   #$80
   LDA   __local_ckd11__0
   SBC   #$FF
   LDA   __local_ckd11__v0_1
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$80
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$01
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
   LDA   __zpabi_ckd__v4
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
   LDX   __local_ckd__v0_1
   LDA   __local_ckd__v0_0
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
   CPY   #$01
   BNE   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDY   #$FF
   STY   HARGS
   INY
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   LDA   __local_check__v0_0
   STA   HARGS+4
   STX   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+12,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   __zpabi_check__v2_0
   CMP   #$02
   LDA   __zpabi_check__v2_1
   SBC   #$00
   LDA   #$00
   ROL
   JSR   ckd8@run0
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
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   __local_check__3
   CMP   #$FF
   BEQ   .if_end@13
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   #$07
   ORA   __zpabi_check__v2_0
   EOR   #$FF
   STA   __local_check__1
   LDA   __zpabi_check__v2_1
   EOR   #$FF
   STA   __local_check__0
   LDA   #$FF
   CLC
   ADC   __local_check__1
   STA   __local_check__3
   LDA   #$7F
   ADC   __local_check__0
   STA   __local_check__2
   LDA   #$00
   ADC   #$00
   STA   __local_check__1
   LDA   #$00
   ADC   #$00
   BNE   .jcmp_skip@10
   LDA   __local_check__1
   BNE   .jcmp_skip@10
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__3
   CMP   #$F7
   BEQ   .if_end@14
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   __zpabi_check__v4
   CMP   #$FF
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   __zpabi_check__v5_1
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v5_0
   CMP   #$FF
   BEQ   .vthread@0
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
   LDA   __zpabi_check__v5_0
.vthread@0:
   AND   __local_check__v0_0
   TAY
   LDA   __zpabi_check__v5_1
   AND   __local_check__v0_1
   TAX
   TYA
   CMP   #$FF
   TXA
   SBC   #$FF
   LDA   #$00
   ROL
   TAX
   LDA   #$07
   CPX   #$00
   BEQ   .if_end@19
.shift_loop@12:
   LSR
   DEX
   BNE   .shift_loop@12
   CMP   #$07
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
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   LDA   #$80
   STA   __zpabi_check__v2_1
   LDA   #$0E
   STA   __zpabi_check__v3_0
   LDA   #$FF
   STA   __zpabi_check__v4
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$01
   TYA
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$00
   STA   __zpabi_ckd__v2_0
   STA   __zpabi_ckd__v3_1
   STA   __zpabi_ckd__v3_2
   STA   __zpabi_ckd__v3_3
   LDA   #$80
   STA   __zpabi_ckd__v2_1
   LDA   #$0E
   STA   __zpabi_ckd__v3_0
   LDA   #$FF
   STA   __zpabi_ckd__v4
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDX   #$00
   LDY   #$01
   TYA
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
