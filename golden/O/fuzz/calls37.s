SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g2	EQU	$2A
__zpabi_f0__0_0	EQU	$80
__zpabi_f0__0_1	EQU	$81
__zpabi_f0__p0_0	EQU	$82
__zpabi_f0__p0_1	EQU	$83
__zpabi_f0__p0_2	EQU	$84
__zpabi_f0__p0_3	EQU	$85
__zpabi_f0__p1_0	EQU	$86
__zpabi_f0__p1_1	EQU	$87
__zpabi_f0__py	EQU	$88
__zpabi_f1__p2	EQU	$89
__zpabi_f1__py	EQU	$8A
__zpabi_f2__p1_0	EQU	$8B
__zpabi_f2__p1_1	EQU	$8C
__zpabi_f2__p1_2	EQU	$8D
__zpabi_f2__p1_3	EQU	$8E
__zpabi_f2__py	EQU	$8F
__local_main__0	EQU	$90
__local_main__1	EQU	$91
__local_main__2	EQU	$92
__local_main__3	EQU	$93
__local_main__4	EQU	$94
__local_main__5	EQU	$95
__local_main__6	EQU	$96
__local_main__7	EQU	$97
__local_main__8	EQU	$98
__local_main__9	EQU	$99
__local_main__10	EQU	$9A
__local_main__11	EQU	$9B
__local_main__m	EQU	$9C
__local_f0__it_1	EQU	$A3
__local_f0__0	EQU	$A4
__local_f0__it_0	EQU	$A5
__local_f0__l1	EQU	$A6
__local_f0__l2_0	EQU	$A7
__local_f0__1	EQU	$A8
__local_f0__2	EQU	$A9
__local_f0__3	EQU	$AA
__local_f0__4	EQU	$AB
__local_f0__5	EQU	$AC
__local_f0__p2_1	EQU	$AD
__local_f0__p2_0	EQU	$AE
__local_f1__l1	EQU	$B5
__local_f1__p1	EQU	$B6
__local_f1__0	EQU	$B7
__local_f1__1	EQU	$B8
__local_f1__2	EQU	$B9
__local_f1__3	EQU	$BA
__local_f2__0	EQU	$BC
__local_f2__l0_3	EQU	$BD
__local_f2__l0_2	EQU	$BE
__local_f2__l0_0	EQU	$BF
__local_f2__1	EQU	$C0
__local_f2__2	EQU	$C1
__local_f2__3	EQU	$C2
__local_f2__ps	EQU	$C3
__local_f2__4	EQU	$C4
__local_f2__p0_1	EQU	$C5
__local_f2__p0_0	EQU	$C6
__local_sfwd__k	EQU	$C7
__local_ssum__t_1	EQU	$C8
__local_ssum__t_0	EQU	$C9
__local_ssum__0	EQU	$CA
__local_ssum__1	EQU	$CB
__local_ssum__2	EQU	$CC
__local_ssum__s	EQU	$CD
__local_ssum__3	EQU	$CE

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__py locals=__local_f0__r_2,__local_f0__r_1,__local_f0__it_1,__local_f0__0,__local_f0__it_0,__local_f0__l1,__local_f0__l2_0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__p2_1,__local_f0__p2_0,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11 indirect=false in_cycle=false param_regs=,,,,,,,,A,X,
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1,__zpabi_f1__p2,__zpabi_f1__py locals=__local_f1__l1,__local_f1__p1,__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4 indirect=false in_cycle=false param_regs=A,X,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__py,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__0,__local_f2__l0_3,__local_f2__l0_2,__local_f2__l0_0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__ps,__local_f2__4,__local_f2__p0_1,__local_f2__p0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,S,S carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__m,__local_main__13,__local_main__14,__local_main__15,__local_main__16 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f1
; call f0 -> f2
; call f1 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call sfwd -> ssum
; share member=f2:__zpabi_f2__py holder=f0 live=f0:f2 forward=f0>f2 writer=f0
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f2@str0 section=.text local=true zero=false merge=true
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$BF,$00,$00,$00 weight=19
; zp g2 size=1 at=auto def=true init=$A1 weight=4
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
   BNE   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

f2:
   SUBROUTINE

   STA   __local_f2__p0_0
   STX   __local_f2__p0_1
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__4
   INC   __local_f2__ps
   BNE   .pull@1
   INC   __local_f2__4
.pull@1:
   LDA   g2
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f2__l0_2
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f2__l0_3
   STA   __local_f2__0
   LDA   g2
   CLC
   SBC   g0
   LDA   __local_f2__l0_2
   SBC   g0+1
   LDA   __local_f2__l0_3
   SBC   g0+2
   LDA   __local_f2__0
   SBC   g0+3
   LDA   #$00
   ROL
   STA   __local_f2__3
   LDA   #$00
   BPL   .sx_done@7
   LDA   #$FF
