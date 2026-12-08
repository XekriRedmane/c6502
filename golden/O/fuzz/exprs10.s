SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v0	EQU	$27
v3	EQU	$28
v4	EQU	$29
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__2	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__4	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__5	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__r	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_check__8	EQU	$8F
__local_ckd10__7	EQU	$8F
__local_ckd11__r	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_check__9	EQU	$90
__local_ckd10__8	EQU	$90
__local_ckd9__8	EQU	$90
__local_check__10	EQU	$91
__local_ckd9__9	EQU	$91
__local_check__11	EQU	$92
__local_ckd9__10	EQU	$92
__local_ckd10__r	EQU	$93
__local_ckd9__11	EQU	$93
__local_ckd9__12	EQU	$94
__local_ckd9__13	EQU	$95
__local_ckd9__14	EQU	$96
__local_ckd9__15	EQU	$97
__local_ckd9__16	EQU	$98
__local_ckd9__r	EQU	$9B

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18,__local_ckd9__r,__local_ckd9__20 indirect=false in_cycle=false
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
; item v2 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$FF weight=7
; zp v0 size=1 at=auto def=true init=$01 weight=6
; zp v3 size=1 at=auto def=true init=$80 weight=4
; zp v4 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__2
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__3
   LDA   v5
   CMP   #$07
   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   LDA   #$03
   ADC   #$00
   STA   HARGS
   LDA   v4
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd8__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd8__2),Y
   LDA   __local_ckd8__r
   ORA   __local_ckd8__r+1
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

   LDA   v2+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__8
   STA   __local_ckd9__16
   STA   __local_ckd9__15
   STA   __local_ckd9__14
   LDA   v1
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd9__13
   LDA   v1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   v2
   SEC
   SBC   v1
   STA   __local_ckd9__12
   LDA   v2+1
   SBC   __local_ckd9__6
   STA   __local_ckd9__11
   LDA   v2+2
   SBC   __local_ckd9__5
   STA   __local_ckd9__10
   LDA   v2+3
   SBC   __local_ckd9__4
   STA   __local_ckd9__9
   LDA   __local_ckd9__8
   SBC   __local_ckd9__3
   STA   __local_ckd9__8
   LDA   __local_ckd9__16
   SBC   __local_ckd9__2
   STA   __local_ckd9__7
   LDA   __local_ckd9__15
   SBC   __local_ckd9__1
   STA   __local_ckd9__6
   LDA   __local_ckd9__14
   SBC   __local_ckd9__0
   STA   __local_ckd9__5
   LDA   __local_ckd9__12
   STA   __local_ckd9__r
   LDA   __local_ckd9__11
   STA   __local_ckd9__r+1
   LDA   #$00
   SBC   #$00
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__4
   TYA
   CLC
   ADC   __local_ckd9__13
   STA   __local_ckd9__3
   BCC   .carry_inc@0
   INC   __local_ckd9__4
.carry_inc@0:
   LDA   #$FF
   CMP   __local_ckd9__12
   LDA   #$7F
   SBC   __local_ckd9__11
   LDA   #$00
   SBC   __local_ckd9__10
   LDA   #$00
   SBC   __local_ckd9__9
   LDA   #$00
   SBC   __local_ckd9__8
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   __local_ckd9__4
   ORA   __local_ckd9__3
   BEQ   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@5:
   LDA   #$01
