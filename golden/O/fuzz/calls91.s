SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
__local_main__m_0	EQU	$80
__zpabi_f1__p1_0	EQU	$80
__local_main__0	EQU	$81
__zpabi_f1__p1_1	EQU	$81
__local_main__1	EQU	$82
__zpabi_f1__p2_0	EQU	$82
__local_main__2	EQU	$83
__zpabi_f1__p2_1	EQU	$83
__local_main__3	EQU	$84
__zpabi_f1__p2_2	EQU	$84
__local_main__4	EQU	$85
__zpabi_f2__p0_0	EQU	$85
__local_main__5	EQU	$86
__zpabi_f2__p0_1	EQU	$86
__zpabi_f2__p0_2	EQU	$87
__local_main__7	EQU	$88
__zpabi_f2__p0_3	EQU	$88
__local_main__8	EQU	$89
__zpabi_f2__p1_0	EQU	$89
__local_main__9	EQU	$8A
__zpabi_f2__p1_1	EQU	$8A
__local_main__m_1	EQU	$8B
__zpabi_f2__p1_2	EQU	$8B
__zpabi_f2__p2_0	EQU	$8C
__zpabi_f2__p2_1	EQU	$8D
__local_f0__p0_1	EQU	$8E
__zpabi_f2__p2_2	EQU	$8E
__local_f0__0	EQU	$8F
__zpabi_f2__p2_3	EQU	$8F
__local_f0__p0_0	EQU	$90
__local_f1__0	EQU	$90
__local_f1__1	EQU	$91
__local_f1__compound_literal	EQU	$96
__local_f1__6	EQU	$97
__local_f1__addr_%56	EQU	$98
__local_f2__r_6	EQU	$9F
__local_f2__r_5	EQU	$A0
__local_f2__r_4	EQU	$A1
__local_f2__r_1	EQU	$A2
__local_f2__r_3	EQU	$A3
__local_f2__r_2	EQU	$A4
__local_f2__r_0	EQU	$A5
__local_f2__1	EQU	$A7
__local_f2__2	EQU	$A8
__local_f2__3	EQU	$A9

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1 locals=__local_f0__p0_1,__local_f0__0,__local_f0__p0_0,__local_f0__1,__local_f0__2 indirect=false in_cycle=false param_regs=A,X
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__p2_2 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__compound_literal,__local_f1__6,__local_f1__addr_%56,__local_f1__8,__local_f1__9,__local_f1__10,__local_f1__11,__local_f1__12,__local_f1__13 indirect=false in_cycle=false param_regs=A,X,,,,,
; def f2 params=__zpabi_f2__0_0,__zpabi_f2__0_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3 locals=__local_f2__r_6,__local_f2__r_5,__local_f2__r_4,__local_f2__r_1,__local_f2__r_3,__local_f2__r_2,__local_f2__r_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,
; def main params= locals=__local_main__m_0,__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__m_1,__local_main__10,__local_main__11 indirect=false in_cycle=false
; call f1 -> f2
; call main -> f0
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=2 at=auto def=true init=$66,$00 weight=10
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

f2:
   SUBROUTINE

   STA   __local_f2__2
   STX   __local_f2__3
   LDA   g1+1
   BMI   .jcmp_neg@0
   ORA   g1
   BNE   .and_false@0
.jcmp_neg@0:
   LDA   g2
   AND   #$07
   TAX
   LDA   g1
   STA   __local_f2__r_6
   LDA   g1+1
   STA   __local_f2__r_5
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   LDA   __local_f2__r_5
   ASL
   ROR   __local_f2__r_5
   ROR   __local_f2__r_6
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   __local_f2__r_6
   ORA   __local_f2__r_5
   BEQ   .and_false@0
   LDA   #$01
   STA   __local_f2__1
   JMP   .and_end@1
.and_false@0:
   LDA   #$00
   STA   __local_f2__1
.and_end@1:
   LDA   g1+1
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_f2__r_5
   STA   __local_f2__r_6
   LDA   __zpabi_f2__p2_0
   ORA   g1
   STA   __local_f2__r_3
   LDA   __zpabi_f2__p2_1
   ORA   g1+1
   STA   __local_f2__r_1
   LDA   __zpabi_f2__p2_2
   ORA   __local_f2__r_5
   STA   __local_f2__r_4
   LDA   __zpabi_f2__p2_3
   ORA   __local_f2__r_6
   STA   __local_f2__r_5
   LDA   g1
   ORA   g1+1
   BEQ   .and_false@2
   LDA   g2
   ORA   g2+1
   ORA   g2+2
   BEQ   .and_false@2
   LDA   #$01
   STA   __local_f2__r_6
   JMP   .and_end@3
