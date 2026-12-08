SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
__zpabi_f0__0_0	EQU	$80
__zpabi_f1__p2_0	EQU	$80
__zpabi_f3__p0_0	EQU	$80
__zpabi_f4__p1_0	EQU	$80
__zpabi_f0__0_1	EQU	$81
__zpabi_f1__p2_1	EQU	$81
__zpabi_f3__p0_1	EQU	$81
__zpabi_f4__p1_1	EQU	$81
__zpabi_f0__p0_0	EQU	$82
__zpabi_f1__p2_2	EQU	$82
__zpabi_f3__p0_2	EQU	$82
__zpabi_f4__p2_0	EQU	$82
__local_f3__r_2	EQU	$83
__zpabi_f0__p0_1	EQU	$83
__zpabi_f1__p2_3	EQU	$83
__zpabi_f4__p2_1	EQU	$83
__local_f3__r_1	EQU	$84
__zpabi_f0__p2_0	EQU	$84
__zpabi_f1__p3_0	EQU	$84
__zpabi_f4__p3_0	EQU	$84
__local_f3__r_0	EQU	$85
__zpabi_f0__p2_1	EQU	$85
__zpabi_f1__p3_1	EQU	$85
__zpabi_f4__p3_1	EQU	$85
__local_f4__0	EQU	$86
__zpabi_f0__p2_2	EQU	$86
__zpabi_f1__p3_2	EQU	$86
__local_f3__1	EQU	$87
__local_f4__1	EQU	$87
__zpabi_f0__p2_3	EQU	$87
__zpabi_f1__p3_3	EQU	$87
__local_f1__0	EQU	$88
__local_f3__2	EQU	$88
__local_f4__2	EQU	$88
__zpabi_f0__p3_0	EQU	$88
__local_f1__q	EQU	$89
__local_f4__3	EQU	$89
__zpabi_f0__p3_1	EQU	$89
__local_f1__ps_1	EQU	$8A
__zpabi_f0__p3_2	EQU	$8A
__local_f1__1	EQU	$8B
__zpabi_f0__p3_3	EQU	$8B
__local_f1__l0_1	EQU	$8C
__zpabi_f0__py	EQU	$8C
__local_f1__l0_0	EQU	$8D
__zpabi_f2__p1_0	EQU	$8D
__zpabi_f2__p1_1	EQU	$8E
__local_f1__py	EQU	$8F
__zpabi_f2__p1_2	EQU	$8F
__zpabi_f2__p1_3	EQU	$90
__zpabi_f2__p2_0	EQU	$91
__zpabi_f2__p2_1	EQU	$92
__zpabi_f2__p2_2	EQU	$93
__local_ssum__t_1	EQU	$94
__zpabi_f2__p2_3	EQU	$94
__local_main__0	EQU	$95
__local_ssum__t_0	EQU	$95
__local_main__1	EQU	$96
__local_main__2	EQU	$97
__local_main__3	EQU	$98
__local_ssum__2	EQU	$98
__local_main__4	EQU	$99
__local_ssum__s_0	EQU	$99
__local_main__5	EQU	$9A
__local_ssum__s_1	EQU	$9A
__local_main__6	EQU	$9B
__local_main__8	EQU	$9D
__local_main__9	EQU	$9E
__local_main__10	EQU	$9F
__local_main__11	EQU	$A0
__local_main__m	EQU	$A1
__local_f0__it_1	EQU	$A8
__local_f0__it_0	EQU	$A9
__local_f0__compound_literal_0	EQU	$AA
__local_f0__l1	EQU	$AB
__local_f0__0	EQU	$AC
__local_f0__ps	EQU	$AD
__local_f0__1	EQU	$AE
__local_f0__pc	EQU	$AF
__local_f0__p1	EQU	$B0

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1,__zpabi_f0__pc,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__p3_2,__zpabi_f0__p3_3,__zpabi_f0__py,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__t0,__local_f0__l0_2,__local_f0__it_1,__local_f0__it_0,__local_f0__compound_literal_0,__local_f0__l1,__local_f0__0,__local_f0__ps,__local_f0__1,__local_f0__pc,__local_f0__p1,__local_f0__2,__local_f0__3,__local_f0__4 indirect=false in_cycle=false param_regs=,,,,A,C,,,,,,,,,,S,S
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1,__zpabi_f1__p0,__zpabi_f1__p1,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__p2_2,__zpabi_f1__p2_3,__zpabi_f1__p3_0,__zpabi_f1__p3_1,__zpabi_f1__p3_2,__zpabi_f1__p3_3,__zpabi_f1__py locals=__local_f1__0,__local_f1__q,__local_f1__ps_1,__local_f1__1,__local_f1__l0_1,__local_f1__l0_0,__local_f1__2,__local_f1__py,__local_f1__3,__local_f1__4,__local_f1__5 indirect=false in_cycle=false param_regs=S,S,A,X,,,,,,,,,Y
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3 locals=__local_f2__r indirect=false in_cycle=false param_regs=A,X,,,,,,,,
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2 locals=__local_f3__r_2,__local_f3__r_1,__local_f3__r_0,__local_f3__0,__local_f3__1,__local_f3__2 indirect=false in_cycle=false param_regs=A,X,,,
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p3_0,__zpabi_f4__p3_1 locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3 indirect=false in_cycle=false param_regs=A,X,,,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__m,__local_main__13,__local_main__14,__local_main__15,__local_main__16 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call main -> f0
; call sfwd -> ssum
; share member=f2:__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3 holder=f0 live=f0:f2 forward=f0>f2 writer=f0
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f0@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$3A weight=17
; zp g1 size=1 at=auto def=true init=$63 weight=10
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

