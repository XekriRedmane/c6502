SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__zpabi_f1__p1_0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__zpabi_f4__p0_0	EQU	$80
__zpabi_f1__p1_1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__zpabi_f4__p0_1	EQU	$81
__zpabi_f1__p1_2	EQU	$82
__zpabi_f2__p2_0	EQU	$82
__zpabi_f4__p0_2	EQU	$82
__zpabi_f1__p1_3	EQU	$83
__zpabi_f2__p2_1	EQU	$83
__zpabi_f4__p0_3	EQU	$83
__zpabi_f1__p2_0	EQU	$84
__zpabi_f3__pp_0	EQU	$84
__zpabi_f4__p2_0	EQU	$84
__zpabi_f1__p2_1	EQU	$85
__zpabi_f3__pp_1	EQU	$85
__zpabi_f4__p2_1	EQU	$85
__local_sfwd__k	EQU	$86
__zpabi_f3__py	EQU	$86
__zpabi_f4__p2_2	EQU	$86
__local_main__0	EQU	$87
__zpabi_f4__p2_3	EQU	$87
__local_main__1	EQU	$88
__local_main__2	EQU	$89
__local_main__3	EQU	$8A
__local_f0__0	EQU	$91
__local_f0__1	EQU	$92
__local_f0__2	EQU	$93
__local_f0__it_1	EQU	$94
__local_f0__it_0	EQU	$95
__local_f0__l1_1	EQU	$96
__local_f0__l1_0	EQU	$97
__local_f0__3	EQU	$98
__local_f0__4	EQU	$99
__local_f0__5	EQU	$9A
__local_f0__p0	EQU	$9B
__local_f1__0	EQU	$9E
__local_f2__0	EQU	$9E
__local_f1__1	EQU	$9F
__local_f2__1	EQU	$9F
__local_f1__2	EQU	$A0
__local_f2__2	EQU	$A0
__local_f1__3	EQU	$A1
__local_f2__3	EQU	$A1
__local_f1__p0_1	EQU	$A2
__local_f2__p1_1	EQU	$A2
__local_f1__p0_0	EQU	$A3
__local_f2__p1_0	EQU	$A3
__local_f2__box3	EQU	$A4
__local_f3__0	EQU	$A9
__local_ssum__t_1	EQU	$A9
__local_f3__1	EQU	$AA
__local_ssum__t_0	EQU	$AA
__local_f3__2	EQU	$AB
__local_ssum__0	EQU	$AB
__local_f3__p0_1	EQU	$AC
__local_ssum__1	EQU	$AC
__local_f3__3	EQU	$AD
__local_ssum__2	EQU	$AD
__local_f3__p0_0	EQU	$AE
__local_ssum__s_0	EQU	$AE
__local_ssum__s_1	EQU	$AF

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_1,__local_f0__l1_0,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__p0,__local_f0__6,__local_f0__7 indirect=false in_cycle=false param_regs=A
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__p0_1,__local_f1__p0_0,__local_f1__4,__local_f1__5 indirect=false in_cycle=false param_regs=A,X,,,,,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2_0,__zpabi_f2__p2_1 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__p1_1,__local_f2__p1_0,__local_f2__box3,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8 indirect=false in_cycle=false param_regs=,,A,X,,
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__pp_0,__zpabi_f3__pp_1,__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__p0_1,__local_f3__3,__local_f3__p0_0 indirect=false in_cycle=false param_regs=A,X,,, carry=true
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p0_2,__zpabi_f4__p0_3,__zpabi_f4__p1,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3 locals=__local_f4__p1 indirect=false in_cycle=false param_regs=,,,,Y,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f1
; call f0 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> f3
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f3@run0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f1@tail0 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$48 weight=28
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
   LDA   __local_sfwd__k
   JMP   ssum