.and_false@2:
   LDA   #$00
   STA   __local_f2__r_6
.and_end@3:
   LDA   __local_f2__r_3
   STA   HARGS
   LDA   __local_f2__r_1
   STA   HARGS+1
   LDA   __local_f2__r_4
   STA   HARGS+2
   LDA   __local_f2__r_5
   STA   HARGS+3
   LDA   __local_f2__r_6
   STA   HARGS+4
   JSR   lsr32
   LDA   g1
   EOR   __local_f2__1
   STA   __local_f2__r_1
   LDA   __zpabi_f2__p0_0
   AND   #$07
   STA   __local_f2__r_4
   LDA   __local_f2__r_1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_f2__r_6
   LDA   __local_f2__r_4
   SEC
   SBC   __local_f2__r_1
   LDA   #$00
   SBC   __local_f2__r_6
   LDA   #$00
   ROL
   STA   __local_f2__r_0
   LDA   #$00
   BPL   .sx_done@10
   LDA   #$FF
.sx_done@10:
   STA   __local_f2__r_2
   STA   __local_f2__r_3
   LDA   #$00
   STA   __local_f2__r_1
   LDA   g1
   CLC
   ADC   __local_f2__1
   STA   HARGS
   LDA   HARGS+5
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   __local_f2__r_4
   LDA   __local_f2__r_0
   LDY   #$00
   STA   (__local_f2__2),Y
   LDA   __local_f2__r_1
   INY
   STA   (__local_f2__2),Y
   LDA   __local_f2__r_2
   INY
   STA   (__local_f2__2),Y
   LDA   __local_f2__r_3
   INY
   STA   (__local_f2__2),Y
   LDA   __local_f2__r_4
   INY
   STA   (__local_f2__2),Y
   LDA   #$64
   INY
   STA   (__local_f2__2),Y
   LDA   #$00
   INY
   STA   (__local_f2__2),Y
   RTS

f1:
   SUBROUTINE

   LDA   __zpabi_f1__p2_0
   CLC
   ADC   __zpabi_f1__p1_0
   STA   __zpabi_f2__p2_0
   LDA   __zpabi_f1__p2_1
   ADC   __zpabi_f1__p1_1
   STA   __local_f1__1
   LDA   __zpabi_f1__p2_2
   ADC   #$00
   LDX   __zpabi_f2__p2_0
   STX   __zpabi_f2__p1_0
   LDX   __local_f1__1
   STX   __zpabi_f2__p1_1
   AND   #$1F
   STA   __zpabi_f2__p1_2
   LDA   __zpabi_f1__p1_0
   CLC
   SBC   g2
   LDA   __zpabi_f1__p1_1
   SBC   g2+1
   LDA   #$00
   SBC   g2+2
   LDA   #$00
   ROL
   STA   __zpabi_f2__p2_0
   LDA   #$00
   BPL   .sx_done@12
   LDA   #$FF
.sx_done@12:
   STA   __zpabi_f2__p2_2
   STA   __zpabi_f2__p2_3
   LDA   #$03
   STA   __zpabi_f2__p0_0
   LDA   #$00
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   STA   __zpabi_f2__p2_1
   LDX   #>__local_f1__addr_%56
   LDA   #<__local_f1__addr_%56
   JSR   f2
   LDA   #$01
   EOR   __local_f1__addr_%56+4
   STA   __local_f1__6
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_f1__1
   LDA   __local_f1__6
   STA   __zpabi_f2__p2_0
   LDA   __local_f1__1
   AND   #$07
   STA   __local_f1__0
   LDA   g2
   CLC
   ADC   __zpabi_f2__p2_0
   STA   __zpabi_f2__p2_0
   LDA   g2+1
   ADC   __local_f1__1
   STA   __local_f1__1
   LDA   g2+2
   ADC   __local_f1__0
   LDX   __zpabi_f2__p2_0
   STX   g2
   LDX   __local_f1__1
   STX   g2+1
   AND   #$07
   STA   g2+2
   LDA   __zpabi_f1__p2_2
   CMP   __zpabi_f1__p2_2
   BNE   .thread@0
   LDA   __zpabi_f1__p2_1
   CMP   __zpabi_f1__p2_1
   BNE   .thread@0
   LDA   __zpabi_f1__p2_0
   CMP   __zpabi_f1__p2_0
   BEQ   .cmp_true@15
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   STA   __local_f1__0
   LDA   #$00
   BNE   .thread@1
   LDA   #$01
   CMP   __local_f1__0
   BEQ   .cmp_true@18
