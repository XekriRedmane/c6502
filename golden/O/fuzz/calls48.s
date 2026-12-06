SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__zpabi_f0__p0_0	EQU	$80
__zpabi_f1__p0_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f1__p0_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_f1__p0_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_f1__p0_3	EQU	$83
__zpabi_f1__pp_0	EQU	$84
__zpabi_f3__p1_0	EQU	$84
__zpabi_f1__pp_1	EQU	$85
__zpabi_f3__p1_1	EQU	$85
__local_f1__r	EQU	$86
__zpabi_f3__p3	EQU	$86
__local_f1__0	EQU	$87
__zpabi_f3__pp_0	EQU	$87
__local_f1__1	EQU	$88
__zpabi_f3__pp_1	EQU	$88
__local_f1__2	EQU	$89
__zpabi_f3__py	EQU	$89
__local_f1__3	EQU	$8A
__zpabi_f4__py	EQU	$8A
__local_f1__4	EQU	$8B
__local_main__m_0	EQU	$8B
__local_f1__5	EQU	$8C
__local_f2__1	EQU	$8C
__local_main__0	EQU	$8C
__local_f1__6	EQU	$8D
__local_f2__2	EQU	$8D
__local_main__m_1	EQU	$8D
__local_f1__7	EQU	$8E
__local_f2__3	EQU	$8E
__local_main__1	EQU	$8E
__local_f1__8	EQU	$8F
__local_main__2	EQU	$8F
__local_f1__py	EQU	$90
__local_f2__8	EQU	$93
__local_f2__9	EQU	$94
__local_f0__3	EQU	$95
__local_f2__py	EQU	$95
__local_f0__4	EQU	$96
__local_f2__p0	EQU	$96
__local_f0__5	EQU	$97
__local_f0__py	EQU	$98
__local_f0__box3	EQU	$99
__local_f3__r	EQU	$A1
__local_sfwd__k	EQU	$A1
__local_f3__0	EQU	$A2
__local_ssum__t_1	EQU	$A2
__local_f3__1	EQU	$A3
__local_ssum__t_0	EQU	$A3
__local_f3__2	EQU	$A4
__local_ssum__0	EQU	$A4
__local_f3__it_1	EQU	$A5
__local_ssum__1	EQU	$A5
__local_f3__it_0	EQU	$A6
__local_ssum__2	EQU	$A6
__local_f3__l2_3	EQU	$A7
__local_ssum__s_0	EQU	$A7
__local_f3__l2_2	EQU	$A8
__local_ssum__s_1	EQU	$A8
__local_f3__l2_1	EQU	$A9
__local_f4__0	EQU	$AC
__local_f4__2	EQU	$AE
__local_f4__4	EQU	$B0
__local_f4__p0_1	EQU	$B1
__local_f4__p0_0	EQU	$B2

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__py locals=__local_f0__r,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__py,__local_f0__box3,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11,__local_f0__12,__local_f0__13 indirect=false in_cycle=false param_regs=,,,,Y changes=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3,__zpabi_f1__pp_0,__zpabi_f1__pp_1,__zpabi_f1__py locals=__local_f1__r,__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__py,__local_f1__9,__local_f1__10,__local_f1__11,__local_f1__12,__local_f1__13,__local_f1__14 indirect=false in_cycle=false param_regs=,,,,,,Y
; def f2 params=__zpabi_f2__p0,__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__9,__local_f2__py,__local_f2__p0,__local_f2__10 indirect=false in_cycle=false param_regs=A,X
; def f3 params=__zpabi_f3__p0,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p2,__zpabi_f3__p3,__zpabi_f3__pp_0,__zpabi_f3__pp_1,__zpabi_f3__py,__zpabi_f3__ps_0,__zpabi_f3__ps_1 locals=__local_f3__r,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__it_1,__local_f3__it_0,__local_f3__l2_3,__local_f3__l2_2,__local_f3__l2_1,__local_f3__l2_0,__local_f3__3 indirect=false in_cycle=false param_regs=A,,,X,,,,,S,S changes=__zpabi_f3__p1_0
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__py locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__p0_1,__local_f4__p0_0,__local_f4__5,__local_f4__6,__local_f4__7 indirect=false in_cycle=false param_regs=A,X,
; def main params= locals=__local_main__m_0,__local_main__0,__local_main__m_1,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f3
; call f0 -> sfwd
; call f0 -> ssum
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> f4
; call f2 -> sfwd
; call f2 -> ssum
; call f3 -> f4
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f4@run1 section=.text local=true zero=false
; item f4@run0 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$B6,$00,$00,$00 weight=23
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   JSR   inline_str_arg
   STA   __local_ssum__s_0
   STX   __local_ssum__s_1
   LDY   #$00
   STY   __local_ssum__t_1
   JMP   .loop@0_continue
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
   INC   __local_ssum__s_0
   BNE   .inc_done@0
   INC   __local_ssum__s_1
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDY   #$00
   LDA   (__local_ssum__s_0),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   JSR   inline_str_ret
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
   BNE   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

