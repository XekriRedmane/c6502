SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v4	EQU	$26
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
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_check__4	EQU	$8E
__local_ckd10__6	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_check__5	EQU	$8F
__local_ckd10__7	EQU	$8F
__local_ckd11__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd11__r	EQU	$92
__local_ckd8__r	EQU	$92
__local_ckd10__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r,__local_ckd11__11 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__r,__local_ckd9__7 indirect=false in_cycle=false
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
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v4 size=1 at=auto def=true init=$01 weight=7
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__8
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__9
   LDX   #$03
.ckd8@reroll@0:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .ckd8@reroll@0
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd8@reroll@1:
   LDA   v5,X
   STA   HARGS+8,X
   DEX
   BPL   .ckd8@reroll@1
   TYA
   STA   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd8__7
   LDA   HARGS+17
   STA   __local_ckd8__6
   LDA   HARGS+18
   STA   __local_ckd8__5
   LDA   HARGS+19
   STA   __local_ckd8__4
   LDA   HARGS+20
   STA   __local_ckd8__3
   LDA   HARGS+21
   STA   __local_ckd8__2
   LDA   HARGS+22
   STA   __local_ckd8__1
   LDA   HARGS+23
   STA   __local_ckd8__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__6
   INY
   STA   (__local_ckd8__8),Y
   LDA   __local_ckd8__7
   CLC
   SBC   #$FF
   LDA   __local_ckd8__6
   SBC   #$FF
   LDA   __local_ckd8__5
   SBC   #$00
   LDA   __local_ckd8__4
   SBC   #$00
   LDA   __local_ckd8__3
   SBC   #$00
   LDA   __local_ckd8__2
   SBC   #$00
   LDA   __local_ckd8__1
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$78
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$24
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

   LDA   v4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__2
   LDA   v4
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd9__0
   LDA   v4
   CLC
   ADC   v4
   STA   __local_ckd9__1
   LDA   __local_ckd9__2
   ADC   __local_ckd9__0
   BMI   .or_true@2
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$02
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__9
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__10
   LDA   v5+3
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd10@reroll@0:
   LDA   v5,X
   STA   HARGS,X
   DEX
   BPL   .ckd10@reroll@0
   LDA   #$04
   STA   HARGS+8
   JSR   asl64
   LDA   HARGS+9
   STA   __local_ckd10__8
   LDA   HARGS+10
   STA   __local_ckd10__7
   LDA   HARGS+11
   STA   __local_ckd10__6
   LDA   HARGS+12
   STA   __local_ckd10__5
   LDA   HARGS+13
   STA   __local_ckd10__4
   LDA   HARGS+14
   STA   __local_ckd10__3
   LDA   HARGS+15
   STA   __local_ckd10__2
   LDA   HARGS+16
   STA   __local_ckd10__0
   LDA   HARGS+9
   LDY   #$00
   STA   (__local_ckd10__9),Y
   LDA   __local_ckd10__7
   INY
   STA   (__local_ckd10__9),Y
   CMP   #$80
   LDA   __local_ckd10__6
   SBC   #$FF
   LDA   __local_ckd10__5
   SBC   #$FF
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   LDA   __local_ckd10__0
   SBC   #$FF
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__8
   LDA   #$7F
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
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
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$F0
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$06
   CLC
   ADC   v5
   STA   __local_ckd11__7
   LDA   #$50
   ADC   v5+1
   STA   __local_ckd11__6
   LDA   #$00
   ADC   v5+2
   TAY
   LDA   #$00
   ADC   v5+3
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__0
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__7
   CLC
   SBC   #$FF
   LDA   __local_ckd11__6
   SBC   #$FF
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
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
   LDA   __local_ckd11__r+1
   CMP   #$50
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$05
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
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__r_3
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   TAY
   TAX
   LDA   v4
   CMP   v2
   LDA   __local_check__r_3
   SBC   v2+1
   TYA
   SBC   v2+2
   TXA
   SBC   v2+3
   BVC   .jcmp_novf@12
   EOR   #$80
.jcmp_novf@12:
   BMI   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDX   #$02
.check@reroll@0:
   LDA   v1,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   LDX   #$03
.check@reroll@1:
   LDA   v5,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   LDA   v1+3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+15
   CMP   v5+3
   BNE   .thread@0
   LDA   HARGS+14
   CMP   v5+2
   BNE   .thread@0
   LDA   HARGS+13
   CMP   v5+1
   BNE   .thread@0
   LDA   HARGS+12
   CMP   v5
   BEQ   .cmp_true@13
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@14
.cmp_true@13:
   LDA   #$01
