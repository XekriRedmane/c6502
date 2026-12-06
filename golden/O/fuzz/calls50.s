SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__zpabi_f0__p0_0	EQU	$80
__zpabi_f1__p1_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f1__p1_1	EQU	$81
__zpabi_f0__p2_0	EQU	$82
__zpabi_f3__p0_0	EQU	$82
__zpabi_f0__p2_1	EQU	$83
__zpabi_f3__p0_1	EQU	$83
__zpabi_f0__p2_2	EQU	$84
__zpabi_f3__p0_2	EQU	$84
__zpabi_f0__p2_3	EQU	$85
__zpabi_f3__p0_3	EQU	$85
__zpabi_f0__p3_0	EQU	$86
__zpabi_f3__p1_0	EQU	$86
__zpabi_f0__p3_1	EQU	$87
__zpabi_f3__p1_1	EQU	$87
__zpabi_f0__p3_2	EQU	$88
__zpabi_f3__p2_0	EQU	$88
__zpabi_f0__p3_3	EQU	$89
__zpabi_f3__p2_1	EQU	$89
__zpabi_f0__pp_0	EQU	$8A
__zpabi_f3__p2_2	EQU	$8A
__zpabi_f0__pp_1	EQU	$8B
__zpabi_f3__p2_3	EQU	$8B
__local_main__0	EQU	$8C
__zpabi_f4__pp_0	EQU	$8C
__local_main__1	EQU	$8D
__zpabi_f4__pp_1	EQU	$8D
__local_main__2	EQU	$8E
__zpabi_f4__p1_0	EQU	$8E
__local_main__3	EQU	$8F
__zpabi_f4__p1_1	EQU	$8F
__zpabi_f4__p1_2	EQU	$90
__local_main__5	EQU	$91
__zpabi_f4__p1_3	EQU	$91
__local_main__6	EQU	$92
__zpabi_f4__p2_0	EQU	$92
__local_main__7	EQU	$93
__zpabi_f4__p2_1	EQU	$93
__local_main__8	EQU	$94
__zpabi_f4__p2_2	EQU	$94
__local_main__mbox	EQU	$95
__zpabi_f4__p2_3	EQU	$95
__zpabi_f4__p3_0	EQU	$96
__zpabi_f4__p3_1	EQU	$97
__zpabi_f5__p1_0	EQU	$98
__local_f0__0	EQU	$99
__zpabi_f5__p1_1	EQU	$99
__local_f0__1	EQU	$9A
__zpabi_f5__p1_2	EQU	$9A
__local_f0__2	EQU	$9B
__zpabi_f5__p1_3	EQU	$9B
__local_f0__3	EQU	$9C
__local_f1__0	EQU	$9C
__local_f0__4	EQU	$9D
__local_f1__1	EQU	$9D
__local_f1__p0	EQU	$A2
__local_f1__addr_%175	EQU	$A3
__local_f2__1	EQU	$AB
__local_f3__compound_literal_5	EQU	$AB
__local_f3__compound_literal_4	EQU	$AC
__local_f2__3	EQU	$AD
__local_f3__compound_literal_1	EQU	$AD
__local_f3__compound_literal_3	EQU	$AE
__local_f3__p3	EQU	$AF
__local_f3__compound_literal_0	EQU	$B0
__local_f2__6	EQU	$B1
__local_f3__0	EQU	$B1
__local_f3__1	EQU	$B2
__local_f3__2	EQU	$B3
__local_f2__it_1	EQU	$B4
__local_f3__box4	EQU	$B4
__local_f2__it_0	EQU	$B5
__local_f2__9	EQU	$B6
__local_f2__10	EQU	$B7
__local_f2__11	EQU	$B8
__local_f2__12	EQU	$B9
__local_f2__13	EQU	$BA
__local_f2__box4	EQU	$BB
__local_f4__0	EQU	$BF
__local_f5__0	EQU	$C0
__local_f5__1	EQU	$C1
__local_f5__2	EQU	$C2

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__p3_2,__zpabi_f0__p3_3,__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8 indirect=false in_cycle=false param_regs=,,A,,,,,,,,,,,S,S
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__p0,__local_f1__addr_%175,__local_f1__7,__local_f1__8,__local_f1__9,__local_f1__10,__local_f1__11,__local_f1__12 indirect=false in_cycle=false param_regs=A,,
; def f2 params=__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__py,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__it_1,__local_f2__it_0,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__box4,__local_f2__15 indirect=false in_cycle=false param_regs=A nz=true
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p2_2,__zpabi_f3__p2_3,__zpabi_f3__p3 locals=__local_f3__compound_literal_6,__local_f3__compound_literal_5,__local_f3__compound_literal_4,__local_f3__compound_literal_1,__local_f3__compound_literal_3,__local_f3__p3,__local_f3__compound_literal_0,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__box4,__local_f3__4,__local_f3__5,__local_f3__6 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p1_2,__zpabi_f4__p1_3,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3,__zpabi_f4__p3_0,__zpabi_f4__p3_1 locals=__local_f4__p0_1,__local_f4__p0_0,__local_f4__0 indirect=false in_cycle=false param_regs=,,A,X,,,,,,,,,,
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p1_0,__zpabi_f5__p1_1,__zpabi_f5__p1_2,__zpabi_f5__p1_3 locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3 indirect=false in_cycle=false param_regs=A,X,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__mbox,__local_main__10,__local_main__11,__local_main__12 indirect=false in_cycle=false
; call f1 -> f2
; call f1 -> f3
; call f2 -> f4
; call f3 -> f4
; call f3 -> f5
; call f4 -> f5
; call main -> f0
; share member=f4:__zpabi_f4__p3_0,__zpabi_f4__p3_1 holder=f2 live=f2:f4 forward=f2>f4 writer=f2
; item f5 section=.text local=true zero=false
; item f4 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f2@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$B1 weight=18
; zp g0 size=2 at=auto def=true init=$A3,$00 weight=17
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f5:
   SUBROUTINE

   LDA   #$00
   BPL   .sx_done@1
   LDA   #$FF