sfwd:
   SUBROUTINE

   TAY
   CLC
   ADC   g0
   STA   g0
   TYA

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   JSR   inline_str_arg
   STA   __local_ssum__s_0
   STX   __local_ssum__s_1
   LDY   #$00
   STY   __local_ssum__t_1
   BEQ   .loop@0_continue
.ssum@rot@0:
   LDA   __local_ssum__t_0
   ASL
   TAX
   LDA   __local_ssum__t_1
   ROL
   PHA
   TXA
   CLC
   ADC   __local_ssum__t_0
   STA   __local_ssum__t_0
   PLA
   ADC   __local_ssum__t_1
   STA   __local_ssum__t_1
   INY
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
   LDA   (__local_ssum__s_0),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   JSR   inline_str_ret
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

f4:
   SUBROUTINE

   LDA   #$00
   SEC
   SBC   g1
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f4__0
   LDA   g0
   STA   __local_f4__2
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f4__3
   LDA   __local_f4__0
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   ASL   __local_f4__2
   ROL   __local_f4__3
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   __zpabi_f4__p1_0
   ORA   __zpabi_f4__p1_1
   BNE   .or_true@0
   LDA   #$00
   BEQ   .or_end@1
.or_true@0:
   LDA   #$01
.or_end@1:
   STA   __local_f4__1
   LDA   __local_f4__3
   BNE   .thread@0
   LDA   __local_f4__2
   CMP   __local_f4__1
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   LDX   #$00
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__1
   STX   __local_f3__2
   LDA   g0
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f3__r_0
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_f3__r_1
   STA   __local_f3__r_2
   LDA   g2
   CMP   g0
   LDA   g2+1
   SBC   __local_f3__r_0
   LDA   g2+2
   SBC   __local_f3__r_1
   LDA   g2+3
   SBC   __local_f3__r_2
   BCC   .lnot_true@12
   LDA   #$00
   BEQ   .lnot_end@13
.lnot_true@12:
   LDA   #$01
.lnot_end@13:
   AND   #$07
   TAX
   LDA   #$01
   STA   __local_f3__r_0
   CPX   #$00
   BEQ   .shift_done@15
