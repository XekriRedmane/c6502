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
__local_check__r_0	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_ckd8__0	EQU	$88
__local_check__0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__1	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd8__3	EQU	$8B
__local_check__3	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_check__4	EQU	$8D
__local_ckd10__r	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_check__5	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_check__6	EQU	$8F
__local_ckd8__r	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_0,__local_check__r_2,__local_check__r_1,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r,__local_ckd10__6 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__r indirect=false in_cycle=false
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
; item v1 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$0D weight=7
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__5
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__6
   LDA   v3+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+2
   STA   HARGS+3
   LDA   v3
   STA   HARGS
   LDA   v3+1
   STA   HARGS+1
   LDA   v1
   JSR   ckd8@run0
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd8__4
   LDA   HARGS+9
   STA   __local_ckd8__3
   LDA   HARGS+10
   STA   __local_ckd8__2
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__5),Y
   LDA   __local_ckd8__3
   INY
   STA   (__local_ckd8__5),Y
   CMP   #$80
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__0
   SBC   #$FF
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   LDA   #$FF
   CMP   __local_ckd8__4
   LDA   #$7F
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd8__1
   BNE   .or_true@0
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

ckd8@run0:
   SUBROUTINE

   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   RTS

ckd9:
   SUBROUTINE

   LDA   v2
   CMP   #$0D
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v4
   CMP   #$12
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$02
   STA   __local_ckd10__1
   LDA   v2
   CMP   #$0A
   LDA   #$04
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__1
   LDA   #$00
   BVC   .ckd_novf@5
   LDA   #$01
.ckd_novf@5:
   TAY
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+1
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__2
   CMP   #$FD
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$00
   CLC
   ADC   #$00
   BVC   .vthread@2
   LDA   #$01
   BNE   .vthread@3
.vthread@2:
   LDA   v2
   CMP   #$0D
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   LDA   #$01
.vthread@3:
   LDX   #$00
   RTS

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

   LDA   v3+1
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
   LDA   v3
   STA   HARGS+4
   LDA   v3+1
   STA   HARGS+5
   JSR   sdivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
   BNE   .or_true@12
   LDA   v0
   EOR   #$FF
   TAY
   LDA   v0+1
   EOR   #$FF
   STA   __local_check__r_0
   LDA   v0+2
   EOR   #$FF
   STA   __local_check__fail_0
   LDA   v0+3
   EOR   #$FF
   STA   __local_check__fail_1
   TYA
   ORA   __local_check__r_0
   ORA   __local_check__fail_0
   ORA   __local_check__fail_1
   BEQ   .or_end@13
.or_true@12:
   LDA   #$01
.or_end@13:
   STA   __local_check__0
   LDA   v4
   PHA
   LDA   v4+1
   STA   __local_check__r_2
   LDA   v4+2
   STA   __local_check__r_0
   LDA   v4+3
   STA   __local_check__fail_1
   LDA   v2
   STA   HARGS
   LDA   v5
   STA   HARGS+1
   JSR   udivmod8
   PLA
   CMP   #$80
   LDA   __local_check__r_2
   SBC   #$00
   LDA   __local_check__r_0
   SBC   #$00
   LDA   __local_check__fail_1
   SBC   #$00
   LDA   #$00
   ROL
   CMP   HARGS+2
   BNE   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   ORA   __local_check__0
   CMP   #$01
   BNE   .check@ssa_block@3
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   v4+3
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   v4+2
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   v4+1
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   v4
   CMP   #$FF
   BEQ   .vthread@0
.jcmp_skip@11:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
   LDA   v4
.vthread@0:
   ORA   v2
   STA   __local_check__0
   LDA   v4+3
   CMP   v4+3
   BNE   .vthread@1
   LDA   v4+2
   CMP   v4+2
   BNE   .vthread@1
   LDA   v4+1
   CMP   v4+1
   BNE   .vthread@1
   LDA   __local_check__0
   CMP   v4
   BEQ   .if_end@18
.vthread@1:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v0+3
   CMP   #$83
   BNE   .jcmp_skip@15
   LDA   v0+2
   CMP   #$E9
   BNE   .jcmp_skip@15
   LDA   v0+1
   CMP   #$60
   BNE   .jcmp_skip@15
   LDA   v0
   CMP   #$E4
   BEQ   .cmp_true@16
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
   LDA   v0+3
   BNE   .cmp_true@16
   LDA   v0+2
   BNE   .cmp_true@16
   LDA   v0+1
   BNE   .cmp_true@16
   LDA   v0
   LDX   #$00
   CMP   v2
   BEQ   .cmp_end@17
.cmp_true@16:
   LDX   #$01
.cmp_end@17:
   STX   __local_check__1
   LDA   v0+3
   STA   HARGS+3
   LDX   #$02
.check@reroll@1:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   LDA   #$FF
   JSR   ckd8@run0
   JSR   udivmod32
   LDA   __local_check__1
   CLC
   ADC   HARGS+8
   STA   __local_check__6
   LDA   #$00
   ADC   HARGS+9
   STA   __local_check__5
   LDA   #$00
   ADC   HARGS+10
   STA   __local_check__4
   LDA   #$00
   ADC   HARGS+11
   STA   __local_check__3
   LDA   v5
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_check__1
   LDA   v1+1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_check__r_2
   STA   __local_check__r_0
   LDA   v0
   CMP   v1
   LDA   v0+1
   SBC   v1+1
   LDA   v0+2
   SBC   __local_check__r_2
   LDA   v0+3
   SBC   __local_check__r_0
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   ORA   v5
   STA   __local_check__r_2
   LDA   __local_check__1
   STA   __local_check__r_0
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_check__6
   STA   HARGS
   LDA   __local_check__5
   STA   HARGS+1
   LDA   __local_check__4
   STA   HARGS+2
   LDA   __local_check__3
   STA   HARGS+3
   LDA   __local_check__r_2
   STA   HARGS+4
   LDA   __local_check__r_0
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+11
   BNE   .jcmp_skip@26
   LDA   HARGS+10
   CMP   #$84
   BNE   .jcmp_skip@26
   LDA   HARGS+9
   CMP   #$6D
   BNE   .jcmp_skip@26
   LDA   HARGS+8
   CMP   #$CF
   BEQ   .if_end@20
.jcmp_skip@26:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v2
   CMP   #$0D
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

v0:
   DC.L  $83E960E4

v1:
   DC.W  $8000

v3:
   DC.W  $FFFF

v4:
   DC.L  $FFFFFFFF

v5:
   DC.B  $01

__zp_init:
   SUBROUTINE

   LDA   #$0D
   STA   v2
   RTS
