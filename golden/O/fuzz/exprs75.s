SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__r_3	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_2	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_1	EQU	$87
__local_check__r_0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__0	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd11__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd8__9	EQU	$91
__local_ckd10__r	EQU	$92
__local_ckd8__10	EQU	$92
__local_ckd8__11	EQU	$93
__local_ckd9__r	EQU	$93
__local_ckd8__12	EQU	$94
__local_ckd8__13	EQU	$95
__local_ckd8__14	EQU	$96
__local_ckd8__15	EQU	$97
__local_ckd8__16	EQU	$98
__local_ckd8__17	EQU	$99
__local_ckd8__18	EQU	$9A
__local_ckd8__19	EQU	$9B
__local_ckd8__20	EQU	$9C
__local_ckd8__21	EQU	$9D
__local_ckd8__22	EQU	$9E
__local_ckd8__r	EQU	$9F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r,__local_ckd10__11,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__11,__local_ckd8__12,__local_ckd8__13,__local_ckd8__14,__local_ckd8__15,__local_ckd8__16,__local_ckd8__17,__local_ckd8__18,__local_ckd8__19,__local_ckd8__20,__local_ckd8__21,__local_ckd8__22,__local_ckd8__r,__local_ckd8__24,__local_ckd8__25,__local_ckd8__26,__local_ckd8__27,__local_ckd8__28,__local_ckd8__29,__local_ckd8__30,__local_ckd8__31 indirect=false in_cycle=false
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
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.bss local=false zero=true
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$01 weight=5
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__21
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__22
   LDA   v1
   STA   __local_ckd8__8
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__7
   STA   __local_ckd8__6
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   LDA   v2
   STA   __local_ckd8__20
   STA   HARGS+8
   LDA   v2+1
   STA   __local_ckd8__19
   STA   HARGS+9
   LDA   v2+2
   STA   __local_ckd8__18
   STA   HARGS+10
   LDA   v2+3
   STA   __local_ckd8__17
   STA   HARGS+11
   LDA   __local_ckd8__8
   STA   HARGS
   LDA   __local_ckd8__7
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$00
   STA   HARGS+12
   LDY   #$00
   STY   HARGS+13
   STY   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   STA   __local_ckd8__16
   LDA   HARGS+17
   STA   __local_ckd8__15
   LDA   HARGS+18
   STA   __local_ckd8__14
   LDA   HARGS+19
   STA   __local_ckd8__13
   LDA   HARGS+20
   STA   __local_ckd8__12
   LDA   HARGS+21
   STA   __local_ckd8__11
   LDA   HARGS+22
   STA   __local_ckd8__10
   LDA   HARGS+23
   STA   __local_ckd8__9
   LDA   v1
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   CLC
   ADC   __local_ckd8__8
   STA   HARGS+8
   LDA   __local_ckd8__7
   ADC   #$00
   STA   HARGS+9
   LDA   __local_ckd8__6
   ADC   #$00
   STA   HARGS+10
   LDA   __local_ckd8__5
   ADC   #$00
   STA   HARGS+11
   LDA   __local_ckd8__4
   ADC   #$00
   STA   HARGS+12
   LDA   __local_ckd8__3
   ADC   #$00
   STA   HARGS+13
   LDA   __local_ckd8__2
   ADC   #$00
   STA   HARGS+14
   LDA   __local_ckd8__1
   ADC   #$00
   STA   HARGS+15
   LDA   __local_ckd8__16
   STA   HARGS
   LDA   __local_ckd8__15
   STA   HARGS+1
   LDA   __local_ckd8__14
   STA   HARGS+2
   LDA   __local_ckd8__13
   STA   HARGS+3
   LDA   __local_ckd8__12
   STA   HARGS+4
   LDA   __local_ckd8__11
   STA   HARGS+5
   LDA   __local_ckd8__10
   STA   HARGS+6
   LDA   __local_ckd8__9
   STA   HARGS+7
   JSR   udivmod64
   LDA   v1
   BEQ   .cmp_end@4
   LDA   #$01
