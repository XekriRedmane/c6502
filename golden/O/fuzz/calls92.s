SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g2	EQU	$27
__local_main__0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__zpabi_f3__p1_0	EQU	$80
__local_main__1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__zpabi_f3__p1_1	EQU	$81
__local_main__2	EQU	$82
__zpabi_f2__p0_2	EQU	$82
__zpabi_f3__p1_2	EQU	$82
__local_main__3	EQU	$83
__zpabi_f2__p0_3	EQU	$83
__zpabi_f3__p1_3	EQU	$83
__zpabi_f2__p0_4	EQU	$84
__zpabi_f3__p1_4	EQU	$84
__zpabi_f2__p2	EQU	$85
__zpabi_f3__p1_5	EQU	$85
__zpabi_f3__p1_6	EQU	$86
__zpabi_f4__pp_0	EQU	$86
__zpabi_f3__p1_7	EQU	$87
__zpabi_f4__pp_1	EQU	$87
__local_main__8	EQU	$88
__zpabi_f3__p2_0	EQU	$88
__local_main__mbox	EQU	$89
__zpabi_f3__p2_1	EQU	$89
__zpabi_f3__p2_2	EQU	$8A
__zpabi_f3__p2_3	EQU	$8B
__local_f1__0	EQU	$8C
__local_f0__0	EQU	$8D
__local_f0__1	EQU	$8E
__local_f0__2	EQU	$8F
__local_f1__3	EQU	$8F
__local_f0__3	EQU	$90
__local_f0__4	EQU	$91
__local_f1__5	EQU	$91
__local_f0__5	EQU	$92
__local_f1__6	EQU	$92
__local_f0__6	EQU	$93
__local_f1__7	EQU	$93
__local_f0__7	EQU	$94
__local_f1__8	EQU	$94
__local_f0__8	EQU	$95
__local_f1__py	EQU	$95
__local_f0__9	EQU	$96
__local_f1__it_1	EQU	$96
__local_f0__10	EQU	$97
__local_f1__it_0	EQU	$97
__local_f0__11	EQU	$98
__local_f1__l1	EQU	$98
__local_f0__12	EQU	$99
__local_f0__13	EQU	$9A
__local_f1__10	EQU	$9A
__local_f0__14	EQU	$9B
__local_f1__11	EQU	$9B
__local_f0__15	EQU	$9C
__local_f2__0	EQU	$9C
__local_f3__0	EQU	$9C
__local_f0__16	EQU	$9D
__local_f2__1	EQU	$9D
__local_f3__l0	EQU	$9D
__local_f0__pp	EQU	$9E
__local_f2__2	EQU	$9E
__local_f3__ps	EQU	$9E
__local_f0__17	EQU	$9F
__local_f2__it_1	EQU	$9F
__local_f3__1	EQU	$9F
__local_f2__it_0	EQU	$A0
__local_f2__l3_1	EQU	$A1
__local_f2__l3_0	EQU	$A2
__local_f2__3	EQU	$A3
__local_f2__4	EQU	$A4
__local_f2__5	EQU	$A5
__local_f2__6	EQU	$A6
__local_f2__box4	EQU	$A7
__local_f4__0	EQU	$AA
__local_f4__1	EQU	$AB
__local_f4__2	EQU	$AC
__local_f4__3	EQU	$AD
__local_f4__4	EQU	$AE
__local_f4__5	EQU	$AF
__local_f4__6	EQU	$B0
__local_f4__7	EQU	$B1
__local_f4__p0_1	EQU	$B2
__local_f4__8	EQU	$B3
__local_f4__9	EQU	$B4
__local_f4__10	EQU	$B5
__local_f4__11	EQU	$B6
__local_f4__12	EQU	$B7
__local_f4__p0_0	EQU	$B8

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pp_0,__zpabi_f0__pp_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11,__local_f0__12,__local_f0__13,__local_f0__14,__local_f0__15,__local_f0__16,__local_f0__pp,__local_f0__17 indirect=false in_cycle=false param_regs=A,X carry=true
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__py locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__py,__local_f1__it_1,__local_f1__it_0,__local_f1__l1,__local_f1__9,__local_f1__10,__local_f1__11 indirect=false in_cycle=false param_regs=A,X,Y nz=true
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p0_4,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__it_1,__local_f2__it_0,__local_f2__l3_1,__local_f2__l3_0,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__box4,__local_f2__8,__local_f2__9 indirect=false in_cycle=false param_regs=,,,,,A,X,
; def f3 params=__zpabi_f3__ps_0,__zpabi_f3__ps_1,__zpabi_f3__p0,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p1_2,__zpabi_f3__p1_3,__zpabi_f3__p1_4,__zpabi_f3__p1_5,__zpabi_f3__p1_6,__zpabi_f3__p1_7,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p2_2,__zpabi_f3__p2_3 locals=__local_f3__0,__local_f3__l0,__local_f3__ps,__local_f3__1 indirect=false in_cycle=false param_regs=S,S,A,,,,,,,,,,,,
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1 locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__p0_1,__local_f4__8,__local_f4__9,__local_f4__10,__local_f4__11,__local_f4__12,__local_f4__p0_0,__local_f4__13 indirect=false in_cycle=false param_regs=,,A,X
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__py locals=__local_f5__p0 indirect=false in_cycle=false param_regs=A,X,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__mbox,__local_main__10,__local_main__11,__local_main__12 indirect=false in_cycle=false
; call f0 -> f5
; call f1 -> f2
; call f1 -> f3
; call f2 -> f4
; call f4 -> f5
; call main -> f0
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f4@run4 section=.text local=true zero=false
; item f4@run2 section=.text local=true zero=false
; item f4@run1 section=.text local=true zero=false
; item f4@run0 section=.text local=true zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f1@run3 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$91 weight=30
; zp g2 size=5 at=auto def=true init=$28,$00,$00,$00,$00 weight=17
; runtime hargs_size=32 hargs_need=26
; @zp-link-meta-end

