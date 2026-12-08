SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__zpabi_f0__p0_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_f0__p0_4	EQU	$84
__zpabi_f0__p0_5	EQU	$85
__zpabi_f0__p1_0	EQU	$86
__zpabi_f0__p1_1	EQU	$87
__zpabi_f0__pp_0	EQU	$88
__zpabi_f0__pp_1	EQU	$89
__zpabi_f4__p1_0	EQU	$8A
__zpabi_f4__p1_1	EQU	$8B
__zpabi_f4__p2_0	EQU	$8C
__zpabi_f4__p2_1	EQU	$8D
__zpabi_f5__p0_0	EQU	$8E
__zpabi_f5__p0_1	EQU	$8F
__zpabi_f5__p0_2	EQU	$90
__zpabi_f5__p0_3	EQU	$91
__zpabi_f5__p0_4	EQU	$92
__zpabi_f5__p0_5	EQU	$93
__zpabi_f5__p2_0	EQU	$94
__zpabi_f5__p2_1	EQU	$95
__zpabi_f5__p2_2	EQU	$96
__zpabi_f5__p2_3	EQU	$97
__zpabi_f5__p2_4	EQU	$98
__zpabi_f5__p2_5	EQU	$99
__zpabi_f5__p3_0	EQU	$9A
__zpabi_f5__p3_1	EQU	$9B
__zpabi_f5__p3_2	EQU	$9C
__zpabi_f5__p3_3	EQU	$9D
__zpabi_f5__p3_4	EQU	$9E
__zpabi_f5__p3_5	EQU	$9F
__local_main__2	EQU	$A2
__local_main__3	EQU	$A3
__local_main__7	EQU	$A7
__local_main__mbox	EQU	$A8
__local_f0__0	EQU	$AC
__local_f0__1	EQU	$AD
__local_f0__l0_1	EQU	$AE
__local_f0__l0_0	EQU	$AF
__local_f0__q	EQU	$B0
__local_f0__ps_1	EQU	$B1
__local_f0__2	EQU	$B2
__local_f0__box3	EQU	$B4
__local_f3__0	EQU	$B8
__local_f3__1	EQU	$B9
__local_f3__2	EQU	$BA
__local_f3__3	EQU	$BB
__local_f3__4	EQU	$BC
__local_f3__5	EQU	$BD
__local_f3__it_1	EQU	$BE
__local_f3__it_0	EQU	$BF
__local_f3__l3_5	EQU	$C0
__local_f3__l3_4	EQU	$C1
__local_f3__l3_3	EQU	$C2
__local_f3__l3_2	EQU	$C3
__local_f3__l3_1	EQU	$C4
__local_f3__l3_0	EQU	$C5
__local_f3__6	EQU	$C6
__local_f3__7	EQU	$C7
__local_f3__8	EQU	$C8
__local_f3__9	EQU	$C9
__local_f3__10	EQU	$CA
__local_f3__11	EQU	$CB
__local_f3__12	EQU	$CC
__local_f3__13	EQU	$CD
__local_f3__14	EQU	$CE
__local_f3__15	EQU	$CF
__local_f3__pp	EQU	$D0
__local_f3__16	EQU	$D1
__local_f4__1	EQU	$D3
__local_f4__2	EQU	$D4
__local_f4__p0_1	EQU	$D5
__local_f4__py	EQU	$D6
__local_f4__3	EQU	$D8
__local_f4__it_1	EQU	$D9
__local_f4__it_0	EQU	$DA
__local_f4__l0_1	EQU	$DB
__local_f4__l0_0	EQU	$DC
__local_f4__pc	EQU	$DD
__local_f4__4	EQU	$DE
__local_f4__5	EQU	$DF
__local_f4__6	EQU	$E0
__local_f4__7	EQU	$E1
__local_f4__8	EQU	$E2
__local_f4__9	EQU	$E3
__local_f4__10	EQU	$E4
__local_f4__11	EQU	$E5
__local_f4__12	EQU	$E6
__local_f4__13	EQU	$E7
__local_f5__0	EQU	$E8
__local_f5__1	EQU	$E9
__local_f5__2	EQU	$EA
__local_f5__3	EQU	$EB
__local_f5__4	EQU	$EC

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p0_4,__zpabi_f0__p0_5,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__1,__local_f0__l0_1,__local_f0__l0_0,__local_f0__q,__local_f0__ps_1,__local_f0__2,__local_f0__3,__local_f0__box3,__local_f0__5,__local_f0__6,__local_f0__7 indirect=false in_cycle=false param_regs=,,,,,,,,,,S,S nz=true
; def f3 params=__zpabi_f3__pp_0,__zpabi_f3__pp_1,__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__it_1,__local_f3__it_0,__local_f3__l3_5,__local_f3__l3_4,__local_f3__l3_3,__local_f3__l3_2,__local_f3__l3_1,__local_f3__l3_0,__local_f3__6,__local_f3__7,__local_f3__8,__local_f3__9,__local_f3__10,__local_f3__11,__local_f3__12,__local_f3__13,__local_f3__14,__local_f3__15,__local_f3__pp,__local_f3__16 indirect=false in_cycle=false param_regs=A,X,Y
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__py,__zpabi_f4__pc locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__p0_1,__local_f4__py,__local_f4__p0_0,__local_f4__3,__local_f4__it_1,__local_f4__it_0,__local_f4__l0_1,__local_f4__l0_0,__local_f4__pc,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__8,__local_f4__9,__local_f4__10,__local_f4__11,__local_f4__12,__local_f4__13 indirect=false in_cycle=false param_regs=A,X,,,,,Y,C
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p0_2,__zpabi_f5__p0_3,__zpabi_f5__p0_4,__zpabi_f5__p0_5,__zpabi_f5__p1,__zpabi_f5__p2_0,__zpabi_f5__p2_1,__zpabi_f5__p2_2,__zpabi_f5__p2_3,__zpabi_f5__p2_4,__zpabi_f5__p2_5,__zpabi_f5__p3_0,__zpabi_f5__p3_1,__zpabi_f5__p3_2,__zpabi_f5__p3_3,__zpabi_f5__p3_4,__zpabi_f5__p3_5,__zpabi_f5__ps_0,__zpabi_f5__ps_1 locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5,__local_f5__6 indirect=false in_cycle=false param_regs=,,,,,,A,,,,,,,,,,,,,S,S carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__mbox,__local_main__9,__local_main__10,__local_main__11 indirect=false in_cycle=false
; call f0 -> f3
; call f3 -> f4
; call f3 -> f5
; call f4 -> f5
; call main -> f0
; item f5 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item f4@run0 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f3@run1 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$2F,$00,$00,$00 weight=32
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

