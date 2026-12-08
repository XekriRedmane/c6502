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
__local_f1__0	EQU	$9C
__local_f1__1	EQU	$9D
__local_f1__pc	EQU	$9E
__local_f1__5	EQU	$A2
__local_f1__8	EQU	$A5
__local_f1__p0	EQU	$A6
__local_f1__addr_%201	EQU	$A7
__local_f2__1	EQU	$AF
__local_f3__pc	EQU	$AF
__local_f2__2	EQU	$B0
__local_f3__compound_literal_4	EQU	$B0
__local_f2__3	EQU	$B1
__local_f3__compound_literal_1	EQU	$B1
__local_f2__pc	EQU	$B2
__local_f3__compound_literal_3	EQU	$B2
__local_f3__p3	EQU	$B3
__local_f3__compound_literal_0	EQU	$B4
__local_f2__5	EQU	$B5
__local_f3__0	EQU	$B5
__local_f3__1	EQU	$B6
__local_f3__box4	EQU	$B7
__local_f2__it_1	EQU	$B8
__local_f2__it_0	EQU	$B9
__local_f2__8	EQU	$BA
__local_f2__9	EQU	$BB
__local_f2__10	EQU	$BC
__local_f2__11	EQU	$BD
__local_f2__12	EQU	$BE
__local_f2__box4	EQU	$BF
__local_f4__p0	EQU	$C3
__local_f5__p0_0	EQU	$C5
__local_f5__0	EQU	$C6
__local_f5__pc	EQU	$C7

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__p3_2,__zpabi_f0__p3_3,__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4 indirect=false in_cycle=false param_regs=,,A,,,,,,,,,,,S,S
; def f1 params=__zpabi_f1__pc,__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__0,__local_f1__1,__local_f1__pc,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__p0,__local_f1__addr_%201,__local_f1__10,__local_f1__11,__local_f1__12,__local_f1__13,__local_f1__14,__local_f1__15 indirect=false in_cycle=false param_regs=C,A,,
; def f2 params=__zpabi_f2__pc,__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__pc,__local_f2__py,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__it_1,__local_f2__it_0,__local_f2__8,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__box4,__local_f2__14 indirect=false in_cycle=false param_regs=C,A
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__pc,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p2_2,__zpabi_f3__p2_3,__zpabi_f3__p3 locals=__local_f3__compound_literal_6,__local_f3__pc,__local_f3__compound_literal_4,__local_f3__compound_literal_1,__local_f3__compound_literal_3,__local_f3__p3,__local_f3__compound_literal_0,__local_f3__0,__local_f3__1,__local_f3__box4,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__6 indirect=false in_cycle=false param_regs=A,X,,,,,C,,,,,,,Y
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p1_2,__zpabi_f4__p1_3,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3,__zpabi_f4__p3_0,__zpabi_f4__p3_1 locals=__local_f4__0,__local_f4__1,__local_f4__p0 indirect=false in_cycle=false param_regs=,,A,X,,,,,,,,,,
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p1_0,__zpabi_f5__p1_1,__zpabi_f5__p1_2,__zpabi_f5__p1_3,__zpabi_f5__pc locals=__local_f5__p0_1,__local_f5__p0_0,__local_f5__0,__local_f5__pc,__local_f5__1,__local_f5__2 indirect=false in_cycle=false param_regs=A,X,,,,,C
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
; item f3@run0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f2@run1 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$B1 weight=21
; zp g0 size=2 at=auto def=true init=$A3,$00 weight=17
; runtime hargs_size=32 hargs_need=9
; @zp-link-meta-end

f5:
   SUBROUTINE

   STA   __local_f5__p0_0
   LDA   #$00
   ROL
   STA   __local_f5__pc
   LDA   __zpabi_f5__p1_3
   BNE   .cmp_true@0
   LDA   __zpabi_f5__p1_2
   BNE   .cmp_true@0
   LDA   __zpabi_f5__p1_1
   BNE   .cmp_true@0
   LDA   __zpabi_f5__p1_0
   CMP   g1
   BNE   .cmp_true@0
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   STA   __local_f5__0
   LDA   __local_f5__pc
   BNE   .cond_end@1
   LDA   #$00
   STA   __local_f5__p0_0
