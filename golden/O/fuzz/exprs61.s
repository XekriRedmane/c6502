SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
v3	EQU	$27
v0	EQU	$28
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__r_6	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_5	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_4	EQU	$87
__local_check__r_3	EQU	$88
__local_check__r_2	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__r_1	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_check__r_0	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_check__0	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd8__r	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_check__1	EQU	$8D
__local_ckd10__5	EQU	$8D
__local_check__2	EQU	$8E
__local_ckd10__r	EQU	$8E
__local_ckd11__r	EQU	$8E
__local_check__3	EQU	$8F
__local_ckd9__r	EQU	$8F
__local_check__4	EQU	$90
__local_check__5	EQU	$91
__local_check__6	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__r_6,__local_check__r_5,__local_check__r_4,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__r,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__r,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7 indirect=false in_cycle=false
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
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v1 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$80 weight=7
; zp v3 size=1 at=auto def=true init=$80 weight=5
; zp v0 size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=16
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__2
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__3
   LDA   v3
   CMP   #$09
   LDA   #$06
   ADC   #$00
   STA   HARGS
   LDA   v3
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd8__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd8__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd8__2),Y
   INY
   STA   (__local_ckd8__2),Y
   LDA   __local_ckd8__r+3
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   CMP   #$03
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$80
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

   LDA   v2
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$11
   STA   __local_ckd9__1
   LDA   v2
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   TAX
   PHA
   LDA   v2
   CLC
   ADC   __local_ckd9__1
   STA   __local_ckd9__1
   TYA
   ADC   #$00
   STA   __local_ckd9__4
   TXA
   ADC   #$00
   STA   __local_ckd9__3
   PLA
   ADC   #$00
   STA   __local_ckd9__2
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd9__4
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+3
   TYA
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
   LDA   __local_ckd9__1
   CMP   #$91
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
   LDA   v3
   CMP   #$0C
   LDA   #$0F
   ADC   #$00
   STA   __local_ckd10__1
   LDA   v2
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+3
   LDA   __local_ckd10__1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   v2
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+5
   STA   __local_ckd10__2
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_ckd10__1
   LDA   HARGS+4
   LDY   #$00
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__2
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__1
   INY
   STA   (__local_ckd10__4),Y
   INY
   STA   (__local_ckd10__4),Y
   LDA   __local_ckd10__r+3
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+2
   CMP   #$FF
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   CMP   #$F8
   BNE   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v2
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_ckd11__2
   LDA   v2
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   TAY
   LDA   v2
   SEC
   SBC   v2
   STA   __local_ckd11__3
   TYA
   SBC   __local_ckd11__2
   STA   __local_ckd11__2
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_ckd11__r+2
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+1
   BMI   .or_true@6
   LDA   __local_ckd11__3
   ORA   __local_ckd11__r+1
   ORA   __local_ckd11__r+2
   ORA   __local_ckd11__r+3
   BNE   .or_true@6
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

   LDX   #$05
.check@reroll@0:
   LDA   v5+1,X
   STA   HARGS+1,X
   DEX
   BPL   .check@reroll@0
   LDA   #$00
   STA   HARGS+7
   LDA   v5
   STA   HARGS
   STA   HARGS+8
   JSR   asl64
   LDA   HARGS+15
   AND   #$7F
   STA   __local_check__r_0
   LDA   v4
   ORA   v4+1
   BNE   .or_true@12
   LDA   v0
   BEQ   .or_end@13
.or_true@12:
   LDA   #$01
.or_end@13:
   LDY   #$00
   CMP   HARGS+9
   TYA
   SBC   HARGS+10
   TYA
   SBC   HARGS+11
   TYA
   SBC   HARGS+12
   TYA
   SBC   HARGS+13
   TYA
   SBC   HARGS+14
   TYA
   SBC   __local_check__r_0
   TYA
   ROL
   STA   __local_check__r_6
   LSR
   TYA
   ROR
   SEC
   SBC   __local_check__r_6
   TAX
   TYA
   SBC   #$00
   STA   __local_check__r_5
   TYA
   SBC   #$00
   STA   __local_check__r_6
   TYA
   SBC   #$00
   STA   __local_check__fail
   TXA
   ORA   __local_check__r_5
   ORA   __local_check__r_6
   ORA   __local_check__fail
   BEQ   .if_end@14
.check@ssa_block@3:
   LDA   #$01
.if_end@14:
   STA   __local_check__fail
   LDX   #$00
   LDA   v4+1
   BMI   .sx_neg@13
   TXA
   JMP   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__r_4
   STA   __local_check__r_5
   LDA   v3
   CMP   v4
   TXA
   SBC   v4+1
   TXA
   SBC   __local_check__r_4
   TXA
   SBC   __local_check__r_5
   BCC   .if_end@15
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@15:
   LDA   v3
   CMP   #$80
   BEQ   .if_end@16
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@16:
   LDA   v5+6
   BNE   .jcmp_skip@15
   LDA   v5+5
   BNE   .jcmp_skip@15
   LDA   v5+4
   BNE   .jcmp_skip@15
   LDA   v5+3
   BNE   .jcmp_skip@15
   LDA   v5+2
   BNE   .jcmp_skip@15
   LDA   v5+1
   BNE   .jcmp_skip@15
   LDA   v5
   CMP   #$0A
   BEQ   .if_end@17