f4:
   SUBROUTINE

   STA   __local_f4__p0_0
   STX   __local_f4__p0_1
   LDA   g0+3
   BNE   .cmp_true@0
   LDA   g0+2
   BNE   .cmp_true@0
   LDA   g0+1
   CMP   __local_f4__p0_1
   BNE   .cmp_true@0
   LDA   g0
   CMP   __local_f4__p0_0
   BNE   .cmp_true@0
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   STA   __local_f4__4
   LDA   __local_f4__p0_0
   CLC
   SBC   g0
   TXA
   JSR   f4@run0
   LDA   #$00
   ROL
   STA   __local_f4__0
   LDA   __local_f4__4
   SEC
   SBC   __local_f4__0
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f4__4
   LDA   __local_f4__p0_0
   ORA   #$01
   STA   HARGS+4
   STX   HARGS+5
   LDA   #$00
   STA   HARGS+6
   LDY   #$00
   STY   HARGS+7
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   LDA   __local_f4__4
   STA   HARGS
   JSR   udivmod32
   LDA   HARGS+12
   STA   HARGS
   LDA   HARGS+13
   STA   HARGS+1
   LDA   HARGS+14
   STA   HARGS+2
   LDA   HARGS+15
   STA   HARGS+3
   LDA   g0
   EOR   #$02
   JSR   f4@run1
   LDA   g0+2
   STA   HARGS+6
   LDA   g0+3
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   STA   __local_f4__2
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f4__0
   LDA   __local_f4__p0_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f4__p0_1
   STA   HARGS+3
   LDA   __local_f4__4
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod16
   LDA   __local_f4__2
   SEC
   SBC   #$FF
   LDA   __local_f4__0
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   HARGS+4
   RTS

f4@run1:
   SUBROUTINE

   ORA   #$01
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   RTS

f4@run0:
   SUBROUTINE

   SBC   g0+1
   LDA   #$00
   SBC   g0+2
   LDA   #$00
   SBC   g0+3
   RTS

f3:
   SUBROUTINE

   LDA   __zpabi_f3__p3
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+3
   LDA   #$E8
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   LDA   __zpabi_f3__p3
   STA   HARGS+2
   JSR   mul16
   LDA   HARGS+5
   STA   __local_f3__it_1
   LDA   __zpabi_f3__p1_0
   SEC
   SBC   g0
   LDA   __zpabi_f3__p1_1
   JSR   f4@run0
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__r
   LDA   HARGS+4
   SEC
   SBC   __local_f3__r
   STA   __local_f3__r
   BCS   .carry_inc@2
   DEC   __local_f3__it_1
   SEC
.carry_inc@2:
   LDA   #$00
   SBC   __local_f3__r
   STA   __local_f3__0
   LDA   #$00
   SBC   __local_f3__it_1
   STA   __local_f3__r
   LDY   #$00
   LDA   (__zpabi_f3__pp_0),Y
   CLC
   ADC   __local_f3__0
   STA   __local_f3__0
   INY
   LDA   (__zpabi_f3__pp_0),Y
   ADC   __local_f3__r
   STA   (__zpabi_f3__pp_0),Y
   LDA   __local_f3__0
   DEY
   STA   (__zpabi_f3__pp_0),Y
   LDA   __zpabi_f3__p1_1
   STA   __local_f3__l2_1
   LDA   #$00
   STA   __local_f3__l2_2
   STA   __local_f3__l2_3
   STA   __local_f3__it_0
   STY   __local_f3__it_1
.loop@2_start:
   LDA   __local_f3__it_0
   SEC
   SBC   #$03
   LDA   __local_f3__it_1
   SBC   #$00
   BVC   .jcmp_novf@10
   EOR   #$80