f4:
   SUBROUTINE

   LDA   __zpabi_f4__p2_0
   ORA   __zpabi_f4__p2_1
   ORA   __zpabi_f4__p2_2
   ORA   __zpabi_f4__p2_3
   BEQ   .and_false@0
   TYA
   BNE   .and_end@1
.and_false@0:
.and_end@1:
   LDA   __zpabi_f4__p0_0
   ORA   __zpabi_f4__p0_1
   ORA   __zpabi_f4__p0_2
   ORA   __zpabi_f4__p0_3
   BNE   .or_true@2
   LDA   __zpabi_f4__p2_0
   BEQ   .or_end@3
.or_true@2:
.or_end@3:
   STY   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__p0_0
   STX   __local_f3__p0_1
   LDA   g0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f3__0
   LDA   g0
   AND   __local_f3__p0_0
   STA   __local_f3__2
   LDA   __local_f3__0
   AND   __local_f3__p0_1
   STA   __local_f3__1
   LDA   g0
   BEQ   .lnot_true@2
   LDA   #$00
   BEQ   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   STA   __local_f3__0
   LDA   __local_f3__1
   BNE   .thread@0
   LDA   __local_f3__2
   CMP   __local_f3__0
   BEQ   .cmp_true@4
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   __local_f3__3
   LDY   #$00
   LDA   (__zpabi_f3__pp_0),Y
   CLC
   ADC   __local_f3__p0_0
   STA   __local_f3__1
   INY
   LDA   (__zpabi_f3__pp_0),Y
   ADC   __local_f3__p0_1
   STA   (__zpabi_f3__pp_0),Y
   LDA   __local_f3__1
   DEY
   STA   (__zpabi_f3__pp_0),Y
   LDA   (__zpabi_f3__pp_0),Y
   STA   __local_f3__p0_1
   INY
   LDA   (__zpabi_f3__pp_0),Y
   STA   __local_f3__2
   LDA   __local_f3__3
   CLC
   ADC   __zpabi_f3__py
   STA   __local_f3__0
   LDA   #$00
   ADC   #$00
   STA   __local_f3__1
   LDA   __local_f3__0
   CLC
   BCC   .carry_inc@1
   INC   __local_f3__1
.carry_inc@1:
   SEC
   SBC   __local_f3__3
   LDA   __local_f3__1
   SBC   #$00
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   JSR   f3@run0
   STA   __local_f3__1
   LDA   __local_f3__p0_1
   SEC
   SBC   #$02
   LDA   __local_f3__2
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   AND   __local_f3__1
   CMP   #$01
   RTS

f3@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p1_0
   STX   __local_f2__p1_1
   LDA   g0
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_f2__0
   LDA   g0
   CLC
   ADC   __zpabi_f2__p0_0
   STA   __local_f2__3
   LDA   __local_f2__0
   ADC   __zpabi_f2__p0_1
   STA   __local_f2__2
   LDA   g0
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f2__0
   LDA   __local_f2__p1_0
   EOR   g0
   STA   __local_f2__1
   TXA
   EOR   __local_f2__0
   STA   __local_f2__0
   LDA   __local_f2__3
   SEC
   SBC   __local_f2__1
   LDA   __local_f2__2
   SBC   __local_f2__0
   LDA   #$00
   ROL
   STA   __local_f2__3
   LDA   __local_f2__p1_0
   SEC
   SBC   #$FF
   TXA
   SBC   #$7F
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   BCC   .and_false@4
   LDA   #$00
   AND   __local_f2__3
   BEQ   .and_false@4
   LDA   #$01
   STA   __local_f2__2
   JMP   .and_end@5
.and_false@4:
   LDA   #$00
   STA   __local_f2__2
