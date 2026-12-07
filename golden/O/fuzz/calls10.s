SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
__local_main__m_0	EQU	$80
__local_main__0	EQU	$81
__local_main__1	EQU	$82
__local_main__2	EQU	$83
__local_main__7	EQU	$88
__local_main__8	EQU	$89
__local_main__9	EQU	$8A
__local_main__m_1	EQU	$8B
__local_f0__r_1	EQU	$8E
__local_f0__r_0	EQU	$8F
__local_f0__0	EQU	$90
__local_f0__1	EQU	$91
__local_f0__it_1	EQU	$92
__local_f0__it_0	EQU	$93
__local_f0__l0_3	EQU	$94
__local_f0__l0_2	EQU	$95
__local_f0__l0_1	EQU	$96
__local_f0__l0_0	EQU	$97
__local_f0__2	EQU	$98
__local_f0__p0	EQU	$99
__local_f0__box1	EQU	$9A
__local_f1__0	EQU	$9F
__local_f1__1	EQU	$A0
__local_f1__l0_3	EQU	$A1
__local_f1__l0_2	EQU	$A2
__local_f1__l0_1	EQU	$A3
__local_f1__l0_0	EQU	$A4
__local_f1__q	EQU	$A5
__local_f1__ps_1	EQU	$A6
__local_f1__2	EQU	$A7
__local_f1__3	EQU	$A8
__local_f1__4	EQU	$A9
__local_f1__5	EQU	$AA
__local_f1__6	EQU	$AB
__local_f1__7	EQU	$AC
__local_f1__8	EQU	$AD
__local_f1__pp	EQU	$AE
__local_f1__9	EQU	$AF
__local_f2__r	EQU	$B0
__local_f2__0	EQU	$B1
__local_sfwd__1	EQU	$B1
__local_sfwd__2	EQU	$B2
__local_sfwd__3	EQU	$B3
__local_sfwd__4	EQU	$B4
__local_f2__4	EQU	$B5
__local_sfwd__5	EQU	$B5
__local_f2__5	EQU	$B6
__local_sfwd__6	EQU	$B6
__local_f2__6	EQU	$B7
__local_sfwd__k	EQU	$B7
__local_ssum__t_1	EQU	$B8
__local_ssum__t_0	EQU	$B9
__local_ssum__0	EQU	$BA
__local_ssum__1	EQU	$BB
__local_ssum__2	EQU	$BC
__local_ssum__s_0	EQU	$BD
__local_f2__13	EQU	$BE
__local_ssum__s_1	EQU	$BE
__local_f2__21	EQU	$C6
__local_f2__22	EQU	$C7

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0 locals=__local_f0__r_1,__local_f0__r_0,__local_f0__0,__local_f0__1,__local_f0__it_1,__local_f0__it_0,__local_f0__l0_3,__local_f0__l0_2,__local_f0__l0_1,__local_f0__l0_0,__local_f0__2,__local_f0__p0,__local_f0__box1,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7 indirect=false in_cycle=false param_regs=S,S,A
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1,__zpabi_f1__pp_0,__zpabi_f1__pp_1 locals=__local_f1__0,__local_f1__1,__local_f1__l0_3,__local_f1__l0_2,__local_f1__l0_1,__local_f1__l0_0,__local_f1__q,__local_f1__ps_1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__pp,__local_f1__9 indirect=false in_cycle=false param_regs=S,S,A,X carry=true
; def f2 params= locals=__local_f2__r,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__14,__local_f2__15,__local_f2__16,__local_f2__17,__local_f2__18,__local_f2__19,__local_f2__20,__local_f2__21,__local_f2__22,__local_f2__23 indirect=false in_cycle=false
; def main params= locals=__local_main__m_0,__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__m_1,__local_main__10,__local_main__11 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__0,__local_sfwd__1,__local_sfwd__2,__local_sfwd__3,__local_sfwd__4,__local_sfwd__5,__local_sfwd__6,__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f1
; call f0 -> f2
; call f1 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item sfwd@run1 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f1@run0 section=.text local=true zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$34 weight=5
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
   STA   __local_sfwd__6
   LDA   g0+1
   ADC   #$00
   STA   __local_sfwd__5
   LDA   g0+2
   ADC   #$00
   STA   __local_sfwd__4
   LDA   g0+3
   ADC   #$00
   STA   __local_sfwd__3
   LDA   g0+4
   ADC   #$00
   STA   __local_sfwd__2
   LDA   g0+5
   ADC   #$00
   STA   __local_sfwd__1
   LDA   g0+6
   ADC   #$00
   AND   #$01
   EOR   #$01
   LDX   __local_sfwd__6
   STX   g0
   LDX   __local_sfwd__5
   STX   g0+1
   LDX   __local_sfwd__4
   STX   g0+2
   LDX   __local_sfwd__3
   STX   g0+3
   LDX   __local_sfwd__2
   STX   g0+4
   LDX   __local_sfwd__1
   JSR   sfwd@run1
   LDA   __local_sfwd__k
   JMP   ssum