.jcmp_novf@10:
   BPL   .loop@2_break
   SEC
   LDA   #$00
   ROL
   STA   __local_f3__r
   LDA   #$01
   STA   __zpabi_f4__py
   LDX   #$00
   LDA   __local_f3__r
   JSR   f4
   STA   __local_f3__0
   ORA   #$00
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f3__r
   LDA   __local_f3__0
   CLC
   ADC   __local_f3__it_0
   STA   __local_f3__2
   LDA   __local_f3__r
   ADC   __local_f3__it_1
   STA   __local_f3__1
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_f3__0
   STA   __local_f3__r
   LDA   __zpabi_f3__p1_0
   CLC
   ADC   __local_f3__2
   STA   __zpabi_f3__p1_0
   LDA   __local_f3__l2_1
   ADC   __local_f3__1
   STA   __local_f3__l2_1
   LDA   __local_f3__l2_2
   ADC   __local_f3__0
   STA   __local_f3__l2_2
   LDA   __local_f3__l2_3
   ADC   __local_f3__r
   STA   __local_f3__l2_3
   INC   __local_f3__it_0
   BEQ   .lb_skip@0
   JMP   .loop@2_start
.lb_skip@0:
   INC   __local_f3__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   g0
   CLC
   ADC   __zpabi_f3__p1_0
   STA   g0
   LDA   g0+1
   ADC   __local_f3__l2_1
   STA   g0+1
   LDA   g0+2
   ADC   __local_f3__l2_2
   STA   g0+2
   LDA   g0+3
   ADC   __local_f3__l2_3
   STA   g0+3
   LDY   #$01
   LDA   (__zpabi_f3__pp_0),Y
   DEY
   ORA   (__zpabi_f3__pp_0),Y
   BEQ   .lnot_true@15
   LDA   #$00
   BEQ   .lnot_end@16
.lnot_true@15:
   LDA   #$01
.lnot_end@16:
   STA   __local_f3__r
   JSR   inline_str_ret
   LDA   __local_f3__r
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p0
   STX   __local_f2__py
   LDA   g0
   JSR   f4@run1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+6
   STA   HARGS+2
   LDA   g0
   STA   HARGS
   LDA   g0+3
   STA   HARGS+7
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   SEC
   SBC   __local_f2__p0
   LDA   HARGS+9
   SBC   #$00
   LDA   HARGS+10
   SBC   #$00
   LDA   HARGS+11
   SBC   #$00
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   STA   __local_f2__9
   LDA   g0
   STA   __local_f2__8
   LDA   __local_f2__9
   ORA   #$01
   STA   HARGS+1
   LDA   g0
   STA   HARGS
   JSR   udivmod8
   LDA   __local_f2__py
   CLC
   ADC   HARGS+2
   STA   __local_f2__1
   LDA   #$00
   ADC   #$00
   STA   __zpabi_f4__py
   LDA   __local_f2__9
   CLC
   ADC   __local_f2__1
   STA   __local_f2__3
   LDA   #$00
   ADC   __zpabi_f4__py
   STA   __local_f2__2
   LDA   #$00
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   LDA   __local_f2__8
   JSR   sfwd
   DC.B  $00
   LDA   __local_f2__p0
   AND   #$07
   TAX
   BEQ   .shift_done@20
.shift_loop@19:
   LSR   __local_f2__9
   DEX
   BNE   .shift_loop@19
.shift_done@20:
   LDA   __local_f2__8
   AND   #$07
   TAX
   LDA   #$03
   STA   __zpabi_f4__py
   CPX   #$00
   BEQ   .shift_done@22
.shift_loop@21:
   ASL   __zpabi_f4__py
   DEX
   BNE   .shift_loop@21
.shift_done@22:
   LDX   #$00
   LDA   __local_f2__9
   JSR   f4
   STA   __local_f2__1
   ORA   #$00
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __zpabi_f4__py
   LDA   __local_f2__3
   EOR   __local_f2__1
   STA   HARGS+8
   LDA   __local_f2__2
   EOR   __zpabi_f4__py
   STA   HARGS+9
   LDA   #$00
   STA   HARGS+10
   STA   HARGS+11
   RTS

f1:
   SUBROUTINE

   STY   __local_f1__py
   LDA   g0
   ORA   g0
   STA   __local_f1__6
   LDA   g0+1
   ORA   g0+1
   STA   __local_f1__5
   LDA   g0+2
   ORA   g0+2
   STA   __local_f1__4
   LDA   g0+3
   ORA   g0+3
   STA   __local_f1__3
   SEC
   LDA   #$00
   SBC   __zpabi_f1__p0_0
   STA   __local_f1__2
   LDA   #$00
   SBC   __zpabi_f1__p0_1
   STA   __local_f1__1
   LDA   #$00
   SBC   __zpabi_f1__p0_2
   STA   __local_f1__0
   LDA   #$00
   SBC   __zpabi_f1__p0_3
   STA   __local_f1__r
   LDA   __local_f1__6
   AND   __local_f1__2
   STA   __local_f1__8
   LDA   __local_f1__5
   AND   __local_f1__1
   STA   __local_f1__7
   LDA   __local_f1__4
   AND   __local_f1__0
   STA   __local_f1__6
   LDA   __local_f1__3
   AND   __local_f1__r
   STA   __local_f1__5
   LDY   #$00
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__4
   INY
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__3
   LDA   __zpabi_f1__p0_3
   CMP   g0+3
   BNE   .cmp_true@25
   LDA   __zpabi_f1__p0_2
   CMP   g0+2
   BNE   .cmp_true@25
   LDA   __zpabi_f1__p0_1
   CMP   g0+1
   BNE   .cmp_true@25
   LDA   __zpabi_f1__p0_0
   CMP   g0
   BNE   .cmp_true@25
   LDA   #$00
   BEQ   .cmp_end@26