.cmp_end@4:
   STA   __local_ckd8__1
   LDA   HARGS+23
   BNE   .cmp_true@5
   LDA   HARGS+22
   BNE   .cmp_true@5
   LDA   HARGS+21
   BNE   .cmp_true@5
   LDA   HARGS+20
   BNE   .cmp_true@5
   LDA   HARGS+19
   CMP   __local_ckd8__17
   BNE   .cmp_true@5
   LDA   HARGS+18
   CMP   __local_ckd8__18
   BNE   .cmp_true@5
   LDA   HARGS+17
   CMP   __local_ckd8__19
   BNE   .cmp_true@5
   LDA   HARGS+16
   CMP   __local_ckd8__20
   BNE   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   AND   __local_ckd8__1
   STA   __local_ckd8__1
   LDA   __local_ckd8__16
   LDY   #$00
   STA   (__local_ckd8__21),Y
   CLC
   SBC   #$7F
   LDA   __local_ckd8__15
   SBC   #$00
   LDA   __local_ckd8__14
   SBC   #$00
   LDA   __local_ckd8__13
   SBC   #$00
   LDA   __local_ckd8__12
   SBC   #$00
   LDA   __local_ckd8__11
   SBC   #$00
   LDA   __local_ckd8__10
   SBC   #$00
   LDA   __local_ckd8__9
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$FF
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

   LDA   v1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_ckd9__6
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   TAY
   TAX
   PHA
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   v1
   SEC
   SBC   #$FF
   STA   __local_ckd9__8
   LDA   __local_ckd9__6
   SBC   #$FF
   STA   __local_ckd9__7
   TYA
   SBC   #$FF
   STA   __local_ckd9__6
   TXA
   SBC   #$FF
   STA   __local_ckd9__5
   PLA
   SBC   #$FF
   STA   __local_ckd9__4
   LDA   __local_ckd9__2
   SBC   #$FF
   STA   __local_ckd9__3
   LDA   __local_ckd9__1
   SBC   #$FF
   STA   __local_ckd9__2
   LDA   __local_ckd9__0
   SBC   #$FF
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@12
   LDA   #$01
.ckd_novf@12:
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
   STA   __local_ckd10__8
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__9
   LDA   v1
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   v1
   STA   HARGS
   LDA   #$FF
   STA   HARGS+4
   LDY   #$FF
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd10__6
   LDA   HARGS+10
   STA   __local_ckd10__5
   LDA   HARGS+11
   STA   __local_ckd10__4
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_ckd10__3
   LDA   HARGS+8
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
   INY
   STA   (__local_ckd10__8),Y
   INY
   STA   (__local_ckd10__8),Y
   INY
   STA   (__local_ckd10__8),Y
   LDA   __local_ckd10__4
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
   CMP   #$FF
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
   CMP   #$FF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_ckd11__0
   LDA   v5
   SEC
   SBC   v1
   STA   __local_ckd11__2
   LDA   v5+1
   SBC   __local_ckd11__0
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@19
   LDA   #$01
.ckd_novf@19:
   LDX   __local_ckd11__1
   STX   __local_ckd11__r+1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$7F
   BNE   .or_true@6
   LDA   __local_ckd11__2
   CMP   #$FF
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

   LDA   v4+1
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   TAY
   TAX
   LDA   v4+1
   ORA   v3+1
   PHA
   TYA
   ORA   v3+2
   STA   __local_check__r_3
   TXA
   ORA   v3+3
   STA   __local_check__fail
   LDA   #$00
   STA   __local_check__0
   PLA
   AND   #$80
   PHA
   LDA   __local_check__r_3
   STA   __local_check__r_1
   LDA   __local_check__fail
   STA   __local_check__r_2
   LDA   v2
   STA   HARGS
   LDA   v2+1
   STA   HARGS+1
   LDA   v0
   STA   HARGS+2
   LDA   v0+1
   STA   HARGS+3
   JSR   mul16
   LDA   __local_check__0
   STA   HARGS
   PLA
   STA   HARGS+1
   LDA   __local_check__r_1
   STA   HARGS+2
   LDA   __local_check__r_2
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
.if_end@12:
   STA   __local_check__fail
   LDX   #$00
   LDA   v1
   BMI   .sx_neg@22
   TXA
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   TAY
   LDA   v1
   CLC
   ADC   v5
   STA   __local_check__r_0
   TYA
   ADC   v5+1
   STA   __local_check__r_1
   LDA   v4
   ORA   v4+1
   BEQ   .or_end@14
