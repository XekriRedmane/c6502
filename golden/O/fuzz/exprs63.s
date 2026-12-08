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
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd11__5	EQU	$8D
__local_check__4	EQU	$8E
__local_ckd11__r	EQU	$8E
__local_check__5	EQU	$8F
__local_ckd8__r	EQU	$8F
__local_check__6	EQU	$90
__local_check__7	EQU	$91
__local_ckd10__9	EQU	$91
__local_check__8	EQU	$92
__local_ckd10__10	EQU	$92
__local_check__9	EQU	$93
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
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18,__local_ckd10__19,__local_ckd10__r,__local_ckd10__21,__local_ckd10__22 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5 indirect=false in_cycle=false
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
; item ckd10@run2 section=.text local=true zero=false
; item ckd10@run1 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.bss local=false zero=true
; item v3 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$0A weight=3
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v2
   CMP   #$05
   LDA   #$0D
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   v4
   STA   __local_ckd8__4
   LDA   v4+1
   SBC   #$00
   STA   __local_ckd8__3
   LDA   v4+2
   SBC   #$00
   STA   __local_ckd8__2
   LDA   v4+3
   SBC   #$00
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
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__4
   CMP   #$F3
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

   LDA   #$00
   BEQ   .tail@0
   LDA   #$01
.tail@0:
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__18
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__19
   LDA   v5
   STA   __local_ckd10__17
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd10__1
   STA   HARGS+1
   LDA   __local_ckd10__17
   STA   HARGS
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   JSR   ckd10@run2
   STA   HARGS+7
   LDA   #$D3
   STA   HARGS+8
   LDA   #$BC
   STA   HARGS+9
   LDA   #$6A
   STA   HARGS+10
   LDA   #$C5
   STA   HARGS+11
   LDA   #$8C
   STA   HARGS+12
   LDA   #$9C
   STA   HARGS+13
   LDA   #$10
   STA   HARGS+14
   LDA   #$78
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__16
   LDA   HARGS+17
   STA   __local_ckd10__15
   LDA   HARGS+18
   STA   __local_ckd10__14
   LDA   HARGS+19
   STA   __local_ckd10__13
   LDA   HARGS+20
   STA   __local_ckd10__12
   LDA   HARGS+21
   STA   __local_ckd10__11
   LDA   HARGS+22
   STA   __local_ckd10__10
   LDA   HARGS+23
   STA   __local_ckd10__9
   LDA   __local_ckd10__1
   ORA   __local_ckd10__17
   BEQ   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@4:
   LDA   #$01
.cmp_end@3:
   CLC
   ADC   __local_ckd10__17
   STA   HARGS+8
   LDA   __local_ckd10__1
   ADC   #$00
   STA   HARGS+9
   JSR   ckd10@run1
   STA   HARGS+10
   JSR   ckd10@run1
   STA   HARGS+11
   JSR   ckd10@run1
   STA   HARGS+12
   JSR   ckd10@run1
   STA   HARGS+13
   JSR   ckd10@run1
   STA   HARGS+14
   JSR   ckd10@run1
   STA   HARGS+15
   LDA   __local_ckd10__16
   STA   HARGS
   LDA   __local_ckd10__15
   STA   HARGS+1
   LDA   __local_ckd10__14
   STA   HARGS+2
   LDA   __local_ckd10__13
   STA   HARGS+3
   LDA   __local_ckd10__12
   STA   HARGS+4
   LDA   __local_ckd10__11
   STA   HARGS+5
   LDA   __local_ckd10__10
   STA   HARGS+6
   LDA   __local_ckd10__9
   STA   HARGS+7
   JSR   udivmod64
   LDA   __local_ckd10__1
   ORA   __local_ckd10__17
   BEQ   .cmp_end@5
   LDA   #$01