.cmp_true@25:
   LDA   #$01
.cmp_end@26:
   CLC
   ADC   __local_f1__4
   BCC   .carry_inc@3
   INC   __local_f1__3
.carry_inc@3:
   LDY   #$00
   STA   (__zpabi_f1__pp_0),Y
   LDA   __local_f1__3
   INY
   STA   (__zpabi_f1__pp_0),Y
   LDA   __local_f1__py
   CLC
   ADC   g0
   STA   __local_f1__2
   LDA   #$00
   ADC   g0+1
   STA   __local_f1__1
   LDA   #$00
   ADC   g0+2
   STA   __local_f1__0
   LDA   #$00
   ADC   g0+3
   STA   __local_f1__r
   LDA   __local_f1__8
   CLC
   ADC   __local_f1__2
   STA   __local_f1__py
   LDA   __local_f1__7
   ADC   __local_f1__1
   STA   __local_f1__8
   LDA   __local_f1__6
   ADC   __local_f1__0
   STA   __local_f1__7
   LDA   __local_f1__5
   ADC   __local_f1__r
   STA   __local_f1__6
   DEY
   LDA   (__zpabi_f1__pp_0),Y
   JSR   ssum
   DC.B  $00
   STA   __local_f1__2
   STX   __local_f1__1
   SEC
   LDA   #$00
   SBC   __local_f1__py
   JSR   sfwd
   DC.B  $00
   STA   __local_f1__r
   STX   __local_f1__0
   LDA   __local_f1__2
   EOR   __local_f1__r
   STA   __local_f1__r
   LDA   __local_f1__1
   EOR   __local_f1__0
   STA   __local_f1__5
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_f1__4
   STA   __local_f1__3
   LDA   __local_f1__py
   CLC
   ADC   __local_f1__r
   STA   __local_f1__r
   LDA   __local_f1__8
   ADC   __local_f1__5
   STA   __local_f1__0
   LDA   __local_f1__7
   ADC   __local_f1__4
   STA   __local_f1__1
   LDA   __local_f1__6
   ADC   __local_f1__3
   STA   __local_f1__2
   LDA   __zpabi_f1__p0_3
   LSR
   STA   __local_f1__6
   LDA   __zpabi_f1__p0_2
   ROR
   STA   __local_f1__5
   LDA   __zpabi_f1__p0_1
   ROR
   STA   __local_f1__4
   LDA   __zpabi_f1__p0_0
   ROR
   STA   __local_f1__3
   ASL   __local_f1__r
   ROL   __local_f1__0
   ROL   __local_f1__1
   ROL   __local_f1__2
   ASL   __local_f1__r
   ROL   __local_f1__0
   ROL   __local_f1__1
   ROL   __local_f1__2
   LDA   __local_f1__r
   CLC
   SBC   __local_f1__3
   LDA   __local_f1__0
   SBC   __local_f1__4
   LDA   __local_f1__1
   SBC   __local_f1__5
   LDA   __local_f1__2
   SBC   __local_f1__6
   LDA   #$00
   ROL
   LDX   #$00
   RTS

f0:
   SUBROUTINE

   LDA   __zpabi_f0__p0_0
   SEC
   SBC   #$64
   LDA   __zpabi_f0__p0_1
   SBC   #$00
   LDA   __zpabi_f0__p0_2
   SBC   #$00
   LDA   __zpabi_f0__p0_3
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f0__5
   LDA   #$00
   BPL   .sx_done@31
   LDA   #$FF
