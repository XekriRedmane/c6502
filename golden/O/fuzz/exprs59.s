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
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd10__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd11__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd11__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd8__r	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd9__6	EQU	$8E
__local_ckd11__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd9__8	EQU	$90
__local_ckd9__9	EQU	$91
__local_ckd9__10	EQU	$92
__local_ckd11__r	EQU	$93
__local_ckd9__11	EQU	$93
__local_ckd9__12	EQU	$94
__local_ckd9__r	EQU	$97

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__r,__local_ckd11__12,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15,__local_ckd11__16,__local_ckd11__17,__local_ckd11__18 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__r,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18 indirect=false in_cycle=false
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
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.bss local=false zero=true
; item v1 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$AE weight=6
; runtime hargs_size=32 hargs_need=10
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v4
   CMP   #$01
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$13
   STA   __local_ckd8__2
   LDA   v2
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd8__1
   LDA   v2
   CLC
   ADC   __local_ckd8__2
   BCC   .carry_inc@0
   INC   __local_ckd8__1
.carry_inc@0:
   STA   __local_ckd8__r
   LDA   __local_ckd8__1
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$C1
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

   LDA   v5
   CLC
   ADC   #$F5
   STA   __local_ckd9__12
   LDA   v5+1
   ADC   #$FF
   STA   __local_ckd9__11
   LDA   v5+2
   ADC   #$FF
   STA   __local_ckd9__10
   LDA   v5+3
   ADC   #$FF
   STA   __local_ckd9__9
   LDA   #$00
   ADC   #$FF
   STA   __local_ckd9__8
   LDA   #$00
   ADC   #$FF
   STA   __local_ckd9__7
   LDA   #$00
   ADC   #$FF
   STA   __local_ckd9__6
   LDA   #$00
   ADC   #$FF
   STA   __local_ckd9__5
   LDA   #$00
   ROL
   LDX   __local_ckd9__12
   STX   __local_ckd9__r
   LDX   __local_ckd9__11
   STX   __local_ckd9__r+1
   LDX   __local_ckd9__10
   STX   __local_ckd9__r+2
   LDX   __local_ckd9__9
   STX   __local_ckd9__r+3
   SEC
   SBC   #$01
   STA   __local_ckd9__4
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__3
   LDA   #$FF
   CMP   __local_ckd9__12
   SBC   __local_ckd9__11
   LDA   #$FF
   SBC   __local_ckd9__10
   LDA   #$7F
   SBC   __local_ckd9__9
   LDA   #$00
   SBC   __local_ckd9__8
   LDA   #$00
   SBC   __local_ckd9__7
   LDA   #$00
   SBC   __local_ckd9__6
   LDA   #$00
   SBC   __local_ckd9__5
   LDA   #$00
   ROL
   STA   __local_ckd9__1
   LDA   __local_ckd9__3
   ORA   __local_ckd9__4
   BEQ   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@4:
   LDA   #$01
.cmp_end@3:
   AND   __local_ckd9__1
   STA   __local_ckd9__2
   SEC
   LDA   __local_ckd9__10
   LDA   __local_ckd9__9
   SBC   #$80
   LDA   __local_ckd9__8
   SBC   #$FF
   LDA   __local_ckd9__7
   SBC   #$FF
   LDA   __local_ckd9__6
   SBC   #$FF
   LDA   __local_ckd9__5
   SBC   #$FF
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_ckd9__1
   LDA   __local_ckd9__5
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd9__1
   STA   __local_ckd9__1
   LDA   __local_ckd9__3
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd9__4
   CMP   #$FF
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   AND   __local_ckd9__1
   ORA   __local_ckd9__2
   BEQ   .or_true@2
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
   CMP   #$FF
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v0
   CMP   #$0F
   LDA   v0+1
   SBC   #$00
   LDA   #$05
   ADC   #$00
   STA   __local_ckd10__2
   LDA   v2
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_ckd10__0
   LDA   __local_ckd10__2
   SEC
   SBC   v2
   STA   __local_ckd10__1
   LDA   #$00
   SBC   __local_ckd10__0
   BMI   .or_true@4
   LDA   __local_ckd10__1
   CMP   #$57
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v4
   CLC
   ADC   #$01
   STA   __local_ckd11__7
   LDA   v4+1
   ADC   #$00
   TAY
   JSR   ckd11@run0
   TAX
   JSR   ckd11@run0
   PHA
   JSR   ckd11@run0
   STA   __local_ckd11__4
   JSR   ckd11@run0
   STA   __local_ckd11__3
   JSR   ckd11@run0
   STA   __local_ckd11__2
   JSR   ckd11@run0
   STA   __local_ckd11__1
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__4
   STA   __local_ckd11__r+4
   LDA   __local_ckd11__3
   STA   __local_ckd11__r+5
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+6
   LDA   __local_ckd11__1
   BCS   .or_true@6
   BNE   .or_true@6
   LDA   __local_ckd11__r+6
   BNE   .or_true@6
   LDA   __local_ckd11__r+5
   BNE   .or_true@6
   LDA   __local_ckd11__r+4
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$01
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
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

   LDA   v0
   STA   HARGS
   STA   HARGS+2
   LDA   v0+1
   STA   HARGS+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   ORA   HARGS+5
   BEQ   .and_false@12
   LDA   v2
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__r_3
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   v5
   CMP   v2
   LDA   v5+1
   SBC   __local_check__r_3
   LDA   v5+2
   SBC   __local_check__fail_0
   LDA   v5+3
   SBC   __local_check__fail_1
   BCS   .check@ssa_block@5
   LDA   v2
   BNE   .check@ssa_block@5
