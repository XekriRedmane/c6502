SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__r	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_check__4	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_check__5	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd8__8	EQU	$90
__local_ckd11__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd11__10	EQU	$92
__local_ckd8__10	EQU	$92
__local_ckd11__11	EQU	$93
__local_ckd8__r	EQU	$93
__local_ckd11__12	EQU	$94
__local_ckd11__13	EQU	$95
__local_ckd11__14	EQU	$96
__local_ckd11__15	EQU	$97
__local_ckd11__16	EQU	$98
__local_ckd11__17	EQU	$99
__local_ckd11__18	EQU	$9A
__local_ckd11__19	EQU	$9B
__local_ckd11__20	EQU	$9C
__local_ckd11__21	EQU	$9D
__local_ckd11__22	EQU	$9E
__local_ckd11__23	EQU	$9F
__local_ckd11__24	EQU	$A0
__local_ckd11__25	EQU	$A1
__local_ckd11__26	EQU	$A2
__local_ckd11__r	EQU	$A3

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17,__local_ckd11__18,__local_ckd11__19,__local_ckd11__20,__local_ckd11__21,__local_ckd11__22,__local_ckd11__23,__local_ckd11__24,__local_ckd11__25,__local_ckd11__26,__local_ckd11__r,__local_ckd11__28 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__r,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run1 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$01 weight=7
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__9
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__10
   LDA   v4+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   v2
   JSR   ckd8@run0
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd8@reroll@0:
   LDA   v4,X
   STA   HARGS+8,X
   DEX
   BPL   .ckd8@reroll@0
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd8__8
   LDA   HARGS+17
   STA   __local_ckd8__7
   LDA   HARGS+18
   STA   __local_ckd8__6
   LDA   HARGS+19
   STA   __local_ckd8__5
   LDA   HARGS+20
   STA   __local_ckd8__4
   LDA   HARGS+21
   STA   __local_ckd8__3
   LDA   HARGS+22
   STA   __local_ckd8__2
   LDA   HARGS+23
   STA   __local_ckd8__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd8__9),Y
   LDA   __local_ckd8__7
   INY
   STA   (__local_ckd8__9),Y
   LDA   __local_ckd8__6
   INY
   STA   (__local_ckd8__9),Y
   LDA   __local_ckd8__5
   INY
   STA   (__local_ckd8__9),Y
   LDA   __local_ckd8__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__8
   SBC   __local_ckd8__7
   LDA   #$FF
   SBC   __local_ckd8__6
   LDA   #$FF
   SBC   __local_ckd8__5
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r+3
   CMP   #$69
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$5E
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$57
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$A1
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

   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   RTS

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   v2
   CMP   #$03
   LDA   #$04
   ADC   #$00
   STA   HARGS
   LDA   v2
   CMP   #$05
   LDA   #$06
   ADC   #$00
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$18
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v0
   CMP   #$13
   LDA   v0+1
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   JSR   ckd10@run1
   CLC
   ADC   #$0C
   STA   __local_ckd10__0
   CMP   #$01
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   BVC   .ckd_novf@4
   LDA   #$01
.ckd_novf@4:
   DEC   __local_ckd10__0
   ORA   #$00
   BNE   .or_true@4
   LDA   __local_ckd10__0
   CMP   #$0B
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__25
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__26
   LDA   v4
   STA   __local_ckd11__24
   LDA   v4+1
   STA   __local_ckd11__23
   LDA   v4+2
   STA   __local_ckd11__22
   LDA   v4+3
   STA   __local_ckd11__21
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd11__20
   STA   __local_ckd11__19
   STA   __local_ckd11__18
   STA   __local_ckd11__1
   LDA   v4
   CMP   #$03
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   JSR   ckd10@run1
   CLC
   ADC   #$02
   STA   __local_ckd11__17
   LDA   __local_ckd11__24
   STA   HARGS
   LDA   __local_ckd11__23
   STA   HARGS+1
   LDA   __local_ckd11__22
   STA   HARGS+2
   LDA   __local_ckd11__21
   STA   HARGS+3
   LDA   __local_ckd11__20
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd11__17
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
   STA   __local_ckd11__16
   LDA   HARGS+17
   STA   __local_ckd11__15
   LDA   HARGS+18
   STA   __local_ckd11__14
   LDA   HARGS+19
   STA   __local_ckd11__13
   LDA   HARGS+20
   STA   __local_ckd11__12
   LDA   HARGS+21
   STA   __local_ckd11__11
   LDA   HARGS+22
   STA   __local_ckd11__10
   LDA   HARGS+23
   STA   __local_ckd11__9
   LDA   __local_ckd11__1
   ORA   __local_ckd11__18
   ORA   __local_ckd11__19
   ORA   __local_ckd11__20
   ORA   __local_ckd11__21
   ORA   __local_ckd11__22
   ORA   __local_ckd11__23
   ORA   __local_ckd11__24
   BEQ   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@9:
   LDA   #$01