.sx_done@1:
   STA   __local_f5__1
   STA   __local_f5__0
   LDA   __zpabi_f5__p1_3
   CMP   __local_f5__0
   BNE   .cmp_true@2
   LDA   __zpabi_f5__p1_2
   CMP   __local_f5__1
   BNE   .cmp_true@2
   LDA   __zpabi_f5__p1_1
   BNE   .cmp_true@2
   LDA   __zpabi_f5__p1_0
   CMP   g1
   BNE   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   STA   __local_f5__1
   LDA   g1
   ORA   #$01
   STA   HARGS+1
   LDA   g1
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   STA   __local_f5__2
   LDA   g1
   CLC
   ADC   __local_f5__1
   AND   #$07
   TAX
   BEQ   .shift_done@6
.shift_loop@5:
   LSR   __local_f5__2
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   __local_f5__2
   BEQ   .cmp_end@7
   LDA   #$01
.cmp_end@7:
   RTS

f4:
   SUBROUTINE

   STA   __zpabi_f5__p1_0
   AND   __zpabi_f5__p1_0
   STA   __local_f4__0
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   CLC
   ADC   __zpabi_f4__p1_0
   STA   __zpabi_f5__p1_0
   INY
   LDA   (__zpabi_f4__pp_0),Y
   ADC   __zpabi_f4__p1_1
   STA   (__zpabi_f4__pp_0),Y
   LDA   __zpabi_f5__p1_0
   DEY
   STA   (__zpabi_f4__pp_0),Y
   LDA   (__zpabi_f4__pp_0),Y
   STA   __zpabi_f5__p1_0
   INY
   LDA   (__zpabi_f4__pp_0),Y
   STA   __zpabi_f5__p1_1
   LDA   g0
   EOR   __zpabi_f5__p1_0
   STA   __zpabi_f5__p1_0
   LDA   g0+1
   EOR   __zpabi_f5__p1_1
   STA   __zpabi_f5__p1_1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDX   __zpabi_f4__p1_1
   LDA   __zpabi_f4__p1_0
   JSR   f5
   LDA   __zpabi_f4__p2_0
   CLC
   ADC   __local_f4__0
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__1
   STX   __local_f3__2
   STY   __local_f3__p3
   LDA   __zpabi_f3__p0_0
   ORA   g0
   STA   __local_f3__compound_literal_3
   LDA   __zpabi_f3__p0_0
   SEC
   SBC   #$01
   LDA   __zpabi_f3__p0_1
   SBC   #$00
   LDA   __zpabi_f3__p0_2
   SBC   #$00
   LDA   __zpabi_f3__p0_3
   SBC   #$00
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   STA   __zpabi_f5__p1_0
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDA   #$00
   STA   __zpabi_f5__p1_1
   LDX   #$00
   LDA   __local_f3__compound_literal_3
   JSR   f5
   STA   __zpabi_f5__p1_0
   LDA   __local_f3__compound_literal_3
   EOR   __zpabi_f5__p1_0
   STA   __local_f3__compound_literal_1
   STA   __local_f3__box4
   LDA   #$00
   STA   __local_f3__box4+1
   LDA   __local_f3__p3
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __zpabi_f4__p1_1
   STA   __zpabi_f4__p1_2
   STA   __zpabi_f4__p1_3
   LDA   #<__local_f3__box4
   STA   __zpabi_f4__pp_0
   LDA   #>__local_f3__box4
   STA   __zpabi_f4__pp_1
   LDA   __local_f3__p3
   STA   __zpabi_f4__p1_0
   LDA   g1
   STA   __zpabi_f4__p3_0
   LDA   #$00
   STA   __zpabi_f4__p2_0
   STA   __zpabi_f4__p2_1
   STA   __zpabi_f4__p2_2
   STA   __zpabi_f4__p2_3
   STA   __zpabi_f4__p3_1
   LDX   #$00
   LDA   __local_f3__compound_literal_3
   JSR   f4
   STA   __zpabi_f5__p1_0
   LDA   __local_f3__compound_literal_1
   EOR   __zpabi_f5__p1_0
   CLC
   ADC   __local_f3__box4
   STA   __local_f3__0
   CLC
   ADC   g1
   STA   g1
   LDA   __zpabi_f3__p1_0
   ORA   #$01
   STA   HARGS+2
   LDA   __zpabi_f3__p1_1
   STA   HARGS+3
   LDA   __local_f3__compound_literal_3
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod16
   LDA   __zpabi_f3__p0_0
   ORA   __zpabi_f3__p0_1
   ORA   __zpabi_f3__p0_2
   ORA   __zpabi_f3__p0_3
   BEQ   .and_false@0
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   SEC
   SBC   HARGS+4
   LDA   #$00
   SBC   HARGS+5
   LDA   #$00
   ROL
   STA   __local_f3__compound_literal_0
   LDA   #$00
   BPL   .sx_done@18
   LDA   #$FF
