SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__zpabi_f2__p1_0	EQU	$80
__zpabi_f2__p1_1	EQU	$81
__zpabi_f2__p1_2	EQU	$82
__zpabi_f2__p1_3	EQU	$83
__zpabi_f2__p3_0	EQU	$84
__zpabi_f2__p3_1	EQU	$85
__zpabi_f2__p3_2	EQU	$86
__zpabi_f2__p3_3	EQU	$87
__zpabi_f2__p0_0	EQU	$88
__zpabi_f2__p0_1	EQU	$89
__zpabi_f2__p0_2	EQU	$8A
__zpabi_f2__p0_3	EQU	$8B
__local_main__0	EQU	$8C
__local_main__1	EQU	$8D
__local_main__2	EQU	$8E
__local_main__3	EQU	$8F
__local_main__4	EQU	$90
__local_main__5	EQU	$91
__local_f0__0	EQU	$9A
__local_f0__l0_3	EQU	$9B
__local_f0__1	EQU	$9C
__local_f0__2	EQU	$9D
__local_f0__it_1	EQU	$9E
__local_f0__it_0	EQU	$9F
__local_f0__l1_3	EQU	$A0
__local_f0__l1_2	EQU	$A1
__local_f0__l1_1	EQU	$A2
__local_f0__l1_0	EQU	$A3
__local_f0__3	EQU	$A4
__local_f0__4	EQU	$A5
__local_f0__5	EQU	$A6
__local_f0__ps	EQU	$A7
__local_f0__6	EQU	$A8
__local_f0__p0_1	EQU	$A9
__local_f0__p0_0	EQU	$AA
__local_f2__0	EQU	$AB
__local_f2__1	EQU	$AC
__local_f2__2	EQU	$AD
__local_f2__3	EQU	$AE
__local_f2__pc	EQU	$AF
__local_f2__p2	EQU	$B0
__local_sfwd__k	EQU	$B3
__local_ssum__t_1	EQU	$B4
__local_ssum__t_0	EQU	$B5
__local_ssum__2	EQU	$B8
__local_ssum__s	EQU	$B9
__local_ssum__3	EQU	$BA

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1 locals=__local_f0__0,__local_f0__l0_3,__local_f0__1,__local_f0__2,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_3,__local_f0__l1_2,__local_f0__l1_1,__local_f0__l1_0,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__ps,__local_f0__6,__local_f0__p0_1,__local_f0__p0_0 indirect=false in_cycle=false param_regs=S,S,A,X,Y
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__pc,__zpabi_f2__p3_0,__zpabi_f2__p3_1,__zpabi_f2__p3_2,__zpabi_f2__p3_3 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__pc,__local_f2__p2,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=,,,,,,,,A,X,C,,,, carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f2
; call f0 -> sfwd
; call f0 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call sfwd -> ssum
; share member=f2:__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3 holder=f0 live=f0:f2 forward=f0>f2 writer=f0
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$25 weight=14
; zp g0 size=2 at=auto def=true init=$09,$00 weight=16
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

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

f2:
   SUBROUTINE

   STA   __local_f2__p2
   LDA   #$00
   ROL
   STA   __local_f2__pc
   LDA   g0+1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f2__1
   STA   __local_f2__0
   LDA   __zpabi_f2__p3_0
   CMP   g0
   LDA   __zpabi_f2__p3_1
   SBC   g0+1
   LDA   __zpabi_f2__p3_2
   SBC   __local_f2__1
   LDA   __zpabi_f2__p3_3
   SBC   __local_f2__0
   LDA   #$00
   ROL
   STA   __local_f2__3
   LDA   __local_f2__pc
   BEQ   .cond_else@2
   LDA   g1
   STA   __local_f2__2
   BPL   .vthread@0_sign
   BMI   .vthread@0
.cond_else@2:
   LDA   #$09
   STA   __local_f2__2
   LDA   g1
.vthread@0:
   BMI   .sx_neg@5
.vthread@0_sign:
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_f2__0
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f2__p1_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f2__p1_1
   STA   HARGS+5
   LDA   __zpabi_f2__p1_2
   STA   HARGS+6
   LDA   __zpabi_f2__p1_3
   STA   HARGS+7
   LDA   g1
   STA   HARGS
   LDA   __local_f2__0
   STA   HARGS+1
   JSR   udivmod32
   LDA   HARGS+12
   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   __local_f2__p2
   CLC
   ADC   __local_f2__2
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   LDA   __local_f2__3
   CMP   g0
   LDA   #$00
   SBC   g0+1
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   BEQ   .cmp_end@10
   SEC
   RTS
.cmp_end@10:
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__6
   INC   __local_f0__ps
   BNE   .pull@11
   INC   __local_f0__6
.pull@11:
   LDA   g1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   TAY
   LDA   g1
   CLC
   ADC   __local_f0__p0_0
   STA   __local_f0__5
   TYA
   ADC   __local_f0__p0_1
   STA   __local_f0__it_0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f0__it_1
   STA   __local_f0__l0_3
   LDA   __local_f0__5
   STA   __local_f0__l1_3
   LDY   #$00
   BEQ   .loop@2_start
.f0@rot@1:
   LDA   __local_f0__l1_3
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l1_3
   BCC   .carry_inc@2
   INC   __local_f0__it_0
   BNE   .carry_inc@2
   INC   __local_f0__it_1
   BNE   .carry_inc@2
   INC   __local_f0__l0_3
.carry_inc@2:
   INC   __local_f0__ps
   BNE   .loop@2_start
   INC   __local_f0__6