.and_false@12:
   STA   __local_check__fail_0
   BEQ   .if_end@16
.check@ssa_block@5:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@16:
   STA   __local_check__fail_1
   LDA   v3+4
   BNE   .jcmp_skip@15
   LDA   v3+3
   BNE   .jcmp_skip@15
   LDA   v3+2
   BNE   .jcmp_skip@15
   LDA   v3+1
   BNE   .jcmp_skip@15
   LDA   v3
   CMP   #$01
   BEQ   .if_end@17
.jcmp_skip@15:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@17:
   LDA   v1
   EOR   v1
   TAY
   LDA   v1+1
   EOR   v1+1
   STA   __local_check__r_0
   LDA   v1+2
   EOR   v1+2
   STA   __local_check__r_1
   LDA   v1+3
   EOR   v1+3
   STA   __local_check__r_2
   LDA   v1+4
   EOR   v1+4
   STA   __local_check__r_3
   TYA
   ORA   __local_check__r_0
   ORA   __local_check__r_1
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@20
   LDA   v4+3
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   AND   #$3F
   STA   __local_check__r_3
   LDA   v1
   CMP   v4
   LDA   v1+1
   SBC   v4+1
   LDA   v1+2
   SBC   v4+2
   LDA   v1+3
   SBC   v4+3
   LDA   v1+4
   SBC   __local_check__r_3
   BCS   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@20:
   LDA   v0
   CMP   v1
   LDA   v0+1
   SBC   v1+1
   LDA   #$00
   SBC   v1+2
   LDA   #$00
   SBC   v1+3
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDY   #$00
   BCC   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@21:
   LDA   v2
   BMI   .sx_neg@19
   TYA
   JMP   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   TAX
   LDA   v5
   CLC
   SBC   #$01
   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   TYA
   ROL
   EOR   #$FF
   SEC
   ADC   #$00
   STA   __local_check__r_2
   LDA   #$80
   SBC   #$00
   STA   __local_check__r_3
   LDA   v2
   EOR   __local_check__r_2
   STA   __local_check__r_2
   TXA
   EOR   __local_check__r_3
   CMP   #$80
   BNE   .jcmp_skip@21
   LDA   __local_check__r_2
   CMP   #$51
   BEQ   .if_end@22
.jcmp_skip@21:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@22:
   LDA   v2
   BMI   .sx_neg@22
   TYA
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   HARGS+3
   LDA   v5
   STA   HARGS
   LDA   v5+1
   STA   HARGS+1
   LDA   v2
   STA   HARGS+2
   JSR   udivmod16
   LDA   HARGS+7
   BNE   .jcmp_skip@24
   LDA   HARGS+6
   CMP   #$0A
   BEQ   .if_end@23
.jcmp_skip@24:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@23:
   LDA   v0
   ORA   v0+1
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   v4
   ORA   v4+1
   ORA   v4+2
   ORA   v4+3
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
   DS.B  2

v1:
   DS.B  4
   DC.B  $20

v3:
   DC.B  $01
   DS.B  4

v4:
   DS.B  4

v5:
   DC.L  $0000000A

__zp_init:
   SUBROUTINE

   LDA   #$AE
   STA   v2
   RTS