.and_end@5:
   LDA   #$E8
   ORA   __local_f2__3
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   __local_f2__1
   LDA   g0
   STA   HARGS+1
   LDA   __local_f2__p1_0
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   JSR   sfwd
   DC.B  $00
   STA   __local_f2__0
   LDA   __local_f2__1
   EOR   __local_f2__0
   CLC
   ADC   __local_f2__3
   STA   __local_f2__box3
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f2__box3+1
   LDA   __local_f2__2
   ORA   __local_f2__p1_0
   STA   __local_f2__2
   LDA   __zpabi_f2__p0_0
   SEC
   SBC   #$01
   LDA   __zpabi_f2__p0_1
   SBC   #$00
   LDA   #$00
   ROL
   STA   __zpabi_f3__py
   LDA   #<__local_f2__box3
   STA   __zpabi_f3__pp_0
   LDA   #>__local_f2__box3
   STA   __zpabi_f3__pp_1
   LDX   __local_f2__p1_1
   LDA   __local_f2__2
   JSR   f3
   LDA   __local_f2__p1_0
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0_0
   STX   __local_f1__p0_1
   LDA   g0
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_f1__2
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __zpabi_f1__p1_0
   SEC
   SBC   g0
   LDA   __zpabi_f1__p1_1
   SBC   __local_f1__2
   LDA   __zpabi_f1__p1_2
   SBC   __local_f1__1
   LDA   __zpabi_f1__p1_3
   SBC   __local_f1__0
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   f3@run0
   SEC
   SBC   __local_f1__p0_0
   LDA   #$00
   SBC   __local_f1__p0_1
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   LDA   #$00
   ROL
   STA   __local_f1__p0_0
   LDA   __zpabi_f1__p1_0
   ORA   __zpabi_f1__p1_1
   ORA   __zpabi_f1__p1_2
   ORA   __zpabi_f1__p1_3
   BEQ   .lnot_true@23
   LDA   #$00
   BEQ   .lnot_end@24
.lnot_true@23:
   LDA   #$01
.lnot_end@24:
   STA   __local_f1__2
   LDA   __zpabi_f1__p1_0
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_f1__0
   LDA   __zpabi_f1__p1_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f1__0
   STA   HARGS+3
   LDA   __zpabi_f1__p2_0
   STA   HARGS
   LDA   __zpabi_f1__p2_1
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   SEC
   SBC   __local_f1__2
   LDA   HARGS+5
   SBC   #$00
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   JSR   f3@run0
   STA   __local_f1__p0_1
   LDA   #$00
   BPL   .sx_done@29
   LDA   #$FF
.sx_done@29:
   STA   __local_f1__3
   LDA   __zpabi_f1__p2_0
   ORA   #$01
   STA   __local_f1__1
   LDA   __zpabi_f1__p2_1
   STA   __local_f1__0
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_f1__p0_1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __local_f1__3
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_f1__1
   STA   HARGS+4
   LDA   __local_f1__0
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+12
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   LDA   __zpabi_f1__p1_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f1__p1_1
   STA   HARGS+5
   STA   HARGS+1
   LDA   __zpabi_f1__p1_2
   STA   HARGS+6
   STA   HARGS+2
   LDA   __zpabi_f1__p1_0
   STA   HARGS
   LDA   __zpabi_f1__p1_3
   STA   HARGS+7
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   #$00
   BPL   .sx_done@33
   LDA   #$FF
.sx_done@33:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f1__p0_0
   JMP   f1@tail0

f1@tail0:
   SUBROUTINE

   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0
   SEC
   LDA   #$00
   SBC   __local_f0__p0
   STA   __local_f0__it_1
   LDA   #$00
   SBC   #$00
   STA   __local_f0__2
   LDA   g0
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   __local_f0__0
   LDA   __local_f0__2
   CMP   __local_f0__0
   BNE   .cmp_true@36
   LDA   __local_f0__it_1
   CMP   g0
   BNE   .cmp_true@36
   LDA   #$00
   BEQ   .cmp_end@37
.cmp_true@36:
   LDA   #$01