.cmp_end@8:
   CLC
   ADC   __local_ckd11__24
   STA   HARGS+8
   LDA   __local_ckd11__23
   ADC   #$00
   STA   HARGS+9
   LDA   __local_ckd11__22
   ADC   #$00
   STA   HARGS+10
   LDA   __local_ckd11__21
   ADC   #$00
   STA   HARGS+11
   LDA   __local_ckd11__20
   ADC   #$00
   STA   HARGS+12
   LDA   __local_ckd11__19
   ADC   #$00
   STA   HARGS+13
   LDA   __local_ckd11__18
   ADC   #$00
   STA   HARGS+14
   LDA   __local_ckd11__1
   ADC   #$00
   STA   HARGS+15
   LDA   __local_ckd11__16
   STA   HARGS
   LDA   __local_ckd11__15
   STA   HARGS+1
   LDA   __local_ckd11__14
   STA   HARGS+2
   LDA   __local_ckd11__13
   STA   HARGS+3
   LDA   __local_ckd11__12
   STA   HARGS+4
   LDA   __local_ckd11__11
   STA   HARGS+5
   LDA   __local_ckd11__10
   STA   HARGS+6
   LDA   __local_ckd11__9
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd11__1
   ORA   __local_ckd11__18
   ORA   __local_ckd11__19
   ORA   __local_ckd11__20
   ORA   __local_ckd11__21
   ORA   __local_ckd11__22
   ORA   __local_ckd11__23
   ORA   __local_ckd11__24
   BEQ   .cmp_end@10
   LDA   #$01
.cmp_end@10:
   STA   __local_ckd11__1
   LDA   HARGS+23
   BNE   .cmp_true@11
   LDA   HARGS+22
   BNE   .cmp_true@11
   LDA   HARGS+21
   BNE   .cmp_true@11
   LDA   HARGS+20
   BNE   .cmp_true@11
   LDA   HARGS+19
   BNE   .cmp_true@11
   LDA   HARGS+18
   BNE   .cmp_true@11
   LDA   HARGS+17
   BNE   .cmp_true@11
   LDA   HARGS+16
   CMP   __local_ckd11__17
   BNE   .cmp_true@11
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   AND   __local_ckd11__1
   STA   __local_ckd11__1
   LDA   __local_ckd11__16
   LDY   #$00
   STA   (__local_ckd11__25),Y
   CLC
   SBC   #$7F
   LDA   __local_ckd11__15
   SBC   #$00
   LDA   __local_ckd11__14
   SBC   #$00
   LDA   __local_ckd11__13
   SBC   #$00
   LDA   __local_ckd11__12
   SBC   #$00
   LDA   __local_ckd11__11
   SBC   #$00
   LDA   __local_ckd11__10
   SBC   #$00
   LDA   __local_ckd11__9
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$E3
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

   LDA   v2
   PHA
   JSR   ckd8@run0
   JSR   mul8
   PLA
   STA   HARGS
   LDA   HARGS+2
   JSR   umul8x8
   ORA   HARGS+1
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v3
   ORA   v3+1
   ORA   v3+2
   ORA   v3+3
   ORA   v3+4
   BNE   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v0+3
   CMP   #$FF
   BNE   .jcmp_skip@16
   LDA   v0+2
   CMP   #$FF
   BNE   .jcmp_skip@16
   LDA   v0+1
   CMP   #$FF
   BNE   .jcmp_skip@16
   LDA   v0
   CMP   #$FF
   BEQ   .sx_neg@17
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   v0+3
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   TAY
   LDA   v0
   EOR   #$FF
   STA   __local_check__5
   LDA   v0+1
   EOR   #$FF
   STA   __local_check__4
   LDA   v0+2
   EOR   #$FF
   STA   __local_check__3
   LDA   v0+3
   EOR   #$FF
   STA   __local_check__2
   TYA
   EOR   #$FF
   STA   __local_check__1
   LDA   v0
   JSR   ckd8@run0
   STA   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   sdivmod32
   LDA   HARGS+11
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_check__r_3
   LDA   __local_check__5
   SEC
   SBC   HARGS+8
   TAY
   LDA   __local_check__4
   SBC   HARGS+9
   STA   __local_check__r_0
   LDA   __local_check__3
   SBC   HARGS+10
   STA   __local_check__r_1
   LDA   __local_check__2
   SBC   HARGS+11
   STA   __local_check__r_2
   LDA   __local_check__1
   SBC   __local_check__r_3
   AND   #$03
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_check__r_3
   TYA
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v5
   STA   HARGS+4
   LDX   #$03