.cond_end@1:
   LDA   __local_f5__0
   CLC
   ADC   __local_f5__p0_0
   STA   __local_f5__p0_0
   LDA   g1
   ORA   #$01
   STA   HARGS+1
   LDA   g1
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   STA   __local_f5__0
   LDA   g1
   CLC
   ADC   __local_f5__p0_0
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   LSR   __local_f5__0
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   __local_f5__0
   BEQ   .cmp_end@5
   LDA   #$01
.cmp_end@5:
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__p0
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
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDX   __zpabi_f4__p1_1
   LDA   __zpabi_f4__p1_0
   SEC
   JSR   f5
   LDA   __local_f4__p0
   AND   __local_f4__p0
   CLC
   ADC   __zpabi_f4__p2_0
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__0
   STX   __local_f3__1
   STY   __local_f3__p3
   LDA   __zpabi_f3__p0_0
   ORA   g0
   STA   __local_f3__compound_literal_3
   BCC   .cond_else@2
   LDA   #$FF
   CLC
   SBC   __zpabi_f3__p2_0
   LDA   #$7F
   SBC   __zpabi_f3__p2_1
   LDA   #$00
   SBC   __zpabi_f3__p2_2
   LDA   #$00
   SBC   __zpabi_f3__p2_3
   LDA   #$00
   ROL
   STA   __zpabi_f5__p1_0
   JMP   .cond_end@3
.cond_else@2:
   LDY   #$07
   STY   __zpabi_f5__p1_0
.cond_end@3:
   LDA   __local_f3__compound_literal_3
   CLC
   ADC   __zpabi_f5__p1_0
   STA   __local_f3__pc
   LDA   __zpabi_f3__p0_0
   CMP   #$01
   LDA   __zpabi_f3__p0_1
   SBC   #$00
   LDA   __zpabi_f3__p0_2
   SBC   #$00
   LDA   __zpabi_f3__p0_3
   SBC   #$00
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   JSR   f3@run0
   STA   __zpabi_f5__p1_0
   LDA   #$00
   BPL   .sx_done@12
   LDA   #$FF
.sx_done@12:
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDA   #$00
   STA   __zpabi_f5__p1_1
   LDX   #$00
   LDA   __local_f3__compound_literal_3
   CLC
   JSR   f5
   STA   __zpabi_f5__p1_0
   LDA   __local_f3__pc
   EOR   __zpabi_f5__p1_0
   STA   __local_f3__compound_literal_1
   STA   __local_f3__box4
   LDA   #$00
   STA   __local_f3__box4+1
   LDA   __local_f3__p3
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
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
   STA   __local_f3__compound_literal_4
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
   BEQ   .and_false@4
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
   CMP   HARGS+4
   LDA   #$00
   ROL
   STA   __local_f3__compound_literal_0
   LDA   #$00
   BPL   .sx_done@16
   LDA   #$FF
.sx_done@16:
   STA   __local_f3__p3
   LDA   __local_f3__compound_literal_4
   JSR   f3@run0
   STA   __local_f3__compound_literal_4
   LDA   g1
   STA   __local_f3__pc
   LDA   __local_f3__compound_literal_0
   LDY   #$00
   STA   (__local_f3__0),Y
   LDA   #$00
   INY
   STA   (__local_f3__0),Y
   LDA   __local_f3__p3
   INY
   STA   (__local_f3__0),Y
   INY
   STA   (__local_f3__0),Y
   LDA   __local_f3__compound_literal_4
   INY
   STA   (__local_f3__0),Y
   LDA   __local_f3__pc
   INY
   STA   (__local_f3__0),Y
   LDA   #$00
   INY
   STA   (__local_f3__0),Y
   RTS

f3@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   RTS

f2:
   SUBROUTINE

   STA   __zpabi_f4__p1_2
   LDA   #$00
   ROL
   STA   __local_f2__pc
   LDA   g0+1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_f2__12
   STA   __local_f2__11
   LDA   #$64
   JSR   f2@run1
   SBC   __local_f2__12
   LDA   #$00
   SBC   __local_f2__11
   BVC   .cmp_novf@19
   EOR   #$80
