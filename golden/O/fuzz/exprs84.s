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
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__2	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__5	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd11__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd11__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd11__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd11__9	EQU	$91
__local_ckd10__r	EQU	$92
__local_ckd11__10	EQU	$92
__local_ckd8__r	EQU	$92
__local_ckd11__11	EQU	$93
__local_ckd9__r	EQU	$93
__local_ckd11__12	EQU	$94
__local_ckd11__13	EQU	$95
__local_ckd11__r	EQU	$98

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__r,__local_ckd8__11 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__r,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18 indirect=false in_cycle=false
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
; item ckd9@run1 section=.text local=true zero=false into=ckd8@run0
; item ckd8@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.bss local=false zero=true
; item v2 section=.data local=false zero=false
; item v3 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v4
   CMP   #$03
   JSR   ckd8@run0
   LDA   #$0C
   ADC   #$00
   CLC
   ADC   v4
   STA   __local_ckd8__7
   LDA   #$00
   ADC   v4+1
   TAY
   LDA   #$00
   ADC   v4+2
   TAX
   LDA   #$00
   ADC   v4+3
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd8__0
   TYA
   STA   __local_ckd8__r+1
   CMP   #$80
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd8__3
   SBC   #$00
   LDA   __local_ckd8__2
   SBC   #$00
   LDA   __local_ckd8__1
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   BCS   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__7
   CMP   #$0D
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

   JSR   ckd9@run1
   LDA   #$0F
   ADC   #$00
   STA   __local_ckd9__8
   LDA   v5+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   __local_ckd9__8
   CLC
   ADC   v5
   STA   __local_ckd9__8
   LDA   #$00
   ADC   v5+1
   STA   __local_ckd9__7
   LDA   #$00
   ADC   v5+2
   STA   __local_ckd9__6
   LDA   #$00
   ADC   v5+3
   STA   __local_ckd9__5
   LDA   #$00
   ADC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   #$00
   ADC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   #$00
   ADC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   #$00
   ADC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd9__7
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__6
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__5
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__4
   STA   __local_ckd9__r+4
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+5
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+6
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+7
   TYA
   BNE   .or_true@2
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
   LDA   __local_ckd9__8
   CMP   #$0E
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run1:
   SUBROUTINE

   LDA   v4
   CMP   #$02

ckd8@run0:
   SUBROUTINE

   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__8
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__9
   JSR   ckd9@run1
   LDA   #$12
   ADC   #$00
   STA   __local_ckd10__4
   LDA   v0+3
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd10@reroll@0:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .ckd10@reroll@0
   LDA   __local_ckd10__4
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
   LDA   HARGS+17
   STA   __local_ckd10__6
   LDA   HARGS+18
   STA   __local_ckd10__5
   LDA   HARGS+19
   STA   __local_ckd10__4
   LDA   HARGS+20
   STA   __local_ckd10__3
   LDA   HARGS+21
   STA   __local_ckd10__2
   LDA   HARGS+22
   STA   __local_ckd10__1
   LDA   HARGS+23
   STA   __local_ckd10__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__6
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__5
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__4
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__3
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__2
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__1
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__0
   INY
   STA   (__local_ckd10__8),Y
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+7
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+6
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+5
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+4
   CMP   #$FE
   BNE   .or_true@4
   LDA   __local_ckd10__r+3
   CMP   #$73
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$2A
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

   LDA   v5+3
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__13
   LDA   v5+3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd11__3
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   #$FF
   CLC
   ADC   v5
   STA   __local_ckd11__12
   LDA   #$FF
   ADC   v5+1
   STA   __local_ckd11__11
   LDA   #$FF
   ADC   v5+2
   STA   __local_ckd11__10
   LDA   #$FF
   ADC   v5+3
   STA   __local_ckd11__9
   LDA   #$FF
   ADC   __local_ckd11__3
   STA   __local_ckd11__8
   LDA   #$FF
   ADC   __local_ckd11__2
   STA   __local_ckd11__7
   LDA   #$FF
   ADC   __local_ckd11__1
   STA   __local_ckd11__6
   LDA   #$FF
   ADC   __local_ckd11__0
   STA   __local_ckd11__5
   LDA   #$00
   ROL
   LDX   __local_ckd11__12
   STX   __local_ckd11__r
   SEC
   SBC   #$01
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd11__4
   TYA
   SEC
   SBC   __local_ckd11__13
   STA   __local_ckd11__3
   BCS   .carry_inc@0
   DEC   __local_ckd11__4
.carry_inc@0:
   LDA   #$7F
   CMP   __local_ckd11__12
   LDA   #$00
   SBC   __local_ckd11__11
   LDA   #$00
   SBC   __local_ckd11__10
   LDA   #$00
   SBC   __local_ckd11__9
   LDA   #$00
   SBC   __local_ckd11__8
   LDA   #$00
   SBC   __local_ckd11__7
   LDA   #$00
   SBC   __local_ckd11__6
   LDA   #$00
   SBC   __local_ckd11__5
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   __local_ckd11__4
   ORA   __local_ckd11__3
   BEQ   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@8:
   LDA   #$01