.sx_done@7:
   STA   __local_f2__2
   STA   __local_f2__1
   LDA   g2
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f2__0
   LDA   __zpabi_f2__py
   CLC
   ADC   g2
   STA   __local_f2__l0_0
   LDA   #$00
   ADC   __local_f2__0
   STA   __local_f2__l0_2
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_f2__l0_3
   STA   __local_f2__0
   LDA   __local_f2__3
   CLC
   ADC   __local_f2__l0_0
   STA   __local_f2__l0_0
   LDA   #$00
   ADC   __local_f2__l0_2
   TAX
   LDA   __local_f2__2
   ADC   __local_f2__l0_3
   STA   __local_f2__l0_2
   LDA   __local_f2__1
   ADC   __local_f2__0
   STA   __local_f2__l0_3
   LDY   #$00
   BEQ   .loop@1_start
.f2@rot@1:
   LDA   __local_f2__l0_0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l0_0
   BCC   .carry_inc@2
   INX
   BNE   .carry_inc@2
   INC   __local_f2__l0_2
   BNE   .carry_inc@2
   INC   __local_f2__l0_3
.carry_inc@2:
   INC   __local_f2__ps
   BNE   .loop@1_start
   INC   __local_f2__4
.loop@1_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__0
   BNE   .f2@rot@1
   LDA   g1
   CMP   #$07
   LDA   g1+1
   SBC   #$00
   LDA   g1+2
   SBC   #$00
   LDA   g1+3
   SBC   #$00
   TYA
   ROL
   JSR   ssum
   DC.B  $41, $00
   LDA   __local_f2__p0_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f2__l0_3
   STA   __local_f2__0
   LDA   g0
   CLC
   SBC   __local_f2__p0_0
   LDA   g0+1
   SBC   __local_f2__p0_1
   LDA   g0+2
   SBC   __local_f2__l0_3
   LDA   g0+3
   SBC   __local_f2__0
   LDA   #$00
   ROL
   JSR   sfwd
   DC.B  $C1, $FF, $00
   LDA   __local_f2__p0_0
   ORA   __local_f2__p0_1
   BNE   .or_true@0
   LDA   __zpabi_f2__p1_0
   ORA   __zpabi_f2__p1_1
   ORA   __zpabi_f2__p1_2
   ORA   __zpabi_f2__p1_3
   BNE   .or_true@0
   LDA   #$00
   STA   __local_f2__l0_0
   BEQ   .or_end@1
.or_true@0:
   LDA   #$01
   STA   __local_f2__l0_0
   LDA   #$00
.or_end@1:
   ORA   #$00
   BPL   .sx_done@15
   LDA   #$FF
.sx_done@15:
   STA   __local_f2__l0_3
   STA   __local_f2__0
   LDA   g1
   CLC
   ADC   __local_f2__l0_0
   STA   __local_f2__l0_0
   LDA   g1+1
   ADC   #$00
   STA   __local_f2__l0_2
   LDA   g1+2
   ADC   __local_f2__l0_3
   STA   __local_f2__l0_3
   LDA   g1+3
   ADC   __local_f2__0
   ORA   __local_f2__l0_3
   ORA   __local_f2__l0_2
   ORA   __local_f2__l0_0
   BEQ   .cmp_end@16
   LDA   #$01
.cmp_end@16:
   STA   __local_f2__0
   LDA   __local_f2__4
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   __local_f2__0
   CMP   #$01
   RTS

f1:
   SUBROUTINE

   STX   __local_f1__p1
   LDA   g1
   STA   __local_f1__3
   LDA   #$00
   SEC
   SBC   __local_f1__p1
   STA   __local_f1__l1
   LDA   __zpabi_f1__p2
   EOR   __local_f1__l1
   STA   __local_f1__2
   TXA
   BEQ   .lnot_true@17
   LDA   #$00
   BEQ   .lnot_end@18
.lnot_true@17:
   LDA   #$01
.lnot_end@18:
   JSR   ssum
   DC.B  $41, $00
   LDA   #$00
   CMP   __local_f1__p1
   BEQ   .cmp_end@20
   LDA   #$01