.cmp_end@4:
   AND   __local_ckd9__1
   STA   __local_ckd9__2
   SEC
   LDA   __local_ckd9__11
   SBC   #$80
   LDA   __local_ckd9__10
   SBC   #$FF
   LDA   __local_ckd9__9
   SBC   #$FF
   LDA   __local_ckd9__8
   SBC   #$FF
   LDA   __local_ckd9__7
   SBC   #$FF
   LDA   __local_ckd9__6
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd9__1
   LDA   __local_ckd9__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd9__1
   STA   __local_ckd9__1
   LDA   __local_ckd9__4
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd9__3
   CMP   #$FF
   BEQ   .cmp_true@7
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
   AND   __local_ckd9__1
   ORA   __local_ckd9__2
   BEQ   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$0D
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v3
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_ckd10__6
   STA   __local_ckd10__5
   STA   __local_ckd10__4
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   #$7F
   CLC
   ADC   v3
   STA   __local_ckd10__8
   LDA   #$00
   ADC   __local_ckd10__6
   STA   __local_ckd10__7
   LDA   #$00
   ADC   __local_ckd10__5
   STA   __local_ckd10__6
   LDA   #$00
   ADC   __local_ckd10__4
   STA   __local_ckd10__5
   LDA   #$00
   ADC   __local_ckd10__3
   STA   __local_ckd10__4
   LDA   #$00
   ADC   __local_ckd10__2
   STA   __local_ckd10__3
   LDA   #$00
   ADC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   #$00
   ADC   __local_ckd10__0
   STA   __local_ckd10__1
   LDA   #$00
   BVC   .ckd_novf@12
   LDA   #$01
.ckd_novf@12:
   TAY
   LDA   __local_ckd10__7
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__6
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__5
   STA   __local_ckd10__r+3
   LDA   __local_ckd10__4
   STA   __local_ckd10__r+4
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+5
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+6
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+7
   TYA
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
   LDA   __local_ckd10__8
   CMP   #$FF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v0
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_ckd11__0
   LDA   #$FF
   SEC
   SBC   v0
   STA   __local_ckd11__4
   LDA   #$FF
   SBC   __local_ckd11__0
   STA   __local_ckd11__3
   LDA   #$FF
   SBC   #$00
   STA   __local_ckd11__2
   LDA   #$FF
   SBC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@15
   LDA   #$01
.ckd_novf@15:
   TAY
   LDA   __local_ckd11__3
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+3
   TYA
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__4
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

   LDA   v3
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__r
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__fail_0
   LDA   v1
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   STA   HARGS+4
   LDA   v3
   STA   HARGS
   LDA   __local_check__r
   STA   HARGS+1
   LDA   __local_check__fail_0
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+11
   CMP   #$FF
   BNE   .jcmp_skip@22
   LDA   HARGS+10
   CMP   #$FF
   BNE   .jcmp_skip@22
   LDA   HARGS+9
   CMP   #$FF
   BNE   .jcmp_skip@22
   LDA   HARGS+8
   CMP   #$80
   BNE   .jcmp_skip@22
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@22:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_check__4
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   AND   #$1F
   STA   __local_check__r
   LDA   __local_check__4
   EOR   #$01
   ORA   v1
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r
   BEQ   .lnot_true@27
   LDA   #$00
   BEQ   .lnot_end@28
.lnot_true@27:
   LDA   #$01
.lnot_end@28:
   STA   HARGS+4
   LDX   #$03
.check@reroll@0:
   LDA   v2,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   JSR   asl32
   LDA   HARGS+8
   BNE   .jcmp_skip@29
   LDA   HARGS+7
   BNE   .jcmp_skip@29
   LDA   HARGS+6
   BNE   .jcmp_skip@29
   LDA   HARGS+5
   CMP   #$0C
   BEQ   .if_end@13
.jcmp_skip@29:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v0
   CMP   #$01
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   v0
   BMI   .sx_neg@30
.vthread@0:
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__1
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   TAY
   TAX
   LDA   v0
   EOR   v2
   STA   HARGS+4
   LDA   __local_check__1
   EOR   v2+1
   STA   HARGS+5
   TYA
   EOR   v2+2
   STA   HARGS+6
   TXA
   EOR   v2+3
   STA   HARGS+7
   LDX   #$03