.jcmp_skip@15:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@17:
   LDA   v0
   BMI   .sx_neg@16
   TXA
   JMP   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__r_6
   TAY
   PHA
   STA   __local_check__3
   STA   __local_check__2
   AND   #$7F
   STA   __local_check__1
   LDA   #$01
   ORA   __local_check__r_6
   PHA
   LDA   v5
   EOR   #$FF
   STA   __local_check__r_6
   LDA   v5+1
   EOR   #$FF
   STA   __local_check__r_0
   LDA   v5+2
   EOR   #$FF
   STA   __local_check__r_1
   LDA   v5+3
   EOR   #$FF
   STA   __local_check__r_2
   LDA   v5+4
   EOR   #$FF
   STA   __local_check__r_3
   LDA   v5+5
   EOR   #$FF
   STA   __local_check__r_4
   LDA   v5+6
   EOR   #$FF
   AND   #$7F
   STA   __local_check__r_5
   LDA   v0
   EOR   __local_check__r_6
   STA   __local_check__r_6
   PLA
   EOR   __local_check__r_0
   STA   __local_check__r_0
   TYA
   EOR   __local_check__r_1
   STA   __local_check__r_1
   PLA
   EOR   __local_check__r_2
   STA   __local_check__r_2
   LDA   __local_check__3
   EOR   __local_check__r_3
   STA   __local_check__r_3
   LDA   __local_check__2
   EOR   __local_check__r_4
   STA   __local_check__r_4
   LDA   __local_check__1
   EOR   __local_check__r_5
   TAY
   LDA   #$80
   ORA   __local_check__r_6
   STA   __local_check__r_6
   TYA
   CMP   #$7F
   BNE   .jcmp_skip@18
   LDA   __local_check__r_4
   CMP   #$FF
   BNE   .jcmp_skip@18
   LDA   __local_check__r_3
   CMP   #$FF
   BNE   .jcmp_skip@18
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@18
   LDA   __local_check__r_1
   CMP   #$FF
   BNE   .jcmp_skip@18
   LDA   __local_check__r_0
   CMP   #$FE
   BNE   .jcmp_skip@18
   LDA   __local_check__r_6
   CMP   #$F5
   BEQ   .if_end@18
.jcmp_skip@18:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@18:
   TXA
   CMP   v1+3
   BNE   .if_end@19
   CMP   v1+2
   BNE   .if_end@19
   CMP   v1+1
   BNE   .if_end@19
   LDA   #$02
   CMP   v1
   BNE   .if_end@19
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@19:
   LDA   v2
   BMI   .sx_neg@22
   TXA
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   TAY
   LDA   v2
   CMP   v4
   TYA
   SBC   v4+1
   BVC   .cmp_novf@24
   EOR   #$80
.cmp_novf@24:
   ASL
   TXA
   ROL
   STA   __local_check__r_4
   LDA   v2
   BMI   .sx_neg@25
   TXA
   JMP   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   TAY
   LDA   v2
   CMP   __local_check__r_4
   TYA
   SBC   #$00
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   TXA
   ROL
   EOR   #$01
   CLC
   ADC   v4
   STA   __local_check__r_5
   LDA   v4+1
   ADC   #$00
   CMP   #$55
   BNE   .jcmp_skip@28
   LDA   __local_check__r_5
   CMP   #$AB
   BEQ   .if_end@20
.jcmp_skip@28:
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@20:
   LDA   v5
   SEC
   SBC   v1
   STA   __local_check__r_0
   LDA   v5+1
   SBC   v1+1
   STA   __local_check__r_1
   LDA   v5+2
   SBC   v1+2
   STA   __local_check__r_2
   LDA   v5+3
   SBC   v1+3
   STA   __local_check__r_3
   LDA   v5+4
   SBC   #$00
   STA   __local_check__r_4
   LDA   v5+5
   SBC   #$00
   STA   __local_check__r_5
   LDA   v5+6
   SBC   #$00
   LDY   __local_check__r_0
   STY   __local_check__6
   LDY   __local_check__r_1
   STY   __local_check__5
   LDY   __local_check__r_2
   STY   __local_check__4
   LDY   __local_check__r_3
   STY   __local_check__3
   LDY   __local_check__r_4
   STY   __local_check__2
   LDY   __local_check__r_5
   STY   __local_check__1
   AND   #$7F
   STA   __local_check__0
   LDA   v0
   BMI   .sx_neg@29
   TXA
   JMP   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_check__r_6
   LDA   v4
   CMP   v0
   LDA   v4+1
   SBC   __local_check__r_6
   BVC   .cmp_novf@31
   EOR   #$80
.cmp_novf@31:
   ASL
   TXA
   ROL
   EOR   #$01
   STA   __local_check__r_0
   LDA   __local_check__6
   CMP   __local_check__r_0
   LDA   __local_check__5
   SBC   #$00
   LDA   __local_check__4
   SBC   #$00
   LDA   __local_check__3
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   LDA   __local_check__1
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   BCC   .check@ssa_block@12
   LDA   v1
   ORA   v1+1
   ORA   v1+2
   ORA   v1+3
   BEQ   .if_end@23
.check@ssa_block@12:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@23:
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
   DS.B  4

v4:
   DC.W  $55AB

v5:
   DC.B  $0A
   DS.B  6

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v0
   LDA   #$80
   STA   v2
   STA   v3
   RTS