sfwd@run1:
   SUBROUTINE

   STX   g0+5
   SEC
   SBC   #$01
   STA   g0+6
   RTS

f2:
   SUBROUTINE

   LDA   g1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__4
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   CMP   g0+6
   BNE   .thread@0
   CMP   g0+5
   BNE   .thread@0
   CMP   g0+4
   BNE   .thread@0
   CMP   g0+3
   BNE   .thread@0
   CMP   g0+2
   BNE   .thread@0
   LDA   __local_f2__4
   CMP   g0+1
   BNE   .thread@0
   LDA   g1
   CMP   g0
   BEQ   .cmp_true@4
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   __local_f2__22
   LDA   #$00
   BPL   .sx_done@8
   LDA   #$FF
.sx_done@8:
   STA   __local_f2__21
   LDA   g0+6
   AND   #$1F
   STA   __local_f2__13
   LDA   g0+6
   AND   #$1F
   STA   __local_f2__r
   LDA   g0
   CLC
   SBC   g0
   LDA   g0+1
   SBC   g0+1
   LDA   g0+2
   SBC   g0+2
   LDA   g0+3
   SBC   g0+3
   LDA   g0+4
   SBC   g0+4
   LDA   g0+5
   SBC   g0+5
   LDA   __local_f2__r
   SBC   __local_f2__13
   LDA   #$00
   ROL
   STA   __local_f2__4
   LDA   #$00
   SEC
   SBC   g0
   STA   __local_f2__5
   LDA   __local_f2__4
   SEC
   SBC   __local_f2__5
   STA   __local_f2__6
   LDA   __local_f2__22
   ORA   #$01
   STA   HARGS+4
   LDA   __local_f2__21
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$02
   STA   HARGS
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+15
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   CMP   g0+6
   BNE   .thread@1
   CMP   g0+5
   BNE   .thread@1
   CMP   g0+4
   BNE   .thread@1
   LDA   HARGS+15
   CMP   g0+3
   BNE   .thread@1
   LDA   HARGS+14
   CMP   g0+2
   BNE   .thread@1
   LDA   HARGS+13
   CMP   g0+1
   BNE   .thread@1
   LDA   HARGS+12
   CMP   g0
   BEQ   .cmp_true@13
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@14
.cmp_true@13:
   LDA   #$01
.cmp_end@14:
   AND   __local_f2__22
   STA   __local_f2__0
   LDA   __local_f2__22
   AND   __local_f2__6
   AND   __local_f2__0
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__pp
   STX   __local_f1__9
   JSR   inline_str_arg
   STA   __local_f1__q
   STX   __local_f1__ps_1
   LDA   g0
   SEC
   SBC   #$03
   LDA   g0+1
   SBC   #$00
   JSR   f1@run0
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f1__l0_0
   LDA   #$00
   BPL   .sx_done@18
   LDA   #$FF
.sx_done@18:
   STA   __local_f1__l0_2
   STA   __local_f1__l0_3
   LDA   #$00
   CMP   g0+6
   BNE   .cmp_true@19
   CMP   g0+5
   BNE   .cmp_true@19
   CMP   g0+4
   BNE   .cmp_true@19
   LDA   __local_f1__l0_3
   CMP   g0+3
   BNE   .cmp_true@19
   CMP   g0+2
   BNE   .cmp_true@19
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@19
   LDA   __local_f1__l0_0
   CMP   g0
   BNE   .cmp_true@19
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   __local_f1__1
   LDA   __local_f1__l0_0
   SEC
   SBC   __local_f1__l0_0
   LDA   #$00
   SBC   #$00
   LDA   __local_f1__l0_2
   SBC   __local_f1__l0_2
   LDA   __local_f1__l0_3
   SBC   __local_f1__l0_3
   LDA   #$00
   ROL
   STA   __local_f1__0
   LDA   #$00
   BNE   .cmp_true@22
   LDA   __local_f1__1
   CMP   __local_f1__0
   BNE   .cmp_true@22
   LDA   #$00
   BEQ   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   STA   __local_f1__8
   LDA   #$00
   BPL   .sx_done@26
   LDA   #$FF
.sx_done@26:
   STA   __local_f1__7
   STA   __local_f1__6
   STA   __local_f1__5
   STA   __local_f1__4
   STA   __local_f1__3
   LDA   g0
   SEC
   SBC   #$E8
   LDA   g0+1
   SBC   #$03
   JSR   f1@run0
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   LDA   #$00
   ROL
   STA   __local_f1__2
   LDY   #$00
   LDA   (__local_f1__pp),Y
   STA   __local_f1__l0_1
   INY
   LDA   (__local_f1__pp),Y
   STA   __local_f1__1
   LDA   #$64
   CMP   __local_f1__l0_0
   BEQ   .cmp_true@28
   LDA   #$00
   BEQ   .cmp_end@29
