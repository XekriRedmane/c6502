SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v5	EQU	$26
v0	EQU	$27
v3	EQU	$28
v2	EQU	$2A
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__1	EQU	$86
__local_ckd__0	EQU	$86
__local_check__2	EQU	$87
__local_check__3	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__6	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__7	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd11__r	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd9__5	EQU	$8D
__local_ckd8__r	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd10__r	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd9__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__r,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r indirect=false in_cycle=false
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
; item v1 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v5 size=1 at=auto def=true init=$01 weight=5
; zp v0 size=1 at=auto def=true init=$58 weight=4
; zp v3 size=2 at=auto def=true init=$00,$00 weight=8
; zp v2 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=2
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__1
   STA   __local_ckd8__3
   STA   __local_ckd8__0
   LDA   #$00
   SEC
   SBC   v4
   STA   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__1
   STA   __local_ckd8__1
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__0
   JSR   ckd8@run0
   JSR   ckd8@run0
   JSR   ckd8@run0
   JSR   ckd8@run0
   LDX   __local_ckd8__1
   STX   __local_ckd8__r+1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$FF
   BNE   .or_true@0
   LDA   __local_ckd8__2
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

ckd8@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   v0
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_ckd9__7
   STA   __local_ckd9__6
   STA   __local_ckd9__5
   LDA   v3
   CMP   #$01
   LDA   v3+1
   SBC   #$00
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0E
   EOR   #$FF
   SEC
   ADC   v0
   STA   __local_ckd9__4
   LDA   __local_ckd9__7
   SBC   #$00
   STA   __local_ckd9__7
   LDA   __local_ckd9__6
   SBC   #$00
   STA   __local_ckd9__6
   LDA   __local_ckd9__5
   SBC   #$00
   STA   __local_ckd9__5
   JSR   ckd8@run0
   STA   __local_ckd9__3
   JSR   ckd8@run0
   STA   __local_ckd9__2
   JSR   ckd8@run0
   STA   __local_ckd9__1
   JSR   ckd8@run0
   STA   __local_ckd9__0
   LDA   __local_ckd9__4
   STA   __local_ckd9__r
   LDA   #$7F
   CMP   __local_ckd9__4
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   SBC   __local_ckd9__3
   LDA   #$00
   SBC   __local_ckd9__2
   LDA   #$00
   SBC   __local_ckd9__1
   LDA   #$00
   SBC   __local_ckd9__0
   BVC   .jcmp_novf@5
   EOR   #$80
.jcmp_novf@5:
   BMI   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$4A
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v1+1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   TAY
   TAX
   LDA   v1
   SEC
   SBC   v5
   STA   __local_ckd10__1
   LDA   v1+1
   SBC   #$00
   STA   __local_ckd10__4
   TYA
   SBC   #$00
   STA   __local_ckd10__3
   TXA
   SBC   #$00
   STA   __local_ckd10__2
   LDA   #$00
   BVC   .ckd_novf@8
   LDA   #$01
.ckd_novf@8:
   TAY
   LDA   __local_ckd10__4
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+3
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__1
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

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   v0
   SEC
   SBC   #$0F
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$11
   STA   HARGS
   LDA   v5
   CMP   #$02
   LDA   #$0C
   ADC   #$00
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd11__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd11__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$D8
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
   ORA   v3+1
   BNE   .or_true@12
   LDA   v5
   BEQ   .or_end@13
.or_true@12:
   LDA   #$01
.or_end@13:
   LDY   #$33
   STY   HARGS
   JSR   umul8x8
   STA   __local_check__2
   LDA   v3
   AND   v3
   TAX
   LDA   #$00
   STA   __local_check__fail
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@11
.shift_loop@10:
   ASL   __local_check__fail
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@10
.shift_done@11:
   LDA   __local_check__2
   CMP   __local_check__0
   BEQ   .check@asm_ssa_block@2
.xjump@0:
   LDA   #$00
   BEQ   .if_end@14
.check@asm_ssa_block@2:
   LDA   HARGS+1
   CMP   __local_check__fail
   BNE   .xjump@0
   LDA   #$01
.if_end@14:
   STA   __local_check__fail
   LDY   #$00
   LDA   v2
   STA   __local_check__0
   BMI   .sx_neg@12
   TYA
   JMP   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_check__1
   LDA   v1+1
   BMI   .sx_neg@14
   TYA
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__7
   EOR   #$80
   STA   __local_check__6
   LDA   v3+1
   BMI   .sx_neg@16
   TYA
   JMP   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__3
   STA   __local_check__2
   LDA   __local_check__6
   CMP   __local_check__2
   BNE   .thread@0
   LDA   __local_check__7
   CMP   __local_check__3
   BNE   .thread@0
   LDA   v1+1
   CMP   v3+1
   BNE   .thread@0
   LDA   v1
   CMP   v3
   BEQ   .cmp_true@18
.thread@0:
   TYA
   JMP   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   TAX
   BEQ   .shift_done@22
.shift_loop@21:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@21
.shift_done@22:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@15
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@15:
   LDA   v0
   CMP   v0
   BNE   .cmp_true@23
   TYA
   JMP   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   STA   __local_check__1
   LDA   v2
   BEQ   .lnot_true@25
   TYA
   JMP   .lnot_end@26
.lnot_true@25:
   LDA   #$01
.lnot_end@26:
   EOR   __local_check__1
   STA   __local_check__0
   STY   __local_check__1
   LDA   v1
   SEC
   SBC   v3
   STA   __local_check__3
   LDA   v1+1
   SBC   v3+1
   ORA   __local_check__3
   BEQ   .and_false@16
   LDA   v3
   BEQ   .and_false@16
   LDX   #$01
   BNE   .and_end@17
.and_false@16:
   TAX
.and_end@17:
   BEQ   .shift_done@28
.shift_loop@27:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   LDA   __local_check__1
   BNE   .jcmp_skip@29
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@18
.jcmp_skip@29:
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@18:
   LDA   v5
   CMP   v1
   TYA
   SBC   v1+1
   BVC   .cmp_novf@30
   EOR   #$80
.cmp_novf@30:
   ASL
   TYA
   ROL
   CMP   v5
   TYA
   ROL
   EOR   #$01
   SEC
   EOR   #$FF
   ADC   #$00
   STA   __local_check__1
   TYA
   SBC   #$00
   CMP   #$FF
   BNE   .jcmp_skip@31
   LDA   __local_check__1
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@31:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@19:
   LDA   v3
   AND   v1
   STA   __local_check__1
   LDA   v3+1
   AND   v1+1
   STA   __local_check__0
   LDA   #$44
   CMP   __local_check__1
   TYA
   SBC   __local_check__0
   BVC   .cmp_novf@32
   EOR   #$80
.cmp_novf@32:
   ASL
   TYA
   ROL
   STA   __local_check__2
   LDA   v2
   BMI   .sx_neg@33
   TYA
   JMP   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_check__0
   CPY   __local_check__0
   BNE   .jcmp_skip@35
   LDA   __local_check__2
   CMP   v2
   BEQ   .if_end@20
.jcmp_skip@35:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@20:
   TYA
   TAX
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

v1:
   DC.W  $0001

v4:
   DC.B  $01

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v2
   STA   v3
   STA   v3+1
   LDA   #$58
   STA   v0
   LDA   #$01
   STA   v5
   RTS
