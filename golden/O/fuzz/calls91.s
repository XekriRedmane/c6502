SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$28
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
__local_f0__l0	EQU	$8F
__zpabi_f2__p2_3	EQU	$8F
__local_f0__0	EQU	$90
__local_f1__0	EQU	$90
__local_f0__1	EQU	$91
__local_f1__1	EQU	$91
__local_f0__ps	EQU	$92
__local_f0__2	EQU	$93
__local_sfwd__k	EQU	$95
__local_f1__compound_literal	EQU	$96
__local_ssum__t_1	EQU	$96
__local_f1__6	EQU	$97
__local_ssum__t_0	EQU	$97
__local_f1__addr_%68	EQU	$98
__local_ssum__0	EQU	$98
__local_ssum__1	EQU	$99
__local_ssum__2	EQU	$9A
__local_ssum__s	EQU	$9B
__local_ssum__3	EQU	$9C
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
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1 locals=__local_f0__p0_1,__local_f0__l0,__local_f0__0,__local_f0__1,__local_f0__ps,__local_f0__2,__local_f0__3 indirect=false in_cycle=false param_regs=S,S,A,X
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__p2_2 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__compound_literal,__local_f1__6,__local_f1__addr_%68,__local_f1__8,__local_f1__9,__local_f1__10,__local_f1__11,__local_f1__12,__local_f1__13 indirect=false in_cycle=false param_regs=A,X,,,,,
; def f2 params=__zpabi_f2__0_0,__zpabi_f2__0_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3 locals=__local_f2__r_6,__local_f2__r_5,__local_f2__r_4,__local_f2__r_1,__local_f2__r_3,__local_f2__r_2,__local_f2__r_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,
; def main params= locals=__local_main__m_0,__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__m_1,__local_main__10,__local_main__11 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> sfwd
; call f0 -> ssum
; call f1 -> f2
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=2 at=auto def=true init=$66,$00 weight=10
; zp g0 size=2 at=auto def=true init=$AF,$00 weight=6
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   PLA
   STA   __local_ssum__s
   PLA
   STA   __local_ssum__3
   INC   __local_ssum__s
   BNE   .pull@0
   INC   __local_ssum__3
.pull@0:
   LDA   #$00
   STA   __local_ssum__t_1
   LDY   #$00
   BEQ   .loop@0_continue
.ssum@rot@0:
   LDA   __local_ssum__t_0
   ASL
   STA   __local_ssum__0
   LDA   __local_ssum__t_1
   ROL
   STA   __local_ssum__1
   LDA   __local_ssum__0
   CLC
   ADC   __local_ssum__t_0
   STA   __local_ssum__t_0
   LDA   __local_ssum__1
   ADC   __local_ssum__t_1
   STA   __local_ssum__t_1
   INC   __local_ssum__s
   BNE   .inc_done@0
   INC   __local_ssum__3
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDA   (__local_ssum__s),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   LDA   __local_ssum__3
   PHA
   LDA   __local_ssum__s
   PHA
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

sfwd:
   SUBROUTINE

   STA   __local_sfwd__k
   CLC
   ADC   g0
   STA   g0
   BCC   .carry_inc@1
   INC   g0+1
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

f2:
   SUBROUTINE

   STA   __local_f2__2
   STX   __local_f2__3
   LDA   g1+1
   BMI   .jcmp_neg@1
   ORA   g1
   BNE   .and_false@0
.jcmp_neg@1:
   LDA   g2
   AND   #$07
   TAX
   LDA   g1
   STA   __local_f2__r_6
   LDA   g1+1
   STA   __local_f2__r_5
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   LDA   __local_f2__r_5
   ASL
   ROR   __local_f2__r_5
   ROR   __local_f2__r_6
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDA   __local_f2__r_6
   ORA   __local_f2__r_5
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   STA   __local_f2__1
   LDA   g1+1
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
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
   BNE   .and_end@3
.and_false@2:
   LDA   #$00