.cmp_end@5:
   STA   __local_ckd10__1
   LDA   HARGS+23
   CMP   #$78
   BNE   .cmp_true@6
   LDA   HARGS+22
   CMP   #$10
   BNE   .cmp_true@6
   LDA   HARGS+21
   CMP   #$9C
   BNE   .cmp_true@6
   LDA   HARGS+20
   CMP   #$8C
   BNE   .cmp_true@6
   LDA   HARGS+19
   CMP   #$C5
   BNE   .cmp_true@6
   LDA   HARGS+18
   CMP   #$6A
   BNE   .cmp_true@6
   LDA   HARGS+17
   CMP   #$BC
   BNE   .cmp_true@6
   LDA   HARGS+16
   CMP   #$D3
   BNE   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__16
   LDY   #$00
   STA   (__local_ckd10__18),Y
   LDA   __local_ckd10__15
   INY
   STA   (__local_ckd10__18),Y
   LDA   __local_ckd10__16
   CLC
   SBC   #$FF
   LDA   __local_ckd10__15
   SBC   #$7F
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
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$60
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$3E
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run2:
   SUBROUTINE

   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   RTS

ckd10@run1:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__4
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__5
   LDA   v3
   CMP   #$02
   LDA   v3+1
   SBC   #$00
   JSR   ckd11@run0
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$05
   STA   __local_ckd11__1
   LDA   v5
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   HARGS+1
   LDA   v5
   STA   HARGS
   LDA   __local_ckd11__1
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   STA   __local_ckd11__2
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_ckd11__1
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__2
   INY
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__1
   INY
   STA   (__local_ckd11__4),Y
   INY
   STA   (__local_ckd11__4),Y
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$32
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run0:
   SUBROUTINE

   LDA   v3+2
   SBC   #$00
   LDA   v3+3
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

   SEC
   LDA   v3+1
   SBC   #$80
   JSR   ckd11@run0
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   TAX
   LDY   #$00
   LDA   #$80
   CLC
   ADC   v0
   STA   __local_check__0
   LDA   #$FF
   ADC   v0+1
   STA   __local_check__r_0
   TXA
   AND   __local_check__0
   STA   __local_check__3
   TYA
   AND   __local_check__r_0
   STA   __local_check__2
   LDA   v2
   STA   HARGS
   TYA
   STA   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v3,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   mul32
   LDA   v4
   EOR   v4
   STA   __local_check__r_2
   LDA   v4+1
   EOR   v4+1
   STA   __local_check__r_3
   LDA   v4+2
   EOR   v4+2
   STA   __local_check__fail_0
   LDA   v4+3
   EOR   v4+3
   STA   __local_check__fail_1
   LDA   HARGS+8
   CMP   __local_check__r_2
   LDA   HARGS+9
   SBC   __local_check__r_3
   LDA   HARGS+10
   SBC   __local_check__fail_0
   LDA   HARGS+11
   SBC   __local_check__fail_1
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
   LDA   __local_check__2
   BEQ   .check@asm_ssa_block@2
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .sink@0
.check@asm_ssa_block@2:
   LDA   __local_check__3
   CMP   __local_check__fail_0
   BEQ   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