f5:
   SUBROUTINE

   RTS

f4:
   SUBROUTINE

   STA   __local_f4__p0_0
   STX   __local_f4__p0_1
   CLC
   ADC   #$FF
   STA   __local_f4__2
   TXA
   ADC   #$7F
   STA   __local_f4__1
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BEQ   .lnot_true@0
   LDA   #$00
   BEQ   .lnot_end@1
.lnot_true@0:
   LDA   #$01
.lnot_end@1:
   STA   __local_f4__0
   LDA   __local_f4__2
   EOR   __local_f4__0
   STA   __local_f4__12
   LDA   __local_f4__1
   STA   __local_f4__11
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f4__10
   STA   __local_f4__9
   STA   __local_f4__8
   LDA   #$01
   CMP   __local_f4__12
   LDA   #$00
   SBC   __local_f4__11
   LDA   #$00
   SBC   __local_f4__10
   LDA   #$00
   SBC   __local_f4__9
   LDA   #$00
   SBC   __local_f4__8
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   STA   __local_f4__7
   LDA   #$00
   BPL   .sx_done@6
   LDA   #$FF
.sx_done@6:
   STA   __local_f4__6
   STA   __local_f4__5
   TXA
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_f4__4
   STA   __local_f4__3
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__2
   INY
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__1
   LDA   g2
   CMP   __local_f4__7
   LDA   g2+1
   SBC   #$00
   LDA   g2+2
   SBC   __local_f4__6
   LDA   g2+3
   SBC   __local_f4__5
   LDA   g2+4
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   JSR   f4@run2
   CLC
   ADC   __local_f4__2
   BCC   .carry_inc@0
   INC   __local_f4__1
.carry_inc@0:
   LDY   #$00
   STA   (__zpabi_f4__pp_0),Y
   LDA   __local_f4__1
   INY
   STA   (__zpabi_f4__pp_0),Y
   LDA   __local_f4__7
   CLC
   SBC   __local_f4__p0_0
   LDA   #$00
   SBC   __local_f4__p0_1
   LDA   __local_f4__6
   SBC   __local_f4__4
   LDA   __local_f4__5
   SBC   __local_f4__3
   LDA   #$00
   ROL
   STA   __local_f4__0
   LDA   g1
   BEQ   .and_false@2
   BNE   .and_end@3
.and_false@2:
   DEY