.and_end@3:
   STA   __local_f2__r_6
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
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f2__r_6
   LDA   __local_f2__r_4
   CMP   __local_f2__r_1
   LDA   #$00
   SBC   __local_f2__r_6
   LDA   #$00
   ROL
   STA   __local_f2__r_0
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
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
   BPL   .sx_done@13
   LDA   #$FF
.sx_done@13:
   STA   __zpabi_f2__p2_2
   STA   __zpabi_f2__p2_3
   LDA   #$03
   STA   __zpabi_f2__p0_0
   LDA   #$00
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   STA   __zpabi_f2__p2_1
   LDX   #>__local_f1__addr_%68
   LDA   #<__local_f1__addr_%68
   JSR   f2
   LDA   #$01
   EOR   __local_f1__addr_%68+4
   STA   __local_f1__6
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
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
   BEQ   .cmp_true@16
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   STA   __local_f1__0
   LDA   #$00
   BNE   .thread@1
   LDA   #$01
   CMP   __local_f1__0
   BEQ   .cmp_true@19
.thread@1:
   LDA   #$00
.cmp_true@19:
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
   LDA   #$02
   CMP   __local_f1__6
   BNE   .cmp_true@22
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   ORA   HARGS+8
   TAX
   LDA   __local_f1__compound_literal
   RTS

f0:
   SUBROUTINE

   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__2
   INC   __local_f0__ps
   BNE   .pull@26
   INC   __local_f0__2
.pull@26:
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
   STA   __local_f0__1
   LDA   #$00
   CMP   g2+2
   BNE   .vthread@0
   CMP   g2+1
   BNE   .vthread@0
   LDA   #$01
   CMP   g2
   BEQ   .cmp_true@27
   LDA   #$00
.vthread@0:
.cmp_true@27:
   STA   __local_f0__p0_1
   LDA   g1+1
   BNE   .thread@3
   LDA   g1
   CMP   __local_f0__p0_1
   BEQ   .cmp_true@30
.thread@3:
   LDA   #$00
   BEQ   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   STA   __local_f0__0
   LDA   __local_f0__1
   STA   __local_f0__l0
   LDY   #$00
   BEQ   .loop@1_start
.f0@rot@1:
   LDA   __local_f0__l0
   CLC
   ADC   __local_f0__p0_1
   STA   __local_f0__l0
   INC   __local_f0__ps
   BNE   .loop@1_start
   INC   __local_f0__2
.loop@1_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__p0_1
   BNE   .f0@rot@1
   LDA   #$FF
   JSR   ssum
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   __local_f0__0
   EOR   #$01
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   LDA   __local_f0__0
   ORA   #$01
   STA   HARGS+1
   LDA   __local_f0__0
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   BNE   .or_true@8
   LDA   __local_f0__l0
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_f0__p0_1
   LDA   __local_f0__1
   EOR   __local_f0__l0
   STA   __local_f0__l0
   LDA   #$00
   EOR   __local_f0__p0_1
   ORA   __local_f0__l0
   BNE   .or_true@8
   LDA   #$00
   BEQ   .or_end@9
.or_true@8:
   LDA   #$01
.or_end@9:
   STA   __local_f0__p0_1
   LDX   #$00
   LDA   __local_f0__2
   PHA
   LDA   __local_f0__ps
   PHA
   LDA   __local_f0__p0_1
   RTS

main:
   SUBROUTINE

   LDX   #$01
   LDA   #$25
   JSR   f0
   DC.B  $00
   STA   __local_main__m_0
   STX   __local_main__m_1
   TXA
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_main__9
   STA   __local_main__8
   LDA   __local_main__m_0
   CLC
   ADC   __local_main__m_0
   STA   __local_main__7
   BCC   .carry_inc@2
   INC   __local_main__m_1
   BNE   .carry_inc@2
   INC   __local_main__9
   BNE   .carry_inc@2
   INC   __local_main__8
.carry_inc@2:
   LDA   g0+1
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_main__4
   STA   __local_main__3
   LDA   g1+1
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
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

g2:
   DC.B  $C8
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g1+1
   LDA   #$AF
   STA   g0
   LDA   #$66
   STA   g1
   RTS