.shift_loop@14:
   LSR   __local_f3__r_0
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   SEC
   LDA   #$00
   SBC   g2
   STA   __local_f3__r_1
   LDA   #$00
   SBC   g2+1
   STA   __local_f3__r_2
   LDA   __zpabi_f3__p0_0
   EOR   __local_f3__r_1
   STA   __local_f3__r_1
   LDA   __zpabi_f3__p0_1
   EOR   __local_f3__r_2
   STA   __local_f3__r_2
   LDA   __local_f3__r_0
   LDY   #$00
   STA   (__local_f3__1),Y
   LDA   __local_f3__r_1
   INY
   STA   (__local_f3__1),Y
   LDA   __local_f3__r_2
   INY
   STA   (__local_f3__1),Y
   RTS

f2:
   SUBROUTINE

   LDA   #$FF
   LDX   #$7F
   RTS

f1:
   SUBROUTINE

   STX   __local_f1__l0_0
   STY   __local_f1__py
   JSR   inline_str_arg
   STA   __local_f1__q
   STX   __local_f1__ps_1
   LDA   __local_f1__l0_0
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_f1__l0_1
   LDA   g0
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_f1__0
   LDA   __local_f1__l0_0
   EOR   g0
   STA   __local_f1__1
   LDA   __local_f1__l0_1
   EOR   __local_f1__0
   STA   __local_f1__0
   SEC
   LDA   #$00
   SBC   __local_f1__1
   STA   __local_f1__l0_0
   LDA   #$00
   SBC   __local_f1__0
   STA   __local_f1__l0_1
   LDA   g0
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_f1__0
   LDA   __local_f1__py
   CLC
   ADC   g0
   STA   __local_f1__1
   LDA   #$00
   ADC   __local_f1__0
   STA   __local_f1__0
   LDA   __local_f1__l0_0
   CLC
   ADC   __local_f1__1
   STA   __local_f1__l0_0
   LDA   __local_f1__l0_1
   ADC   __local_f1__0
   STA   __local_f1__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f1@rot@1:
   LDA   __local_f1__l0_0
   CLC
   ADC   __local_f1__0
   STA   __local_f1__l0_0
   BCC   .carry_inc@1
   INC   __local_f1__l0_1
.carry_inc@1:
   INC   __local_f1__q
   BNE   .loop@1_start
   INC   __local_f1__ps_1
.loop@1_start:
   LDA   (__local_f1__q),Y
   STA   __local_f1__0
   BNE   .f1@rot@1
   LDA   g1
   STA   HARGS
   LDA   __zpabi_f1__p3_0
   STA   HARGS+1
   JSR   mul8
   LDA   #$17
   SEC
   SBC   HARGS+2
   EOR   #$03
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   PHA
   STX   __local_f1__ps_1
   LDA   __zpabi_f1__p3_0
   JSR   sfwd
   DC.B  $C1, $FF, $00
   STA   __local_f1__q
   STX   __local_f1__0
   PLA
   EOR   __local_f1__q
   STA   __local_f1__q
   LDA   __local_f1__ps_1
   EOR   __local_f1__0
   STA   __local_f1__0
   LDA   __local_f1__l0_0
   CLC
   ADC   __local_f1__q
   STA   __local_f1__q
   LDA   __local_f1__l0_1
   ADC   __local_f1__0
   STA   __local_f1__0
   JSR   inline_str_ret
   LDX   __local_f1__0
   LDA   __local_f1__q
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p1
   LDA   #$00
   ROL
   STA   __local_f0__pc
   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__1
   INC   __local_f0__ps
   BNE   .pull@24
   INC   __local_f0__1