.cmp_end@7:
   AND   __local_ckd11__1
   STA   __local_ckd11__2
   LDA   __local_ckd11__12
   CMP   #$80
   LDA   __local_ckd11__11
   SBC   #$FF
   LDA   __local_ckd11__10
   SBC   #$FF
   LDA   __local_ckd11__9
   SBC   #$FF
   LDA   __local_ckd11__8
   SBC   #$FF
   LDA   __local_ckd11__7
   SBC   #$FF
   LDA   __local_ckd11__6
   SBC   #$FF
   LDA   __local_ckd11__5
   SBC   #$FF
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd11__1
   LDA   __local_ckd11__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd11__1
   STA   __local_ckd11__1
   LDA   __local_ckd11__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd11__3
   CMP   #$FF
   BEQ   .cmp_true@10
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   AND   __local_ckd11__1
   ORA   __local_ckd11__2
   BEQ   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$FE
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

   LDA   v5
   STA   __local_check__r
   LDA   v5+1
   STA   __local_check__0
   ASL
   ROR   __local_check__0
   ROR   __local_check__r
   SEC
   LDA   #$00
   SBC   __local_check__r
   STA   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__0
   BNE   .jcmp_skip@13
   LDA   __local_check__fail_0
   CMP   #$01
   BNE   .jcmp_skip@13
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@15
.jcmp_skip@13:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@15:
   STA   __local_check__fail_1
   LDA   v3
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__5
   LDA   v2
   CLC
   SBC   v2
   LDA   v2+1
   SBC   v2+1
   LDA   v2+2
   SBC   v2+2
   LDA   v2+3
   SBC   v2+3
   LDA   #$00
   ROL
   STA   __local_check__r
   LDA   v1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAY
   TAX
   PHA
   LDA   v1
   CMP   v0
   TYA
   SBC   v0+1
   TXA
   SBC   v0+2
   PLA
   SBC   v0+3
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   TAX
   LDA   #$00
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@20
.shift_loop@19:
   ASL   __local_check__r
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@19
.shift_done@20:
   LDA   v3
   CMP   __local_check__r
   LDA   __local_check__5
   SBC   __local_check__0
   BVC   .jcmp_novf@21
   EOR   #$80
.jcmp_novf@21:
   BPL   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@16:
   LDA   v0+1
   EOR   #$01
   CMP   #$F5
   BNE   .jcmp_skip@22
   LDA   v0
   CMP   #$1D
   BEQ   .if_end@17
.jcmp_skip@22:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$02
   CLC
   SBC   v4
   LDA   #$00
   SBC   v4+1
   LDA   #$00
   SBC   v4+2
   LDA   #$00
   SBC   v4+3
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   CMP   v0+3
   BNE   .thread@1
   CMP   v0+2
   BNE   .thread@1
   CMP   v0+1
   BNE   .thread@1
   LDA   v1
   CMP   v0
   BEQ   .cmp_true@25
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@26
.cmp_true@25:
   LDA   #$01
.cmp_end@26:
   CLC
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__5
   LDA   v2
   ORA   v2+1
   ORA   v2+2
   ORA   v2+3
   BEQ   .and_false@19
   LDA   #$01
.and_false@19:
.and_end@20:
   EOR   v2
   STA   __local_check__2
   LDA   #$00
   EOR   v2+1
   STA   __local_check__1
   LDA   #$00
   EOR   v2+2
   STA   __local_check__0
   LDA   #$00
   EOR   v2+3
   STA   __local_check__r
   LDA   #$00
   CMP   __local_check__r
   BNE   .if_end@21
   CMP   __local_check__0
   BNE   .if_end@21
   CMP   __local_check__1
   BNE   .if_end@21
   LDA   __local_check__5
   CMP   __local_check__2
   BNE   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   v3
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@22:
   LDA   #$01
   SEC
   SBC   v2
   STA   __local_check__3
   LDA   #$00
   SBC   v2+1
   STA   __local_check__2
   LDA   #$00
   SBC   v2+2
   STA   __local_check__1
   LDA   #$00
   SBC   v2+3
   STA   __local_check__0
   LDA   v0
   CMP   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   LDA   #$00
   ROL
   STA   __local_check__3
   LDA   v4
   CLC
   SBC   #$07
   JSR   ckd8@run0
   LDA   #$00
   ROL
   STA   HARGS+4
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   JSR   lsr32
   LDA   HARGS+5
   CMP   __local_check__3
   LDA   HARGS+6
   SBC   #$00
   LDA   HARGS+7
   SBC   #$00
   LDA   HARGS+8
   SBC   #$00
   BCS   .if_end@23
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
   DC.L  $E9FFF41D

v1:
   DS.B  1

v2:
   DC.L  $FFFFFFFF

v3:
   DS.B  1

v4:
   DC.L  $00000001

v5:
   DC.L  $FFFFFFFF
