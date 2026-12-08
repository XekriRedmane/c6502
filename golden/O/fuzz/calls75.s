SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__local_f3__0	EQU	$80
__zpabi_f0__p1_0	EQU	$80
__zpabi_f1__p0_0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__zpabi_f0__p1_1	EQU	$81
__zpabi_f1__p0_1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__zpabi_f0__p1_2	EQU	$82
__zpabi_f2__p0_2	EQU	$82
__local_f3__3	EQU	$83
__zpabi_f0__p1_3	EQU	$83
__zpabi_f2__p0_3	EQU	$83
__local_f3__4	EQU	$84
__local_main__0	EQU	$84
__zpabi_f4__p0_0	EQU	$84
__local_f3__5	EQU	$85
__local_main__1	EQU	$85
__zpabi_f4__p0_1	EQU	$85
__local_f3__box5	EQU	$86
__local_main__2	EQU	$86
__zpabi_f4__p0_2	EQU	$86
__local_main__3	EQU	$87
__zpabi_f4__p0_3	EQU	$87
__zpabi_f4__p1_0	EQU	$88
__zpabi_f4__p1_1	EQU	$89
__zpabi_f2__p1_0	EQU	$8A
__zpabi_f4__p2_0	EQU	$8A
__zpabi_f2__p1_1	EQU	$8B
__zpabi_f4__p2_1	EQU	$8B
__zpabi_f2__p1_2	EQU	$8C
__zpabi_f4__p2_2	EQU	$8C
__zpabi_f2__p1_3	EQU	$8D
__zpabi_f4__p2_3	EQU	$8D
__zpabi_f5__p0_0	EQU	$8E
__zpabi_f5__p0_1	EQU	$8F
__local_f0__0	EQU	$90
__zpabi_f5__p1_0	EQU	$90
__local_f0__l0_3	EQU	$91
__zpabi_f5__p1_1	EQU	$91
__local_f0__l0_2	EQU	$92
__zpabi_f5__p1_2	EQU	$92
__local_f0__l0_0	EQU	$93
__zpabi_f5__p1_3	EQU	$93
__local_f0__l2	EQU	$94
__local_f2__0	EQU	$94
__local_f0__1	EQU	$95
__local_f2__l0_3	EQU	$95
__local_f0__2	EQU	$96
__local_f0__3	EQU	$97
__local_f0__4	EQU	$98
__local_f2__l0_2	EQU	$98
__local_f0__5	EQU	$99
__local_f2__l0_1	EQU	$99
__local_f0__6	EQU	$9A
__local_f2__l0_0	EQU	$9A
__local_f0__7	EQU	$9B
__local_f2__ps	EQU	$9B
__local_f0__ps	EQU	$9C
__local_f2__3	EQU	$9C
__local_f0__8	EQU	$9D
__local_f2__box4	EQU	$9D
__local_f0__pc	EQU	$9E
__local_f0__p0	EQU	$9F
__local_f4__pp	EQU	$A2
__local_f4__2	EQU	$A3
__local_f4__it_1	EQU	$A4
__local_f4__it_0	EQU	$A5
__local_f4__l3	EQU	$A6
__local_f4__box5	EQU	$A7
__local_f5__0	EQU	$AA
__local_f5__1	EQU	$AB
__local_f5__pp	EQU	$AC
__local_f5__2	EQU	$AD

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pc,__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__l0_3,__local_f0__l0_2,__local_f0__l0_0,__local_f0__l2,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__ps,__local_f0__8,__local_f0__pc,__local_f0__p0 indirect=false in_cycle=false param_regs=C,A,,,,,S,S
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__0 indirect=false in_cycle=false param_regs=,,A,X carry=true
; def f2 params=__zpabi_f2__ps_0,__zpabi_f2__ps_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3 locals=__local_f2__0,__local_f2__l0_3,__local_f2__1,__local_f2__2,__local_f2__l0_2,__local_f2__l0_1,__local_f2__l0_0,__local_f2__ps,__local_f2__3,__local_f2__box4,__local_f2__5 indirect=false in_cycle=false param_regs=S,S,,,,,,,, carry=true
; def f3 params= locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__box5,__local_f3__7 indirect=false in_cycle=false
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p0_2,__zpabi_f4__p0_3,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3,__zpabi_f4__p3 locals=__local_f4__t0,__local_f4__0,__local_f4__1,__local_f4__pp,__local_f4__2,__local_f4__it_1,__local_f4__it_0,__local_f4__l3,__local_f4__box5,__local_f4__4 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,,Y
; def f5 params=__zpabi_f5__pp_0,__zpabi_f5__pp_1,__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p1_0,__zpabi_f5__p1_1,__zpabi_f5__p1_2,__zpabi_f5__p1_3 locals=__local_f5__r,__local_f5__0,__local_f5__1,__local_f5__pp,__local_f5__2 indirect=false in_cycle=false param_regs=A,X,,,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11 indirect=false in_cycle=false
; call f2 -> f4
; call f3 -> f5
; call f4 -> f5
; call main -> f0
; share member=f2:__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3 member=f4:__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3 live=f2:f4 forward=f2>f4
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$BA weight=19
; zp g0 size=2 at=auto def=true init=$74,$00 weight=10
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f5:
   SUBROUTINE

   STA   __local_f5__pp
   STX   __local_f5__2
   LDA   g0
   ORA   g0+1
   BEQ   .f5@jthread@0
   LDA   g2
   ORA   g2+1
   ORA   g2+2
   ORA   g2+3
   BNE   .or_true@2