f5:
   SUBROUTINE

   LDA   #$E8
   SEC
   SBC   __zpabi_f5__p0_0
   TAY
   LDA   #$03
   SBC   __zpabi_f5__p0_1
   STA   __local_f5__4
   LDA   #$00
   SBC   __zpabi_f5__p0_2
   STA   __local_f5__3
   LDA   #$00
   SBC   __zpabi_f5__p0_3
   STA   __local_f5__2
   LDA   #$00
   SBC   __zpabi_f5__p0_4
   STA   __local_f5__1
   LDA   #$00
   SBC   __zpabi_f5__p0_5
   AND   #$1F
   EOR   #$10
   SEC
   SBC   #$10
   STA   __local_f5__0
   TYA
   ORA   __local_f5__4
   ORA   __local_f5__3
   ORA   __local_f5__2
   ORA   __local_f5__1
   ORA   __local_f5__0
   BEQ   .and_false@2
   LDA   __zpabi_f5__p2_0
   EOR   #$FF
   TAY
   LDA   __zpabi_f5__p2_1
   EOR   #$FF
   STA   __local_f5__4
   LDA   __zpabi_f5__p2_2
   EOR   #$FF
   STA   __local_f5__3
   LDA   __zpabi_f5__p2_3
   EOR   #$FF
   STA   __local_f5__2
   LDA   __zpabi_f5__p2_4
   EOR   #$FF
   STA   __local_f5__1
   LDA   __zpabi_f5__p2_5
   EOR   #$FF
   STA   __local_f5__0
   TYA
   ORA   __local_f5__4
   ORA   __local_f5__3
   ORA   __local_f5__2
   ORA   __local_f5__1
   ORA   __local_f5__0
   BEQ   .and_false@2
   LDA   #$01
   BNE   .and_end@3
