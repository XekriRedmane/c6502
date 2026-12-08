SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g2	EQU	$27
__local_f1__0	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f1__l0_1	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__local_f1__l0_0	EQU	$82
__zpabi_f0__p0_2	EQU	$82
__zpabi_f0__p1_0	EQU	$83
__zpabi_f0__p1_1	EQU	$84
__local_f1__ps	EQU	$85
__zpabi_f0__p1_2	EQU	$85
__local_f1__3	EQU	$86
__zpabi_f0__p1_3	EQU	$86
__local_f3__0	EQU	$87
__zpabi_f2__p0_0	EQU	$87
__local_f3__1	EQU	$88
__zpabi_f2__p0_1	EQU	$88
__zpabi_f2__p0_2	EQU	$89
__local_f3__3	EQU	$8A
__zpabi_f2__p1	EQU	$8A
__local_main__0	EQU	$8B
__local_main__1	EQU	$8C
__local_main__2	EQU	$8D
__local_main__3	EQU	$8E
__local_main__4	EQU	$8F
__local_main__5	EQU	$90
__local_f0__0	EQU	$94
__local_f0__2	EQU	$96
__local_f0__3	EQU	$97
__local_f0__it_1	EQU	$98
__local_f0__it_0	EQU	$99
__local_f0__l0_1	EQU	$9A
__local_f0__l0_0	EQU	$9B
__local_f0__box2	EQU	$9C
__local_f2__0	EQU	$A3
__local_ssum__t_1	EQU	$A3
__local_f2__1	EQU	$A4
__local_ssum__t_0	EQU	$A4
__local_f2__2	EQU	$A5
__local_f2__3	EQU	$A6
__local_f2__pp	EQU	$A7
__local_ssum__2	EQU	$A7
__local_f2__4	EQU	$A8
__local_ssum__s	EQU	$A8
__local_ssum__3	EQU	$A9

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pc,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__it_1,__local_f0__it_0,__local_f0__l0_1,__local_f0__l0_0,__local_f0__box2,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10 indirect=false in_cycle=false param_regs=C,,,,,,,,Y carry=true
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1 locals=__local_f1__0,__local_f1__l0_1,__local_f1__l0_0,__local_f1__1,__local_f1__2,__local_f1__ps,__local_f1__3,__local_f1__4,__local_f1__5 indirect=false in_cycle=false param_regs=S,S carry=true
; def f2 params=__zpabi_f2__pp_0,__zpabi_f2__pp_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p1,__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__pp,__local_f2__4 indirect=false in_cycle=false param_regs=A,X,,,,,Y
; def f3 params=__zpabi_f3__pc,__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3 indirect=false in_cycle=false param_regs=C,A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f2
; call f0 -> f3
; call f0 -> sfwd
; call f0 -> ssum
; call f1 -> sfwd
; call f1 -> ssum
; call main -> f0
; call sfwd -> ssum
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f3@run1 section=.text local=true zero=false
; item f3@run0 section=.text local=true zero=false
; item f2@in section=.text local=false zero=false into=f2
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$7B weight=22
; zp g2 size=4 at=auto def=true init=$73,$00,$00,$00 weight=37
; runtime hargs_size=32 hargs_need=20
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

f3:
   SUBROUTINE

   LDA   g0
   STA   __local_f3__0
   LDA   g2
   AND   #$07
   TAX
   LDA   #$00
   STA   __local_f3__1
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_f3__0
   ROL   __local_f3__1
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   __local_f3__0
   ORA   __local_f3__1
   BNE   .or_true@0
   LDA   g2+3
   BNE   .or_true@0
   LDA   g2+2
   BNE   .or_true@0
   LDA   g2+1
   BNE   .or_true@0
   LDA   g2
   CMP   g2
   BNE   .or_true@0
   LDA   #$00
   BEQ   .or_end@1
.or_true@0:
   LDA   #$01