.check@reroll@1:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   #$07
   CMP   HARGS+12
   LDA   #$00
   SBC   HARGS+13
   LDA   #$00
   SBC   HARGS+14
   LDA   #$00
   SBC   HARGS+15
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   ckd10@run1
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__r_2
   LDA   #$00
   SBC   #$00
   ORA   __local_check__r_2
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v2
   BNE   .if_end@22
   LDA   v1+1
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__r_1
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   v3+4
   CMP   __local_check__r_3
   BNE   .cmp_true@24
   LDA   v3+3
   CMP   __local_check__r_2
   BNE   .cmp_true@24
   LDA   v3+2
   CMP   __local_check__r_1
   BNE   .cmp_true@24
   LDA   v3+1
   CMP   v1+1
   BNE   .cmp_true@24
   LDA   v3
   LDX   #$00
   CMP   v1
   BEQ   .cmp_end@25
.cmp_true@24:
   LDX   #$01
.cmp_end@25:
   STX   __local_check__r_2
   LDA   v4
   ORA   v4+1
   ORA   v4+2
   ORA   v4+3
   BEQ   .and_false@20
   LDA   #$01
.and_false@20:
.and_end@21:
   STA   __local_check__r_3
   LDA   __local_check__r_2
   CMP   __local_check__r_3
   BNE   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   v0+3
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   __local_check__r_3
   LDA   v3
   SEC
   SBC   v0
   STA   __local_check__0
   LDA   v3+1
   SBC   v0+1
   STA   __local_check__r_0
   LDA   v3+2
   SBC   v0+2
   STA   __local_check__r_1
   LDA   v3+3
   SBC   v0+3
   STA   __local_check__r_2
   LDA   v3+4
   SBC   __local_check__r_3
   AND   #$03
   LDX   __local_check__0
   STX   __local_check__5
   LDX   __local_check__r_0
   STX   __local_check__4
   LDX   __local_check__r_1
   STX   __local_check__3
   LDX   __local_check__r_2
   STX   __local_check__2
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_check__1
   LDA   v0+3
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_check__r_3
   LDA   __local_check__5
   SEC
   SBC   v0
   STA   __local_check__0
   LDA   __local_check__4
   SBC   v0+1
   STA   __local_check__r_0
   LDA   __local_check__3
   SBC   v0+2
   STA   __local_check__r_1
   LDA   __local_check__2
   SBC   v0+3
   STA   __local_check__r_2
   LDA   __local_check__1
   SBC   __local_check__r_3
   AND   #$03
   LDX   __local_check__0
   STX   __local_check__2
   LDX   __local_check__r_0
   STX   __local_check__1
   LDX   __local_check__r_1
   STX   __local_check__0
   LDX   __local_check__r_2
   STX   __local_check__r_0
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_check__r_1
   LDA   v0+3
   BNE   .cmp_true@31
   LDA   v0+2
   BNE   .cmp_true@31
   LDA   v0+1
   BNE   .cmp_true@31
   LDA   v0
   CMP   v2
   BNE   .cmp_true@31
   LDA   #$00
   BEQ   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   ORA   v4
   STA   __local_check__r_2
   LDA   __local_check__r_1
   BNE   .if_end@23
   LDA   __local_check__r_0
   BNE   .if_end@23
   LDA   __local_check__0
   BNE   .if_end@23
   LDA   __local_check__1
   BNE   .if_end@23
   LDA   __local_check__2
   CMP   __local_check__r_2
   BNE   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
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
   DC.L  $FFFFFFFF

v1:
   DC.W  $0001

v3:
   DC.B  $DF
   DC.B  $7C
   DC.B  $C5
   DC.B  $33
   DC.B  $01

v4:
   DC.L  $695E57A1

v5:
   DC.B  $7F

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v2
   RTS