.and_false@2:
   LDA   #$00
.and_end@3:
   STA   __local_f5__0
   JSR   inline_str_ret
   LDA   __local_f5__0
   CMP   #$01
   RTS

f4:
   SUBROUTINE

   STA   __zpabi_f5__p0_2
   STX   __local_f4__p0_1
   STY   __local_f4__py
   LDA   #$00
   ROL
   STA   __local_f4__pc
   LDA   g0
   CMP   #$FF
   JSR   f4@run0
   STA   __local_f4__1
   LDA   __zpabi_f4__p1_0
   AND   #$07
   TAY
   LDA   #$64
   STA   __zpabi_f5__p3_0
   TYA
   TAX
   BEQ   .shift_done@1
.shift_loop@0:
   LSR   __zpabi_f5__p3_0
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   LDA   __local_f4__1
   ORA   __zpabi_f5__p3_0
   STA   __local_f4__l0_0
   LDX   #$00
   STX   __local_f4__l0_1
   CLC
   ADC   #$03
   STA   __local_f4__2
   TXA
   ADC   #$00
   STA   __local_f4__1
   LDA   __zpabi_f5__p0_2
   ORA   __local_f4__p0_1
   BEQ   .lnot_true@2
   TXA
   JMP   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   STA   __zpabi_f5__p3_0
   LDA   __local_f4__1
   BNE   .thread@0
   LDA   __local_f4__2
   CMP   __zpabi_f5__p3_0
   BEQ   .cmp_true@4
.thread@0:
   TXA
   JMP   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   __local_f4__it_0
   TXA
   BPL   .sx_done@8
   LDA   #$FF
.sx_done@8:
   STA   __local_f4__it_1
   STA   __local_f4__3
   LDA   __local_f4__it_0
   STA   HARGS
   STX   HARGS+1
   LDA   __local_f4__it_1
   STA   HARGS+2
   STA   HARGS+3
   STY   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .and_false@4
   LDA   __local_f4__it_0
   ORA   __local_f4__it_1
   ORA   __local_f4__3
   BEQ   .and_false@4
   LDA   #$01
   STA   __local_f4__13
   LDA   #$00
   BEQ   .and_end@5
.and_false@4:
   LDA   #$00
   STA   __local_f4__13
.and_end@5:
   STA   __local_f4__12
   LDA   __local_f4__py
   CLC
   ADC   __local_f4__13
   STA   __local_f4__p0_1
   LDA   #$00
   ADC   #$00
   STA   __local_f4__2
   LDA   __local_f4__l0_0
   CLC
   ADC   __local_f4__p0_1
   STA   __local_f4__p0_1
   LDA   __local_f4__l0_1
   ADC   __local_f4__2
   STA   __local_f4__2
   LDA   __local_f4__pc
   BEQ   .cond_else@6
   LDA   #$00
   CMP   __local_f4__3
   BNE   .cmp_end@10
   CMP   __local_f4__it_1
   BNE   .cmp_end@10
   CMP   #$00
   BNE   .thread@1
   LDA   __local_f4__13
   CMP   __local_f4__it_0
   BEQ   .cmp_true@9
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   JMP   .cond_end@7
.cond_else@6:
   LDA   #$07
