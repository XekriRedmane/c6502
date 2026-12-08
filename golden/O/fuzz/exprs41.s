SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v4	EQU	$26
v3	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__0	EQU	$86
__local_ckd__0	EQU	$86
__local_check__1	EQU	$87
__local_check__2	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__3	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__4	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__5	EQU	$8B
__local_check__6	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_check__7	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_check__8	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd8__r	EQU	$8E
__local_check__9	EQU	$8F
__local_ckd11__7	EQU	$8F
__local_ckd10__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd11__r	EQU	$92
__local_ckd10__11	EQU	$93
__local_ckd10__12	EQU	$94
__local_ckd10__13	EQU	$95
__local_ckd10__14	EQU	$96
__local_ckd10__15	EQU	$97
__local_ckd10__16	EQU	$98
__local_ckd10__17	EQU	$99
__local_ckd10__18	EQU	$9A
__local_ckd10__19	EQU	$9B
__local_ckd10__r	EQU	$9C

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18,__local_ckd10__19,__local_ckd10__r,__local_ckd10__21 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v4 size=1 at=auto def=true init=$0F weight=7
; zp v3 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=30
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__4
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__5
   LDA   v3
   STA   HARGS+4
   LDA   #$80
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$00
   STA   HARGS
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd8__2
   LDA   HARGS+10
   STA   __local_ckd8__1
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__4),Y
   CMP   #$80
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__1
   SBC   #$FF
   LDA   __local_ckd8__0
   EOR   #$80
   SBC   #$7F
   BCC   .or_true@0
   LDA   __local_ckd8__r
   BNE   .or_true@0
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

   LDA   v4
   SEC
   SBC   #$01
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$07
   STA   __local_ckd9__2
   LDA   v4
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd9__0
   LDA   __local_ckd9__2
   SEC
   SBC   v4
   STA   __local_ckd9__1
   LDA   #$00
   SBC   __local_ckd9__0
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$F9
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__18
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__19
   LDA   v3
   STA   __local_ckd10__17
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd10__1
   LDA   __local_ckd10__17
   LSR
   LDA   #$00
   ROR
   STA   __local_ckd10__16
   LDA   #$00
   SEC
   SBC   __local_ckd10__17
   STA   __local_ckd10__15
   LDA   #$00
   SBC   __local_ckd10__1
   STA   __local_ckd10__14
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__13
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__12
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__11
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__10
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__9
   BCS   .carry_inc@0
   DEC   __local_ckd10__16
.carry_inc@0:
   LDA   __local_ckd10__1
   ORA   __local_ckd10__17
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@6:
   LDA   #$01
.cmp_end@5:
   CLC
   ADC   __local_ckd10__17
   STA   HARGS+8
   LDA   __local_ckd10__1
   ADC   #$00
   STA   HARGS+9
   JSR   ckd10@run0
   STA   HARGS+10
   JSR   ckd10@run0
   STA   HARGS+11
   JSR   ckd10@run0
   STA   HARGS+12
   JSR   ckd10@run0
   STA   HARGS+13
   JSR   ckd10@run0
   STA   HARGS+14
   JSR   ckd10@run0
   STA   HARGS+15
   LDA   __local_ckd10__15
   STA   HARGS
   LDA   __local_ckd10__14
   STA   HARGS+1
   LDA   __local_ckd10__13
   STA   HARGS+2
   LDA   __local_ckd10__12
   STA   HARGS+3
   LDA   __local_ckd10__11
   STA   HARGS+4
   LDA   __local_ckd10__10
   STA   HARGS+5
   LDA   __local_ckd10__9
   STA   HARGS+6
   LDA   __local_ckd10__16
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd10__1
   ORA   __local_ckd10__17
   BEQ   .cmp_end@7
   LDA   #$01