.cmp_end@20:
   JSR   sfwd
   DC.B  $41, $00
   LDA   g1+3
   CMP   g0+3
   BNE   .thread@0
   LDA   g1+2
   CMP   g0+2
   BNE   .thread@0
   LDA   g1+1
   CMP   g0+1
   BNE   .thread@0
   LDA   g1
   CMP   g0
   BEQ   .cmp_true@21
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   STA   __local_f1__1
   LDA   __local_f1__2
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_f1__0
   STA   __local_f1__p1
   STA   __local_f1__l1
   LDA   __local_f1__3
   SEC
   SBC   __local_f1__2
   STA   __zpabi_f2__p1_0
   LDA   #$00
   SBC   __local_f1__0
   STA   __zpabi_f2__p1_1
   LDA   #$00
   SBC   __local_f1__p1
   STA   __zpabi_f2__p1_2
   LDA   #$00
   SBC   __local_f1__l1
   STA   __zpabi_f2__p1_3
   SEC
   LDA   #$00
   SBC   g1
   STA   __zpabi_f2__py
   LDX   #$00
   LDA   __local_f1__1
   JSR   f2@str0
   BCC   .if_else@3
   LDA   __local_f1__3
   CLC
   ADC   #$03
   JMP   .if_end@2
.if_else@3:
   LDA   __local_f1__3
   EOR   #$05
.if_end@2:
   STA   __local_f1__l1
   LDA   #$07
   EOR   __local_f1__l1
   STA   __local_f1__2
   LDX   #$03
.f1@reroll@0:
   LDA   g0,X
   STA   HARGS,X
   DEX
   BPL   .f1@reroll@0
   LDA   #$65
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   __local_f1__2
   CLC
   SBC   HARGS+8
   LDA   #$00
   SBC   HARGS+9
   LDA   #$00
   SBC   HARGS+10
   LDA   #$00
   SBC   HARGS+11
   LDA   #$00
   ROL
   LDX   #$00
   RTS

f2@str0:
   SUBROUTINE

   JSR   f2
   DC.B  $48, $45, $4C, $4C, $4F, $00
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p2_0
   STX   __local_f0__p2_1
   LDA   g2
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __zpabi_f2__p1_1
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   HARGS+2
   STA   HARGS+3
   LDA   g0
   ORA   #$01
   STA   HARGS+4
   LDX   #$02
.f0@reroll@0:
   LDA   g0+1,X
   STA   HARGS+5,X
   DEX
   BPL   .f0@reroll@0
   LDA   g2
   STA   HARGS
   LDA   __zpabi_f2__p1_1
   STA   HARGS+1
   JSR   udivmod32
   LDA   g0+3
   CMP   __zpabi_f0__p0_3
   BNE   .cmp_true@30
   LDA   g0+2
   CMP   __zpabi_f0__p0_2
   BNE   .cmp_true@30
   LDA   g0+1
   CMP   __zpabi_f0__p0_1
   BNE   .cmp_true@30
   LDA   g0
   CMP   __zpabi_f0__p0_0
   BNE   .cmp_true@30
   LDA   #$00
   BEQ   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   STA   __local_f0__it_1
   LDA   #$00
   BPL   .sx_done@34
   LDA   #$FF
.sx_done@34:
   STA   __zpabi_f2__p1_0
   STA   __zpabi_f2__p1_1
   LDA   HARGS+12
   AND   __local_f0__it_1
   STA   __local_f0__2
   LDA   HARGS+14
   AND   __zpabi_f2__p1_0
   STA   __local_f0__l2_0
   LDA   HARGS+15
   AND   __zpabi_f2__p1_1
   STA   __local_f0__it_0
   SEC
   LDA   #$00
   SBC   __local_f0__p2_0
   ASL
   STA   __local_f0__l1
   LDA   g1
   CMP   #$E8
   LDA   #$00
   SBC   #$03
   LDA   #$00
   ROL
   STA   __local_f0__5
   LDA   __zpabi_f0__p1_0
   ORA   __zpabi_f0__p1_1
   BEQ   .lnot_true@35
   LDA   #$00
   BEQ   .lnot_end@36
.lnot_true@35:
   LDA   #$01
.lnot_end@36:
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__0
   LDA   #$00
   ADC   #$00
   STA   __local_f0__it_1
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __zpabi_f2__p1_0
   STA   __zpabi_f2__p1_1
   LDA   __local_f0__2
   CLC
   ADC   __local_f0__0
   STA   __local_f0__4
   LDA   #$00
   ADC   __local_f0__it_1
   STA   __local_f0__3
   LDA   __local_f0__l2_0
   ADC   __zpabi_f2__p1_0
   STA   __local_f0__2
   LDA   __local_f0__it_0
   ADC   __zpabi_f2__p1_1
   STA   __local_f0__1
   LDA   __zpabi_f0__p1_0
   STA   __local_f0__l2_0
   LDA   __zpabi_f0__p1_1
   STA   __local_f0__it_0
   LDA   #$00
   STA   __local_f0__0
   LDY   #$00
   STY   __local_f0__it_1
.loop@2_start:
   LDA   __local_f0__0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@39
   EOR   #$80