.cond_end@7:
   STA   __local_f4__1
   LDA   __local_f4__p0_1
   CLC
   ADC   __local_f4__1
   STA   __local_f4__l0_0
   LDA   __local_f4__2
   ADC   #$00
   STA   __local_f4__l0_1
   LDA   __zpabi_f4__p2_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f4__11
   STA   __local_f4__10
   STA   __local_f4__9
   STA   __local_f4__8
   LDA   __zpabi_f4__p1_0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f4__7
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_f4__6
   STA   __local_f4__5
   STA   __local_f4__4
   STA   __local_f4__pc
   LDA   #$00
   STA   __local_f4__it_0
   LDY   #$00
   STY   __local_f4__it_1
.loop@1_start:
   LDA   __local_f4__it_0
   CMP   #$03
   LDA   __local_f4__it_1
   SBC   #$00
   BVC   .jcmp_novf@18
   EOR   #$80
.jcmp_novf@18:
   BMI   .f4@reach@0
.loop@1_break:
   LDA   g0
   CLC
   ADC   __local_f4__l0_0
   STA   g0
   LDA   g0+1
   ADC   __local_f4__l0_1
   STA   g0+1
   BCC   .carry_inc@0
   INC   g0+2
   BNE   .carry_inc@0
   INC   g0+3
.carry_inc@0:
   LDA   #$01
   ORA   __zpabi_f4__p1_0
   STA   __local_f4__2
   LDA   __zpabi_f4__p2_1
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   TAY
   STA   __zpabi_f5__p3_0
   LDA   __zpabi_f4__p2_0
   CMP   g0
   LDA   __zpabi_f4__p2_1
   SBC   g0+1
   TYA
   SBC   g0+2
   LDA   __zpabi_f5__p3_0
   SBC   g0+3
   LDA   __local_f4__2
   ADC   #$00
   BCC   .carry_inc@1
   INC   __local_f4__7
.carry_inc@1:
   LDX   __local_f4__7
   RTS
.f4@reach@0:
   LDA   #$03
   CMP   __local_f4__l0_0
   LDA   #$00
   SBC   __local_f4__l0_1
   LDA   #$00
   ROL
   STA   __local_f4__3
   LDA   #$00
   BPL   .sx_done@20
   LDA   #$FF
.sx_done@20:
   STA   __zpabi_f5__p0_2
   LDA   __zpabi_f4__p1_0
   CMP   g0
   LDA   __zpabi_f4__p1_1
   SBC   g0+1
   LDA   #$00
   SBC   g0+2
   LDA   #$00
   SBC   g0+3
   LDA   #$00
   ROL
   STA   __local_f4__1
   LDA   __local_f4__13
   CMP   __zpabi_f4__p1_0
   LDA   __local_f4__12
   SBC   __local_f4__7
   LDA   #$00
   SBC   __local_f4__6
   LDA   #$00
   SBC   __local_f4__5
   LDA   #$00
   SBC   __local_f4__4
   LDA   #$00
   SBC   __local_f4__pc
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __zpabi_f5__p3_0
   LDA   #$00
   BPL   .sx_done@23
   LDA   #$FF