.cmp_end@7:
   STA   __local_ckd10__1
   LDA   HARGS+23
   CMP   #$7F
   BNE   .cmp_true@8
   LDA   HARGS+22
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+21
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+20
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+19
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+18
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+17
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   HARGS+16
   CMP   #$FF
   BNE   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__15
   EOR   #$FF
   SEC
   SBC   #$FF
   LDY   #$00
   STA   (__local_ckd10__18),Y
   LDA   __local_ckd10__15
   CLC
   SBC   #$80
   LDA   __local_ckd10__14
   SBC   #$00
   LDA   __local_ckd10__13
   SBC   #$00
   LDA   __local_ckd10__12
   SBC   #$00
   LDA   __local_ckd10__11
   SBC   #$00
   LDA   __local_ckd10__10
   SBC   #$00
   LDA   __local_ckd10__9
   SBC   #$00
   LDA   __local_ckd10__16
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   v4
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_ckd11__1
   LDA   v5
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_ckd11__0
   LDA   v4
   CLC
   ADC   v5
   STA   __local_ckd11__7
   LDA   __local_ckd11__1
   ADC   __local_ckd11__0
   STA   __local_ckd11__6
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_ckd11__r+7
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   BMI   .or_true@6
   LDA   __local_ckd11__r+7
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$0F
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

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

   LDA   v4
   CMP   #$0F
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
   LDA   v2
   CLC
   ADC   #$FF
   TAY
   LDA   v2+1
   ADC   #$FF
   TAX
   LDA   v2+2
   ADC   #$FF
   PHA
   LDA   v2+3
   ADC   #$3F
   AND   #$3F
   STA   __local_check__0
   TYA
   CMP   #$7F
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   BCS   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v3
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__0
   LDA   #$FF
   CLC
   ADC   v3
   STA   __local_check__1
   LDA   #$FF
   ADC   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@19
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@14
.jcmp_skip@19:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v5+1
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_check__9
   STA   __local_check__8
   STA   __local_check__7
   AND   #$03
   STA   __local_check__6
   LDA   v2
   SEC
   SBC   v0
   TAY
   LDA   v2+1
   SBC   v0+1
   STA   __local_check__4
   LDA   v2+2
   SBC   v0+2
   STA   __local_check__3
   LDA   v2+3
   SBC   v0+3
   STA   __local_check__2
   LDA   #$00
   SBC   v0+4
   STA   __local_check__1
   LDA   #$00
   SBC   v0+5
   AND   #$03
   STA   __local_check__0
   TYA
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .and_false@15
   LDA   #$01
.and_false@15:
.and_end@16:
   STA   __local_check__5
   LDY   #$00
   LDA   v5
   CMP   __local_check__5
   LDA   v5+1
   SBC   #$00
   LDA   __local_check__9
   SBC   #$00
   LDA   __local_check__8
   SBC   #$00
   LDA   __local_check__7
   SBC   #$00
   LDA   __local_check__6
   SBC   #$00
   TYA
   ROL
   CMP   #$01
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$FF
   EOR   v1
   STA   __local_check__9
   LDA   #$FF
   EOR   v1+1
   STA   __local_check__8
   TYA
   EOR   v1+2
   STA   __local_check__7
   TYA
   EOR   v1+3
   STA   __local_check__6
   TYA
   EOR   v1+4
   STA   __local_check__5
   TYA
   EOR   v1+5
   STA   __local_check__4
   LDA   v4
   BMI   .sx_neg@22
   TYA
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__2
   BMI   .sx_neg@24
   TYA
   JMP   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_check__1
   AND   #$3F
   CMP   v2+3
   BNE   .thread@0
   LDA   __local_check__1
   CMP   v2+2
   BNE   .thread@0
   LDA   __local_check__2
   CMP   v2+1
   BNE   .thread@0
   LDA   v4
   CMP   v2
   BEQ   .cmp_true@26
.thread@0:
   TYA
   JMP   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   STA   HARGS+8
   TYA
   STA   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STA   HARGS+13
   LDA   __local_check__9
   STA   HARGS
   LDA   __local_check__8
   STA   HARGS+1
   LDA   __local_check__7
   STA   HARGS+2
   LDA   __local_check__6
   STA   HARGS+3
   LDA   __local_check__5
   STA   HARGS+4
   LDA   __local_check__4
   STA   HARGS+5
   TYA
   JSR   check@run1
   JSR   mul64
   LDA   HARGS+16
   ORA   HARGS+17
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v4
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_check__4
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   LDX   v4
   STX   HARGS+8
   LDX   __local_check__4
   STX   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   AND   #$03
   STA   HARGS+13
   LDX   #$05
.check@reroll@0:
   LDA   v1,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   JSR   check@run1
   JSR   udivmod64
   LDA   HARGS+29
   BNE   .jcmp_skip@33
   LDA   HARGS+28
   BNE   .jcmp_skip@33
   LDA   HARGS+27
   BNE   .jcmp_skip@33
   LDA   HARGS+26
   BNE   .jcmp_skip@33
   LDA   HARGS+25
   BNE   .jcmp_skip@33
   LDA   HARGS+24
   CMP   #$02
   BEQ   .if_end@19
.jcmp_skip@33:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   #$FF
   STA   __local_check__0
   STA   __local_check__1
   LDX   v2
   BEQ   .shift_done@35
.shift_loop@34:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@34
.shift_done@35:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@22
   LDA   v1
   ORA   v1+1
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   v4
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_check__2
   LDA   v2
   CMP   v2
   LDA   v2+1
   SBC   v2+1
   LDA   v2+2
   SBC   v2+2
   LDA   v2+3
   SBC   v2+3
   LDA   #$00
   ROL
   EOR   v4
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@38
   LDA   __local_check__1
   CMP   #$F2
   BEQ   .if_end@23
.jcmp_skip@38:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v0:
   DC.B  $0F
   DS.B  5

v1:
   DS.B  5
   DC.B  $02

v2:
   DS.B  4

v5:
   DC.W  $8000

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v3
   LDA   #$0F
   STA   v4
   RTS
