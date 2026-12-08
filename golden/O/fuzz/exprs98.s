SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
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
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__r	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__r	EQU	$8C
__local_ckd11__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd11__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd11__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd11__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd11__r	EQU	$93
__local_ckd8__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__r,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17,__local_ckd11__18 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__r,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17,__local_ckd8__18 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__r,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run2 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run3 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.bss local=false zero=true
; item v3 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=25
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v5
   CMP   #$0D
   JSR   ckd8@run0
   LDA   #$0C
   ADC   #$00
   CLC
   ADC   #$FF
   STA   __local_ckd8__8
   LDA   #$00
   ADC   #$FF
   STA   __local_ckd8__7
   JSR   ckd8@run2
   STA   __local_ckd8__6
   JSR   ckd8@run2
   STA   __local_ckd8__5
   JSR   ckd8@run2
   STA   __local_ckd8__4
   JSR   ckd8@run2
   STA   __local_ckd8__3
   JSR   ckd8@run2
   STA   __local_ckd8__2
   JSR   ckd8@run2
   STA   __local_ckd8__1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd8__7
   STA   __local_ckd8__r+1
   LDA   __local_ckd8__6
   STA   __local_ckd8__r+2
   LDA   __local_ckd8__5
   STA   __local_ckd8__r+3
   LDA   __local_ckd8__4
   STA   __local_ckd8__r+4
   LDA   __local_ckd8__3
   STA   __local_ckd8__r+5
   LDA   __local_ckd8__2
   STA   __local_ckd8__r+6
   LDA   __local_ckd8__1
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
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__8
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

ckd8@run2:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd8@run0:
   SUBROUTINE

   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__2
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__3
   LDA   v5
   CMP   #$06
   JSR   ckd8@run0
   LDA   #$11
   ADC   #$00
   LDY   #$00
   STY   HARGS
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd9__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd9__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   INY
   STA   (__local_ckd9__2),Y
   LDA   __local_ckd9__r
   ORA   __local_ckd9__r+1
   ORA   __local_ckd9__r+2
   ORA   __local_ckd9__r+3
   ORA   __local_ckd9__r+4
   ORA   __local_ckd9__r+5
   ORA   __local_ckd9__r+6
   ORA   __local_ckd9__r+7
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__2
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__3
   LDA   v5
   CMP   #$05
   JSR   ckd8@run0
   LDA   #$06
   ADC   #$00
   STA   __local_ckd10__1
   LDA   v2
   CMP   #$05
   LDA   v2+1
   SBC   #$00
   LDA   v2+2
   SBC   #$00
   LDA   v2+3
   SBC   #$00
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$11
   STA   HARGS+1
   LDA   __local_ckd10__1
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   LDY   #$00
   STA   (__local_ckd10__2),Y
   LDA   __local_ckd10__r
   CMP   #$77
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$FF
   SEC
   SBC   v5
   STA   __local_ckd11__8
   LDA   #$FF
   SBC   v5+1
   STA   __local_ckd11__7
   LDA   #$00
   SBC   v5+2
   STA   __local_ckd11__6
   LDA   #$00
   SBC   v5+3
   STA   __local_ckd11__5
   JSR   ckd11@run3
   STA   __local_ckd11__4
   JSR   ckd11@run3
   STA   __local_ckd11__3
   JSR   ckd11@run3
   STA   __local_ckd11__2
   JSR   ckd11@run3
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd11__7
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__6
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__5
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__4
   STA   __local_ckd11__r+4
   LDA   __local_ckd11__3
   STA   __local_ckd11__r+5
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+6
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+7
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+7
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$FE
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$F9
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$83
   BNE   .or_true@6
   LDA   __local_ckd11__8
   CMP   #$D4
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run3:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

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
   ORA   v4+1
   ORA   v4+2
   ORA   v4+3
   ORA   v4+4
   ORA   v4+5
   BEQ   .check@jthread@0
   LDA   v1
   ORA   v1+1
   ORA   v1+2
   ORA   v1+3
   BNE   .vthread@0
.check@jthread@0:
   LDA   v1
   CMP   v1
   LDA   v1+1
   SBC   v1+1
   LDA   v1+2
   SBC   v1+2
   LDA   v1+3
   SBC   v1+3
   BCC   .check@ssa_block@5