.sx_done@23:
   STA   __zpabi_f5__p3_2
   STA   __zpabi_f5__p3_3
   STA   __zpabi_f5__p3_4
   STA   __zpabi_f5__p3_5
   LDA   __local_f4__3
   STA   __zpabi_f5__p0_0
   LDA   #$00
   STA   __zpabi_f5__p0_1
   LDA   __zpabi_f5__p0_2
   STA   __zpabi_f5__p0_3
   STA   __zpabi_f5__p0_4
   STA   __zpabi_f5__p0_5
   LDA   __zpabi_f4__p2_0
   STA   __zpabi_f5__p2_0
   LDA   __zpabi_f4__p2_1
   STA   __zpabi_f5__p2_1
   LDA   __local_f4__11
   STA   __zpabi_f5__p2_2
   LDA   __local_f4__10
   STA   __zpabi_f5__p2_3
   LDA   __local_f4__9
   STA   __zpabi_f5__p2_4
   LDA   __local_f4__8
   STA   __zpabi_f5__p2_5
   LDA   #$00
   STA   __zpabi_f5__p3_1
   LDA   __local_f4__1
   JSR   f5
   DC.B  $7F, $05, $78, $00
   LDA   __local_f4__it_0
   ADC   #$00
   STA   __local_f4__1
   LDA   #$00
   ADC   __local_f4__it_1
   STA   __zpabi_f5__p3_0
   LDA   __local_f4__l0_0
   CLC
   ADC   __local_f4__1
   STA   __local_f4__l0_0
   LDA   __local_f4__l0_1
   ADC   __zpabi_f5__p3_0
   STA   __local_f4__l0_1
   INC   __local_f4__it_0
   BNE   .lb_skip@0
   INC   __local_f4__it_1
.lb_skip@0:
   JMP   .loop@1_start

f4@run0:
   SUBROUTINE

   LDA   g0+1
   SBC   #$00
   LDA   g0+2
   SBC   #$00
   LDA   g0+3
   SBC   #$00
   LDA   #$00
   ROL
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__pp
   STX   __local_f3__16
   JSR   f3@run1
   BEQ   .lnot_true@26
   LDA   #$00
   BEQ   .lnot_end@27
.lnot_true@26:
   LDA   #$01
.lnot_end@27:
   STA   __local_f3__15
   AND   #$07
   TAX
   LDA   __local_f3__15
   STA   __local_f3__1
   LDA   #$00
   STA   __local_f3__2
   CPX   #$00
   BEQ   .vthread@1
.shift_loop@28:
   LSR   __local_f3__2
   ROR   __local_f3__1
   DEX
   BNE   .shift_loop@28
   CMP   #$00
   BNE   .thread@2
.vthread@1:
   LDA   __local_f3__15
   CMP   __local_f3__15
   BEQ   .cmp_true@30
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   STA   __local_f3__0
   LDA   __local_f3__1
   CLC
   SBC   __local_f3__0
   LDA   __local_f3__2
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f3__14
   LDA   #$00
   BPL   .sx_done@34
   LDA   #$FF
.sx_done@34:
   STA   __local_f3__13
   STA   __local_f3__12
   LDA   g0
   CLC
   SBC   __local_f3__15
   JSR   f4@run0
   AND   __local_f3__14
   STA   __local_f3__11
   LDA   #$00
   STA   __local_f3__10
   LDA   __local_f3__12
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_f3__l3_4
   STA   __local_f3__l3_5
   LDY   #$00
   LDA   (__local_f3__pp),Y
   STA   __local_f3__3
   INY
   LDA   (__local_f3__pp),Y
   STA   __local_f3__2
   LDA   #$00
   BPL   .sx_done@38
   LDA   #$FF
.sx_done@38:
   STA   __local_f3__1
   STA   __local_f3__0
   LDA   __local_f3__14
   CMP   __local_f3__11
   LDA   #$00
   SBC   #$00
   LDA   __local_f3__13
   SBC   __local_f3__1
   LDA   __local_f3__12
   SBC   __local_f3__0
   BVC   .cmp_novf@39
   EOR   #$80
.cmp_novf@39:
   ASL
   LDA   __local_f3__3
   ADC   #$00
   BCC   .carry_inc@2
   INC   __local_f3__2
.carry_inc@2:
   DEY
   STA   (__local_f3__pp),Y
   LDA   __local_f3__2
   INY
   STA   (__local_f3__pp),Y
   LDA   __local_f3__10
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __local_f3__9
   STA   __local_f3__8
   STA   __local_f3__7
   STA   __local_f3__6
   LDA   __local_f3__14
   STA   __local_f3__l3_0
   LDA   __local_f3__13
   STA   __local_f3__l3_2
   STA   __local_f3__l3_3
   LDA   #$00
   STA   __local_f3__l3_1
   STA   __local_f3__it_0
   DEY
   STY   __local_f3__it_1
