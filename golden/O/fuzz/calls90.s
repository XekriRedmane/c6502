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
__local_f1__q	EQU	$83
__zpabi_f0__p1_0	EQU	$83
__local_f1__ps_1	EQU	$84
__zpabi_f0__p1_1	EQU	$84
__local_f1__1	EQU	$85
__zpabi_f0__p1_2	EQU	$85
__zpabi_f0__p1_3	EQU	$86
__local_f3__0	EQU	$87
__zpabi_f2__pp_0	EQU	$87
__local_f3__1	EQU	$88
__zpabi_f2__pp_1	EQU	$88
__local_f3__2	EQU	$89
__local_sfwd__k	EQU	$89
__zpabi_f2__p0_0	EQU	$89
__zpabi_f2__p0_1	EQU	$8A
__local_f3__4	EQU	$8B
__zpabi_f2__p0_2	EQU	$8B
__zpabi_f2__py	EQU	$8C
__local_main__0	EQU	$8D
__local_main__1	EQU	$8E
__local_main__2	EQU	$8F
__local_main__3	EQU	$90
__local_main__4	EQU	$91
__local_main__5	EQU	$92
__local_main__6	EQU	$93
__local_main__7	EQU	$94
__local_main__8	EQU	$95
__local_f0__0	EQU	$98
__local_f0__it_1	EQU	$9A
__local_f0__it_0	EQU	$9B
__local_f0__l0_1	EQU	$9C
__local_f0__l0_0	EQU	$9D
__local_f0__2	EQU	$9E
__local_f0__py	EQU	$9F
__local_f0__box2	EQU	$A0
__local_f2__0	EQU	$A5
__local_ssum__t_1	EQU	$A5
__local_f2__1	EQU	$A6
__local_ssum__t_0	EQU	$A6
__local_f2__2	EQU	$A7
__local_ssum__0	EQU	$A7
__local_f2__3	EQU	$A8
__local_ssum__1	EQU	$A8
__local_f2__4	EQU	$A9
__local_ssum__2	EQU	$A9
__local_f2__5	EQU	$AA
__local_ssum__s_0	EQU	$AA
__local_f2__p1	EQU	$AB
__local_ssum__s_1	EQU	$AB

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__it_1,__local_f0__it_0,__local_f0__l0_1,__local_f0__l0_0,__local_f0__2,__local_f0__py,__local_f0__box2,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7 indirect=false in_cycle=false param_regs=,,,,,,,Y carry=true
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1 locals=__local_f1__0,__local_f1__l0_1,__local_f1__l0_0,__local_f1__q,__local_f1__ps_1,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4 indirect=false in_cycle=false param_regs=S,S carry=true
; def f2 params=__zpabi_f2__pp_0,__zpabi_f2__pp_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p1,__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__p1 indirect=false in_cycle=false param_regs=,,,,,A,
; def f3 params=__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f2
; call f0 -> f3
; call f0 -> sfwd
; call f0 -> ssum
; call f1 -> sfwd
; call f1 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f2@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$7B weight=22
; zp g2 size=4 at=auto def=true init=$73,$00,$00,$00 weight=21
; runtime hargs_size=32 hargs_need=20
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
   BEQ   .shift_done@1
.shift_loop@0:
   ASL   __local_f3__0
   ROL   __local_f3__1
   DEX
   BNE   .shift_loop@0
.shift_done@1:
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
   STA   __local_f3__4
   JMP   .or_end@1
.or_true@0:
   LDA   #$01
   STA   __local_f3__4
.or_end@1:
   LDA   g0
   BNE   .or_true@2
   LDA   __local_f3__4
   BEQ   .or_end@3
.or_true@2:
.or_end@3:
   LDA   #$00
   BPL   .sx_done@3
   LDA   #$FF
.sx_done@3:
   STA   __local_f3__1
   STA   __local_f3__0
   LDA   g2
   CLC
   SBC   g0
   LDA   g2+1
   SBC   #$00
   LDA   g2+2
   SBC   __local_f3__1
   LDA   g2+3
   SBC   __local_f3__0
   BCC   .lnot_true@4
   LDA   #$00
   BEQ   .lnot_end@5
.lnot_true@4:
   LDA   #$01
