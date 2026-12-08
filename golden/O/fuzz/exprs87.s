SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v0	EQU	$27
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
__local_ckd8__1	EQU	$89
__local_check__0	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__1	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_check__2	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd11__5	EQU	$8D
__local_ckd8__r	EQU	$8D
__local_ckd11__6	EQU	$8E
__local_ckd11__r	EQU	$8F

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__r indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8 indirect=false in_cycle=false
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
; item v2 section=.bss local=false zero=true
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$80 weight=5
; zp v0 size=2 at=auto def=true init=$01,$00 weight=9
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v0
   LSR
   LSR
   LSR
   LSR
   STA   __local_ckd8__1
   LDA   v0
   ASL
   ASL
   ASL
   ASL
   SEC
   SBC   v0
   BCS   .carry_inc@0
   DEC   __local_ckd8__1
.carry_inc@0:
   STA   __local_ckd8__r
   LDA   __local_ckd8__1
   STA   __local_ckd8__r+1
   LDA   #$00
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$0F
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

   LDA   v1
   CMP   #$0F
   LDA   #$09
   ADC   #$00
   CLC
   ADC   v1
   STA   __local_ckd9__2
   LDA   #$00
   ADC   #$00
   BCS   .or_true@2
   BNE   .or_true@2
   LDA   __local_ckd9__2
   CMP   #$8A
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v1
   CMP   #$10
   LDA   #$08
   ADC   #$00
   SEC
   SBC   #$FF
   STA   __local_ckd10__1
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd10__1
   CMP   #$0A
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__5
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__6
   LDA   v0+1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd11__1
   LDA   v3
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   v0
   STA   HARGS
   LDA   v0+1
   STA   HARGS+1
   LDA   __local_ckd11__1
   STA   HARGS+2
   STA   HARGS+3
   LDA   v3
   STA   HARGS+4
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd11__4
   LDA   HARGS+9
   STA   __local_ckd11__3
   LDA   HARGS+10
   STA   __local_ckd11__2
   LDA   HARGS+11
   STA   __local_ckd11__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd11__5),Y
   LDA   __local_ckd11__0
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd11__1
   LDA   #$FF
   CMP   __local_ckd11__4
   LDA   #$00
   SBC   __local_ckd11__3
   LDA   #$00
   SBC   __local_ckd11__2
   LDA   #$00
   SBC   __local_ckd11__0
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd11__1
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$E5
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

   LDA   v2
   ORA   v2+1
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   v0
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   HARGS+4
   LDA   HARGS+6
   STA   HARGS+5
   LDA   HARGS+7
   STA   HARGS+6
   LDA   HARGS+8
   STA   HARGS+7
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   v2+1
   AND   #$07
   EOR   #$04
   SEC
   SBC   #$04
   STA   __local_check__2
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   TAY
   TAX
   LDA   v2
   CMP   v4
   LDA   __local_check__2
   SBC   v4+1
   TYA
   SBC   v4+2
   TXA
   SBC   v4+3
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   HARGS+4
   LDX   #$03
.check@reroll@1:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@1
   JSR   asl32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v1
   CMP   #$80
   BEQ   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v4+3
   CMP   #$62
   BNE   .jcmp_skip@9
   LDA   v4+2
   CMP   #$AA
   BNE   .jcmp_skip@9
   LDA   v4+1
   CMP   #$C2
   BNE   .jcmp_skip@9
   LDA   v4
   CMP   #$C9
   BEQ   .if_end@15
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   #$01
   EOR   v2
   STA   __local_check__1
   LDA   #$00
   EOR   v2+1
   STA   __local_check__0
   LDA   v0+1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   TAY
   TAX
   LDA   v0
   CMP   #$02
   LDA   v0+1
   SBC   #$00
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   LDA   #$00
   ROL
   ORA   __local_check__1
   STA   __local_check__r_2
   LDA   __local_check__0
   BNE   .jcmp_skip@12
   LDA   __local_check__r_2
   CMP   #$01
   BEQ   .if_end@16
.jcmp_skip@12:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v0
   ORA   #$02
   STA   HARGS+2
   LDA   v0+1
   STA   HARGS+3
   STA   HARGS+1
   LDA   v0
   STA   HARGS
   JSR   sdivmod16
   LDA   HARGS+5
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   HARGS+4
   ORA   HARGS+5
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   v5+1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   v4
   EOR   v5
   TAY
   LDA   v4+1
   EOR   v5+1
   STA   __local_check__r_1
   LDA   v4+2
   EOR   __local_check__r_2
   STA   __local_check__r_2
   LDA   v4+3
   EOR   __local_check__r_3
   STA   __local_check__r_3
   TYA
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .lnot_true@17
   LDA   #$00
   BEQ   .lnot_end@18
.lnot_true@17:
   LDA   #$01
.lnot_end@18:
   STA   __local_check__r_2
   LDY   #$00
   TYA
   EOR   #$04
   SEC
   SBC   #$04
   ORA   __local_check__r_2
   BEQ   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   v2
   EOR   #$98
   STA   __local_check__1
   LDA   v0
   ORA   v0
   STA   __local_check__r_0
   LDA   v0+1
   ORA   v0+1
   STA   __local_check__r_1
   LDA   v2+1
   BNE   .or_true@19
   LDA   v2
   CMP   v1
   BNE   .or_true@19
   LDA   v0
   ORA   v0+1
   BEQ   .or_end@20
.or_true@19:
   LDA   #$01
.or_end@20:
   STA   __local_check__r_2
   LDA   v2+1
   CMP   __local_check__r_1
   BNE   .cmp_true@19
   LDA   __local_check__1
   CMP   __local_check__r_0
   BNE   .cmp_true@19
   TYA
   JMP   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   CMP   __local_check__r_2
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

v2:
   DS.B  2

v3:
   DC.B  $E5

v4:
   DC.L  $62AAC2C9

v5:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v0+1
   LDA   #$01
   STA   v0
   LDA   #$80
   STA   v1
   RTS