.loop@2_start:
   LDA   __local_f3__it_0
   CMP   #$03
   LDA   __local_f3__it_1
   SBC   #$00
   BVC   .jcmp_novf@42
   EOR   #$80
.jcmp_novf@42:
   BMI   .lb_skip@2
   JMP   .loop@2_break
.lb_skip@2:
   LDA   __local_f3__l3_0
   EOR   __local_f3__15
   STA   __zpabi_f5__p2_0
   LDA   __local_f3__l3_1
   STA   __zpabi_f5__p2_1
   LDA   __local_f3__l3_2
   STA   __zpabi_f5__p2_2
   LDA   __local_f3__l3_3
   STA   __zpabi_f5__p2_3
   LDA   __local_f3__l3_4
   STA   __zpabi_f5__p2_4
   LDA   __local_f3__l3_5
   STA   __zpabi_f5__p2_5
   LDA   g0
   STA   __zpabi_f5__p0_0
   LDA   g0+1
   STA   __zpabi_f5__p0_1
   LDA   g0+2
   STA   __zpabi_f5__p0_2
   LDA   g0+3
   STA   __zpabi_f5__p0_3
   LDA   #$00
   STA   __zpabi_f5__p0_4
   STA   __zpabi_f5__p0_5
   LDA   __local_f3__11
   STA   __zpabi_f5__p3_0
   LDA   __local_f3__10
   STA   __zpabi_f5__p3_1
   LDA   __local_f3__9
   STA   __zpabi_f5__p3_2
   LDA   __local_f3__8
   STA   __zpabi_f5__p3_3
   LDA   __local_f3__7
   STA   __zpabi_f5__p3_4
   LDA   __local_f3__6
   STA   __zpabi_f5__p3_5
   LDA   __local_f3__l3_0
   JSR   f5
   DC.B  $41, $00
   LDA   __local_f3__it_0
   ADC   #$00
   STA   __local_f3__5
   LDA   #$00
   ADC   __local_f3__it_1
   STA   __local_f3__4
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_f3__3
   STA   __local_f3__2
   STA   __local_f3__1
   STA   __local_f3__0
   LDA   __local_f3__l3_0
   CLC
   ADC   __local_f3__5
   STA   __local_f3__5
   LDA   __local_f3__l3_1
   ADC   __local_f3__4
   STA   __local_f3__4
   LDA   __local_f3__l3_2
   ADC   __local_f3__3
   STA   __local_f3__3
   LDA   __local_f3__l3_3
   ADC   __local_f3__2
   STA   __local_f3__2
   LDA   __local_f3__l3_4
   ADC   __local_f3__1
   STA   __local_f3__1
   LDA   __local_f3__l3_5
   ADC   __local_f3__0
   AND   #$1F
   LDX   __local_f3__5
   STX   __local_f3__l3_0
   LDX   __local_f3__4
   STX   __local_f3__l3_1
   LDX   __local_f3__3
   STX   __local_f3__l3_2
   LDX   __local_f3__2
   STX   __local_f3__l3_3
   LDX   __local_f3__1
   STX   __local_f3__l3_4
   EOR   #$10
   SEC
   SBC   #$10
   STA   __local_f3__l3_5
   INC   __local_f3__it_0
   BNE   .lb_skip@1
   INC   __local_f3__it_1
.lb_skip@1:
   JMP   .loop@2_start