.thread@1:
   LDA   #$00
.cmp_true@18:
   STA   __local_f1__compound_literal
   LDA   g2
   ORA   #$01
   STA   HARGS+4
   LDA   g2+1
   STA   HARGS+5
   LDA   g2+2
   STA   HARGS+6
   LDA   __zpabi_f1__p2_0
   STA   HARGS
   LDA   __zpabi_f1__p2_1
   STA   HARGS+1
   LDA   __zpabi_f1__p2_2
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   STA   HARGS+7
   JSR   udivmod32
   LDA   __local_f1__6
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_f1__0
   LDA   #$00
   CMP   __local_f1__0
   BNE   .cmp_true@23
   LDA   #$02
   CMP   __local_f1__6
   BNE   .cmp_true@23
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   ORA   HARGS+8
   TAX
   LDA   __local_f1__compound_literal
   RTS

f0:
   SUBROUTINE

   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   STA   __local_f0__0
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_f0__p0_0
   LDA   #$00
   CMP   g2+2
   BNE   .vthread@0
   CMP   g2+1
   BNE   .vthread@0
   LDA   #$01
   CMP   g2
   BEQ   .cmp_true@30
   LDA   #$00
.vthread@0:
.cmp_true@30:
   STA   __local_f0__p0_1
   LDA   g1+1
   BNE   .thread@3
   LDA   g1
   CMP   __local_f0__p0_1
   BEQ   .cmp_true@33
.thread@3:
   LDA   #$00
   BEQ   .cmp_end@34
.cmp_true@33:
   LDA   #$01
.cmp_end@34:
   STA   __local_f0__p0_1
   ORA   #$01
   STA   HARGS+1
   LDA   __local_f0__p0_1
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   BNE   .or_true@8
   LDA   __local_f0__0
   EOR   __local_f0__0
   STA   __local_f0__0
   LDA   #$00
   EOR   __local_f0__p0_0
   ORA   __local_f0__0
   BNE   .or_true@8
   LDA   #$00
   LDX   #$00
   RTS
.or_true@8:
   LDA   #$01
   LDX   #$00
   RTS

main:
   SUBROUTINE

   LDX   #$01
   LDA   #$25
   JSR   f0
   STA   __local_main__m_0
   STX   __local_main__m_1
   TXA
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_main__9
   STA   __local_main__8
   LDA   __local_main__m_0
   CLC
   ADC   __local_main__m_0
   STA   __local_main__7
   BCC   .carry_inc@0
   INC   __local_main__m_1
   BNE   .carry_inc@0
   INC   __local_main__9
   BNE   .carry_inc@0
   INC   __local_main__8
.carry_inc@0:
   LDA   g0+1
   BMI   .sx_neg@38
   LDA   #$00
   BEQ   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   STA   __local_main__4
   STA   __local_main__3
   LDA   g1+1
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __local_main__0
   STA   __local_main__m_0
   LDA   g0
   EOR   g1
   STA   __local_main__2
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__5
   LDA   __local_main__4
   EOR   __local_main__0
   STA   __local_main__4
   LDA   __local_main__3
   EOR   __local_main__m_0
   STA   __local_main__3
   LDA   __local_main__2
   EOR   g2
   STA   __local_main__2
   LDA   __local_main__5
   EOR   g2+1
   STA   __local_main__1
   LDA   __local_main__4
   EOR   g2+2
   STA   __local_main__0
   LDA   __local_main__3
   STA   __local_main__m_0
   LDA   __local_main__7
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__m_1
   EOR   __local_main__1
   STA   __local_main__1
   LDA   __local_main__9
   EOR   __local_main__0
   STA   HARGS+2
   LDA   __local_main__8
   EOR   __local_main__m_0
   STA   HARGS+3
   LDA   __local_main__2
   STA   HARGS
   LDA   __local_main__1
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__2
   EOR   HARGS+5
   STA   __local_main__m_0
   LDA   __local_main__1
   EOR   HARGS+6
   TAX
   LDA   __local_main__m_0
   RTS

g0:
   DC.W  $00AF

g2:
   DC.B  $C8
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   LDA   #$66
   STA   g1
   RTS