.pull@24:
   LDA   __zpabi_f0__p2_0
   STA   HARGS
   LDA   __zpabi_f0__p2_1
   STA   HARGS+1
   LDA   __zpabi_f0__p2_2
   STA   HARGS+2
   LDA   __zpabi_f0__p2_3
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   EOR   #$FF
   STA   __local_f0__l1
   LDA   __zpabi_f0__p2_0
   CMP   #$01
   LDA   __zpabi_f0__p2_1
   SBC   #$00
   LDA   __zpabi_f0__p2_2
   SBC   #$00
   LDA   __zpabi_f0__p2_3
   SBC   #$00
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__it_1
   LDA   #$00
   ADC   #$00
   STA   __zpabi_f2__p1_0
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   AND   #$03
   STA   __zpabi_f2__p1_1
   LDA   #$02
   CLC
   ADC   __local_f0__it_1
   TAY
   LDA   #$00
   ADC   __zpabi_f2__p1_0
   JSR   f0@run0
   TYA
   STA   __local_f0__0
   LDA   __zpabi_f2__p1_0
   STA   __local_f0__compound_literal_0
   LDA   __zpabi_f2__p1_1
   AND   #$03
   STA   __local_f0__it_0
   LDA   __local_f0__pc
   BEQ   .cond_else@6
   LDA   __local_f0__p1
   JMP   .cond_end@7
.cond_else@6:
   LDA   #$03
.cond_end@7:
   CLC
   ADC   __local_f0__0
   STA   __local_f0__it_1
   LDA   __local_f0__compound_literal_0
   ADC   #$00
   STA   __zpabi_f2__p1_0
   LDA   __local_f0__it_0
   ADC   #$00
   LDX   __zpabi_f2__p1_0
   AND   #$03
   STA   __zpabi_f2__p1_0
   LDY   #$00
   BEQ   .loop@2_start
.f0@rot@2:
   LDA   __local_f0__it_1
   CLC
   ADC   __zpabi_f2__p1_1
   BCC   .carry_inc@2
   INX
   BNE   .carry_inc@2
   INC   __zpabi_f2__p1_0
.carry_inc@2:
   STA   __local_f0__it_1
   LDA   __zpabi_f2__p1_0
   AND   #$03
   STA   __zpabi_f2__p1_0
   INC   __local_f0__ps
   BNE   .loop@2_start
   INC   __local_f0__1
.loop@2_start:
   LDA   (__local_f0__ps),Y
   STA   __zpabi_f2__p1_1
   BNE   .f0@rot@2
   LDA   __zpabi_f0__p0_0
   STA   __zpabi_f2__p2_0
   LDA   __zpabi_f0__p0_1
   STA   __zpabi_f2__p2_1
   BMI   .sx_neg@28
   TYA
   JMP   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __zpabi_f2__p2_2
   STA   __zpabi_f2__p2_3
   LDA   __zpabi_f0__p3_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f0__p3_1
   STA   HARGS+5
   LDA   __zpabi_f0__p3_2
   STA   HARGS+6
   LDA   __zpabi_f0__p3_3
   STA   HARGS+7
   LDA   __local_f0__p1
   STA   HARGS
   TYA
   STA   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@3_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@30
   EOR   #$80
.jcmp_novf@30:
   BPL   .loop@3_break
   LDA   g0
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __zpabi_f2__p1_1
   LDA   #$01
   CLC
   ADC   g0
   JSR   f0@run0
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __zpabi_f2__p1_2
   STA   __zpabi_f2__p1_3
   LDX   HARGS+9
   LDA   HARGS+8
   JSR   f2
   CLC
   ADC   __local_f0__it_0
   CLC
   ADC   __local_f0__l1
   STA   __local_f0__l1
   INC   __local_f0__it_0
   BNE   .loop@3_start
   INC   __local_f0__it_1
   JMP   .loop@3_start