.f5@jthread@0:
   LDA   g1
   BEQ   .f5@ssa_block@8
   LDA   __zpabi_f5__p0_0
   ORA   __zpabi_f5__p0_1
   BNE   .or_true@2
.f5@ssa_block@8:
   LDA   #$00
   BEQ   .or_end@3
.or_true@2:
   LDA   #$01
.or_end@3:
   STA   __local_f5__1
   LDY   #$01
   LDA   (__local_f5__pp),Y
   STA   __local_f5__0
   DEY
   LDA   (__local_f5__pp),Y
   CLC
   ADC   __local_f5__1
   BCC   .carry_inc@0
   INC   __local_f5__0
.carry_inc@0:
   STA   (__local_f5__pp),Y
   LDA   __local_f5__0
   INY
   STA   (__local_f5__pp),Y
   LDA   #$01
   CMP   __zpabi_f5__p1_0
   LDA   #$00
   SBC   __zpabi_f5__p1_1
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   STA   __local_f5__1
   LDA   #$00
   BPL   .sx_done@2
   LDA   #$FF
.sx_done@2:
   CMP   g2+3
   BNE   .cmp_true@3
   CMP   g2+2
   BNE   .cmp_true@3
   LDA   #$00
   CMP   g2+1
   BNE   .cmp_true@3
   LDA   __local_f5__1
   CMP   g2
   BNE   .cmp_true@3
   LDA   #$00
   RTS
.cmp_true@3:
   LDA   #$01
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__pp
   STX   __local_f4__2
   LDA   #$64
   CLC
   SBC   __zpabi_f4__p0_0
   LDA   #$00
   SBC   __zpabi_f4__p0_1
   LDA   #$00
   SBC   __zpabi_f4__p0_2
   LDA   #$00
   SBC   __zpabi_f4__p0_3
   LDA   #$00
   ROL
   ORA   g1
   STA   __local_f4__l3
   LDY   #$00
   LDA   (__local_f4__pp),Y
   STA   __zpabi_f5__p0_0
   INY
   LDA   (__local_f4__pp),Y
   STA   __zpabi_f5__p1_0
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@6
   LDA   #$FF
   CMP   g0
   BNE   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   CLC
   ADC   __zpabi_f5__p0_0
   BCC   .carry_inc@1
   INC   __zpabi_f5__p1_0
.carry_inc@1:
   DEY
   STA   (__local_f4__pp),Y
   LDA   __zpabi_f5__p1_0
   INY
   STA   (__local_f4__pp),Y
   LDA   #$01
   STA   __local_f4__box5
   LDA   #$00
   STA   __local_f4__box5+1
   STA   __local_f4__it_0
   DEY
   STY   __local_f4__it_1