.sink@0:
   SEC
   SBC   v1
   STA   __local_check__2
   LDA   #$00
   SBC   v1+1
   STA   __local_check__1
   LDA   #$00
   SBC   v1+2
   STA   __local_check__0
   LDA   #$00
   SBC   v1+3
   STA   __local_check__r_0
   LDA   #$00
   SBC   v1+4
   STA   __local_check__r_1
   LDA   #$00
   SBC   v1+5
   STA   __local_check__r_2
   LDA   #$00
   SBC   v1+6
   AND   #$7F
   STA   __local_check__r_3
   SEC
   LDA   #$00
   SBC   __local_check__2
   STA   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__0
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__r_0
   STA   __local_check__r_0
   LDA   #$00
   SBC   __local_check__r_1
   STA   __local_check__r_1
   LDA   #$00
   SBC   __local_check__r_2
   STA   __local_check__r_2
   LDA   #$00
   SBC   __local_check__r_3
   LDX   __local_check__2
   STX   __local_check__9
   LDX   __local_check__1
   STX   __local_check__8
   LDX   __local_check__0
   STX   __local_check__7
   LDX   __local_check__r_0
   STX   __local_check__6
   LDX   __local_check__r_1
   STX   __local_check__5
   LDX   __local_check__r_2
   STX   __local_check__4
   AND   #$7F
   STA   __local_check__3
   LDA   #$7F
   SEC
   SBC   v3
   STA   __local_check__r_0
   LDA   #$00
   SBC   v3+1
   STA   __local_check__r_1
   LDA   #$00
   SBC   v3+2
   STA   __local_check__r_2
   LDA   #$00
   SBC   v3+3
   STA   __local_check__r_3
   SEC
   LDA   #$00
   SBC   __local_check__r_0
   STA   __local_check__2
   LDA   #$00
   SBC   __local_check__r_1
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__r_2
   STA   __local_check__0
   LDA   #$00
   SBC   __local_check__r_3
   STA   __local_check__r_0
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAY
   TAX
   AND   #$7F
   PHA
   LDA   __local_check__2
   CMP   __local_check__9
   LDA   __local_check__1
   SBC   __local_check__8
   LDA   __local_check__0
   SBC   __local_check__7
   LDA   __local_check__r_0
   SBC   __local_check__6
   TYA
   SBC   __local_check__5
   TXA
   SBC   __local_check__4
   PLA
   SBC   __local_check__3
   BCS   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDX   v3
   LDA   #$02
   STA   __local_check__r_1
   LDA   #$00
   STA   __local_check__r_0
   CPX   #$00
   BEQ   .shift_done@19
.shift_loop@18:
   ASL   __local_check__r_1
   ROL   __local_check__r_0
   DEX
   BNE   .shift_loop@18
.shift_done@19:
   LDA   __local_check__r_0
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   TAY
   TAX
   LDA   __local_check__r_1
   CMP   v3
   LDA   __local_check__r_0
   SBC   v3+1
   TYA
   SBC   v3+2
   TXA
   SBC   v3+3
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BPL   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v3+3
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_check__r_1
   STA   __local_check__r_2
   AND   #$7F
   STA   __local_check__r_3
   LDA   #$00
   CMP   __local_check__r_3
   BNE   .cmp_end@26
   CMP   __local_check__r_2
   BNE   .cmp_end@26
   CMP   __local_check__r_1
   BNE   .cmp_end@26
   CMP   v3+3
   BNE   .cmp_end@26
   CMP   v3+2
   BNE   .cmp_end@26
   CMP   v3+1
   BNE   .cmp_end@26
   LDA   #$80
   CMP   v3
   BEQ   .cmp_true@25
   LDA   #$00
   BEQ   .cmp_end@26
.cmp_true@25:
   LDA   #$01
.cmp_end@26:
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STA   HARGS+14
   LDY   #$02
   STY   HARGS
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   JSR   ckd10@run2
   STY   HARGS+7
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+22
   AND   #$07
   STA   __local_check__r_3
   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
   ORA   HARGS+20
   ORA   HARGS+21
   ORA   __local_check__r_3
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v4+3
   BNE   .jcmp_skip@28
   LDA   v4+2
   BNE   .jcmp_skip@28
   LDA   v4+1
   BNE   .jcmp_skip@28
   LDA   v4
   CMP   #$01
   BEQ   .vthread@1
.jcmp_skip@28:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
   LDA   v4
.vthread@1:
   AND   v3
   TAX
   LDA   #$FF
   CMP   v2
   BEQ   .cmp_true@29
   LDA   #$00
   BEQ   .cmp_end@30
.cmp_true@29:
   LDA   #$01
.cmp_end@30:
   CPX   #$00
   BEQ   .shift_done@32
.shift_loop@31:
   LSR
   DEX
   BNE   .shift_loop@31
.shift_done@32:
   EOR   #$FF
   STA   __local_check__r_2
   LDA   #$00
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@33
   LDA   __local_check__r_2
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@33:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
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
   DS.B  6
   DC.B  $40

v1:
   DS.B  7

v3:
   DS.B  4

v4:
   DC.L  $00000001

v5:
   DC.B  $0A

__zp_init:
   SUBROUTINE

   LDA   #$0A
   STA   v2
   RTS
