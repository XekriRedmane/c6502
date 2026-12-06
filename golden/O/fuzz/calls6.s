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
__local_f0__1	EQU	$9B
__local_f0__2	EQU	$9C
__local_f0__3	EQU	$9D
__local_f0__it_1	EQU	$9E
__local_f0__it_0	EQU	$9F
__local_f0__l1_3	EQU	$A0
__local_f0__l1_2	EQU	$A1
__local_f0__l1_1	EQU	$A2
__local_f0__l1_0	EQU	$A3
__local_f0__4	EQU	$A4
__local_f0__p0_1	EQU	$A5
__local_f0__p0_0	EQU	$A6
__local_f2__0	EQU	$A7
__local_f2__1	EQU	$A8
__local_f2__2	EQU	$A9
__local_f2__p2	EQU	$AB
__local_sfwd__k	EQU	$AD
__local_ssum__t_1	EQU	$AE
__local_ssum__t_0	EQU	$AF
__local_ssum__0	EQU	$B0
__local_ssum__1	EQU	$B1
__local_ssum__2	EQU	$B2
__local_ssum__s_0	EQU	$B3
__local_ssum__s_1	EQU	$B4

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_3,__local_f0__l1_2,__local_f0__l1_1,__local_f0__l1_0,__local_f0__4,__local_f0__p0_1,__local_f0__p0_0 indirect=false in_cycle=false param_regs=S,S,A,X,Y
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p3_0,__zpabi_f2__p3_1,__zpabi_f2__p3_2,__zpabi_f2__p3_3 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__p2,__local_f2__4 indirect=false in_cycle=false param_regs=,,,,,,,,A,X,,,, carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f2
; call f0 -> sfwd
; call f0 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call sfwd -> ssum
; share member=f2:__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3 holder=f0 live=f0:f2 forward=f0>f2 writer=f0
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$25 weight=13
; zp g0 size=2 at=auto def=true init=$09,$00 weight=16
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
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

f2:
   SUBROUTINE

   STA   __local_f2__p2
   LDA   g0+1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__1
   STA   __local_f2__0
   LDA   __zpabi_f2__p3_0
   SEC
   SBC   g0
   LDA   __zpabi_f2__p3_1
   SBC   g0+1
   LDA   __zpabi_f2__p3_2
   SBC   __local_f2__1
   LDA   __zpabi_f2__p3_3
   SBC   __local_f2__0
   LDA   #$00
   ROL
   STA   __local_f2__2
   LDA   g1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f2__0
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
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
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   LDA   __local_f2__2
   SEC
   SBC   g0
   LDA   #$00
   SBC   g0+1
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   BEQ   .cmp_end@7
   SEC
   RTS
.cmp_end@7:
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   LDA   g1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f0__0
   LDA   g1
   CLC
   ADC   __local_f0__p0_0
   STA   __local_f0__4
   LDA   __local_f0__0
   ADC   __local_f0__p0_1
   STA   __local_f0__l1_3
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_f0__it_0
   STA   __local_f0__it_1
   LDA   g1
   BEQ   .and_false@4
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
   JSR   ssum
   DC.B  $C1, $FF, $00
   STA   __local_f0__3
   STX   __local_f0__2
   LDA   __local_f0__p0_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__4
   SEC
   SBC   __local_f0__p0_0
   LDA   __local_f0__l1_3
   SBC   __local_f0__p0_1
   LDA   __local_f0__it_0
   SBC   __local_f0__1
   LDA   __local_f0__it_1
   SBC   __local_f0__0
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   JSR   sfwd
   DC.B  $C1, $FF, $00
   STA   __local_f0__1
   STX   __local_f0__0
   LDA   __local_f0__3
   EOR   __local_f0__1
   STA   __local_f0__3
   LDA   __local_f0__2
   EOR   __local_f0__0
   STA   __local_f0__2
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   #$01
   CLC
   ADC   __local_f0__3
   STA   __local_f0__l1_0
   LDA   #$00
   ADC   __local_f0__2
   STA   __local_f0__l1_1
   LDA   #$00
   ADC   __local_f0__1
   STA   __local_f0__l1_2
   LDA   #$00
   ADC   __local_f0__0
   STA   __local_f0__l1_3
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
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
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
   BVC   .jcmp_novf@19
   EOR   #$80
.jcmp_novf@19:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@8
   LDA   #$01
   STA   __local_f0__1
   LDA   #$00
   BEQ   .and_end@9
.and_false@8:
   LDA   #$00
   STA   __local_f0__1
.and_end@9:
   ORA   #$00
   BPL   .sx_done@21
   LDA   #$FF
.sx_done@21:
   STA   __zpabi_f2__p3_2
   STA   __zpabi_f2__p3_3
   LDA   #$01
   STA   __zpabi_f2__p1_0
   LDA   #$00
   STA   __zpabi_f2__p1_1
   STA   __zpabi_f2__p1_2
   STA   __zpabi_f2__p1_3
   STA   __zpabi_f2__p3_1
   LDA   __local_f0__1
   STA   __zpabi_f2__p3_0
   LDX   __local_f0__p0_1
   LDA   __local_f0__p0_0
   JSR   f2
   LDA   #$00
   ROL
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__3
   LDA   #$00
   ADC   __local_f0__it_1
   STA   __local_f0__2
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   CLC
   ADC   __local_f0__3
   STA   __local_f0__l1_0
   LDA   __local_f0__l1_1
   ADC   __local_f0__2
   STA   __local_f0__l1_1
   LDA   __local_f0__l1_2
   ADC   __local_f0__1
   STA   __local_f0__l1_2
   LDA   __local_f0__l1_3
   ADC   __local_f0__0
   STA   __local_f0__l1_3
   INC   __local_f0__it_0
   BEQ   .lb_skip@0
   JMP   .loop@1_start
.lb_skip@0:
   INC   __local_f0__it_1
   JMP   .loop@1_start
.loop@1_break:
   LDA   g0+1
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   SEC
   SBC   g0
   STA   __local_f0__3
   LDA   __local_f0__l1_1
   SBC   g0+1
   STA   __local_f0__2
   LDA   __local_f0__l1_2
   SBC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__l1_3
   SBC   __local_f0__0
   STA   __local_f0__0
   LDA   __local_f0__4
   SEC
   SBC   __local_f0__3
   STA   __local_f0__3
   LDA   #$00
   SBC   __local_f0__2
   STA   __local_f0__2
   LDA   #$00
   SBC   __local_f0__1
   STA   __local_f0__1
   LDA   #$00
   SBC   __local_f0__0
   STA   __local_f0__0
   JSR   inline_str_ret
   LDA   __local_f0__3
   STA   HARGS+8
   LDA   __local_f0__2
   STA   HARGS+9
   LDA   __local_f0__1
   STA   HARGS+10
   LDA   __local_f0__0
   STA   HARGS+11
   RTS

main:
   SUBROUTINE

   LDX   #$00
   LDY   #$DD
   LDA   #$6B
   JSR   f0
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   g0+1
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_main__5
   STA   __local_main__4
   LDA   g1
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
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
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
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