.loop@2_break:
   LDA   g0
   CLC
   ADC   __local_f3__l3_0
   STA   __local_f3__4
   LDA   g0+1
   ADC   __local_f3__l3_1
   STA   __local_f3__3
   LDA   g0+2
   ADC   __local_f3__l3_2
   STA   __local_f3__2
   LDA   g0+3
   ADC   __local_f3__l3_3
   LDX   __local_f3__4
   STX   g0
   LDX   __local_f3__3
   STX   g0+1
   LDX   __local_f3__2
   STX   g0+2
   STA   g0+3
   LDY   #$00
   LDA   (__local_f3__pp),Y
   STA   __zpabi_f4__p2_0
   INY
   LDA   (__local_f3__pp),Y
   STA   __zpabi_f4__p2_1
   LDA   #$00
   STA   __zpabi_f4__p1_0
   STA   __zpabi_f4__p1_1
   LDA   __local_f3__11
   LDX   __local_f3__10
   LDY   #$07
   CLC
   JSR   f4
   STA   __local_f3__1
   STX   __local_f3__0
   LDA   __local_f3__14
   EOR   __local_f3__1
   STA   __local_f3__3
   LDA   #$00
   EOR   __local_f3__0
   STA   __local_f3__2
   LDA   __local_f3__13
   STA   __local_f3__1
   LDA   __local_f3__12
   STA   __local_f3__0
   LDA   g0
   CLC
   ADC   __local_f3__3
   STA   g0
   LDA   g0+1
   ADC   __local_f3__2
   STA   g0+1
   LDA   g0+2
   ADC   __local_f3__1
   STA   g0+2
   LDA   g0+3
   ADC   __local_f3__0
   STA   g0+3
   LDA   #$FF
   CMP   __local_f3__l3_0
   LDA   #$00
   SBC   __local_f3__l3_1
   LDA   #$00
   SBC   __local_f3__l3_2
   LDA   #$00
   SBC   __local_f3__l3_3
   LDA   #$00
   SBC   __local_f3__l3_4
   LDA   #$00
   SBC   __local_f3__l3_5
   BVC   .cmp_novf@45
   EOR   #$80
.cmp_novf@45:
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__2
   LDA   __local_f3__15
   BEQ   .and_false@8
   JSR   f3@run1
   BEQ   .and_false@8
   LDA   #$01
   BNE   .and_end@9
.and_false@8:
   LDA   #$00
.and_end@9:
   STA   __local_f3__1
   LDA   __local_f3__2
   CMP   __local_f3__1
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@46
   EOR   #$80
.cmp_novf@46:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f3__0
   LDA   #$00
   BPL   .sx_done@48
   LDA   #$FF
.sx_done@48:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f3__0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f3@run1:
   SUBROUTINE

   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   RTS

f0:
   SUBROUTINE

   JSR   inline_str_arg
   STA   __local_f0__q
   STX   __local_f0__ps_1
   JSR   f3@run1
   BEQ   .and_false@20
   SEC
   LDA   #$00
   SBC   __zpabi_f0__p0_0
   TAY
   LDA   #$00
   SBC   __zpabi_f0__p0_1
   STA   __local_f0__2
   LDA   #$00
   SBC   __zpabi_f0__p0_2
   STA   __local_f0__l0_0
   LDA   #$00
   SBC   __zpabi_f0__p0_3
   STA   __local_f0__l0_1
   LDA   #$00
   SBC   __zpabi_f0__p0_4
   STA   __local_f0__1
   LDA   #$00
   SBC   __zpabi_f0__p0_5
   AND   #$1F
   EOR   #$10
   SEC
   SBC   #$10
   STA   __local_f0__0
   TYA
   ORA   __local_f0__2
   ORA   __local_f0__l0_0
   ORA   __local_f0__l0_1
   ORA   __local_f0__1
   ORA   __local_f0__0
   BEQ   .and_false@20
   LDA   #$01
   STA   __local_f0__l0_0
   LDA   #$00
   BEQ   .and_end@21
.and_false@20:
   LDA   #$00
   STA   __local_f0__l0_0
