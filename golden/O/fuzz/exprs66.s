SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
v0	EQU	$27
v4	EQU	$28
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__0	EQU	$86
__local_check__r_0	EQU	$87
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd9__5	EQU	$8D
__local_ckd9__6	EQU	$8E
__local_ckd11__r	EQU	$8F
__local_ckd8__r	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd9__8	EQU	$90
__local_ckd9__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r indirect=false in_cycle=false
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
; item v1 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$FF weight=8
; zp v0 size=1 at=auto def=true init=$06 weight=3
; zp v4 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=21
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v5+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   STA   __local_ckd8__2
   LDA   v5
   SEC
   SBC   v2
   STA   __local_ckd8__0
   LDA   v5+1
   SBC   #$00
   STA   __local_ckd8__4
   TYA
   SBC   #$00
   STA   __local_ckd8__3
   BCS   .carry_inc@0
   DEC   __local_ckd8__2
.carry_inc@0:
   LDA   __local_ckd8__0
   STA   __local_ckd8__r
   CMP   #$80
   LDA   __local_ckd8__4
   SBC   #$FF
   LDA   __local_ckd8__3
   SBC   #$FF
   LDA   __local_ckd8__2
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$7F
   CMP   __local_ckd8__0
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$01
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

   LDA   v3+1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_ckd9__5
   STA   __local_ckd9__4
   STA   __local_ckd9__3
   STA   __local_ckd9__2
   STA   __local_ckd9__1
   STA   __local_ckd9__0
   LDA   v2
   SEC
   SBC   v3
   STA   __local_ckd9__8
   LDA   #$00
   SBC   v3+1
   STA   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__5
   STA   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__4
   STA   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__3
   STA   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__2
   STA   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__1
   STA   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__0
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@6
   LDA   #$01
.ckd_novf@6:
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
   CMP   #$F7
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v2
   SEC
   SBC   v0
   BCC   .or_true@4
   CMP   #$F9
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v4
   CMP   #$0A
   LDA   #$07
   ADC   #$00
   CLC
   ADC   v2
   STA   __local_ckd11__4
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__3
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__2
   LDA   #$00
   ADC   #$00
   STA   __local_ckd11__1
   LDA   #$00
   BVC   .ckd_novf@7
   LDA   #$01
.ckd_novf@7:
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
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__4
   CMP   #$06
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

   LDA   v4
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v3+1
   BNE   .jcmp_skip@8
   LDA   v3
   CMP   #$08
   BEQ   .if_end@13
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v5
   ORA   v5+1
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v3
   ORA   v3+1
   BEQ   .and_false@16
   LDA   v4
   BEQ   .and_false@16
   LDA   #$01
   STA   __local_check__r_0
   LDA   #$00
   BEQ   .and_end@17
.and_false@16:
   STA   __local_check__r_0
.and_end@17:
   AND   __local_check__r_0
   TAX
   LDA   #$00
   LDY   #$00
   STY   HARGS+1
   STA   HARGS+2
   TXA
   STA   HARGS
   STY   HARGS+3
   STY   HARGS+4
   LDA   v2
   AND   v1
   STA   HARGS+8
   TYA
   AND   v1+1
   STA   HARGS+9
   TYA
   AND   v1+2
   STA   HARGS+10
   TYA
   AND   v1+3
   STA   HARGS+11
   TYA
   STA   HARGS+12
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
   ORA   HARGS+20
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v2
   CMP   v2
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDY   #$00
   LDA   v0
   CLC
   SBC   #$FF
   TYA
   SBC   #$FF
   TYA
   SBC   #$FF
   TYA
   SBC   #$7F
   TYA
   SBC   #$00
   TYA
   ROL
   CLC
   SBC   #$00
   TYA
   ROL
   TAX
   LDA   #$02
   CPX   #$00
   BEQ   .if_end@21
.shift_loop@9:
   LSR
   DEX
   BNE   .shift_loop@9
   CMP   #$02
   BEQ   .if_end@21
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

v1:
   DC.L  $00000001

v3:
   DC.W  $0008

v5:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v4
   LDA   #$06
   STA   v0
   LDA   #$FF
   STA   v2
   RTS