.lnot_end@5:
   STA   __local_f3__2
   LDA   #$00
   BPL   .sx_done@7
   LDA   #$FF
.sx_done@7:
   STA   __local_f3__1
   STA   __local_f3__0
   LDA   g2
   SEC
   SBC   __local_f3__4
   LDA   g2+1
   SBC   #$00
   LDA   g2+2
   SBC   __local_f3__1
   LDA   g2+3
   SBC   __local_f3__0
   LDA   #$00
   ROL
   CLC
   ADC   __local_f3__2
   STA   __local_f3__0
   LDA   #$00
   ADC   #$00
   TAX
   LDA   __local_f3__0
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p1
   LDA   __zpabi_f2__p0_2
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f2__0
   LDA   __zpabi_f2__p0_0
   SEC
   SBC   g1
   LDA   __zpabi_f2__p0_1
   SBC   g1+1
   LDA   __zpabi_f2__p0_2
   SBC   g1+2
   LDA   __local_f2__0
   SBC   g1+3
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   JSR   f2@run0
   AND   g0
   EOR   #$FF
   STA   __local_f2__1
   LDA   #$00
   EOR   #$FF
   STA   __local_f2__0
   LDY   #$00
   LDA   (__zpabi_f2__pp_0),Y
   CLC
   ADC   __local_f2__1
   STA   __local_f2__1
   INY
   LDA   (__zpabi_f2__pp_0),Y
   ADC   __local_f2__0
   STA   (__zpabi_f2__pp_0),Y
   LDA   __local_f2__1
   DEY
   STA   (__zpabi_f2__pp_0),Y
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
   STX   __local_f2__5
   LDX   __local_f2__1
   STX   __local_f2__4
   EOR   #$02
   SEC
   SBC   #$02
   STA   __local_f2__3
   LDA   #$64
   SEC
   SBC   __local_f2__p1
   STA   __local_f2__2
   LDA   #$00
   SBC   #$00
   STA   __local_f2__1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f2__0
   LDA   __local_f2__5
   SEC
   SBC   __local_f2__2
   LDA   __local_f2__4
   SBC   __local_f2__1
   LDA   __local_f2__3
   SBC   __local_f2__0
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   JSR   f2@run0
   STA   __local_f2__0
   LDA   #$00
   BPL   .sx_done@15
   LDA   #$FF
.sx_done@15:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f2__0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f2@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

f1:
   SUBROUTINE

   JSR   inline_str_arg
   STA   __local_f1__q
   STX   __local_f1__ps_1
   LDA   g2
   ORA   #$01
   STA   HARGS+4
   LDA   g2+1
   STA   HARGS+5
   LDA   g2+2
   STA   HARGS+6
   LDA   g2+3
   STA   HARGS+7
   LDA   g1
   STA   HARGS
   LDA   g1+1
   STA   HARGS+1
   LDA   g1+2
   STA   HARGS+2
   LDA   g1+3
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+15
   BNE   .cmp_true@16
   LDA   HARGS+14
   BNE   .cmp_true@16
   LDA   HARGS+13
   BNE   .cmp_true@16
   LDA   HARGS+12
   CMP   g0
   BNE   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   STA   __local_f1__l0_0
   LDA   g0
   AND   #$07
   TAX
   LDA   #$03
   STA   __local_f1__0
   LDA   #$00
   STA   __local_f1__l0_1
   CPX   #$00
   BEQ   .shift_done@20
.shift_loop@19:
   ASL   __local_f1__0
   ROL   __local_f1__l0_1
   DEX
   BNE   .shift_loop@19
.shift_done@20:
   LDA   __local_f1__0
   SEC
   SBC   #$01
   LDA   __local_f1__l0_1
   SBC   #$00
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   f2@run0
   STA   __local_f1__1
   LDA   #$00
   STA   __local_f1__l0_1
   JMP   .loop@1_start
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
   LDY   #$00
   LDA   (__local_f1__q),Y
   STA   __local_f1__0
   BNE   .f1@rot@1
   LDA   #$03
   CMP   __local_f1__1
   BNE   .cmp_true@22
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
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
   JSR   inline_str_ret
   LDA   __local_f1__0
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__py
   LDA   #$00
   SEC
   SBC   __zpabi_f0__p0_0
   LDA   #$00
   SBC   __zpabi_f0__p0_1
   LDA   #$00
   SBC   __zpabi_f0__p0_2
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   JSR   f2@run0
   STA   __local_f0__l0_1
   LDA   #$00
   BPL   .sx_done@27
   LDA   #$FF
