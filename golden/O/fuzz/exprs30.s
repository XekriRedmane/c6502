SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v5	EQU	$26
v1	EQU	$27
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
__local_ckd11__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd10__r	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__r	EQU	$8C
__local_ckd11__5	EQU	$8D
__local_ckd9__r	EQU	$8D
__local_ckd11__6	EQU	$8E
__local_ckd11__7	EQU	$8F
__local_ckd11__8	EQU	$90
__local_ckd11__9	EQU	$91
__local_ckd11__10	EQU	$92
__local_ckd11__11	EQU	$93
__local_ckd11__12	EQU	$94
__local_ckd11__13	EQU	$95
__local_ckd11__14	EQU	$96
__local_ckd11__15	EQU	$97
__local_ckd11__r	EQU	$9A

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17,__local_ckd11__r,__local_ckd11__19,__local_ckd11__20,__local_ckd11__21,__local_ckd11__22,__local_ckd11__23,__local_ckd11__24,__local_ckd11__25 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6 indirect=false in_cycle=false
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
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v5 size=1 at=auto def=true init=$01 weight=8
; zp v1 size=1 at=auto def=true init=$0A weight=4
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__2
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__3
   LDA   v2
   CMP   #$0F
   LDA   v2+1
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$09
   STA   HARGS
   LDA   v5
   CMP   #$0F
   LDA   #$02
   ADC   #$00
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd8__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd8__2),Y
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$12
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

   LDA   v5
   CMP   #$13
   LDA   #$09
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   #$01
   STA   __local_ckd9__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@1
   LDA   #$01
.ckd_novf@1:
   TAY
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+1
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__2
   CMP   #$F8
   BNE   .or_true@2
   LDA   #$00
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
   STA   HARGS
   JSR   umul8x8
   STA   __local_ckd10__1
   LDA   HARGS+1
   LDY   #$00
   STA   (__local_ckd10__2),Y
   LDA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$01
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd11__15
   STA   __local_ckd11__14
   STA   __local_ckd11__13
   STA   __local_ckd11__12
   STA   __local_ckd11__11
   STA   __local_ckd11__10
   STA   __local_ckd11__9
   LDA   v1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd11__6
   STA   __local_ckd11__5
   STA   __local_ckd11__4
   STA   __local_ckd11__3
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   v3
   CLC
   ADC   v1
   STA   __local_ckd11__8
   LDA   __local_ckd11__15
   ADC   __local_ckd11__6
   STA   __local_ckd11__7
   LDA   __local_ckd11__14
   ADC   __local_ckd11__5
   STA   __local_ckd11__6
   LDA   __local_ckd11__13
   ADC   __local_ckd11__4
   STA   __local_ckd11__5
   LDA   __local_ckd11__12
   ADC   __local_ckd11__3
   STA   __local_ckd11__4
   LDA   __local_ckd11__11
   ADC   __local_ckd11__2
   STA   __local_ckd11__3
   LDA   __local_ckd11__10
   ADC   __local_ckd11__1
   STA   __local_ckd11__2
   LDA   __local_ckd11__9
   ADC   __local_ckd11__0
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@6
   LDA   #$01
.ckd_novf@6:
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
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__8
   CMP   #$C7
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

   LDA   v2+1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$03
.check@reroll@0:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   v2
   STA   HARGS+4
   LDA   v2+1
   STA   HARGS+5
   JSR   sdivmod32
   LDX   HARGS+12
   LDA   #$00
   CPX   #$00
   BEQ   .shift_done@10
.shift_loop@9:
   LSR
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   STA   __local_check__fail_1
   LDA   v2
   ORA   v2+1
   BEQ   .and_false@12
   LDA   v5
   BEQ   .and_false@12
   LDX   #$01
   BNE   .and_end@13
.and_false@12:
   TAX
.and_end@13:
   BEQ   .shift_done@12
.shift_loop@11:
   LSR   __local_check__fail_1
   DEX
   BNE   .shift_loop@11
.shift_done@12:
   LDA   __local_check__fail_1
   BNE   .check@ssa_block@3
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@14:
   LDA   v3+3
   CMP   #$22
   BNE   .jcmp_skip@13
   LDA   v3+2
   CMP   #$52
   BNE   .jcmp_skip@13
   LDA   v3+1
   CMP   #$7D
   BNE   .jcmp_skip@13
   LDA   v3
   CMP   #$BD
   BEQ   .if_end@15
.jcmp_skip@13:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDA   v5
   AND   #$02
   BEQ   .if_end@20
   LDA   #$7F
   AND   v5
   TAX
   SEC
   LDA   v3+1
   SBC   #$80
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   LDA   #$00
   ROL
   CPX   #$00
   BEQ   .shift_done@15
.shift_loop@14:
   LSR
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   ORA   #$00
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   v1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   TAY
   LDA   v1
   CLC
   SBC   #$00
   TYA
   SBC   #$00
   LDA   #$00
   ROL
   TAY
   LDA   v5
   CLC
   SBC   v3
   LDA   #$00
   SBC   v3+1
   LDA   #$00
   SBC   v3+2
   LDA   #$00
   SBC   v3+3
   TYA
   ADC   #$00
   CLC
   ADC   v3
   STA   __local_check__r_0
   LDA   #$00
   ADC   v3+1
   STA   __local_check__r_1
   LDA   #$00
   ADC   v3+2
   STA   __local_check__r_2
   LDA   #$00
   ADC   v3+3
   CMP   #$22
   BNE   .jcmp_skip@18
   LDA   __local_check__r_2
   CMP   #$52
   BNE   .jcmp_skip@18
   LDA   __local_check__r_1
   CMP   #$7D
   BNE   .jcmp_skip@18
   LDA   __local_check__r_0
   CMP   #$BE
   BEQ   .if_end@22
.jcmp_skip@18:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   LDA   v0+3
   BNE   .jcmp_skip@19
   LDA   v0+2
   BNE   .jcmp_skip@19
   LDA   v0+1
   BNE   .jcmp_skip@19
   LDA   v0
   CMP   #$01
   BEQ   .if_end@23
.jcmp_skip@19:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@23:
   LDA   v3+3
   BNE   .if_end@24
   LDA   v3+2
   BNE   .if_end@24
   LDA   v3+1
   BNE   .if_end@24
   LDA   v3
   CMP   #$80
   BEQ   .if_end@24
   LDA   #$00
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   v1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   HARGS+1
   LDA   v1
   STA   HARGS
   LDA   v4
   STA   HARGS+2
   LDA   v4+1
   STA   HARGS+3
   JSR   udivmod16
   LDA   v1
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   TAY
   LDA   v1
   CLC
   SBC   HARGS+6
   TYA
   SBC   HARGS+7
   LDA   #$00
   ROL
   TAY
   SEC
   LDA   #$00
   SBC   v2
   STA   __local_check__r_2
   LDA   #$00
   SBC   v2+1
   STA   __local_check__r_3
   TYA
   CMP   __local_check__r_2
   LDA   #$00
   SBC   __local_check__r_3
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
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
   DC.W  $FFFF

v3:
   DC.L  $22527DBD

v4:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$0A
   STA   v1
   LDA   #$01
   STA   v5
   RTS