.cmp_true@28:
   LDA   #$01
.cmp_end@29:
   CLC
   ADC   __local_f1__l0_1
   BCC   .carry_inc@1
   INC   __local_f1__1
.carry_inc@1:
   LDY   #$00
   STA   (__local_f1__pp),Y
   LDA   __local_f1__1
   INY
   STA   (__local_f1__pp),Y
   LDA   #$00
   STA   __local_f1__l0_1
   BEQ   .loop@1_start
.f1@rot@1:
   LDA   __local_f1__l0_0
   CLC
   ADC   __local_f1__0
   STA   __local_f1__l0_0
   BCC   .carry_inc@2
   INC   __local_f1__l0_1
   BNE   .carry_inc@2
   INC   __local_f1__l0_2
   BNE   .carry_inc@2
   INC   __local_f1__l0_3
.carry_inc@2:
   INC   __local_f1__q
   BNE   .loop@1_start
   INC   __local_f1__ps_1
.loop@1_start:
   LDY   #$00
   LDA   (__local_f1__q),Y
   STA   __local_f1__0
   BNE   .f1@rot@1
   LDA   #$00
   BPL   .sx_done@31
   LDA   #$FF
.sx_done@31:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __local_f1__8
   CLC
   SBC   __local_f1__l0_0
   LDA   #$00
   SBC   __local_f1__l0_1
   LDA   __local_f1__1
   SBC   __local_f1__l0_2
   LDA   __local_f1__0
   SBC   __local_f1__l0_3
   LDA   #$00
   ROL
   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   __local_f1__8
   BEQ   .and_false@0
   LDA   __local_f1__2
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   JSR   sfwd
   DC.B  $48, $45, $4C, $4C, $4F, $00
   JSR   f2
   LDY   #$00
   LDA   (__local_f1__pp),Y
   BEQ   .lb_skip@0
   JMP   .or_true@2
.lb_skip@0:
   LDA   g1
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_f1__l0_0
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   __local_f1__l0_1
   STA   __local_f1__l0_2
   STA   __local_f1__l0_3
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __local_f1__8
   SEC
   SBC   g1
   STA   __local_f1__q
   LDA   #$00
   SBC   __local_f1__l0_0
   STA   __local_f1__l0_0
   LDA   __local_f1__7
   SBC   __local_f1__l0_1
   STA   __local_f1__l0_1
   LDA   __local_f1__6
   SBC   __local_f1__l0_2
   STA   __local_f1__l0_2
   LDA   __local_f1__5
   SBC   __local_f1__l0_3
   STA   __local_f1__l0_3
   LDA   __local_f1__4
   SBC   __local_f1__1
   STA   __local_f1__1
   LDA   __local_f1__3
   SBC   __local_f1__0
   AND   #$01
   EOR   #$01
   STA   __local_f1__0
   DEC   __local_f1__0
   LDA   __local_f1__q
   ORA   __local_f1__l0_0
   ORA   __local_f1__l0_1
   ORA   __local_f1__l0_2
   ORA   __local_f1__l0_3
   ORA   __local_f1__1
   ORA   __local_f1__0
   BNE   .or_true@2
   LDA   #$00
   STA   __local_f1__0
   BEQ   .or_end@3
.or_true@2:
   LDA   #$01
   STA   __local_f1__0
.or_end@3:
   JSR   inline_str_ret
   LDA   __local_f1__0
   CMP   #$01
   RTS