.and_end@3:
   LDA   __local_f4__0
   LDX   #$00
   JSR   f5
   STA   __local_f4__1
   LDA   __local_f4__7
   ORA   __local_f4__p0_0
   STA   __local_f4__0
   LDA   __local_f4__8
   BNE   .thread@0
   LDA   __local_f4__9
   CMP   __local_f4__5
   BNE   .thread@0
   LDA   __local_f4__10
   CMP   __local_f4__6
   BNE   .thread@0
   LDA   __local_f4__11
   BNE   .thread@0
   LDA   __local_f4__12
   CMP   __local_f4__7
   BEQ   .cmp_true@10
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   HARGS+1
   LDA   __local_f4__0
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   EOR   __local_f4__1
   JSR   f4@run4
   LDA   __local_f4__7
   CMP   #$03
   LDA   #$00
   SBC   #$00
   LDA   __local_f4__6
   SBC   #$00
   LDA   __local_f4__5
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f4__p0_1
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   STA   __local_f4__7
   STA   __local_f4__6
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__3
   INY
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__2
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   HARGS+2
   STA   HARGS+3
   STA   __local_f4__1
   LDA   __local_f4__12
   ORA   #$01
   STA   HARGS+8
   LDA   __local_f4__11
   STA   HARGS+9
   LDA   __local_f4__10
   STA   HARGS+10
   LDA   __local_f4__9
   STA   HARGS+11
   LDA   __local_f4__3
   STA   HARGS
   LDA   __local_f4__2
   STA   HARGS+1
   LDA   __local_f4__1
   JSR   f4@run1
   LDA   __local_f4__8
   JSR   f4@run0
   LDA   __local_f4__p0_1
   CLC
   ADC   HARGS+16
   STA   HARGS+8
   LDA   #$00
   ADC   HARGS+17
   STA   HARGS+9
   LDA   __local_f4__7
   ADC   HARGS+18
   STA   HARGS+10
   LDA   __local_f4__6
   ADC   HARGS+19
   STA   HARGS+11
   RTS

f4@run4:
   SUBROUTINE

   CLC
   ADC   g1
   STA   g1
   RTS

f4@run2:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

f4@run1:
   SUBROUTINE

   STA   HARGS+4
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   RTS

f4@run0:
   SUBROUTINE

   STA   HARGS+12
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JMP   sdivmod64

f3:
   SUBROUTINE

   PLA
   STA   __local_f3__ps
   PLA
   STA   __local_f3__1
   INC   __local_f3__ps
   BNE   .pull@17
   INC   __local_f3__1
.pull@17:
   LDA   __zpabi_f3__p2_3
   BNE   .cmp_true@18
   LDA   __zpabi_f3__p2_2
   BNE   .cmp_true@18
   LDA   __zpabi_f3__p2_1
   BNE   .cmp_true@18
   LDA   __zpabi_f3__p2_0
   CMP   #$03
   BNE   .cmp_true@18
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   STA   HARGS
   LDA   g1
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   __local_f3__l0
   LDY   #$00
   BEQ   .loop@0_start
.f3@rot@0:
   LDA   __local_f3__l0
   CLC
   ADC   __local_f3__0
   STA   __local_f3__l0
   INC   __local_f3__ps
   BNE   .loop@0_start
   INC   __local_f3__1
.loop@0_start:
   LDA   (__local_f3__ps),Y
   STA   __local_f3__0
   BNE   .f3@rot@0
   LDX   g0+1
   LDA   __local_f3__1
   PHA
   LDA   __local_f3__ps
   PHA
   LDA   g0
   RTS

f2:
   SUBROUTINE

   LDA   g1
   STA   __local_f2__6
   LDA   #$00
   BPL   .sx_done@22
   LDA   #$FF
.sx_done@22:
   CMP   __zpabi_f2__p0_4
   BNE   .thread@1
   CMP   __zpabi_f2__p0_3
   BNE   .thread@1
   CMP   __zpabi_f2__p0_2
   BNE   .thread@1
   LDA   #$00
   CMP   __zpabi_f2__p0_1
   BNE   .cmp_end@24
   LDA   g1
   CMP   __zpabi_f2__p0_0
   BEQ   .cmp_true@23
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   ORA   g0
   BEQ   .and_false@6
   LDA   __zpabi_f2__p2
   BEQ   .and_false@6
   LDA   #$00
   STA   __local_f2__5
   STA   __local_f2__4
   BEQ   .sx_done@27
.and_false@6:
   LDA   #$01
   STA   __local_f2__5
   LDA   #$00
   STA   __local_f2__4
   BPL   .sx_done@27
   LDA   #$FF