.loop@2_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__0
   BNE   .f0@rot@1
   LDA   g1
   BEQ   .and_false@8
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@8
   LDA   #$01
   BNE   .and_end@9
.and_false@8:
   TYA
.and_end@9:
   JSR   ssum
   DC.B  $C1, $FF, $00
   STA   __local_f0__2
   STX   __local_f0__1
   LDA   __local_f0__p0_1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_f0__4
   STA   __local_f0__3
   LDA   __local_f0__l1_3
   CMP   __local_f0__p0_0
   LDA   __local_f0__it_0
   SBC   __local_f0__p0_1
   LDA   __local_f0__it_1
   SBC   __local_f0__4
   LDA   __local_f0__l0_3
   SBC   __local_f0__3
   BVC   .cmp_novf@18
   EOR   #$80
.cmp_novf@18:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   JSR   sfwd
   DC.B  $C1, $FF, $00
   STA   __local_f0__l0_3
   STX   __local_f0__0
   LDA   __local_f0__2
   EOR   __local_f0__l0_3
   STA   __local_f0__2
   LDA   __local_f0__1
   EOR   __local_f0__0
   STA   __local_f0__1
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_f0__l0_3
   STA   __local_f0__0
   LDA   #$01
   CLC
   ADC   __local_f0__2
   STA   __local_f0__l1_0
   LDA   #$00
   ADC   __local_f0__1
   STA   __local_f0__l1_1
   LDA   #$00
   ADC   __local_f0__l0_3
   STA   __local_f0__l1_2
   LDA   #$00
   ADC   __local_f0__0
   STA   __local_f0__l1_3
   PHP
   SEI
   LDA   __local_f0__p0_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__p0_1
   STA   HARGS+3
   LDA   #$E8
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+6
   STA   __zpabi_f2__p0_0
   LDA   HARGS+7
   STA   __zpabi_f2__p0_1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@3_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@23
   EOR   #$80
.jcmp_novf@23:
   BPL   .loop@3_break
   LDA   __local_f0__l1_0
   SEC
   SBC   __local_f0__p0_0
   STA   __local_f0__2
   LDA   __local_f0__l1_1
   SBC   __local_f0__p0_1
   STA   __local_f0__1
   LDA   __local_f0__l1_2
   SBC   __local_f0__4
   STA   __local_f0__l0_3
   LDA   __local_f0__l1_3
   SBC   __local_f0__3
   STA   __local_f0__0
   LDA   #$62
   CMP   __local_f0__2
   LDA   #$00
   SBC   __local_f0__1
   LDA   #$00
   SBC   __local_f0__l0_3
   LDA   #$00
   SBC   __local_f0__0
   BVC   .cmp_novf@24
   EOR   #$80
.cmp_novf@24:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__1
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@12
   LDA   #$01
   BNE   .and_end@13
.loop@3_break:
   PLP
   LDA   g0+1
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   __local_f0__l0_3
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   SEC
   SBC   g0
   STA   __local_f0__2
   LDA   __local_f0__l1_1
   SBC   g0+1
   STA   __local_f0__1
   LDA   __local_f0__l1_2
   SBC   __local_f0__l0_3
   STA   __local_f0__l0_3
   LDA   __local_f0__l1_3
   SBC   __local_f0__0
   STA   __local_f0__0
   LDA   __local_f0__5
   SEC
   SBC   __local_f0__2
   STA   HARGS+8
   LDA   #$00
   SBC   __local_f0__1
   STA   HARGS+9
   LDA   #$00
   SBC   __local_f0__l0_3
   STA   HARGS+10
   LDA   #$00
   SBC   __local_f0__0
   STA   HARGS+11
   LDA   __local_f0__6
   PHA
   LDA   __local_f0__ps
   PHA
   RTS
.and_false@12:
   LDA   #$00
.and_end@13:
   STA   __zpabi_f2__p3_0
   LDA   #$01
   STA   __zpabi_f2__p1_0
   LDA   #$00
   STA   __zpabi_f2__p1_1
   STA   __zpabi_f2__p1_2
   STA   __zpabi_f2__p1_3
   STA   __zpabi_f2__p3_1
   STA   __zpabi_f2__p3_2
   STA   __zpabi_f2__p3_3
   LDA   __local_f0__1
   LSR
   LDX   __local_f0__p0_1
   LDA   __local_f0__p0_0
   JSR   f2
   LDA   __local_f0__it_0
   ADC   #$00
   STA   __local_f0__2
   LDA   #$00
   ADC   __local_f0__it_1
   STA   __local_f0__1
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_f0__l0_3
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   CLC
   ADC   __local_f0__2
   STA   __local_f0__l1_0
   LDA   __local_f0__l1_1
   ADC   __local_f0__1
   STA   __local_f0__l1_1
   LDA   __local_f0__l1_2
   ADC   __local_f0__l0_3
   STA   __local_f0__l1_2
   LDA   __local_f0__l1_3
   ADC   __local_f0__0
   STA   __local_f0__l1_3
   INC   __local_f0__it_0
   BNE   .lb_skip@0
   INC   __local_f0__it_1
.lb_skip@0:
   JMP   .loop@3_start

main:
   SUBROUTINE

   LDX   #$00
   LDY   #$DD
   LDA   #$6B
   JSR   f0
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   g0+1
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_main__5
   STA   __local_main__4
   LDA   g1
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   __local_main__1
   LDA   __local_main__4
   EOR   __local_main__0
   STA   __local_main__0
   LDA   HARGS+8
   EOR   __local_main__3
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
   TAY
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   TYA
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   LDA   #$09
   STA   g0
   LDA   #$25
   STA   g1
   RTS