.cmp_novf@19:
   ASL
   LDA   g1
   SBC   #$00
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@20
   EOR   #$80
.cmp_novf@20:
   JSR   f3@run0
   EOR   #$01
   STA   __zpabi_f4__p3_0
   LDA   #$00
   STA   __zpabi_f4__p3_1
   LDA   g0
   ORA   g0+1
   ORA   __local_f2__12
   ORA   __local_f2__11
   BEQ   .and_false@6
   LDA   g1
   BEQ   .and_false@6
   LDA   #$01
   BNE   .and_end@7
.and_false@6:
   LDA   #$00
.and_end@7:
   JSR   f2@run1
   SBC   __local_f2__12
   LDA   #$00
   SBC   __local_f2__11
   BVC   .cmp_novf@21
   EOR   #$80
.cmp_novf@21:
   JSR   f3@run0
   STA   __local_f2__10
   CLC
   ADC   __zpabi_f4__p1_2
   STA   __local_f2__1
   LDA   #$00
   ADC   #$00
   STA   __zpabi_f4__p2_0
   LDA   g0
   CLC
   ADC   __local_f2__1
   STA   __local_f2__3
   LDA   g0+1
   ADC   __zpabi_f4__p2_0
   STA   __local_f2__2
   BCC   .carry_inc@0
   INC   __local_f2__12
   BNE   .carry_inc@0
   INC   __local_f2__11
.carry_inc@0:
   LDA   __local_f2__pc
   BEQ   .cond_else@8
   LDA   #$02
   CLC
   ADC   g1
   STA   __local_f2__1
   LDA   #$00
   ADC   #$00
   JMP   .cond_end@9
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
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
   BNE   .loop@0_start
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
   SBC   __local_f2__9
   RTS
.cond_else@8:
   LDA   #$07
   STA   __local_f2__1
   LDA   #$00
.cond_end@9:
   STA   __zpabi_f4__p2_0
   LDA   __local_f2__3
   CLC
   ADC   __local_f2__1
   STA   __local_f2__9
   LDA   __local_f2__2
   ADC   __zpabi_f4__p2_0
   STA   __local_f2__8
   BCC   .carry_inc@1
   INC   __local_f2__12
   BNE   .carry_inc@1
   INC   __local_f2__11
.carry_inc@1:
   STA   __local_f2__box4+1
   LDA   __local_f2__9
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@0_start:
   LDA   __local_f2__it_0
   CMP   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BPL   .loop@0_break
   LDA   __zpabi_f4__p3_1
   BNE   .thread@0
   LDA   __zpabi_f4__p3_0
   CMP   #$FF
   BEQ   .cmp_true@23
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   STA   __local_f2__5
   LDA   __local_f2__9
   CMP   __local_f2__10
   LDA   __local_f2__8
   SBC   #$00
   LDA   __local_f2__12
   SBC   #$00
   LDA   __local_f2__11
   SBC   #$00
   BVC   .cmp_novf@26
   EOR   #$80
.cmp_novf@26:
   JSR   f3@run0
   EOR   #$01
   STA   __zpabi_f4__p1_0
   LDA   #$00
   BPL   .sx_done@28
   LDA   #$FF
.sx_done@28:
   STA   __zpabi_f4__p1_2
   LDA   g0+1
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   CMP   __local_f2__11
   BNE   .thread@1
   CMP   __local_f2__12
   BNE   .thread@1
   LDA   g0+1
   CMP   __local_f2__8
   BNE   .thread@1
   LDA   g0
   CMP   __local_f2__9
   BEQ   .cmp_true@31
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   STA   __zpabi_f4__p2_0
   LDA   #$00
   BPL   .sx_done@35
   LDA   #$FF
.sx_done@35:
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
   LDA   __local_f2__5
   JSR   f4
   STA   __local_f2__1
   ORA   #$00
   BPL   .lb_skip@0
   JMP   .sx_neg@36
.lb_skip@0:
   LDA   #$00
   JMP   .sx_done@37