.loop@0_start:
   LDA   __local_f4__it_0
   CMP   #$03
   LDA   __local_f4__it_1
   SBC   #$00
   BVC   .jcmp_novf@9
   EOR   #$80
.jcmp_novf@9:
   BPL   .loop@0_break
   LDA   #$01
   CLC
   SBC   __zpabi_f4__p2_0
   LDA   #$00
   SBC   __zpabi_f4__p2_1
   LDA   #$00
   SBC   __zpabi_f4__p2_2
   LDA   #$00
   SBC   __zpabi_f4__p2_3
   LDA   #$00
   ROL
   STA   __zpabi_f5__p0_0
   LDA   __local_f4__l3
   BEQ   .and_false@12
   LDA   #$01
   BNE   .and_end@13
.and_false@12:
   LDA   #$00
.and_end@13:
   STA   __zpabi_f5__p1_0
   LDA   #$00
   STA   __zpabi_f5__p0_1
   STA   __zpabi_f5__p1_1
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDX   #>__local_f4__box5
   LDA   #<__local_f4__box5
   JSR   f5
   CLC
   ADC   __local_f4__it_0
   CLC
   ADC   __local_f4__l3
   STA   __local_f4__l3
   INC   __local_f4__it_0
   BNE   .loop@0_start
   INC   __local_f4__it_1
   JMP   .loop@0_start
.loop@0_break:
   LDA   __zpabi_f4__p2_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f4__p2_1
   STA   HARGS+5
   LDA   __zpabi_f4__p2_2
   STA   HARGS+6
   LDA   __zpabi_f4__p2_3
   STA   HARGS+7
   LDA   #$64
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDX   #$03
.f4@reroll@0:
   LDA   HARGS+12,X
   STA   HARGS+8,X
   DEX
   BPL   .f4@reroll@0
   RTS

f3:
   SUBROUTINE

   LDA   g1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __zpabi_f5__p0_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __zpabi_f5__p1_0
   TAY
   LDA   g1
   CMP   g2
   LDA   __zpabi_f5__p0_1
   SBC   g2+1
   LDA   __zpabi_f5__p1_0
   SBC   g2+2
   TYA
   SBC   g2+3
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f3__box5
   LDA   #$00
   STA   __local_f3__box5+1
   LDA   g1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __zpabi_f5__p0_1
   LDA   g0
   ORA   g0+1
   BNE   .or_true@14
   LDA   #$00
   BEQ   .or_end@15
.or_true@14:
   LDA   #$01
.or_end@15:
   STA   __zpabi_f5__p1_0
   LDA   g1
   STA   __zpabi_f5__p0_0
   LDA   #$00
   STA   __zpabi_f5__p1_1
   STA   __zpabi_f5__p1_2
   STA   __zpabi_f5__p1_3
   LDX   #>__local_f3__box5
   LDA   #<__local_f3__box5
   JSR   f5
   LDA   g1
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __zpabi_f5__p0_1
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __zpabi_f5__p1_0
   TAY
   LDA   g1
   AND   g2
   STA   __local_f3__5
   LDA   __zpabi_f5__p0_1
   AND   g2+1
   STA   __local_f3__4
   LDA   __zpabi_f5__p1_0
   AND   g2+2
   STA   __local_f3__3
   TYA
   AND   g2+3
   STA   __zpabi_f5__p0_1
   LDA   g1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_f3__0
   LDA   g1
   ORA   #$01
   STA   __zpabi_f5__p1_0
   LDA   __local_f3__0
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_f3__5
   STA   HARGS
   LDA   __local_f3__4
   STA   HARGS+1
   LDA   __local_f3__3
   STA   HARGS+2
   LDA   __zpabi_f5__p0_1
   STA   HARGS+3
   LDA   __zpabi_f5__p1_0
   STA   HARGS+4
   LDA   __local_f3__0
   STA   HARGS+5
   JSR   sdivmod32
   LDX   HARGS+9
   LDA   HARGS+8
   RTS

f2:
   SUBROUTINE

   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__3
   INC   __local_f2__ps
   BNE   .pull@25
   INC   __local_f2__3