.or_true@13:
   LDA   #$01
.or_end@14:
   STA   __local_check__r_2
   LDA   __local_check__r_1
   BNE   .thread@0
   LDA   __local_check__r_0
   CMP   __local_check__r_2
   BEQ   .cmp_true@24
.thread@0:
   TXA
   JMP   .cmp_end@25
.cmp_true@24:
   LDA   #$01
.cmp_end@25:
   CMP   v5
   TXA
   SBC   v5+1
   BVC   .jcmp_novf@27
   EOR   #$80
.jcmp_novf@27:
   BPL   .if_end@15
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@15:
   LDA   v3
   ORA   v3+1
   ORA   v3+2
   ORA   v3+3
   BEQ   .if_end@16
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@16:
   LDA   v4
   ORA   v4+1
   BEQ   .if_end@19
   LDA   v3
   CLC
   SBC   v0
   LDA   v3+1
   SBC   v0+1
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   TXA
   ROL
   STA   __local_check__0
   LDA   v4+1
   BMI   .sx_neg@28
   TXA
   JMP   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   v2
   CLC
   ADC   v4
   TAY
   LDA   v2+1
   ADC   v4+1
   PHA
   LDA   v2+2
   ADC   __local_check__r_2
   STA   __local_check__r_2
   LDA   v2+3
   ADC   __local_check__r_3
   STA   __local_check__r_3
   TYA
   CMP   __local_check__0
   PLA
   SBC   #$00
   LDA   __local_check__r_2
   SBC   #$00
   LDA   __local_check__r_3
   SBC   #$00
   BCC   .if_end@19
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@19:
   LDA   v5+1
   ASL
   TXA
   ROL
   EOR   #$01
   TAY
   LDA   #$02
   CMP   v3
   TXA
   SBC   v3+1
   TXA
   SBC   v3+2
   TXA
   SBC   v3+3
   TXA
   ROL
   STA   __local_check__r_3
   TYA
   CMP   __local_check__r_3
   BNE   .if_end@20
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@20:
   LDA   v4
   CMP   #$FF
   LDA   v4+1
   SBC   #$00
   BVC   .cmp_novf@32
   EOR   #$80
.cmp_novf@32:
   ASL
   TXA
   ROL
   TAY
   LDA   v0
   CMP   v2
   LDA   v0+1
   SBC   v2+1
   TXA
   SBC   v2+2
   TXA
   SBC   v2+3
   TXA
   ROL
   EOR   #$FF
   STA   __local_check__r_0
   TYA
   CMP   __local_check__r_0
   TXA
   SBC   #$FE
   TXA
   SBC   #$FF
   TXA
   SBC   #$FF
   BVC   .jcmp_novf@33
   EOR   #$80
.jcmp_novf@33:
   BPL   .if_end@21
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@21:
   LDA   v0+1
   CMP   #$FF
   BNE   .jcmp_skip@34
   LDA   v0
   CMP   #$FF
   BEQ   .if_end@22
.jcmp_skip@34:
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@22:
   LDA   v2+3
   CMP   #$FF
   BNE   .jcmp_skip@35
   LDA   v2+2
   CMP   #$FF
   BNE   .jcmp_skip@35
   LDA   v2+1
   CMP   #$FF
   BNE   .jcmp_skip@35
   LDA   v2
   CMP   #$FF
   BEQ   .if_end@23
.jcmp_skip@35:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@23:
   LDA   __local_check__fail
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
   DC.W  $FFFF

v2:
   DC.L  $FFFFFFFF

v3:
   DS.B  4

v4:
   DS.B  2

v5:
   DC.W  $8000

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v1
   RTS