.sx_done@18:
   STA   __local_f3__p3
   LDA   __local_f3__0
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__compound_literal_4
   LDA   g1
   STA   __local_f3__compound_literal_5
   LDA   __local_f3__compound_literal_0
   LDY   #$00
   STA   (__local_f3__1),Y
   LDA   #$00
   INY
   STA   (__local_f3__1),Y
   LDA   __local_f3__p3
   INY
   STA   (__local_f3__1),Y
   INY
   STA   (__local_f3__1),Y
   LDA   __local_f3__compound_literal_4
   INY
   STA   (__local_f3__1),Y
   LDA   __local_f3__compound_literal_5
   INY
   STA   (__local_f3__1),Y
   LDA   #$00
   INY
   STA   (__local_f3__1),Y
   RTS

f2:
   SUBROUTINE

   STA   __zpabi_f4__p1_0
   LDA   g0+1
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_f2__13
   STA   __local_f2__12
   LDA   #$64
   SEC
   SBC   g0
   LDA   #$00
   SBC   g0+1
   LDA   #$00
   SBC   __local_f2__13
   LDA   #$00
   SBC   __local_f2__12
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   f2@run0
   STA   __zpabi_f4__p2_0
   LDA   g1
   SEC
   SBC   __zpabi_f4__p2_0
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   JSR   f2@run0
   STA   __zpabi_f4__p3_0
   LDA   #$00
   STA   __zpabi_f4__p3_1
   LDA   g0
   ORA   g0+1
   ORA   __local_f2__13
   ORA   __local_f2__12
   BEQ   .and_false@2
   LDA   g1
   BEQ   .and_false@2
   LDA   #$01
   STA   __local_f2__3
   LDA   #$00
   BEQ   .and_end@3