.pull@25:
   LDA   g0
   CMP   __zpabi_f2__p0_0
   LDA   g0+1
   SBC   __zpabi_f2__p0_1
   LDA   #$00
   SBC   __zpabi_f2__p0_2
   LDA   #$00
   SBC   __zpabi_f2__p0_3
   BVC   .cmp_novf@26
   EOR   #$80
.cmp_novf@26:
   ASL
   LDA   #$07
   SBC   #$00
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   LDA   #$00
   ROL
   STA   __local_f2__l0_0
   LDA   #$00
   BPL   .sx_done@29
   LDA   #$FF
.sx_done@29:
   STA   __local_f2__l0_2
   STA   __local_f2__l0_3
   LDA   #$00
   STA   __local_f2__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f2@rot@1:
   LDA   __local_f2__l0_0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l0_0
   BCC   .carry_inc@2
   INC   __local_f2__l0_1
   BNE   .carry_inc@2
   INC   __local_f2__l0_2
   BNE   .carry_inc@2
   INC   __local_f2__l0_3
.carry_inc@2:
   INC   __local_f2__ps
   BNE   .loop@1_start
   INC   __local_f2__3
.loop@1_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__0
   BNE   .f2@rot@1
   LDA   __local_f2__l0_0
   STA   __local_f2__box4
   LDA   __local_f2__l0_1
   STA   __local_f2__box4+1
   LDA   __local_f2__l0_0
   ORA   __local_f2__l0_1
   ORA   __local_f2__l0_2
   ORA   __local_f2__l0_3
   BEQ   .and_false@16
   LDA   #$01
   BNE   .and_end@17
.and_false@16:
   LDA   #$00
.and_end@17:
   STA   __zpabi_f4__p1_0
   LDY   g0
   LDA   #$02
   STA   __zpabi_f4__p0_0
   LDA   #$00
   STA   __zpabi_f4__p0_1
   STA   __zpabi_f4__p0_2
   STA   __zpabi_f4__p0_3
   STA   __zpabi_f4__p1_1
   LDA   #<__local_f2__box4
   LDX   #>__local_f2__box4
   JSR   f4
   LDA   __local_f2__box4
   STA   __local_f2__l0_3
   LDA   __local_f2__l0_0
   EOR   HARGS+8
   CLC
   ADC   __local_f2__l0_3
   CLC
   ADC   g1
   STA   g1
   LDA   __zpabi_f4__p2_0
   AND   #$64
   BEQ   .cmp_end@32
   LDA   #$01
.cmp_end@32:
   STA   __local_f2__0
   LDA   __local_f2__3
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   __local_f2__0
   CMP   #$01
   RTS

f1:
   SUBROUTINE

   LDA   g1
   BEQ   .cmp_end@33
   SEC
   RTS
.cmp_end@33:
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0
   LDA   #$00
   ROL
   STA   __local_f0__pc
   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__8
   INC   __local_f0__ps
   BNE   .pull@34
   INC   __local_f0__8
.pull@34:
   LDA   g2
   CLC
   ADC   #$01
   PHA
   LDA   g2+1
   ADC   #$00
   STA   __local_f0__2
   LDA   g2+2
   ADC   #$00
   STA   __local_f0__1
   LDA   g2+3
   ADC   #$00
   STA   __local_f0__l2
   LDA   __zpabi_f0__p1_0
   AND   #$07
   STA   HARGS+4
   LDA   __zpabi_f0__p1_0
   STA   HARGS
   LDA   __zpabi_f0__p1_1
   STA   HARGS+1
   LDA   __zpabi_f0__p1_2
   STA   HARGS+2
   LDA   __zpabi_f0__p1_3
   STA   HARGS+3
   JSR   asl32
   PLA
   ORA   HARGS+5
   STA   __local_f0__7
   LDA   __local_f0__2
   ORA   HARGS+6
   STA   __local_f0__6
   LDA   __local_f0__1
   ORA   HARGS+7
   STA   __local_f0__5
   LDA   __local_f0__l2
   ORA   HARGS+8
   STA   __local_f0__4
   LDA   __local_f0__p0
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   HARGS+1
   LDA   g0
   ORA   #$01
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   LDA   __local_f0__p0
   STA   HARGS
   JSR   udivmod16
   LDA   __local_f0__7
   CMP   HARGS+6
   LDA   __local_f0__6
   SBC   HARGS+7
   LDA   __local_f0__5
   SBC   #$00
   LDA   __local_f0__4
   SBC   #$00
   BVC   .cmp_novf@37
   EOR   #$80
