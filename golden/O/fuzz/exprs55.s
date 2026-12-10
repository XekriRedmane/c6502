SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
v3	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_check__2	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd8__2	EQU	$8A

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals= indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$80 weight=7
; zp v3 size=1 at=auto def=true init=$00 weight=4
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v1
   CLC
   ADC   #$99
   STA   __local_ckd8__2
   LDA   v1+1
   ADC   #$5B
   STA   __local_ckd8__1
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd8__1
   CMP   #$DB
   BNE   .or_true@0
   LDA   __local_ckd8__2
   CMP   #$99
   BNE   .or_true@0
   LDA   #$00
   TAX
   RTS
.or_true@0:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   v2
   CMP   #$08
   LDA   #$05
   ADC   #$00
   CLC
   BCS   .or_true@2
   CMP   #$06
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

ckd11:
   SUBROUTINE

   LDA   v2
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd11__1
   LDA   v2
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__1
   CMP   #$FF
   BNE   .or_true@6
   LDA   v2
   CMP   #$80
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   LDA   #$01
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

   LDA   v3
   ORA   v2
   EOR   v1
   STA   __local_check__r
   LDA   v1+1
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   AND   #$1F
   CMP   #$1F
   BNE   .jcmp_skip@7
   LDA   v1+1
   CMP   #$80
   BNE   .jcmp_skip@7
   LDA   __local_check__r
   CMP   #$80
   BNE   .jcmp_skip@7
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@7:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v2
   CMP   #$80
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v0
   BNE   .or_true@14
   LDA   v3
   BEQ   .or_end@15
.or_true@14:
   LDA   #$01
.or_end@15:
   STA   __local_check__1
   LDA   v3
   CMP   __local_check__1
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   BCC   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@18:
   LDA   #$07
   CLC
   SBC   v5
   LDA   #$00
   SBC   v5+1
   LDA   #$00
   SBC   v5+2
   LDA   #$00
   ROL
   STA   __local_check__2
   LDA   v0
   BEQ   .and_false@20
   LDA   v4
   ORA   v4+1
   ORA   v4+2
   BEQ   .and_false@20
   LDX   #$01
   BNE   .and_end@21
.and_false@20:
   TAX
.and_end@21:
   LDA   #$00
   STA   __local_check__3
   CPX   #$00
   BEQ   .shift_done@9
.shift_loop@8:
   ASL   __local_check__2
   ROL   __local_check__3
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   __local_check__3
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   AND   #$03
   TAY
   LDA   __local_check__2
   CMP   v5
   LDA   __local_check__3
   SBC   v5+1
   TYA
   SBC   v5+2
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@22
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   LDA   v2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   LDY   #$80
   STY   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDX   #$02
.check@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+3
   LDY   #$07
   STY   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   STA   __local_check__r
   LDA   HARGS+9
   STA   __local_check__0
   LDA   HARGS+10
   AND   #$03
   LSR
   STA   __local_check__1
   ROR   __local_check__0
   ROR   __local_check__r
   LDA   __local_check__r
   ORA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@23
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@23:
   LDA   v2
   CMP   #$80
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
   DC.B  $0F

v1:
   DC.W  $8000

v4:
   DC.B  $FF
   DC.B  $FF
   DC.B  $1F

v5:
   DS.B  3

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v3
   LDA   #$80
   STA   v2
   RTS