.cmp_end@37:
   STA   __local_f0__5
   EOR   #$FF
   STA   __local_f0__l1_0
   LDA   #$00
   EOR   #$FF
   STA   __local_f0__l1_1
   LDA   g0
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   __local_f0__2
   LDA   __local_f0__l1_0
   SEC
   SBC   __local_f0__5
   STA   __local_f0__1
   LDA   __local_f0__l1_1
   SBC   #$00
   STA   __local_f0__0
   LDA   g0
   EOR   __local_f0__1
   STA   __local_f0__4
   LDA   __local_f0__2
   EOR   __local_f0__0
   STA   __local_f0__3
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@1_start:
   LDA   __local_f0__it_0
   SEC
   SBC   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@41
   EOR   #$80
.jcmp_novf@41:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   g0
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   HARGS+1
   LDA   __local_f0__4
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__3
   STA   HARGS+3
   LDA   g0
   STA   HARGS
   JSR   sdivmod16
   LDX   HARGS+5
   LDA   g0
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   __local_f0__0
   LDA   __local_f0__p0
   CLC
   ADC   g0
   STA   __zpabi_f1__p2_0
   LDA   #$00
   ADC   __local_f0__0
   STA   __zpabi_f1__p2_1
   LDA   #$FF
   STA   __zpabi_f1__p1_0
   LDA   #$00
   STA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p1_2
   STA   __zpabi_f1__p1_3
   LDA   HARGS+4
   JSR   f1
   LDA   HARGS+8
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__1
   LDA   HARGS+9
   ADC   __local_f0__it_1
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   CLC
   ADC   __local_f0__1
   STA   __local_f0__l1_0
   LDA   __local_f0__l1_1
   ADC   __local_f0__0
   STA   __local_f0__l1_1
   INC   __local_f0__it_0
   BEQ   .lb_skip@0
   JMP   .loop@1_start
.lb_skip@0:
   INC   __local_f0__it_1
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f0__p0
   ORA   __local_f0__p0
   STA   __local_f0__0
   LDA   __local_f0__5
   CMP   #$64
   BEQ   .cmp_true@46
   LDA   #$00
   BEQ   .cmp_end@47
.cmp_true@46:
   LDA   #$01
.cmp_end@47:
   STA   __zpabi_f2__p2_0
   LDA   __local_f0__l1_0
   STA   __zpabi_f2__p0_0
   LDA   #$00
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p2_1
   LDX   #$00
   LDA   __local_f0__0
   JSR   f2
   STA   __local_f0__0
   LDA   __local_f0__4
   EOR   __local_f0__0
   STA   __local_f0__it_0
   LDA   __local_f0__3
   STA   __local_f0__it_1
   LDA   __local_f0__5
   ASL
   STA   __local_f0__1
   LDA   #$00
   STA   __local_f0__2
   ROL   __local_f0__2
   LDA   __local_f0__1
   CLC
   ADC   __local_f0__5
   BCC   .carry_inc@2
   INC   __local_f0__2
.carry_inc@2:
   ORA   __local_f0__2
   BNE   .or_true@8
   LDA   __local_f0__it_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__it_1
   STA   HARGS+3
   LDA   __local_f0__5
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   ORA   HARGS+5
   BNE   .or_true@8
   LDA   #$00
   STA   __local_f0__1
   JMP   .or_end@9
.or_true@8:
   LDA   #$01
   STA   __local_f0__1
   LDA   #$00
.or_end@9:
   ORA   #$00
   BPL   .sx_done@49
   LDA   #$FF
.sx_done@49:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f0__1
   JMP   f1@tail0

main:
   SUBROUTINE

   LDA   #$75
   JSR   f0
   LDA   g0
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   HARGS+8
   EOR   g0
   STA   __local_main__3
   LDA   HARGS+9
   EOR   __local_main__2
   STA   __local_main__2
   LDA   HARGS+10
   EOR   __local_main__1
   STA   HARGS+2
   LDA   HARGS+11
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
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$48
   STA   g0
   RTS