f1@run0:
   SUBROUTINE

   LDA   g0+2
   SBC   #$00
   LDA   g0+3
   SBC   #$00
   LDA   g0+4
   SBC   #$00
   LDA   g0+5
   SBC   #$00
   LDA   g0+6
   SBC   #$00
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0
   LDA   g0
   STA   __local_f0__it_1
   LDA   g0+1
   STA   __local_f0__1
   LDA   g0+2
   STA   __local_f0__0
   LDA   g0+3
   STA   __local_f0__r_0
   JSR   f2
   STA   __local_f0__r_1
   LDA   __local_f0__it_1
   EOR   __local_f0__r_1
   STA   __local_f0__l0_0
   LDA   __local_f0__1
   STA   __local_f0__l0_1
   LDA   __local_f0__0
   STA   __local_f0__l0_2
   LDA   __local_f0__r_0
   STA   __local_f0__l0_3
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_f0__0
   STA   __local_f0__r_0
   STA   __local_f0__r_1
   LDA   g0
   CLC
   ADC   __local_f0__l0_0
   STA   __local_f0__2
   LDA   g0+1
   ADC   __local_f0__l0_1
   STA   __local_f0__it_0
   LDA   g0+2
   ADC   __local_f0__l0_2
   STA   __local_f0__it_1
   LDA   g0+3
   ADC   __local_f0__l0_3
   STA   __local_f0__1
   LDA   g0+4
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   g0+5
   ADC   __local_f0__r_0
   STA   __local_f0__r_0
   LDA   g0+6
   ADC   __local_f0__r_1
   AND   #$01
   EOR   #$01
   LDX   __local_f0__2
   STX   g0
   LDX   __local_f0__it_0
   STX   g0+1
   LDX   __local_f0__it_1
   STX   g0+2
   LDX   __local_f0__1
   STX   g0+3
   LDX   __local_f0__0
   STX   g0+4
   LDX   __local_f0__r_0
   JSR   sfwd@run1
   LDA   __local_f0__l0_0
   STA   __local_f0__box1
   LDA   __local_f0__l0_1
   STA   __local_f0__box1+1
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
   BVC   .jcmp_novf@38
   EOR   #$80
.jcmp_novf@38:
   BPL   .loop@2_break
   LDX   #>__local_f0__box1
   LDA   #<__local_f0__box1
   JSR   f1
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   #$00
   ROL
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__1
   LDA   #$00
   ADC   __local_f0__it_1
   STA   __local_f0__0
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   __local_f0__r_0
   STA   __local_f0__r_1
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__1
   STA   __local_f0__l0_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__0
   STA   __local_f0__l0_1
   LDA   __local_f0__l0_2
   ADC   __local_f0__r_0
   STA   __local_f0__l0_2
   LDA   __local_f0__l0_3
   ADC   __local_f0__r_1
   STA   __local_f0__l0_3
   INC   __local_f0__it_0
   BNE   .loop@2_start
   INC   __local_f0__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   __local_f0__box1
   STA   __local_f0__r_1
   LDA   __local_f0__box1+1
   STA   __local_f0__1
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __local_f0__0
   STA   __local_f0__r_0
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__r_1
   STA   __local_f0__r_1
   LDA   __local_f0__l0_1
   ADC   __local_f0__1
   STA   HARGS+1
   LDA   __local_f0__l0_2
   ADC   __local_f0__0
   STA   HARGS+2
   LDA   __local_f0__l0_3
   ADC   __local_f0__r_0
   STA   HARGS+3
   LDA   g1
   CLC
   ADC   __local_f0__r_1
   STA   g1
   LDA   g0
   AND   #$07
   STA   HARGS+4
   LDA   __local_f0__r_1
   STA   HARGS
   JSR   asl32
   LDA   __local_f0__p0
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_f0__r_1
   SEC
   LDA   #$00
   SBC   __local_f0__p0
   STA   __local_f0__1
   LDA   #$00
   SBC   __local_f0__r_1
   STA   __local_f0__0
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   __local_f0__r_0
   STA   __local_f0__r_1
   LDA   HARGS+5
   SEC
   SBC   __local_f0__1
   LDA   HARGS+6
   SBC   __local_f0__0
   LDA   HARGS+7
   SBC   __local_f0__r_0
   LDA   HARGS+8
   SBC   __local_f0__r_1
   BVC   .cmp_novf@47
   EOR   #$80
.cmp_novf@47:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f0__r_0
   LDA   #$00
   STA   __local_f0__r_1
   JSR   inline_str_ret
   LDX   __local_f0__r_1
   LDA   __local_f0__r_0
   RTS

main:
   SUBROUTINE

   LDA   #$D1
   JSR   f0
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   STA   __local_main__m_0
   STX   __local_main__m_1
   TXA
   BMI   .sx_neg@48
   LDA   #$00
   BEQ   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   STA   __local_main__9
   STA   __local_main__8
   LDA   __local_main__m_0
   CLC
   ADC   __local_main__m_0
   STA   __local_main__7
   BCC   .carry_inc@3
   INC   __local_main__m_1
   BNE   .carry_inc@3
   INC   __local_main__9
   BNE   .carry_inc@3
   INC   __local_main__8
.carry_inc@3:
   LDA   g1
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   __local_main__1
   STA   __local_main__0
   STA   __local_main__m_0
   LDA   g0
   EOR   g1
   STA   __local_main__2
   LDA   g0+1
   EOR   __local_main__1
   STA   __local_main__1
   LDA   g0+2
   EOR   __local_main__0
   STA   __local_main__0
   LDA   g0+3
   EOR   __local_main__m_0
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
   DC.B  $93
   DS.B  6

__zp_init:
   SUBROUTINE

   LDA   #$34
   STA   g1
   RTS