.and_false@2:
   LDA   #$00
   STA   __local_f2__3
.and_end@3:
   ORA   #$00
   BPL   .sx_done@24
   LDA   #$FF
.sx_done@24:
   STA   __local_f2__1
   STA   __zpabi_f4__p2_0
   LDA   __local_f2__3
   SEC
   SBC   g0
   LDA   #$00
   SBC   g0+1
   LDA   __local_f2__1
   SBC   __local_f2__13
   LDA   __zpabi_f4__p2_0
   SBC   __local_f2__12
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   ASL
   LDA   #$00
   ROL
   STA   __local_f2__11
   CLC
   ADC   __zpabi_f4__p1_0
   STA   __local_f2__1
   LDA   #$00
   ADC   #$00
   STA   __zpabi_f4__p2_0
   LDA   g0
   CLC
   ADC   __local_f2__1
   STA   __local_f2__10
   LDA   g0+1
   ADC   __zpabi_f4__p2_0
   STA   __local_f2__9
   BCC   .carry_inc@0
   INC   __local_f2__13
   BNE   .carry_inc@0
   INC   __local_f2__12
.carry_inc@0:
   STA   __local_f2__box4+1
   LDA   __local_f2__10
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@0_start:
   LDA   __local_f2__it_0
   SEC
   SBC   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@26
   EOR   #$80
.jcmp_novf@26:
   BMI   .lb_skip@1
   JMP   .loop@0_break
.lb_skip@1:
   LDA   __zpabi_f4__p3_1
   BNE   .thread@0
   LDA   __zpabi_f4__p3_0
   CMP   #$FF
   BEQ   .cmp_true@27
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@28
.cmp_true@27:
   LDA   #$01
.cmp_end@28:
   STA   __local_f2__6
   LDA   __local_f2__10
   SEC
   SBC   __local_f2__11
   LDA   __local_f2__9
   SBC   #$00
   LDA   __local_f2__13
   SBC   #$00
   LDA   __local_f2__12
   SBC   #$00
   BVC   .cmp_novf@30
   EOR   #$80
.cmp_novf@30:
   JSR   f2@run0
   STA   __zpabi_f4__p1_0
   LDA   #$00
   BPL   .sx_done@32
   LDA   #$FF
.sx_done@32:
   STA   __zpabi_f4__p1_2
   LDA   g0+1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   CMP   __local_f2__12
   BNE   .thread@1
   CMP   __local_f2__13
   BNE   .thread@1
   LDA   g0+1
   CMP   __local_f2__9
   BNE   .thread@1
   LDA   g0
   CMP   __local_f2__10
   BEQ   .cmp_true@35
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@36
.cmp_true@35:
   LDA   #$01
.cmp_end@36:
   STA   __zpabi_f4__p2_0
   LDA   #$00
   BPL   .sx_done@39
   LDA   #$FF