.sx_done@31:
   STA   __local_f0__4
   STA   __local_f0__3
   TYA
   CLC
   ADC   __zpabi_f0__p0_0
   STA   __zpabi_f0__p0_0
   LDA   #$00
   ADC   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_1
   LDA   #$00
   ADC   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_2
   LDA   #$00
   ADC   __zpabi_f0__p0_3
   STA   __zpabi_f0__p0_3
   LDA   __local_f0__5
   CLC
   ADC   __zpabi_f0__p0_0
   STA   __local_f0__py
   LDA   #$00
   ADC   __zpabi_f0__p0_1
   STA   __local_f0__5
   LDA   __local_f0__4
   ADC   __zpabi_f0__p0_2
   STA   __local_f0__4
   LDA   __local_f0__3
   ADC   __zpabi_f0__p0_3
   STA   __local_f0__3
   LDA   #$E8
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   __zpabi_f0__p0_0
   STX   __zpabi_f0__p0_1
   LDA   #$07
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   STA   __zpabi_f0__p0_2
   STX   __zpabi_f0__p0_3
   LDA   __zpabi_f0__p0_0
   EOR   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_0
   LDA   __zpabi_f0__p0_1
   EOR   __zpabi_f0__p0_3
   STA   __zpabi_f0__p0_1
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDA   __local_f0__py
   CLC
   ADC   __zpabi_f0__p0_0
   STA   __local_f0__py
   LDA   __local_f0__5
   ADC   __zpabi_f0__p0_1
   STA   __local_f0__5
   LDA   __local_f0__4
   ADC   __zpabi_f0__p0_2
   STA   __local_f0__4
   LDA   __local_f0__3
   ADC   __zpabi_f0__p0_3
   STA   __local_f0__3
   LDA   __local_f0__py
   STA   __local_f0__box3
   LDA   __local_f0__5
   STA   __local_f0__box3+1
   LDA   __local_f0__py
   SEC
   SBC   __local_f0__py
   LDA   __local_f0__5
   SBC   __local_f0__5
   LDA   __local_f0__4
   SBC   __local_f0__4
   LDA   __local_f0__3
   SBC   __local_f0__3
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   ASL
   LDA   #$00
   ROL
   TAX
   LDA   g0
   EOR   #$FF
   STA   __zpabi_f3__py
   LDA   g0
   STA   __zpabi_f3__p1_0
   LDA   g0+1
   STA   __zpabi_f3__p1_1
   LDA   #$07
   STA   __zpabi_f3__p3
   LDA   #<__local_f0__box3
   STA   __zpabi_f3__pp_0
   LDA   #>__local_f0__box3
   STA   __zpabi_f3__pp_1
   LDA   __local_f0__py
   JSR   f3
   DC.B  $41, $00
   STA   __zpabi_f0__p0_3
   LDA   __local_f0__py
   EOR   __zpabi_f0__p0_3
   STA   __local_f0__py
   LDA   __local_f0__box3
   STA   __zpabi_f0__p0_0
   LDA   __local_f0__box3+1
   STA   __zpabi_f0__p0_1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDA   __local_f0__py
   CLC
   ADC   __zpabi_f0__p0_0
   STA   __zpabi_f0__p0_0
   LDA   __local_f0__5
   ADC   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_1
   LDA   __local_f0__4
   ADC   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_2
   LDA   __local_f0__3
   ADC   __zpabi_f0__p0_3
   STA   __zpabi_f0__p0_3
   LDA   g0
   CLC
   ADC   __zpabi_f0__p0_0
   STA   g0
   LDA   g0+1
   ADC   __zpabi_f0__p0_1
   STA   g0+1
   LDA   g0+2
   ADC   __zpabi_f0__p0_2
   STA   g0+2
   LDA   g0+3
   ADC   __zpabi_f0__p0_3
   STA   g0+3
   LDA   #$0E
   LDX   #$00
   RTS

main:
   SUBROUTINE

   LDA   #$BD
   STA   __zpabi_f0__p0_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDY   #$47
   JSR   f0
   STA   __local_main__m_0
   STX   __local_main__m_1
   TXA
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_main__2
   STA   __local_main__0
   LDA   __local_main__m_0
   CLC
   ADC   __local_main__m_0
   BCC   .carry_inc@4
   INC   __local_main__m_1
   BNE   .carry_inc@4
   INC   __local_main__2
   BNE   .carry_inc@4
   INC   __local_main__0
.carry_inc@4:
   EOR   g0
   STA   __local_main__1
   LDA   __local_main__m_1
   EOR   g0+1
   STA   __local_main__m_1
   LDA   __local_main__2
   EOR   g0+2
   STA   HARGS+2
   LDA   __local_main__0
   EOR   g0+3
   STA   HARGS+3
   LDA   __local_main__1
   STA   HARGS
   LDA   __local_main__m_1
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__1
   EOR   HARGS+5
   STA   __local_main__m_0
   LDA   __local_main__m_1
   EOR   HARGS+6
   TAX
   LDA   __local_main__m_0
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$B6
   STA   g0
   RTS
