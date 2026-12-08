SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v4	EQU	$26
v5	EQU	$28
v1	EQU	$29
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
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_check__3	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_ckd11__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd8__10	EQU	$92
__local_ckd9__r	EQU	$92
__local_ckd8__11	EQU	$93
__local_ckd10__12	EQU	$94
__local_ckd8__12	EQU	$94
__local_ckd10__13	EQU	$95
__local_ckd8__13	EQU	$95
__local_ckd10__r	EQU	$96
__local_ckd8__r	EQU	$98

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__r,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__r,__local_ckd8__17 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17 indirect=false in_cycle=false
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
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v4 size=2 at=auto def=true init=$FF,$FF weight=8
; zp v5 size=1 at=auto def=true init=$FF weight=4
; zp v1 size=1 at=auto def=true init=$80 weight=3
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v3+1
   JSR   ckd8@run0
   STA   __local_ckd8__13
   LDA   v3+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   TAX
   PHA
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   v3
   SEC
   SBC   #$FF
   STA   __local_ckd8__12
   LDA   v3+1
   SBC   #$FF
   STA   __local_ckd8__11
   TYA
   SBC   #$FF
   STA   __local_ckd8__10
   TXA
   SBC   #$FF
   STA   __local_ckd8__9
   PLA
   SBC   #$FF
   STA   __local_ckd8__8
   LDA   __local_ckd8__2
   SBC   #$FF
   STA   __local_ckd8__7
   LDA   __local_ckd8__1
   SBC   #$FF
   STA   __local_ckd8__6
   LDA   __local_ckd8__0
   SBC   #$FF
   STA   __local_ckd8__5
   LDA   __local_ckd8__12
   STA   __local_ckd8__r
   LDA   __local_ckd8__11
   STA   __local_ckd8__r+1
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd8__4
   TYA
   SEC
   SBC   __local_ckd8__13
   STA   __local_ckd8__3
   BCS   .carry_inc@0
   DEC   __local_ckd8__4
.carry_inc@0:
   LDA   #$FF
   CMP   __local_ckd8__12
   LDA   #$7F
   SBC   __local_ckd8__11
   LDA   #$00
   SBC   __local_ckd8__10
   LDA   #$00
   SBC   __local_ckd8__9
   LDA   #$00
   SBC   __local_ckd8__8
   LDA   #$00
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   ORA   __local_ckd8__3
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   STA   __local_ckd8__2
   SEC
   LDA   __local_ckd8__11
   SBC   #$80
   LDA   __local_ckd8__10
   SBC   #$FF
   LDA   __local_ckd8__9
   SBC   #$FF
   LDA   __local_ckd8__8
   SBC   #$FF
   LDA   __local_ckd8__7
   SBC   #$FF
   LDA   __local_ckd8__6
   SBC   #$FF
   LDA   __local_ckd8__5
   SBC   #$FF
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   JSR   ckd8@run0
   EOR   #$01
   STA   __local_ckd8__1
   LDA   __local_ckd8__5
   JSR   ckd8@run0
   AND   __local_ckd8__1
   STA   __local_ckd8__1
   LDA   __local_ckd8__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd8__3
   CMP   #$FF
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   AND   __local_ckd8__1
   ORA   __local_ckd8__2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$02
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

   ASL
   LDA   #$00
   ROL
   RTS

ckd9:
   SUBROUTINE

   LDA   v4+1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   TAY
   STA   __local_ckd9__5
   LDA   v4
   SEC
   SBC   v3
   STA   __local_ckd9__4
   LDA   v4+1
   SBC   #$00
   STA   __local_ckd9__7
   TYA
   SBC   #$00
   STA   __local_ckd9__6
   BCS   .carry_inc@1
   DEC   __local_ckd9__5
.carry_inc@1:
   LDA   __local_ckd9__5
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   LDX   __local_ckd9__7
   STX   __local_ckd9__r+1
   LDX   __local_ckd9__6
   STX   __local_ckd9__r+2
   LDX   __local_ckd9__5
   STX   __local_ckd9__r+3
   STA   __local_ckd9__r+7
   LDA   __local_ckd9__5
   JSR   ckd8@run0
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__4
   CMP   #$FE
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__12
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__13
   LDA   v1
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_ckd10__10
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_ckd10__9
   LDA   v3+3
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   v1
   STA   HARGS
   LDA   __local_ckd10__10
   STA   HARGS+1
   LDA   __local_ckd10__9
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd10@reroll@0:
   LDA   v3,X
   STA   HARGS+8,X
   DEX
   BPL   .ckd10@reroll@0
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd10__8
   LDA   HARGS+17
   STA   __local_ckd10__7
   LDA   HARGS+18
   STA   __local_ckd10__6
   LDA   HARGS+19
   STA   __local_ckd10__5
   LDA   HARGS+20
   STA   __local_ckd10__4
   LDA   HARGS+21
   STA   __local_ckd10__3
   LDA   HARGS+22
   STA   __local_ckd10__2
   LDA   HARGS+23
   STA   __local_ckd10__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd10__12),Y
   LDA   __local_ckd10__7
   INY
   STA   (__local_ckd10__12),Y
   LDA   __local_ckd10__6
   INY
   STA   (__local_ckd10__12),Y
   LDA   __local_ckd10__5
   INY
   STA   (__local_ckd10__12),Y
   LDA   __local_ckd10__0
   JSR   ckd8@run0
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__8
   SBC   __local_ckd10__7
   LDA   #$FF
   SBC   __local_ckd10__6
   LDA   #$FF
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   JSR   ckd8@run0
   ORA   __local_ckd10__1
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
   LDA   __local_ckd10__r
   CMP   #$80
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v0
   CMP   #$0B
   LDA   v0+1
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   LDA   #$0F
   ADC   #$00
   CLC
   ADC   v4
   STA   __local_ckd11__2
   LDA   v4+1
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@21
   LDA   #$01