.sx_done@39:
   STA   __zpabi_f4__p2_2
   STA   __zpabi_f4__p2_3
   LDA   #<__local_f2__box4
   STA   __zpabi_f4__pp_0
   LDA   #>__local_f2__box4
   STA   __zpabi_f4__pp_1
   LDA   __zpabi_f4__p1_2
   STA   __zpabi_f4__p1_3
   LDA   #$00
   STA   __zpabi_f4__p1_1
   STA   __zpabi_f4__p2_1
   LDX   #$00
   LDA   __local_f2__6
   JSR   f4
   STA   __local_f2__1
   ORA   #$00
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __zpabi_f4__p2_0
   LDA   __local_f2__1
   CLC
   ADC   __local_f2__it_0
   STA   __local_f2__1
   LDA   __zpabi_f4__p2_0
   ADC   __local_f2__it_1
   STA   __zpabi_f4__p2_0
   LDA   __zpabi_f4__p3_0
   CLC
   ADC   __local_f2__1
   STA   __zpabi_f4__p3_0
   LDA   __zpabi_f4__p3_1
   ADC   __zpabi_f4__p2_0
   STA   __zpabi_f4__p3_1
   INC   __local_f2__it_0
   BEQ   .lb_skip@0
   JMP   .loop@0_start
.lb_skip@0:
   INC   __local_f2__it_1
   JMP   .loop@0_start
.loop@0_break:
   LDA   __zpabi_f4__p3_0
   CLC
   ADC   __local_f2__box4
   CLC
   ADC   g1
   STA   g1
   LDA   g0
   SEC
   SBC   __local_f2__10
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

   STA   __local_f1__p0
   ORA   #$00
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   __local_f1__1
   LDA   g1
   AND   __local_f1__p0
   STA   __local_f1__0
   LDA   __zpabi_f1__p1_0
   ORA   __zpabi_f1__p1_1
   BEQ   .and_false@4
   LDA   __local_f1__0
   SEC
   SBC   #$07
   BVC   .jcmp_novf@46
   EOR   #$80
.jcmp_novf@46:
   BPL   .and_end@5
.and_false@4:
.and_end@5:
   LDA   __zpabi_f1__p1_1
   BMI   .sx_neg@47
   LDA   #$00
   BEQ   .sx_done@48
.sx_neg@47:
   LDA   #$FF
.sx_done@48:
   STA   __zpabi_f3__p0_2
   SEC
   LDA   #$00
   SBC   __local_f1__p0
   STA   __zpabi_f3__p1_0
   LDA   #$00
   SBC   __local_f1__1
   STA   __zpabi_f3__p1_1
   LDA   __zpabi_f1__p1_1
   BMI   .sx_neg@49
   LDA   #$00
   BEQ   .sx_done@50
.sx_neg@49:
   LDA   #$FF
.sx_done@50:
   STA   __zpabi_f3__p2_2
   STA   __zpabi_f3__p2_3
   LDA   __zpabi_f1__p1_0
   STA   __zpabi_f3__p0_0
   LDA   __zpabi_f1__p1_1
   STA   __zpabi_f3__p0_1
   LDA   __zpabi_f3__p0_2
   STA   __zpabi_f3__p0_3
   LDA   __zpabi_f1__p1_0
   STA   __zpabi_f3__p2_0
   LDA   __zpabi_f1__p1_1
   STA   __zpabi_f3__p2_1
   LDA   #<__local_f1__addr_%175
   LDX   #>__local_f1__addr_%175
   LDY   #$01
   JSR   f3
   LDA   #$63
   JSR   f2
   LDA   __local_f1__p0
   SEC
   SBC   #$FF
   BVC   .cmp_novf@51
   EOR   #$80
.cmp_novf@51:
   JSR   f2@run0
   RTS