f2@run1:
   SUBROUTINE

   CMP   g0
   LDA   #$00
   SBC   g0+1
   LDA   #$00
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0
   LDA   #$00
   ROL
   STA   __local_f1__pc
   LDA   __local_f1__p0
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __zpabi_f3__p2_2
   LDA   g1
   AND   __local_f1__p0
   STA   __local_f1__0
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   __local_f1__1
   LDA   __local_f1__pc
   BEQ   .cond_else@14
   LDA   g1
   CMP   g1
   LDA   #$00
   ROL
   JMP   .cond_end@15
.cond_else@14:
   LDA   #$07
.cond_end@15:
   STA   __local_f1__pc
   LDA   #$FF
   CLC
   ADC   __local_f1__pc
   STA   __local_f1__8
   LDA   __zpabi_f1__p1_1
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   __zpabi_f3__p0_2
   LDA   __zpabi_f1__p1_0
   AND   #$07
   TAX
   BEQ   .shift_done@47
.shift_loop@46:
   ASL   __local_f1__0
   ROL   __local_f1__1
   DEX
   BNE   .shift_loop@46
.shift_done@47:
   LDA   #$11
   CMP   __local_f1__0
   LDA   #$00
   SBC   __local_f1__1
   BVC   .cmp_novf@48
   EOR   #$80
.cmp_novf@48:
   JSR   f3@run0
   STA   __local_f1__5
   SEC
   LDA   #$00
   SBC   __local_f1__p0
   STA   __zpabi_f3__p1_0
   LDA   #$00
   SBC   __zpabi_f3__p2_2
   STA   __zpabi_f3__p1_1
   LDA   __zpabi_f1__p1_1
   BMI   .sx_neg@49
   LDA   #$00
   BEQ   .sx_done@50
.sx_neg@49:
   LDA   #$FF
.sx_done@50:
   STA   __zpabi_f3__p2_2
   LDA   __local_f1__8
   BNE   .or_true@16
   LDA   __local_f1__p0
   BNE   .or_true@16
   LDY   #$00
   BEQ   .or_end@17
.or_true@16:
   LDY   #$01
.or_end@17:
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
   LDA   __zpabi_f3__p2_2
   STA   __zpabi_f3__p2_3
   LDA   __local_f1__5
   LSR
   LDA   #<__local_f1__addr_%201
   LDX   #>__local_f1__addr_%201
   JSR   f3
   PHP
   SEI
   LDA   #$64
   CLC
   ADC   __local_f1__8
   CLC
   JSR   f2
   PLP
   LDA   __local_f1__p0
   SEC
   SBC   __local_f1__8
   BVC   .cmp_novf@51
   EOR   #$80
.cmp_novf@51:
   JSR   f3@run0
   EOR   #$01
   RTS

f0:
   SUBROUTINE

   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__2
   INY
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__1
   LDA   __zpabi_f0__p2_3
   BNE   .thread@2
   LDA   __zpabi_f0__p2_2
   BNE   .thread@2
   LDA   __zpabi_f0__p2_1
   BNE   .thread@2
   LDA   __zpabi_f0__p2_0
   CMP   g1
   BEQ   .cmp_true@52
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@53
.cmp_true@52:
   LDA   #$01
.cmp_end@53:
   CLC
   ADC   __local_f0__2
   BCC   .carry_inc@2
   INC   __local_f0__1
.carry_inc@2:
   DEY
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   INY
   STA   (__zpabi_f0__pp_0),Y
   LDA   g0+1
   BMI   .sx_neg@55
   LDA   #$00
   BEQ   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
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
   BMI   .sx_neg@57
   LDA   #$00
   BEQ   .sx_done@58
.sx_neg@57:
   LDA   #$FF
.sx_done@58:
   STA   __local_main__7
   STA   __local_main__6
   STA   __local_main__5
   LDA   g0+1
   BMI   .sx_neg@59
   LDA   #$00
   BEQ   .sx_done@60
.sx_neg@59:
   LDA   #$FF
.sx_done@60:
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
   LDA   #$A3
   STA   g0
   LDA   #$B1
   STA   g1
   RTS