.and_end@21:
   STA   __local_f0__l0_1
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   CLC
   ADC   __zpabi_f0__p1_0
   STA   __local_f0__1
   INY
   LDA   (__zpabi_f0__pp_0),Y
   ADC   __zpabi_f0__p1_1
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   DEY
   STA   (__zpabi_f0__pp_0),Y
   JMP   .loop@4_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l0_0
   BCC   .carry_inc@3
   INC   __local_f0__l0_1
.carry_inc@3:
   INC   __local_f0__q
   BNE   .loop@4_start
   INC   __local_f0__ps_1
.loop@4_start:
   LDA   (__local_f0__q),Y
   STA   __local_f0__0
   BNE   .f0@rot@0
   LDA   __local_f0__l0_0
   STA   __local_f0__box3
   LDA   __local_f0__l0_1
   STA   __local_f0__box3+1
   LDY   g0
   LDA   #<__local_f0__box3
   LDX   #>__local_f0__box3
   JSR   f3
   LDA   __local_f0__l0_0
   EOR   HARGS+8
   TAY
   LDA   __local_f0__l0_1
   EOR   HARGS+9
   TAX
   LDA   __local_f0__box3
   STA   __local_f0__1
   LDA   __local_f0__box3+1
   STA   __local_f0__0
   TYA
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   TXA
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   g0
   CLC
   ADC   __local_f0__1
   STA   g0
   LDA   g0+1
   ADC   __local_f0__0
   STA   g0+1
   BCC   .carry_inc@4
   INC   g0+2
   BNE   .carry_inc@4
   INC   g0+3
.carry_inc@4:
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__1
   LDA   #$00
   INY
   CMP   (__zpabi_f0__pp_0),Y
   BNE   .vthread@2
   LDA   #$01
   CMP   __local_f0__1
   BEQ   .cmp_true@49
   LDA   #$00
.vthread@2:
.cmp_true@49:
   STA   __local_f0__q
   LDA   __zpabi_f0__p1_1
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   CMP   __zpabi_f0__p0_5
   BNE   .cmp_true@54
   CMP   __zpabi_f0__p0_4
   BNE   .cmp_true@54
   CMP   __zpabi_f0__p0_3
   BNE   .cmp_true@54
   CMP   __zpabi_f0__p0_2
   BNE   .cmp_true@54
   LDA   __zpabi_f0__p1_1
   CMP   __zpabi_f0__p0_1
   BNE   .cmp_true@54
   LDA   __zpabi_f0__p1_0
   CMP   __zpabi_f0__p0_0
   BNE   .cmp_true@54
   LDA   #$00
   BEQ   .cmp_end@55
.cmp_true@54:
   LDA   #$01
.cmp_end@55:
   STA   __local_f0__0
   LDA   __local_f0__q
   CMP   __local_f0__0
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@57
   EOR   #$80
.cmp_novf@57:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__0
   JSR   inline_str_ret
   LDA   __local_f0__0
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDY   #$8C
   STY   __zpabi_f0__p0_0
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   STA   __zpabi_f0__p0_4
   STA   __zpabi_f0__p0_5
   STA   __zpabi_f0__p1_1
   LDA   #$AE
   STA   __zpabi_f0__p1_0
   LDA   #<__local_main__mbox
   STA   __zpabi_f0__pp_0
   LDA   #>__local_main__mbox
   STA   __zpabi_f0__pp_1
   JSR   f0
   DC.B  $41, $00
   STA   __local_main__7
   BMI   .sx_neg@58
   LDA   #$00
   BEQ   .sx_done@59
.sx_neg@58:
   LDA   #$FF
.sx_done@59:
   TAY
   TAX
   PHA
   LDA   __local_main__7
   EOR   g0
   STA   __local_main__3
   TYA
   EOR   g0+1
   STA   __local_main__2
   TXA
   EOR   g0+2
   STA   HARGS+2
   PLA
   EOR   g0+3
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
   STA   g0+2
   STA   g0+3
   LDA   #$2F
   STA   g0
   RTS