.cmp_novf@37:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f0__3
   LDA   #$00
   BPL   .sx_done@39
   LDA   #$FF
.sx_done@39:
   STA   __local_f0__2
   STA   __local_f0__1
   LDA   __local_f0__pc
   BEQ   .cond_else@18
   LDA   g1
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __local_f0__l0_2
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   TAY
   TAX
   LDA   g1
   EOR   __local_f0__3
   STA   __local_f0__l0_0
   TYA
   EOR   __local_f0__2
   STA   __local_f0__l0_3
   TXA
   EOR   __local_f0__1
   JMP   .cond_end@19
.cond_else@18:
   LDA   #$08
   STA   __local_f0__l0_0
   LDA   #$00
   STA   __local_f0__l0_2
   STA   __local_f0__l0_3
.cond_end@19:
   STA   __local_f0__0
   LDA   __local_f0__7
   CLC
   ADC   __local_f0__l0_0
   STA   __local_f0__l0_0
   LDA   __local_f0__6
   ADC   __local_f0__l0_2
   TAX
   LDA   __local_f0__5
   ADC   __local_f0__l0_3
   STA   __local_f0__l0_2
   LDA   __local_f0__4
   ADC   __local_f0__0
   STA   __local_f0__l0_3
   LDY   #$00
   BEQ   .loop@2_start
.f0@rot@2:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l0_0
   BCC   .carry_inc@3
   INX
   BNE   .carry_inc@3
   INC   __local_f0__l0_2
   BNE   .carry_inc@3
   INC   __local_f0__l0_3
.carry_inc@3:
   INC   __local_f0__ps
   BNE   .loop@2_start
   INC   __local_f0__8
.loop@2_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__0
   BNE   .f0@rot@2
   LDA   g1
   CMP   g1
   BNE   .cmp_true@44
   TYA
   JMP   .cmp_end@45
.cmp_true@44:
   LDA   #$01
.cmp_end@45:
   STA   __local_f0__0
   TYA
   BPL   .sx_done@47
   LDA   #$FF
.sx_done@47:
   STA   HARGS+2
   STA   HARGS+3
   LDA   g2
   ORA   #$01
   STA   HARGS+4
   LDX   #$02
.f0@reroll@0:
   LDA   g2+1,X
   STA   HARGS+5,X
   DEX
   BPL   .f0@reroll@0
   LDA   __local_f0__0
   STA   HARGS
   STY   HARGS+1
   JSR   sdivmod32
   LDX   #$03
.f0@reroll@1:
   LDA   HARGS+12,X
   STA   HARGS+8,X
   DEX
   BPL   .f0@reroll@1
   LDA   __local_f0__8
   PHA
   LDA   __local_f0__ps
   PHA
   RTS

main:
   SUBROUTINE

   LDA   #$91
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDA   #$22
   CLC
   JSR   f0
   DC.B  $41, $00
   LDA   g1
   BMI   .sx_neg@48
   LDA   #$00
   BEQ   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   TAY
   LDA   g0+1
   EOR   __local_main__2
   TAX
   LDA   #$00
   EOR   __local_main__1
   PHA
   LDA   #$00
   EOR   __local_main__0
   STA   __local_main__0
   TYA
   EOR   g2
   STA   __local_main__3
   TXA
   EOR   g2+1
   STA   __local_main__2
   PLA
   EOR   g2+2
   STA   __local_main__1
   LDA   __local_main__0
   EOR   g2+3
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

g2:
   DC.L  $000000AC

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   LDA   #$74
   STA   g0
   LDA   #$BA
   STA   g1
   RTS