.sx_done@27:
   STA   __local_f2__2
   STA   __local_f2__1
   STA   __local_f2__0
   LDA   __zpabi_f2__p0_0
   CMP   g1
   LDA   __zpabi_f2__p0_1
   SBC   #$00
   LDA   __zpabi_f2__p0_2
   SBC   __local_f2__2
   LDA   __zpabi_f2__p0_3
   SBC   __local_f2__1
   LDA   __zpabi_f2__p0_4
   SBC   __local_f2__0
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   JSR   f4@run2
   CLC
   ADC   #$01
   STA   __local_f2__l3_0
   LDA   #$00
   ADC   #$00
   STA   __local_f2__l3_1
   LDA   __local_f2__6
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_f2__3
   STA   __local_f2__box4+1
   LDA   __local_f2__6
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@1_start:
   LDA   __local_f2__it_0
   CMP   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@31
   EOR   #$80
.jcmp_novf@31:
   BPL   .loop@1_break
   LDA   __local_f2__5
   CMP   __local_f2__6
   LDA   __local_f2__4
   SBC   __local_f2__3
   LDA   #$00
   ROL
   STA   __local_f2__0
   LDA   #<__local_f2__box4
   STA   __zpabi_f4__pp_0
   LDA   #>__local_f2__box4
   STA   __zpabi_f4__pp_1
   LDX   #$00
   LDA   __local_f2__0
   JSR   f4
   LDA   HARGS+8
   CLC
   ADC   __local_f2__it_0
   STA   __local_f2__1
   LDA   HARGS+9
   ADC   __local_f2__it_1
   STA   __local_f2__0
   LDA   __local_f2__l3_0
   CLC
   ADC   __local_f2__1
   STA   __local_f2__l3_0
   LDA   __local_f2__l3_1
   ADC   __local_f2__0
   STA   __local_f2__l3_1
   INC   __local_f2__it_0
   BNE   .loop@1_start
   INC   __local_f2__it_1
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f2__l3_0
   CLC
   ADC   __local_f2__box4
   JSR   f4@run4
   LDA   __local_f2__5
   CLC
   SBC   __zpabi_f2__p2
   LDA   __local_f2__4
   SBC   #$00
   LDA   #$00
   ROL
   LDX   #$00
   RTS

f1:
   SUBROUTINE

   STY   __local_f1__py
   LDA   g0+3
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_f1__0
   LDA   g2+4
   CMP   __local_f1__0
   BNE   .thread@2
   LDA   g2+3
   CMP   g0+3
   BNE   .thread@2
   LDA   g2+2
   CMP   g0+2
   BNE   .thread@2
   LDA   g2+1
   CMP   g0+1
   BNE   .thread@2
   LDA   g2
   CMP   g0
   BEQ   .cmp_true@34
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@35
.cmp_true@34:
   LDA   #$01
.cmp_end@35:
   STA   __local_f1__8
   LDA   #$00
   BPL   .sx_done@38
   LDA   #$FF
.sx_done@38:
   STA   __local_f1__7
   STA   __local_f1__6
   STA   __local_f1__5
   LDA   g1
   ORA   #$01
   STA   __zpabi_f3__p2_0
   LDA   #$00
   BPL   .sx_done@40
   LDA   #$FF
.sx_done@40:
   STA   HARGS+10
   STA   HARGS+11
   STA   __local_f1__0
   LDA   g2
   STA   HARGS
   LDA   g2+1
   STA   HARGS+1
   LDA   g2+2
   STA   HARGS+2
   LDA   g2+3
   STA   HARGS+3
   LDA   g2+4
   JSR   f4@run1
   LDA   __zpabi_f3__p2_0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   __local_f1__0
   JSR   f4@run0
   LDA   __local_f1__8
   CMP   HARGS+16
   LDA   #$00
   SBC   HARGS+17
   LDA   __local_f1__7
   SBC   HARGS+18
   LDA   __local_f1__6
   SBC   HARGS+19
   LDA   __local_f1__5
   SBC   HARGS+20
   BVC   .cmp_novf@41
   EOR   #$80
.cmp_novf@41:
   JSR   f4@run2
   STA   __local_f1__5
   LDA   g1
   EOR   g1
   STA   __local_f1__0
   LDA   g0
   CMP   __local_f1__0
   LDA   g0+1
   SBC   #$00
   LDA   g0+2
   SBC   #$00
   LDA   g0+3
   SBC   #$00
   BVC   .cmp_novf@42
   EOR   #$80
