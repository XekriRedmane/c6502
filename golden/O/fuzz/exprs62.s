SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v5	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_0	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_check__2	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__4	EQU	$8B
__local_check__5	EQU	$8C
__local_check__6	EQU	$8D
__local_check__7	EQU	$8E

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals= indirect=false in_cycle=false
; def ckd11 params= locals= indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.bss local=false zero=true
; item v2 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=1 at=auto def=true init=$80 weight=5
; zp v5 size=1 at=auto def=true init=$01 weight=4
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v5
   SEC
   SBC   #$0D
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run0
   CLC
   ADC   #$12
   CLC
   ADC   v1
   STA   __local_ckd8__2
   LDA   #$00
   ADC   v1+1
   BCS   .or_true@0
   BNE   .or_true@0
   LDA   __local_ckd8__2
   CMP   #$12
   BNE   .or_true@0
   LDA   #$00
   TAX
   RTS
.or_true@0:
   LDA   #$01
   LDX   #$00
   RTS

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDA   v3
   CMP   #$14
   LDA   #$02
   ADC   #$00
   STA   __local_ckd9__1
   LDA   v5
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_ckd9__1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STY   HARGS+7
   STY   HARGS+12
   STA   HARGS+13
   LDA   v5
   STA   HARGS+8
   STY   HARGS+14
   STY   HARGS+15
   JSR   mul64
   SEC
   LDA   HARGS+18
   LDA   HARGS+19
   SBC   #$80
   LDA   HARGS+20
   SBC   #$00
   LDA   HARGS+21
   SBC   #$00
   LDA   HARGS+22
   SBC   #$00
   LDA   HARGS+23
   SBC   #$00
   BCS   .or_true@2
   LDA   HARGS+19
   BNE   .or_true@2
   LDA   HARGS+18
   BNE   .or_true@2
   LDA   HARGS+17
   BNE   .or_true@2
   LDA   HARGS+16
   CMP   #$03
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

   LDX   #$00
   TXA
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

   LDA   v0+3
   BNE   .jcmp_skip@3
   LDA   v0+2
   BNE   .jcmp_skip@3
   LDA   v0+1
   BNE   .jcmp_skip@3
   LDA   v0
   CMP   #$01
   BNE   .jcmp_skip@3
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@13
.jcmp_skip@3:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@13:
   STA   __local_check__fail_1
   LDA   v0
   STA   __local_check__7
   LDA   v0+1
   STA   __local_check__6
   LDA   v0+2
   STA   __local_check__5
   LDA   v0+3
   STA   __local_check__4
   LDA   #$02
   CMP   v4
   LDA   #$00
   SBC   v4+1
   LDA   #$00
   SBC   v4+2
   LDA   #$00
   SBC   v4+3
   LDA   #$00
   ROL
   STA   __local_check__3
   LDX   #$03
.check@reroll@0:
   LDA   v0,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDX   #$03
.check@reroll@1:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@1
   JSR   mul32
   LDX   #$03
.check@reroll@2:
   LDA   HARGS+8,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@2
   LDA   __local_check__3
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   __local_check__7
   CLC
   ADC   HARGS+8
   STA   __local_check__2
   LDA   __local_check__6
   ADC   HARGS+9
   STA   __local_check__1
   LDA   __local_check__5
   ADC   HARGS+10
   STA   __local_check__0
   LDA   __local_check__4
   ADC   HARGS+11
   BNE   .jcmp_skip@4
   LDA   __local_check__0
   BNE   .jcmp_skip@4
   LDA   __local_check__1
   BNE   .jcmp_skip@4
   LDA   __local_check__2
   CMP   #$01
   BEQ   .if_end@14
.jcmp_skip@4:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v2+1
   BNE   .jcmp_skip@5
   LDA   v2
   CMP   #$08
   BEQ   .if_end@15
.jcmp_skip@5:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v5
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__0
   LDA   v2
   CMP   v5
   LDA   v2+1
   SBC   __local_check__0
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   ckd8@run0
   TAY
   LDA   v3
   CLC
   SBC   #$45
   TYA
   ADC   #$00
   STA   __local_check__r_0
   LDA   #$00
   CMP   v0
   SBC   v0+1
   LDA   #$00
   SBC   v0+2
   LDA   #$80
   SBC   v0+3
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   JSR   ckd8@run0
   TAX
   LDA   #$00
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@11
.shift_loop@10:
   ASL   __local_check__r_0
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@10
.shift_done@11:
   LDA   __local_check__0
   BNE   .jcmp_skip@12
   LDA   __local_check__r_0
   CMP   #$02
   BEQ   .if_end@16
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v3
   CMP   #$80
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v1
   ORA   v1+1
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   v3
   CMP   #$80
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

v0:
   DC.L  $00000001

v1:
   DS.B  2

v2:
   DC.W  $0008

v4:
   DC.L  $2BF3F8EA

__zp_init:
   SUBROUTINE

   LDA   #$80
   STA   v3
   LDA   #$01
   STA   v5
   RTS
