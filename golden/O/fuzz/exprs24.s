SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v3	EQU	$27
v2	EQU	$28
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
__local_check__2	EQU	$89
__local_ckd10__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__4	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd8__r	EQU	$8D
__local_ckd10__r	EQU	$8E
__local_ckd9__r	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__r,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10 indirect=false in_cycle=false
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
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$0F weight=7
; zp v3 size=1 at=auto def=true init=$0C weight=6
; zp v2 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v3
   SEC
   SBC   #$0A
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   JSR   ckd8@run0
   CLC
   ADC   #$0D
   SEC
   SBC   v0
   STA   __local_ckd8__2
   LDA   #$00
   SBC   v0+1
   TAY
   JSR   ckd8@run0
   TAX
   TYA
   STA   __local_ckd8__r+1
   TXA
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__2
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

ckd8@run0:
   SUBROUTINE

   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDA   v5
   CMP   #$0F
   LDA   v5+1
   SBC   #$00
   LDA   #$0E
   ADC   #$00
   CLC
   ADC   v4
   STA   __local_ckd9__4
   LDA   #$00
   ADC   #$00
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   TYA
   STA   __local_ckd9__r+1
   TXA
   STA   __local_ckd9__r+2
   PLA
   BCS   .or_true@2
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__4
   CMP   #$BA
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #<__local_ckd10__r
   STA   __local_ckd10__4
   LDA   #>__local_ckd10__r
   STA   __local_ckd10__5
   LDA   v1
   CMP   #$11
   LDA   #$09
   ADC   #$00
   STA   HARGS+4
   LDA   v5
   STA   HARGS
   LDA   v5+1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+9
   STA   __local_ckd10__2
   LDA   HARGS+10
   STA   __local_ckd10__1
   LDA   HARGS+11
   STA   __local_ckd10__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__2
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__1
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__0
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__r
   ORA   __local_ckd10__r+1
   ORA   __local_ckd10__r+2
   ORA   __local_ckd10__r+3
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$FF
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

   LDA   v0
   AND   v2
   STA   __local_check__4
   LDA   v5
   ORA   v0
   TAY
   LDA   v5+1
   ORA   v0+1
   TAX
   TYA
   CLC
   SBC   __local_check__4
   TXA
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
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
   LDA   v1
   CMP   #$0F
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v3
   CMP   #$0C
   BEQ   .vthread@0
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   v3
   BMI   .sx_neg@1
.vthread@0:
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_check__2
   LDA   v3
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   LDA   v3
   CMP   v2
   TYA
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   v3
   ADC   #$00
   BCC   .carry_inc@0
   INC   __local_check__2
.carry_inc@0:
   CMP   v2
   LDA   __local_check__2
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   JSR   ckd8@run0
   CMP   #$01
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v5
   ORA   v5+1
   BEQ   .lnot_true@7
   LDA   #$00
   BEQ   .lnot_end@8
.lnot_true@7:
   LDA   #$01
.lnot_end@8:
   SEC
   SBC   v1
   STA   __local_check__0
   LDA   #$00
   SBC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   __local_check__0
   CMP   #$F2
   BEQ   .if_end@17
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   CMP   #$0F
   BEQ   .vthread@1
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
   LDA   v1
.vthread@1:
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   mul32
   LDA   HARGS+8
   STA   __local_check__3
   LDA   HARGS+9
   STA   __local_check__2
   LDA   HARGS+10
   STA   __local_check__1
   LDA   HARGS+11
   STA   __local_check__0
   LDA   #$01
   AND   v1
   STA   __local_check__r
   LDA   v3
   SEC
   SBC   v3
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   JSR   ckd8@run0
   STA   HARGS
   LDA   __local_check__r
   STA   HARGS+1
   JSR   udivmod8
   LDA   __local_check__0
   BNE   .if_end@19
   LDA   __local_check__1
   BNE   .if_end@19
   LDA   __local_check__2
   BNE   .if_end@19
   LDA   __local_check__3
   CMP   HARGS+3
   BNE   .if_end@19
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
   DC.L  $00000001

v4:
   DC.L  $488B09AC

v5:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v2
   LDA   #$0F
   STA   v1
   LDA   #$0C
   STA   v3
   RTS