.or_end@1:
   STA   __local_f3__3
   LDA   g2
   CLC
   SBC   g0
   JSR   f3@run0
   JSR   f3@run1
   TAY
   LDA   g2
   CMP   __local_f3__3
   JSR   f3@run0
   TYA
   ADC   #$00
   LDX   #$00
   RTS

f3@run1:
   SUBROUTINE

   LDA   #$00
   ROL
   EOR   #$01
   RTS

f3@run0:
   SUBROUTINE

   LDA   g2+1
   SBC   #$00
   LDA   g2+2
   SBC   #$00
   LDA   g2+3
   SBC   #$00
   RTS

f2@in:
   SUBROUTINE

   STA   HARGS
   STY   HARGS+1
   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __zpabi_f2__p1
   LDA   DPTR
   CLC
   ADC   #$01
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA
   LDY   HARGS+1
   LDA   HARGS

f2:
   SUBROUTINE

   STA   __local_f2__pp
   STX   __local_f2__4
   LDA   __zpabi_f2__p0_2
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   LDA   __zpabi_f2__p0_0
   CMP   g1
   LDA   __zpabi_f2__p0_1
   SBC   g1+1
   LDA   __zpabi_f2__p0_2
   SBC   g1+2
   TYA
   SBC   g1+3
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   JSR   f3@run1
   AND   g0
   EOR   #$FF
   STA   __local_f2__1
   LDA   #$00
   EOR   #$FF
   STA   __local_f2__0
   LDY   #$00
   LDA   (__local_f2__pp),Y
   CLC
   ADC   __local_f2__1
   STA   __local_f2__1
   INY
   LDA   (__local_f2__pp),Y
   ADC   __local_f2__0
   STA   (__local_f2__pp),Y
   LDA   __local_f2__1
   DEY
   STA   (__local_f2__pp),Y
   SEC
   LDA   #$00
   SBC   __zpabi_f2__p0_0
   STA   __local_f2__2
   LDA   #$00
   SBC   __zpabi_f2__p0_1
   STA   __local_f2__1
   LDA   #$00
   SBC   __zpabi_f2__p0_2
   AND   #$03
   LDX   __local_f2__2
   STX   __local_f2__4
   LDX   __local_f2__1
   STX   __local_f2__pp
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_f2__3
   LDA   #$64
   SEC
   SBC   __zpabi_f2__p1
   STA   __local_f2__2
   LDA   #$00
   SBC   #$00
   STA   __local_f2__1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_f2__0
   LDA   __local_f2__4
   CMP   __local_f2__2
   LDA   __local_f2__pp
   SBC   __local_f2__1
   LDA   __local_f2__3
   SBC   __local_f2__0
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   JSR   f3@run1
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

f1:
   SUBROUTINE

   PLA
   STA   __local_f1__ps
   PLA
   STA   __local_f1__3
   INC   __local_f1__ps
   BNE   .pull@9
   INC   __local_f1__3
.pull@9:
   LDA   g2
   ORA   #$01
   STA   HARGS+4
   LDX   #$02
.f1@reroll@0:
   LDA   g2+1,X
   STA   HARGS+5,X
   DEX
   BPL   .f1@reroll@0
   LDX   #$03
.f1@reroll@1:
   LDA   g1,X
   STA   HARGS,X
   DEX
   BPL   .f1@reroll@1
   JSR   udivmod32
   LDA   HARGS+15
   BNE   .cmp_true@10
   LDA   HARGS+14
   BNE   .cmp_true@10
   LDA   HARGS+13
   BNE   .cmp_true@10
   LDA   HARGS+12
   CMP   g0
   BNE   .cmp_true@10
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   __local_f1__l0_0
   LDA   #$00
   STA   __local_f1__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f1@rot@1:
   CLC
   ADC   __local_f1__l0_0
   STA   __local_f1__l0_0
   BCC   .carry_inc@1
   INC   __local_f1__l0_1
