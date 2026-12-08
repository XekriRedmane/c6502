SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v1	EQU	$27
v2	EQU	$28
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_ckd11__0	EQU	$88
__local_check__r_0	EQU	$89
__local_check__0	EQU	$8A
__local_ckd9__5	EQU	$8D
__local_ckd9__6	EQU	$8E
__local_ckd9__8	EQU	$90
__local_ckd9__9	EQU	$91
__local_ckd9__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__r,__local_ckd10__3 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__r indirect=false in_cycle=false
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
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item v0 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v3 size=1 at=auto def=true init=$01 weight=6
; zp v1 size=1 at=auto def=true init=$01 weight=3
; zp v2 size=1 at=auto def=true init=$FF weight=3
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #$75
   CMP   #$75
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

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__9
   LDA   v0
   CMP   #$12
   LDA   v0+1
   SBC   #$00
   LDA   v0+2
   SBC   #$00
   LDA   v0+3
   SBC   #$00
   LDA   #$07
   ADC   #$00
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   #$F5
   STA   HARGS+2
   LDA   #$FF
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   STA   __local_ckd9__6
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd9__5
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__6
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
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
   LDA   __local_ckd9__r
   CMP   #$B3
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   #$98
   CMP   #$98
   BNE   .or_true@4
   LDA   #$4A
   CMP   #$4A
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v4+3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   TAY
   TAX
   PHA
   STA   __local_ckd11__0
   LDA   v4
   CLC
   SBC   #$FF
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd11__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   v4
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

   LDA   v3
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   TAY
   LDA   v3
   CMP   v1
   TYA
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   LDX   v0
   BEQ   .shift_done@8
.shift_loop@7:
   LSR
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   ORA   #$00
   BEQ   .and_false@12
   LDA   v2
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_check__fail_0
   LDA   v2
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__r_2
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__r_3
   STA   __local_check__fail_1
   LDA   v5
   CMP   v2
   LDA   #$00
   SBC   __local_check__fail_0
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   JSR   check@run1
   STA   __local_check__fail_0
   LDA   v4
   CMP   v2
   LDA   v4+1
   SBC   __local_check__r_2
   LDA   v4+2
   SBC   __local_check__r_3
   LDA   v4+3
   SBC   __local_check__fail_1
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   JSR   check@run1
   STA   __local_check__fail_1
   LDA   __local_check__fail_0
   CMP   __local_check__fail_1
   BCS   .check@ssa_block@3
.and_false@12:
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@14:
   STA   __local_check__fail_1
   LDA   v1
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@15:
   LDA   v2
   STA   __local_check__r_0
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   PHA
   LDA   v3
   STA   HARGS+1
   LDA   v1
   STA   HARGS+2
   LDA   #$00
   STA   HARGS
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   HARGS+2
   LDA   HARGS+5
   STA   HARGS+3
   LDA   __local_check__r_0
   STA   HARGS
   PLA
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+7
   BNE   .jcmp_skip@21
   LDA   HARGS+6
   CMP   #$FF
   BEQ   .if_end@16
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@16:
   LDA   v3
   SEC
   SBC   v3
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   JSR   check@run1
   STA   __local_check__0
   LDA   v0+3
   CMP   v4+3
   BNE   .cmp_true@23
   LDA   v0+2
   CMP   v4+2
   BNE   .cmp_true@23
   LDA   v0+1
   CMP   v4+1
   BNE   .cmp_true@23
   LDA   v0
   CMP   v4
   BNE   .cmp_true@23
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   EOR   #$FF
   SEC
   ADC   __local_check__0
   STA   HARGS
   LDA   #$00
   SBC   #$00
   STA   HARGS+1
   LDA   v3
   AND   #$7F
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   ORA   HARGS+5
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   v3
   BEQ   .if_end@21
   JSR   check@run0
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   JSR   check@run0
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   v4+3
   CMP   #$FF
   BNE   .jcmp_skip@26
   LDA   v4+2
   CMP   #$FF
   BNE   .jcmp_skip@26
   LDA   v4+1
   CMP   #$FF
   BNE   .jcmp_skip@26
   LDA   v4
   CMP   #$FF
   BEQ   .if_end@25
.jcmp_skip@26:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

check@run0:
   SUBROUTINE

   LDA   v0
   ORA   v0+1
   ORA   v0+2
   ORA   v0+3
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
   DS.B  4

v4:
   DC.L  $FFFFFFFF

v5:
   DC.B  $FF

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   v1
   STA   v3
   LDA   #$FF
   STA   v2
   RTS