f0:
   SUBROUTINE

   LDA   g0+1
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f0__p3_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f0__p3_1
   STA   HARGS+5
   LDA   __zpabi_f0__p3_2
   STA   HARGS+6
   LDA   __zpabi_f0__p3_3
   STA   HARGS+7
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   JSR   sdivmod32
   LDA   __zpabi_f0__p3_0
   SEC
   SBC   #$E8
   STA   __local_f0__3
   LDA   __zpabi_f0__p3_1
   SBC   #$03
   STA   __local_f0__2
   LDA   __zpabi_f0__p3_2
   SBC   #$00
   STA   __local_f0__1
   LDA   __zpabi_f0__p3_3
   SBC   #$00
   STA   __local_f0__0
   LDA   __local_f0__3
   SEC
   SBC   HARGS+8
   LDA   __local_f0__2
   SBC   HARGS+9
   LDA   __local_f0__1
   SBC   HARGS+10
   LDA   __local_f0__0
   SBC   HARGS+11
   BVC   .cmp_novf@54
   EOR   #$80
.cmp_novf@54:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__0
   LSR
   BCS   .or_true@10
   LDA   __local_f0__0
   BEQ   .or_end@11
.or_true@10:
.or_end@11:
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__4
   INY
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__3
   LDA   #$00
   BPL   .sx_done@56
   LDA   #$FF
.sx_done@56:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __zpabi_f0__p2_3
   CMP   __local_f0__0
   BNE   .thread@2
   LDA   __zpabi_f0__p2_2
   CMP   __local_f0__1
   BNE   .thread@2
   LDA   __zpabi_f0__p2_1
   BNE   .thread@2
   LDA   __zpabi_f0__p2_0
   CMP   g1
   BEQ   .cmp_true@57
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@58
.cmp_true@57:
   LDA   #$01
.cmp_end@58:
   CLC
   ADC   __local_f0__4
   BCC   .carry_inc@1
   INC   __local_f0__3
.carry_inc@1:
   LDY   #$00
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__3
   INY
   STA   (__zpabi_f0__pp_0),Y
   LDA   g0+1
   BMI   .sx_neg@60
   LDA   #$00
   BEQ   .sx_done@61
.sx_neg@60:
   LDA   #$FF
.sx_done@61:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __zpabi_f0__p2_0
   CLC
   SBC   g0
   LDA   __zpabi_f0__p2_1
   SBC   g0+1
   LDA   __zpabi_f0__p2_2
   SBC   __local_f0__1
   LDA   __zpabi_f0__p2_3
   SBC   __local_f0__0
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
   LDA   #$26
   STA   __zpabi_f0__p0_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   LDA   #$47
   STA   __zpabi_f0__p2_0
   LDA   #$00
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p3_1
   STA   __zpabi_f0__p3_2
   STA   __zpabi_f0__p3_3
   LDA   #$9D
   STA   __zpabi_f0__p3_0
   LDA   #<__local_main__mbox
   STA   __zpabi_f0__pp_0
   LDA   #>__local_main__mbox
   STA   __zpabi_f0__pp_1
   LDA   #$E4
   JSR   f0
   DC.B  $48, $45, $4C, $4C, $4F, $00
   STA   __local_main__8
   ORA   #$00
   BMI   .sx_neg@62
   LDA   #$00
   BEQ   .sx_done@63
.sx_neg@62:
   LDA   #$FF
.sx_done@63:
   STA   __local_main__7
   STA   __local_main__6
   STA   __local_main__5
   LDA   g0+1
   BMI   .sx_neg@64
   LDA   #$00
   BEQ   .sx_done@65
.sx_neg@64:
   LDA   #$FF
.sx_done@65:
   STA   __local_main__1
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__8
   EOR   __local_main__3
   STA   __local_main__3
   LDA   __local_main__7
   EOR   g0+1
   STA   __local_main__2
   LDA   __local_main__6
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__5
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
   LDA   #$A3
   STA   g0
   LDA   #$B1
   STA   g1
   RTS