.carry_inc@1:
   INC   __local_f1__ps
   BNE   .loop@1_start
   INC   __local_f1__3
.loop@1_start:
   LDA   (__local_f1__ps),Y
   BNE   .f1@rot@1
   LDA   #$01
   JSR   ssum
   DC.B  $00
   LDA   g0
   ORA   #$01
   STA   HARGS+1
   LDA   #$03
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   #$07
   CLC
   SBC   __local_f1__l0_0
   LDA   #$00
   SBC   __local_f1__l0_1
   LDA   #$00
   ROL
   STA   __local_f1__0
   LDA   __local_f1__3
   PHA
   LDA   __local_f1__ps
   PHA
   LDA   __local_f1__0
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__it_0
   LDA   #$00
   ROL
   STA   __local_f0__l0_0
   LDA   #$00
   CMP   __zpabi_f0__p0_0
   SBC   __zpabi_f0__p0_1
   LDA   #$00
   SBC   __zpabi_f0__p0_2
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   JSR   f3@run1
   STA   HARGS
   LDA   g1
   CLC
   ADC   g2
   STA   HARGS+4
   LDA   g1+1
   ADC   g2+1
   STA   HARGS+5
   LDA   g1+2
   ADC   g2+2
   STA   HARGS+6
   LDA   g1+3
   ADC   g2+3
   STA   HARGS+7
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+8
   STA   __local_f0__0
   AND   __zpabi_f0__p0_0
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__it_1
   LDA   #$00
   ADC   #$00
   STA   __local_f0__3
   LDA   HARGS+8
   CLC
   ADC   __local_f0__it_1
   STA   __local_f0__it_1
   LDA   HARGS+9
   ADC   __local_f0__3
   LDX   __local_f0__it_1
   STX   __local_f0__it_0
   STA   __local_f0__it_1
   LDA   __local_f0__l0_0
   BEQ   .cond_else@6
   LDA   __local_f0__0
   JMP   .cond_end@7
.cond_else@6:
   LDA   #$03
.cond_end@7:
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__l0_0
   LDA   __local_f0__it_1
   ADC   #$00
   STA   __local_f0__l0_1
   LDA   __local_f0__l0_0
   CMP   #$FF
   LDA   __local_f0__l0_1
   SBC   #$00
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   ASL
   LDA   #$00
   ROL
   JSR   ssum
   DC.B  $41, $00
   STA   __local_f0__it_0
   STX   __local_f0__it_1
   LDA   g0
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   EOR   __local_f0__it_0
   STA   __local_f0__3
   TXA
   EOR   __local_f0__it_1
   STA   __local_f0__2
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__3
   STA   __local_f0__it_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__2
   STA   __local_f0__it_1
   STA   __local_f0__box2+1
   LDA   __local_f0__it_0
   STA   __local_f0__box2
   LDA   __zpabi_f0__p1_0
   AND   #$07
   TAX
   LDA   #$00
   STA   __zpabi_f2__p0_1
   CPX   #$00
   BEQ   .shift_done@18
.shift_loop@17:
   ASL   __local_f0__0
   ROL   __zpabi_f2__p0_1
   DEX
   BNE   .shift_loop@17
.shift_done@18:
   LDA   __zpabi_f2__p0_1
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __zpabi_f2__p0_2
   LDA   __local_f0__0
   STA   __zpabi_f2__p0_0
   LDA   g0
   STA   __zpabi_f2__p1
   LDA   #<__local_f0__box2
   LDX   #>__local_f0__box2
   LDY   #$64
   JSR   f2
   LDA   __local_f0__it_0
   EOR   HARGS+8
   STA   __zpabi_f2__p0_1
   LDA   __local_f0__it_1
   EOR   HARGS+9
   TAY
   LDA   __zpabi_f2__p0_1
   CLC
   ADC   __local_f0__box2
   STA   __local_f0__l0_0
   TYA
   ADC   __local_f0__box2+1
   STA   __local_f0__l0_1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __zpabi_f2__p0_1
   STA   __local_f0__0
   LDA   g1
   CLC
   ADC   __local_f0__l0_0
   STA   g1
   LDA   g1+1
   ADC   __local_f0__l0_1
   STA   g1+1
   LDA   g1+2
   ADC   __zpabi_f2__p0_1
   STA   g1+2
   LDA   g1+3
   ADC   __local_f0__0
   STA   g1+3
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@2_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@23
   EOR   #$80