.vthread@0:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@16
.check@ssa_block@5:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@16:
   STA   __local_check__fail_1
   LDA   v0+3
   ORA   #$80
   TAY
   LDA   v0
   CMP   v4
   LDA   v0+1
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   TYA
   SBC   #$00
   JSR   ckd11@run3
   JSR   ckd11@run3
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__r_3
   LDA   #$00
   CMP   v3+6
   BNE   .cmp_true@4
   CMP   v3+5
   BNE   .cmp_true@4
   CMP   v3+4
   BNE   .cmp_true@4
   LDA   v5+3
   CMP   v3+3
   BNE   .cmp_true@4
   LDA   v5+2
   CMP   v3+2
   BNE   .cmp_true@4
   LDA   v5+1
   CMP   v3+1
   BNE   .cmp_true@4
   LDA   v5
   LDX   #$00
   CMP   v3
   BEQ   .cmp_end@5
.cmp_true@4:
   LDX   #$01
.cmp_end@5:
   STX   HARGS
   JSR   check@run1
   STA   HARGS+5
   ASL
   TYA
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$D4
   STA   HARGS+8
   TYA
   STA   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STA   HARGS+13
   ASL
   TYA
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+14
   STA   HARGS+15
   JSR   sdivmod64
   LDX   HARGS+24
   LDA   #$00
   STA   __local_check__r_2
   CPX   #$00
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_check__r_3
   ROL   __local_check__r_2
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_check__r_2
   BNE   .jcmp_skip@9
   LDA   __local_check__r_3
   CMP   #$02
   BEQ   .if_end@17
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@17:
   LDA   v4
   EOR   #$FF
   STA   __local_check__1
   LDA   v4+1
   EOR   #$FF
   STA   __local_check__0
   LDA   v4+2
   EOR   #$FF
   STA   __local_check__r_0
   LDA   v4+3
   EOR   #$FF
   STA   __local_check__r_1
   LDA   v4+4
   EOR   #$FF
   STA   __local_check__r_2
   LDA   v4+5
   EOR   #$FF
   AND   #$0F
   EOR   #$08
   SEC
   SBC   #$08
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_1
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_0
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@18
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@18:
   LDX   #$03
.check@reroll@0:
   LDA   v1,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDX   #$03
.check@reroll@1:
   LDA   v0,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   JSR   udivmod32
   LDX   #$03
.check@reroll@2:
   LDA   HARGS+8,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@2
   LDX   #$03
.check@reroll@3:
   LDA   v1,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@3
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   HARGS+8
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@19:
   LDA   v2
   ORA   v2+1
   ORA   v2+2
   ORA   v2+3
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   v4+5
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   AND   #$0F
   STA   __local_check__r_3
   LDA   v3
   SEC
   SBC   v4
   TAY
   LDA   v3+1
   SBC   v4+1
   TAX
   LDA   v3+2
   SBC   v4+2
   PHA
   LDA   v3+3
   SBC   v4+3
   STA   __local_check__r_0
   LDA   v3+4
   SBC   v4+4
   STA   __local_check__r_1
   LDA   v3+5
   SBC   v4+5
   STA   __local_check__r_2
   LDA   v3+6
   SBC   __local_check__r_3
   AND   #$0F
   STA   __local_check__r_3
   TYA
   CMP   #$FF
   TXA
   SBC   #$FF
   PLA
   SBC   #$00
   LDA   __local_check__r_0
   SBC   #$00
   LDA   __local_check__r_1
   SBC   #$00
   LDA   __local_check__r_2
   SBC   #$00
   LDA   __local_check__r_3
   SBC   #$00
   LDA   #$00
   ROL
   ASL
   ASL
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   v2+3
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   #$7D
   CMP   v2
   LDA   #$D3
   SBC   v2+1
   LDA   #$49
   SBC   v2+2
   LDA   #$90
   SBC   v2+3
   LDA   #$8D
   SBC   __local_check__r_2
   LDA   #$03
   SBC   __local_check__r_3
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   ASL
   LDA   #$00
   ROL
   STA   HARGS
   JSR   check@run1
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDX   #$03
.check@reroll@4:
   LDA   v5,X
   STA   HARGS+8,X
   DEX
   BPL   .check@reroll@4
   TYA
   STA   HARGS+12
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   v3
   AND   HARGS+16
   TAY
   LDA   v3+1
   AND   HARGS+17
   STA   __local_check__1
   LDA   v3+2
   AND   HARGS+18
   STA   __local_check__0
   LDA   v3+3
   AND   HARGS+19
   STA   __local_check__r_0
   LDA   v3+4
   AND   HARGS+20
   STA   __local_check__r_1
   LDA   v3+5
   AND   HARGS+21
   STA   __local_check__r_2
   LDA   v3+6
   AND   HARGS+22
   STA   __local_check__r_3
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@23:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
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
   DC.L  $93310674

v1:
   DC.L  $FFFFFFFF

v2:
   DS.B  4

v3:
   DC.B  $07
   DS.B  6

v4:
   DS.B  6

v5:
   DC.L  $01077C2B