.sx_done@27:
   STA   HARGS+2
   STA   HARGS+3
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
   LDA   __local_f0__l0_1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   mul32
   LDA   HARGS+8
   STA   __local_f0__0
   AND   __zpabi_f0__p0_0
   CLC
   ADC   __local_f0__py
   STA   __local_f0__l0_1
   LDA   #$00
   ADC   #$00
   STA   __local_f0__it_0
   LDA   HARGS+8
   CLC
   ADC   __local_f0__l0_1
   STA   __local_f0__l0_1
   LDA   HARGS+9
   ADC   __local_f0__it_0
   STA   __local_f0__it_0
   STA   __local_f0__2
   LDA   __local_f0__l0_1
   STA   __local_f0__py
   SEC
   SBC   #$FF
   LDA   __local_f0__it_0
   SBC   #$00
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   ASL
   LDA   #$00
   ROL
   JSR   ssum
   DC.B  $41, $00
   STA   __local_f0__l0_0
   STX   __local_f0__l0_1
   LDA   g0
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   STA   __local_f0__it_0
   STX   __local_f0__it_1
   LDA   __local_f0__l0_0
   EOR   __local_f0__it_0
   STA   __local_f0__it_0
   LDA   __local_f0__l0_1
   EOR   __local_f0__it_1
   STA   __local_f0__it_1
   LDA   __local_f0__py
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__l0_0
   LDA   __local_f0__2
   ADC   __local_f0__it_1
   STA   __local_f0__l0_1
   STA   __local_f0__box2+1
   LDA   __local_f0__l0_0
   STA   __local_f0__box2
   LDA   __zpabi_f0__p1_0
   AND   #$07
   TAX
   LDA   #$00
   STA   __zpabi_f2__p0_1
   CPX   #$00
   BEQ   .shift_done@36
.shift_loop@35:
   ASL   __local_f0__0
   ROL   __zpabi_f2__p0_1
   DEX
   BNE   .shift_loop@35
.shift_done@36:
   LDA   __zpabi_f2__p0_1
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __zpabi_f2__p0_2
   LDA   #<__local_f0__box2
   STA   __zpabi_f2__pp_0
   LDA   #>__local_f0__box2
   STA   __zpabi_f2__pp_1
   LDA   __local_f0__0
   STA   __zpabi_f2__p0_0
   LDA   #$64
   STA   __zpabi_f2__py
   LDA   g0
   JSR   f2
   LDA   __local_f0__l0_0
   EOR   HARGS+8
   STA   __zpabi_f2__p0_1
   LDA   __local_f0__l0_1
   EOR   HARGS+9
   STA   __local_f0__0
   LDA   __zpabi_f2__p0_1
   CLC
   ADC   __local_f0__box2
   STA   __local_f0__l0_0
   LDA   __local_f0__0
   ADC   __local_f0__box2+1
   STA   __local_f0__l0_1
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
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
   SEC
   SBC   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@41
   EOR   #$80
.jcmp_novf@41:
   BPL   .loop@2_break
   LDA   g0
   BEQ   .and_false@4
   LDA   g2
   ORA   g2+1
   ORA   g2+2
   ORA   g2+3
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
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
   BNE   .loop@2_start
   INC   __local_f0__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   __local_f0__l0_1
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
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
   BEQ   .cmp_end@44
   SEC
   RTS
.cmp_end@44:
   CMP   #$01
   RTS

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
   JSR   f0
   LDA   #$00
   ROL
   STA   __local_main__8
   LDA   g0
   EOR   g1
   STA   __local_main__7
   LDA   #$00
   EOR   g1+1
   STA   __local_main__6
   LDA   #$00
   EOR   g1+2
   STA   __local_main__5
   LDA   #$00
   EOR   g1+3
   STA   __local_main__4
   LDA   __local_main__7
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__6
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   g2+2
   STA   __local_main__1
   LDA   __local_main__4
   EOR   g2+3
   STA   __local_main__0
   LDA   __local_main__8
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
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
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