.loop@3_break:
   LDA   __zpabi_f0__p2_0
   STA   __local_f0__compound_literal_0
   LDA   __local_f0__p1
   BNE   .or_true@8
   LDA   __zpabi_f0__p3_0
   ORA   __zpabi_f0__p3_1
   ORA   __zpabi_f0__p3_2
   ORA   __zpabi_f0__p3_3
   BNE   .or_true@8
   LDA   #$00
   STA   __local_f0__it_0
   BEQ   .or_end@9
.or_true@8:
   LDA   #$01
   STA   __local_f0__it_0
   LDA   #$00
.or_end@9:
   STA   __local_f0__it_1
   LDA   g1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __zpabi_f2__p1_1
   LDA   g1
   ORA   #$01
   STA   HARGS+2
   LDA   __zpabi_f2__p1_1
   STA   HARGS+3
   LDA   __local_f0__l1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   __local_f0__it_0
   AND   HARGS+4
   STA   __zpabi_f2__p1_0
   LDA   __local_f0__it_1
   AND   HARGS+5
   STA   __zpabi_f2__p1_1
   LDA   __local_f0__compound_literal_0
   LDY   #$00
   STA   (__zpabi_f0__0_0),Y
   LDA   __zpabi_f2__p1_0
   INY
   STA   (__zpabi_f0__0_0),Y
   LDA   __zpabi_f2__p1_1
   INY
   STA   (__zpabi_f0__0_0),Y
   LDA   __local_f0__1
   PHA
   LDA   __local_f0__ps
   PHA
   RTS

f0@run0:
   SUBROUTINE

   STA   __zpabi_f2__p1_0
   LDA   #$00
   ADC   __zpabi_f2__p1_1
   STA   __zpabi_f2__p1_1
   RTS

main:
   SUBROUTINE

   LDA   #<__local_main__m
   STA   __zpabi_f0__0_0
   LDA   #>__local_main__m
   STA   __zpabi_f0__0_1
   LDA   #$11
   STA   __zpabi_f0__p0_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p3_1
   LDA   #$4A
   STA   __zpabi_f0__p2_0
   LDA   #$00
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p3_2
   STA   __zpabi_f0__p3_3
   LDA   #$08
   STA   __zpabi_f0__p3_0
   LDA   #$DF
   STA   __zpabi_f0__py
   LDA   #$68
   SEC
   JSR   f0
   DC.B  $7F, $05, $78, $00
   LDA   __local_main__m
   STA   __local_main__4
   LDA   __local_main__m+1
   STA   __local_main__3
   LDA   __local_main__m+2
   STA   __local_main__2
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__4
   CLC
   ADC   __local_main__3
   STA   __local_main__11
   LDA   #$00
   ADC   __local_main__2
   STA   __local_main__10
   LDA   #$00
   ADC   __local_main__1
   STA   __local_main__9
   LDA   #$00
   ADC   __local_main__0
   STA   __local_main__8
   LDA   g0
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   __local_main__6
   STA   __local_main__5
   STA   __local_main__4
   LDA   g1
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   TAY
   LDA   __local_main__6
   EOR   __local_main__2
   TAX
   LDA   __local_main__5
   EOR   __local_main__1
   PHA
   LDA   __local_main__4
   EOR   __local_main__0
   STA   __local_main__4
   TYA
   EOR   g2
   STA   __local_main__3
   TXA
   EOR   g2+1
   STA   __local_main__2
   PLA
   EOR   g2+2
   STA   __local_main__1
   LDA   __local_main__4
   EOR   g2+3
   STA   __local_main__0
   LDA   __local_main__11
   EOR   __local_main__3
   STA   __local_main__3
   LDA   __local_main__10
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__9
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__8
   EOR   __local_main__0
   STA   HARGS+3
   LDA   __local_main__3
   STA   HARGS
   LDA   __local_main__2
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__3
   EOR   HARGS+5
   TAY
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   TYA
   RTS

g2:
   DC.L  $00000010

__zp_init:
   SUBROUTINE

   LDA   #$3A
   STA   g0
   LDA   #$63
   STA   g1
   RTS