.cmp_novf@42:
   JSR   f4@run2
   STA   __local_f1__l1
   LDA   g2
   STA   __local_f1__11
   LDA   __local_f1__py
   CLC
   ADC   g2
   CLC
   ADC   __local_f1__5
   STA   __local_f1__10
   LDA   #$00
   STA   __local_f1__it_0
   LDY   #$00
   STY   __local_f1__it_1
.loop@2_start:
   LDA   __local_f1__it_0
   CMP   #$03
   LDA   __local_f1__it_1
   SBC   #$00
   BVC   .jcmp_novf@45
   EOR   #$80
.jcmp_novf@45:
   BPL   .loop@2_break
   SEC
   LDA   #$00
   SBC   g1
   STA   __local_f1__py
   LDA   #$00
   SBC   #$00
   STA   __local_f1__8
   BMI   .sx_neg@46
   LDA   #$00
   BEQ   .sx_done@47
.loop@2_break:
   LDA   g1
   EOR   #$FF
   STA   __local_f1__8
   LDA   #$00
   EOR   #$FF
   STA   __local_f1__7
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   __local_f1__6
   LDA   #$02
   SEC
   SBC   __local_f1__11
   BVC   .cmp_novf@52
   EOR   #$80
.cmp_novf@52:
   ASL
   LDA   #$00
   ROL
   STA   __local_f1__3
   LDA   __local_f1__l1
   EOR   g2
   STA   __zpabi_f2__p2
   LDA   __local_f1__8
   STA   __zpabi_f2__p0_0
   LDA   __local_f1__7
   STA   __zpabi_f2__p0_1
   LDA   __local_f1__6
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   STA   __zpabi_f2__p0_4
   LDX   #$00
   LDA   __local_f1__3
   JSR   f2
   STA   __local_f1__0
   LDA   __local_f1__11
   EOR   __local_f1__0
   JSR   f4@run4
   SEC
   LDA   #$00
   SBC   __local_f1__10
   RTS
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   STA   __local_f1__7
   LDA   __local_f1__11
   BEQ   .and_false@12
   JSR   f1@run3
   BEQ   .and_false@12
   LDA   #$01
   STA   __zpabi_f3__p2_0
   LDA   #$00
   BEQ   .and_end@13
.and_false@12:
   LDA   #$00
   STA   __zpabi_f3__p2_0
.and_end@13:
   ORA   #$00
   BPL   .sx_done@49
   LDA   #$FF
.sx_done@49:
   STA   __zpabi_f3__p2_2
   STA   __zpabi_f3__p2_3
   LDA   __local_f1__py
   STA   __zpabi_f3__p1_0
   LDA   __local_f1__8
   STA   __zpabi_f3__p1_1
   LDA   __local_f1__7
   STA   __zpabi_f3__p1_2
   STA   __zpabi_f3__p1_3
   STA   __zpabi_f3__p1_4
   STA   __zpabi_f3__p1_5
   STA   __zpabi_f3__p1_6
   STA   __zpabi_f3__p1_7
   LDA   #$00
   STA   __zpabi_f3__p2_1
   LDA   __local_f1__l1
   JSR   f3
   DC.B  $C1, $FF, $00
   CLC
   ADC   __local_f1__it_0
   CLC
   ADC   __local_f1__l1
   STA   __local_f1__l1
   INC   __local_f1__it_0
   BNE   .lb_skip@0
   INC   __local_f1__it_1
.lb_skip@0:
   JMP   .loop@2_start

f1@run3:
   SUBROUTINE

   LDA   g2
   ORA   g2+1
   ORA   g2+2
   ORA   g2+3
   ORA   g2+4
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__pp
   STX   __local_f0__17
   LDA   #$00
   BPL   .sx_done@56
   LDA   #$FF
.sx_done@56:
   CMP   g0+3
   BNE   .cmp_true@57
   CMP   g0+2
   BNE   .cmp_true@57
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@57
   LDA   g1
   CMP   g0
   BNE   .cmp_true@57
   LDA   #$00
   BEQ   .cmp_end@58
.cmp_true@57:
   LDA   #$01
.cmp_end@58:
   STA   __local_f0__16
   LDA   #$00
   BPL   .sx_done@61
   LDA   #$FF