.ckd_novf@21:
   TAY
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+1
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__2
   CMP   #$0E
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

   LDA   v1
   CMP   #$80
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
   LDA   v5
   CMP   #$FF
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v4+1
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   TAY
   TAX
   LDA   #$EA
   ORA   v0
   STA   __local_check__r_0
   LDA   #$A1
   ORA   v0+1
   STA   __local_check__r_1
   LDA   #$40
   ORA   v0+2
   STA   __local_check__r_2
   LDA   #$5F
   ORA   v0+3
   STA   __local_check__r_3
   LDA   v4
   CLC
   ADC   __local_check__r_0
   STA   __local_check__r_0
   LDA   v4+1
   ADC   __local_check__r_1
   STA   __local_check__r_1
   TYA
   ADC   __local_check__r_2
   STA   __local_check__r_2
   TXA
   ADC   __local_check__r_3
   BNE   .if_end@14
   LDA   __local_check__r_2
   BNE   .if_end@14
   LDA   __local_check__r_1
   CMP   #$26
   BNE   .if_end@14
   LDA   __local_check__r_0
   CMP   #$86
   BNE   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v5
   STA   __local_check__r_2
   LDA   #$00
   STA   __local_check__r_1
   LDX   v3
   BEQ   .shift_done@28
.shift_loop@27:
   ASL   __local_check__r_2
   ROL   __local_check__r_1
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   LDA   __local_check__r_1
   BNE   .if_end@15
   LDA   __local_check__r_2
   CMP   v5
   BNE   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v4
   CMP   v4
   LDA   v4+1
   SBC   v4+1
   BVC   .cmp_novf@32
   EOR   #$80
.cmp_novf@32:
   ASL
   LDA   v3
   SBC   #$00
   STA   __local_check__r_0
   LDA   v3+1
   SBC   #$00
   STA   __local_check__r_1
   LDA   v3+2
   SBC   #$00
   STA   __local_check__r_2
   LDA   v3+3
   SBC   #$00
   STA   __local_check__r_3
   SEC
   LDA   #$00
   SBC   __local_check__r_0
   TAY
   LDA   #$00
   SBC   __local_check__r_1
   STA   __local_check__r_1
   LDA   #$00
   SBC   __local_check__r_2
   STA   __local_check__r_2
   LDA   #$00
   SBC   __local_check__r_3
   STA   __local_check__r_3
   TYA
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v0+3
   BNE   .jcmp_skip@33
   LDA   v0+2
   BNE   .jcmp_skip@33
   LDA   v0+1
   BNE   .jcmp_skip@33
   LDA   v0
   CMP   #$01
   BEQ   .if_end@17
.jcmp_skip@33:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v4+1
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   TAY
   TAX
   LDA   v4
   CLC
   ADC   v2
   PHA
   LDA   v4+1
   ADC   v2+1
   STA   __local_check__r_1
   TYA
   ADC   v2+2
   STA   __local_check__r_2
   TXA
   ADC   v2+3
   STA   __local_check__r_3
   PLA
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BNE   .vthread@0
   LDA   v4
   ORA   v4+1
   BNE   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.vthread@0:
   LDA   v3
   CMP   v1
   LDA   #$FF
   STA   __local_check__3
   STA   __local_check__2
   BMI   .sx_neg@41
   LDA   #$00
.sx_neg@41:
   STA   __local_check__1
   STA   __local_check__0
   LDX   #$03
.check@reroll@0:
   LDA   v3,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDX   #$03
.check@reroll@1:
   LDA   v2,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   JSR   sdivmod32
   SEC
   LDA   #$00
   SBC   HARGS+12
   TAY
   LDA   #$00
   SBC   HARGS+13
   TAX
   LDA   #$00
   SBC   HARGS+14
   PHA
   LDA   #$00
   SBC   HARGS+15
   STA   __local_check__r_3
   TYA
   CMP   __local_check__3
   TXA
   SBC   __local_check__2
   PLA
   SBC   __local_check__1
   LDA   __local_check__r_3
   SBC   __local_check__0
   BVC   .jcmp_novf@43
   EOR   #$80
.jcmp_novf@43:
   BPL   .if_end@21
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
   DC.L  $00000001

v2:
   DC.L  $FFFFFFFF

v3:
   DC.L  $00000001

__zp_init:
   SUBROUTINE

   LDA   #$80
   STA   v1
   LDA   #$FF
   STA   v4
   STA   v4+1
   STA   v5
   RTS