.jcmp_novf@39:
   BPL   .loop@2_break
   LDA   g0
   STA   HARGS+1
   LDA   __local_f0__l2_0
   STA   HARGS
   JSR   mul8
   LDX   HARGS+2
   LDA   #$00
   AND   __local_f0__p2_0
   STA   __zpabi_f1__py
   LDA   __local_f0__l1
   STA   __zpabi_f1__p2
   LDA   #$07
   JSR   f1
   CLC
   ADC   __local_f0__0
   STA   __zpabi_f2__p1_0
   TXA
   ADC   __local_f0__it_1
   STA   __zpabi_f2__p1_1
   LDA   __local_f0__l2_0
   CLC
   ADC   __zpabi_f2__p1_0
   STA   __local_f0__l2_0
   LDA   __local_f0__it_0
   ADC   __zpabi_f2__p1_1
   STA   __local_f0__it_0
   INC   __local_f0__0
   BNE   .loop@2_start
   INC   __local_f0__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   g0
   CLC
   ADC   __local_f0__l2_0
   STA   g0
   LDA   g0+1
   ADC   __local_f0__it_0
   STA   g0+1
   BCC   .carry_inc@3
   INC   g0+2
   BNE   .carry_inc@3
   INC   g0+3
.carry_inc@3:
   LDA   __zpabi_f0__p1_0
   STA   __zpabi_f2__py
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__0
.loop@3_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__0
   SBC   #$00
   BVC   .jcmp_novf@40
   EOR   #$80
.jcmp_novf@40:
   BPL   .loop@3_break
   LDA   __local_f0__p2_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__p2_1
   STA   HARGS+3
   LDA   __local_f0__l1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod16
   LDX   HARGS+7
   LDA   #$E8
   CLC
   ADC   __zpabi_f0__p1_0
   STA   __zpabi_f2__p1_0
   LDA   #$03
   ADC   __zpabi_f0__p1_1
   STA   __zpabi_f2__p1_1
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __zpabi_f2__p1_2
   STA   __zpabi_f2__p1_3
   LDA   HARGS+6
   JSR   f2@str0
   LDA   __local_f0__it_0
   ADC   __local_f0__l1
   STA   __local_f0__l1
   INC   __local_f0__it_0
   BNE   .loop@3_start
   INC   __local_f0__0
   JMP   .loop@3_start
.loop@3_break:
   LDA   #$00
   BPL   .sx_done@44
   LDA   #$FF
.sx_done@44:
   STA   __zpabi_f2__p1_0
   STA   __zpabi_f2__p1_1
   LDA   __local_f0__1
   CMP   __zpabi_f2__p1_1
   BNE   .cmp_true@45
   LDA   __local_f0__2
   CMP   __zpabi_f2__p1_0
   BNE   .cmp_true@45
   LDA   __local_f0__3
   BNE   .cmp_true@45
   LDA   __local_f0__4
   CMP   __local_f0__5
   BNE   .cmp_true@45
   LDA   #$00
   BEQ   .cmp_end@46
.cmp_true@45:
   LDA   #$01
.cmp_end@46:
   CMP   #$03
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@48
   EOR   #$80
.cmp_novf@48:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDX   __zpabi_f0__p0_0
   STX   __zpabi_f2__p1_0
   LDX   __zpabi_f0__p0_1
   STX   __zpabi_f2__p1_1
   LDY   #$00
   STA   (__zpabi_f0__0_0),Y
   LDA   __zpabi_f2__p1_0
   INY
   STA   (__zpabi_f0__0_0),Y
   LDA   __zpabi_f2__p1_1
   INY
   STA   (__zpabi_f0__0_0),Y
   RTS

main:
   SUBROUTINE

   LDA   #<__local_main__m
   STA   __zpabi_f0__0_0
   LDA   #>__local_main__m
   STA   __zpabi_f0__0_1
   LDA   #$05
   STA   __zpabi_f0__p0_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p1_1
   LDA   #$00
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDA   #$2C
   STA   __zpabi_f0__p1_0
   LDA   #$7F
   STA   __zpabi_f0__py
   LDX   #$01
   LDA   #$05
   JSR   f0
   LDA   __local_main__m
   STA   __local_main__4
   LDA   __local_main__m+1
   STA   __local_main__3
   LDA   __local_main__m+2
   STA   __local_main__2
   BMI   .sx_neg@49
   LDA   #$00
   BEQ   .sx_done@50
.sx_neg@49:
   LDA   #$FF
.sx_done@50:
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
   EOR   g1
   STA   __local_main__7
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__6
   LDA   g0+2
   EOR   g1+2
   STA   __local_main__5
   LDA   g0+3
   EOR   g1+3
   STA   __local_main__4
   LDA   g2
   BMI   .sx_neg@51
   LDA   #$00
   BEQ   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__7
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__6
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   __local_main__1
   LDA   __local_main__4
   EOR   __local_main__0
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
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
   RTS

g1:
   DC.L  $00000083

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$BF
   STA   g0
   LDA   #$A1
   STA   g2
   RTS
