SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v4	EQU	$26
v5	EQU	$27
v2	EQU	$28
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__r	EQU	$85
__local_check__0	EQU	$86
__local_ckd__0	EQU	$86
__local_ckd11__0	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd9__5	EQU	$8D
__local_ckd11__r	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd9__7	EQU	$8F
__local_ckd10__r	EQU	$90
__local_ckd9__8	EQU	$90
__local_ckd9__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__r,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__r,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5 indirect=false in_cycle=false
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
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v4 size=1 at=auto def=true init=$04 weight=4
; zp v5 size=1 at=auto def=true init=$00 weight=4
; zp v2 size=1 at=auto def=true init=$01 weight=3
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDY   #$00
   BNE   .or_true@0
   LDA   #$6E
   CMP   #$6E
   BNE   .or_true@0
   TYA
   LDX   #$00
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   v4
   SEC
   SBC   #$0D
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$10
   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_ckd9__8
   JSR   ckd9@run0
   STA   __local_ckd9__7
   JSR   ckd9@run0
   STA   __local_ckd9__6
   JSR   ckd9@run0
   STA   __local_ckd9__5
   JSR   ckd9@run0
   STA   __local_ckd9__4
   JSR   ckd9@run0
   STA   __local_ckd9__3
   JSR   ckd9@run0
   STA   __local_ckd9__2
   JSR   ckd9@run0
   STA   __local_ckd9__1
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __local_ckd9__7
   STX   __local_ckd9__r+1
   LDX   __local_ckd9__6
   STX   __local_ckd9__r+2
   LDX   __local_ckd9__5
   STX   __local_ckd9__r+3
   LDX   __local_ckd9__4
   STX   __local_ckd9__r+4
   LDX   __local_ckd9__3
   STX   __local_ckd9__r+5
   LDX   __local_ckd9__2
   STX   __local_ckd9__r+6
   LDX   __local_ckd9__1
   STX   __local_ckd9__r+7
   CMP   #$01
   BNE   .or_true@2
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
   LDA   __local_ckd9__8
   CMP   #$F0
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   v5
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd10__4
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   LDA   v5
   CLC
   ADC   v0
   STA   __local_ckd10__1
   LDA   __local_ckd10__4
   ADC   v0+1
   BCC   .carry_inc@0
   INC   __local_ckd10__3
   BNE   .carry_inc@0
   INC   __local_ckd10__2
.carry_inc@0:
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__2
   BMI   .or_true@4
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__1
   CMP   #$FF
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v5
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   #$06
   CLC
   ADC   v5
   STA   __local_ckd11__3
   LDA   #$DA
   ADC   __local_ckd11__2
   TAY
   LDA   #$80
   ADC   __local_ckd11__1
   TAX
   LDA   #$00
   ADC   __local_ckd11__0
   PHA
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$80
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$DA
   BNE   .or_true@6
   LDA   __local_ckd11__3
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

   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDA   v2
   STA   HARGS+4
   JSR   mul32
   LDA   v0
   STA   __local_check__fail
   LDA   v0+1
   STA   __local_check__r
   LDX   v1
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_check__fail
   ROL   __local_check__r
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_check__fail
   CLC
   SBC   v0
   LDA   __local_check__r
   SBC   v0+1
   LDA   #$00
   ROL
   STA   HARGS+4
   LDX   #$03
.check@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
.if_end@12:
   STA   __local_check__fail
   LDY   #$00
   LDA   v3
   ORA   v3+1
   BEQ   .vthread@0
   TYA
   BEQ   .if_end@13
.vthread@0:
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@13:
   LDA   v2
   CMP   #$01
   BEQ   .if_end@14
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@14:
   LDA   v0+1
   CMP   #$FF
   BNE   .jcmp_skip@11
   LDA   v0
   CMP   #$FF
   BEQ   .if_end@15
.jcmp_skip@11:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@15:
   LDA   v4
   BMI   .sx_neg@12
   TYA
   JMP   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   TAX
   LDA   v4
   CMP   #$01
   TXA
   SBC   #$00
   TYA
   ROL
   STA   __local_check__r
   LDX   v4
   LDA   #$00
   STA   __local_check__0
   CPX   #$00
   BEQ   .shift_done@17
.shift_loop@16:
   ASL   __local_check__r
   ROL   __local_check__0
   DEX
   BNE   .shift_loop@16
.shift_done@17:
   LDA   __local_check__0
   BNE   .jcmp_skip@18
   LDA   __local_check__r
   CMP   #$10
   BEQ   .if_end@16
.jcmp_skip@18:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@16:
   LDA   v5
   BEQ   .lnot_true@19
   TYA
   JMP   .lnot_end@20
.lnot_true@19:
   LDA   #$01
.lnot_end@20:
   STA   __local_check__0
   TYA
   CMP   v3+1
   BNE   .cmp_end@22
   CMP   v3
   BNE   .cmp_end@22
   LDA   #$01
.cmp_end@22:
   EOR   __local_check__0
   BEQ   .check@ssa_block@9
   LDA   v2
   BNE   .if_end@20
.check@ssa_block@9:
   LDA   __local_check__fail
   ORA   #$40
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

v0:
   DC.W  $FFFF

v1:
   DC.W  $0001

v3:
   DC.W  $0009

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v5
   LDA   #$01
   STA   v2
   LDA   #$04
   STA   v4
   RTS