.check@reroll@1:
   LDA   v2,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   JSR   mul32
   LDA   v3
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   __local_check__1
   LDA   v0
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_check__r
   LDA   v3
   AND   v0
   STA   __local_check__5
   LDA   __local_check__1
   AND   __local_check__r
   STA   __local_check__4
   BMI   .sx_neg@38
   LDA   #$00
   BEQ   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   STA   __local_check__r
   LDA   #$00
   CMP   __local_check__r
   BNE   .cmp_true@40
   CMP   __local_check__0
   BNE   .cmp_true@40
   CMP   __local_check__1
   BNE   .cmp_true@40
   CMP   __local_check__2
   BNE   .cmp_true@40
   CMP   __local_check__3
   BNE   .cmp_true@40
   CMP   __local_check__4
   BNE   .cmp_true@40
   LDA   #$07
   LDX   #$00
   CMP   __local_check__5
   BEQ   .cmp_end@41
.cmp_true@40:
   LDX   #$01
.cmp_end@41:
   STX   __local_check__r
   LDA   HARGS+11
   BNE   .if_end@15
   LDA   HARGS+10
   BNE   .if_end@15
   LDA   HARGS+9
   BNE   .if_end@15
   LDA   HARGS+8
   CMP   __local_check__r
   BNE   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v0
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_check__4
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   __local_check__3
   TAY
   STA   __local_check__2
   STA   __local_check__1
   AND   #$1F
   STA   __local_check__0
   TYA
   CLC
   ADC   #$80
   STA   __local_check__r
   BCC   .carry_inc@1
   INC   __local_check__2
   BNE   .carry_inc@1
   INC   __local_check__1
   BNE   .carry_inc@1
   INC   __local_check__0
.carry_inc@1:
   LDA   __local_check__0
   AND   #$1F
   LDY   #$00
   ORA   #$00
   BNE   .thread@1
   LDA   __local_check__1
   BNE   .thread@1
   LDA   __local_check__2
   BNE   .thread@1
   LDA   __local_check__r
   BNE   .thread@1
   LDA   __local_check__3
   BNE   .thread@1
   LDA   __local_check__4
   BNE   .thread@1
   LDA   v0
   CMP   v1
   BEQ   .cmp_true@47
.thread@1:
   TYA
   JMP   .cmp_end@48
.cmp_true@47:
   LDA   #$01
.cmp_end@48:
   EOR   #$FF
   STA   __local_check__0
   TYA
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@50
   LDA   __local_check__0
   CMP   #$FF
   BEQ   .if_end@16
.jcmp_skip@50:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v5
   SEC
   SBC   v4
   STA   __local_check__11
   LDA   v5+1
   SBC   #$00
   STA   __local_check__10
   LDA   v5+2
   SBC   #$00
   STA   __local_check__9
   LDA   v5+3
   SBC   #$00
   STA   __local_check__8
   LDX   #$03
.check@reroll@2:
   LDA   v5,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@2
   LDA   v0
   STA   HARGS+4
   JSR   lsr32
   LDA   v1
   BMI   .sx_neg@53
   LDA   #$00
   BEQ   .sx_done@54
.sx_neg@53:
   LDA   #$FF
.sx_done@54:
   STA   __local_check__2
   LDA   v3
   BMI   .sx_neg@55
   LDA   #$00
   BEQ   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
   STA   __local_check__r
   LDA   v1
   ORA   v3
   TAY
   LDA   __local_check__2
   ORA   __local_check__r
   TAX
   LDA   __local_check__11
   CMP   HARGS+5
   LDA   __local_check__10
   SBC   HARGS+6
   LDA   __local_check__9
   SBC   HARGS+7
   LDA   __local_check__8
   SBC   HARGS+8
   LDA   #$00
   ROL
   STA   __local_check__0
   TYA
   CMP   v4
   TXA
   SBC   #$00
   BVC   .cmp_novf@57
   EOR   #$80
.cmp_novf@57:
   ASL
   LDA   #$00
   ROL
   AND   __local_check__0
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   v1
   CMP   #$FF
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

v2:
   DC.L  $0000000C

v5:
   DC.L  $00000006

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v4
   LDA   #$01
   STA   v0
   LDA   #$FF
   STA   v1
   LDA   #$80
   STA   v3
   RTS