.cmp_end@14:
   ORA   v1
   STA   __local_check__r_0
   LDA   v1+3
   BNE   .jcmp_skip@16
   LDA   v1+2
   BNE   .jcmp_skip@16
   LDA   v1+1
   BNE   .jcmp_skip@16
   LDA   __local_check__r_0
   CMP   #$02
   BEQ   .if_end@13
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v4
   LSR
   LDA   #$00
   ROR
   SEC
   SBC   v4
   STA   __local_check__5
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__4
   LDA   v4
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_check__r_1
   LDA   v4
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_check__r_3
   LDA   v4
   SEC
   SBC   v4
   STA   __local_check__3
   LDA   __local_check__r_1
   SBC   __local_check__r_3
   STA   __local_check__2
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   TAY
   TAX
   LDA   v2
   ORA   v2
   STA   __local_check__r_0
   LDA   v2+1
   ORA   v2+1
   STA   __local_check__r_1
   LDA   v2+2
   ORA   v2+2
   STA   __local_check__r_2
   LDA   v2+3
   ORA   v2+3
   STA   __local_check__r_3
   LDA   __local_check__3
   CMP   __local_check__r_0
   LDA   __local_check__2
   SBC   __local_check__r_1
   TYA
   SBC   __local_check__r_2
   TXA
   SBC   __local_check__r_3
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__r_3
   LDA   __local_check__4
   BNE   .if_end@14
   LDA   __local_check__5
   CMP   __local_check__r_3
   BNE   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v5
   STA   HARGS
   STA   HARGS+4
   LDA   v5+1
   STA   HARGS+1
   STA   HARGS+5
   LDA   v5+2
   STA   HARGS+2
   STA   HARGS+6
   LDA   v5+3
   STA   HARGS+3
   STA   HARGS+7
   JSR   mul32
   LDA   #$01
   AND   HARGS+8
   STA   HARGS+4
   LDX   #$03
.check@reroll@2:
   LDA   v1,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@2
   JSR   asl32
   LDA   HARGS+8
   BNE   .jcmp_skip@29
   LDA   HARGS+7
   BNE   .jcmp_skip@29
   LDA   HARGS+6
   BNE   .jcmp_skip@29
   LDA   HARGS+5
   CMP   #$04
   BEQ   .if_end@17
.jcmp_skip@29:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   SEC
   LDA   #$00
   SBC   v5
   STA   __local_check__r_2
   LDA   #$00
   SBC   v5+1
   BNE   .jcmp_skip@30
   LDA   __local_check__r_2
   CMP   #$01
   BEQ   .if_end@18
.jcmp_skip@30:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v3
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_check__r_1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   v0
   SEC
   SBC   v3
   TAY
   LDA   v0+1
   SBC   __local_check__r_1
   TAX
   LDA   v0+2
   SBC   __local_check__r_2
   PHA
   LDA   v0+3
   SBC   __local_check__r_3
   STA   __local_check__r_3
   TYA
   EOR   #$FF
   STA   __local_check__r_0
   TXA
   EOR   #$FF
   STA   __local_check__r_1
   PLA
   EOR   #$FF
   TAY
   LDA   __local_check__r_3
   EOR   #$FF
   TAX
   LDA   __local_check__r_0
   CMP   v1
   LDA   __local_check__r_1
   SBC   v1+1
   TYA
   SBC   v1+2
   TXA
   SBC   v1+3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   v1+3
   BNE   .jcmp_skip@35
   LDA   v1+2
   BNE   .jcmp_skip@35
   LDA   v1+1
   BNE   .jcmp_skip@35
   LDA   v1
   CMP   #$02
   BEQ   .if_end@20
.jcmp_skip@35:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   #$BA
   STA   HARGS
   LDA   #$DC
   STA   HARGS+1
   LDA   #$FE
   STA   HARGS+2
   LDA   #$FF
   STA   HARGS+3
   LDX   #$03
.check@reroll@3:
   LDA   v2,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@3
   JSR   mul32
   LDA   v5
   SEC
   SBC   v1
   STA   __local_check__r_0
   LDA   v5+1
   SBC   v1+1
   STA   __local_check__r_1
   LDA   v5+2
   SBC   #$00
   STA   __local_check__r_2
   LDA   v5+3
   SBC   #$00
   STA   __local_check__r_3
   LDA   HARGS+11
   CMP   __local_check__r_3
   BNE   .if_end@21
   LDA   HARGS+10
   CMP   __local_check__r_2
   BNE   .if_end@21
   LDA   HARGS+9
   CMP   __local_check__r_1
   BNE   .if_end@21
   LDA   HARGS+8
   CMP   __local_check__r_0
   BNE   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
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
   DC.L  $822A87DC

v1:
   DC.L  $00000002

v2:
   DC.L  $00000001

v3:
   DC.B  $01

v5:
   DC.L  $FFFFFFFF

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v4
   RTS