.jcmp_novf@23:
   BMI   .f0@reach@0
.loop@2_break:
   LDA   __local_f0__l0_1
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __zpabi_f2__p0_1
   STA   __local_f0__0
   LDA   g2
   CLC
   ADC   __local_f0__l0_0
   STA   g2
   LDA   g2+1
   ADC   __local_f0__l0_1
   STA   g2+1
   LDA   g2+2
   ADC   __zpabi_f2__p0_1
   STA   g2+2
   LDA   g2+3
   ADC   __local_f0__0
   STA   g2+3
   LDA   #$02
   EOR   __local_f0__l0_0
   BEQ   .cmp_end@26
   SEC
   RTS
.cmp_end@26:
   CMP   #$01
   RTS
.f0@reach@0:
   LDA   g2
   CLC
   ADC   g2
   TAY
   LDA   g2+1
   ADC   g2+1
   TAX
   LDA   g2+2
   ADC   g2+2
   STA   __zpabi_f2__p0_1
   LDA   g2+3
   ADC   g2+3
   PHA
   TYA
   CLC
   SBC   #$0F
   TXA
   SBC   #$00
   LDA   __zpabi_f2__p0_1
   SBC   #$00
   PLA
   SBC   #$00
   LDA   #$00
   ROL
   STA   __zpabi_f2__p0_1
   LDA   g0
   BEQ   .and_false@8
   LDA   g2
   ORA   g2+1
   ORA   g2+2
   ORA   g2+3
   BEQ   .and_false@8
   LDA   #$01
.and_false@8:
.and_end@9:
   STA   __local_f0__0
   LDA   __zpabi_f2__p0_1
   LSR
   LDA   __local_f0__0
   JSR   f3
   CLC
   ADC   __local_f0__it_0
   STA   __zpabi_f2__p0_1
   TXA
   ADC   __local_f0__it_1
   STA   __local_f0__0
   LDA   __local_f0__l0_0
   CLC
   ADC   __zpabi_f2__p0_1
   STA   __local_f0__l0_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__0
   STA   __local_f0__l0_1
   INC   __local_f0__it_0
   BNE   .lb_skip@0
   INC   __local_f0__it_1
.lb_skip@0:
   JMP   .loop@2_start

main:
   SUBROUTINE

   LDA   #$D2
   STA   __zpabi_f0__p0_0
   LDA   #$1D
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDY   #$FE
   SEC
   JSR   f0
   LDA   #$00
   ROL
   TAY
   LDA   g0
   EOR   g1
   TAX
   LDA   #$00
   EOR   g1+1
   PHA
   LDA   #$00
   EOR   g1+2
   STA   __local_main__5
   LDA   #$00
   EOR   g1+3
   STA   __local_main__4
   TXA
   EOR   g2
   STA   __local_main__3
   PLA
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   g2+2
   STA   __local_main__1
   LDA   __local_main__4
   EOR   g2+3
   STA   __local_main__0
   TYA
   EOR   __local_main__3
   STA   __local_main__3
   LDA   #$00
   EOR   __local_main__2
   STA   __local_main__2
   LDA   #$00
   EOR   __local_main__1
   STA   HARGS+2
   LDA   #$00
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

g1:
   DC.L  $000000A2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2+1
   STA   g2+2
   STA   g2+3
   LDA   #$7B
   STA   g0
   LDA   #$73
   STA   g2
   RTS