.sx_done@61:
   STA   __local_f0__15
   STA   __local_f0__14
   LDA   g1
   STA   __local_f0__13
   JSR   f1@run3
   BNE   .or_true@14
   LDA   __local_f0__13
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BCS   .or_true@14
   LDA   #$00
   STA   __local_f0__12
   BEQ   .or_end@15
.or_true@14:
   LDA   #$01
   STA   __local_f0__12
   LDA   #$00
.or_end@15:
   STA   __local_f0__11
   ORA   #$00
   BPL   .sx_done@63
   LDA   #$FF
.sx_done@63:
   STA   __local_f0__10
   STA   __local_f0__9
   STA   __local_f0__8
   LDA   g0+3
   BMI   .sx_neg@64
   LDA   #$00
   BEQ   .sx_done@65
.sx_neg@64:
   LDA   #$FF
.sx_done@65:
   STA   __local_f0__0
   LDA   __local_f0__12
   CLC
   ADC   g0
   STA   __local_f0__7
   LDA   #$00
   ADC   g0+1
   STA   __local_f0__6
   LDA   __local_f0__10
   ADC   g0+2
   STA   __local_f0__5
   LDA   __local_f0__9
   ADC   g0+3
   STA   __local_f0__4
   LDA   __local_f0__8
   ADC   __local_f0__0
   STA   __local_f0__3
   LDA   g0+3
   CMP   __local_f0__14
   BNE   .thread@3
   LDA   g0+2
   CMP   __local_f0__15
   BNE   .thread@3
   LDA   g0+1
   BNE   .thread@3
   LDA   g0
   CMP   __local_f0__16
   BEQ   .cmp_true@66
.thread@3:
   LDA   #$00
   BEQ   .cmp_end@67
.cmp_true@66:
   LDA   #$01
.cmp_end@67:
   ORA   #$01
   STA   __local_f0__2
   LDA   #$00
   BPL   .sx_done@70
   LDA   #$FF
.sx_done@70:
   STA   HARGS+10
   STA   HARGS+11
   STA   __local_f0__0
   LDA   __local_f0__7
   STA   HARGS
   LDA   __local_f0__6
   STA   HARGS+1
   LDA   __local_f0__5
   STA   HARGS+2
   LDA   __local_f0__4
   STA   HARGS+3
   LDA   __local_f0__3
   JSR   f4@run1
   LDA   __local_f0__2
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   __local_f0__0
   JSR   f4@run0
   LDY   #$00
   LDA   (__local_f0__pp),Y
   CLC
   ADC   HARGS+24
   STA   __local_f0__1
   INY
   LDA   (__local_f0__pp),Y
   ADC   HARGS+25
   STA   (__local_f0__pp),Y
   LDA   __local_f0__1
   DEY
   STA   (__local_f0__pp),Y
   LDA   __local_f0__13
   ORA   #$01
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS
   JSR   udivmod8
   LDA   g0+3
   BMI   .sx_neg@71
   LDA   #$00
   BEQ   .sx_done@72
.sx_neg@71:
   LDA   #$FF
.sx_done@72:
   STA   __local_f0__0
   LDA   g0
   CMP   __local_f0__12
   LDA   g0+1
   SBC   __local_f0__11
   LDA   g0+2
   SBC   __local_f0__10
   LDA   g0+3
   SBC   __local_f0__9
   LDA   __local_f0__0
   SBC   __local_f0__8
   BVC   .cmp_novf@73
   EOR   #$80
.cmp_novf@73:
   JSR   f4@run2
   TAY
   LDA   HARGS+3
   LDX   #$00
   JSR   f5
   STA   __local_f0__0
   LDA   __local_f0__16
   EOR   __local_f0__0
   JSR   f4@run4
   LDA   __local_f0__13
   BEQ   .cmp_end@74
   SEC
   RTS
.cmp_end@74:
   CMP   #$01
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDX   #>__local_main__mbox
   LDA   #<__local_main__mbox
   JSR   f0
   LDA   #$00
   ROL
   STA   __local_main__8
   LDA   g0
   EOR   g1
   EOR   g2
   STA   __local_main__3
   LDA   g0+1
   EOR   g2+1
   STA   __local_main__2
   LDA   g0+2
   EOR   g2+2
   STA   __local_main__1
   LDA   g0+3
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

g0:
   DC.L  $000000AC

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2+1
   STA   g2+2
   STA   g2+3
   STA   g2+4
   LDA   #$91
   STA   g1
   LDA   #$28
   STA   g2
   RTS
