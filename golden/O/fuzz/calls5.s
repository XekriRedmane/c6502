SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_main__0	EQU	$80
__zpabi_f2__p0	EQU	$80
__local_main__1	EQU	$81
__zpabi_f2__p2_0	EQU	$81
__local_main__2	EQU	$82
__zpabi_f2__p2_1	EQU	$82
__local_main__3	EQU	$83
__zpabi_f2__p2_2	EQU	$83
__zpabi_f2__p2_3	EQU	$84
__zpabi_f2__p3	EQU	$85
__zpabi_f3__p1	EQU	$86
__zpabi_f4__pp_0	EQU	$87
__local_main__8	EQU	$88
__zpabi_f4__pp_1	EQU	$88
__local_main__9	EQU	$89
__zpabi_f4__py	EQU	$89
__local_f2__t0	EQU	$8A
__local_f2__0	EQU	$8B
__local_main__m_0	EQU	$8B
__local_f0__r	EQU	$8C
__local_f2__1	EQU	$8C
__local_f0__l0_1	EQU	$8D
__local_f2__it_1	EQU	$8D
__local_f0__l0_0	EQU	$8E
__local_f2__it_0	EQU	$8E
__local_f2__l1_3	EQU	$8F
__local_f0__l0_3	EQU	$90
__local_f2__l1_2	EQU	$90
__local_f0__l0_2	EQU	$91
__local_f2__l1_1	EQU	$91
__local_f0__1	EQU	$92
__local_f2__l1_0	EQU	$92
__local_f0__2	EQU	$93
__local_f2__box4	EQU	$93
__local_f0__ps	EQU	$94
__local_f0__3	EQU	$95
__local_f0__py	EQU	$96
__local_f3__0	EQU	$9B
__local_f3__1	EQU	$9C
__local_f3__box4	EQU	$9E
__local_f4__1	EQU	$A1

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__py,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__r,__local_f0__l0_1,__local_f0__l0_0,__local_f0__0,__local_f0__l0_3,__local_f0__l0_2,__local_f0__1,__local_f0__2,__local_f0__ps,__local_f0__3,__local_f0__py indirect=false in_cycle=false param_regs=A,S,S
; def f2 params=__zpabi_f2__p0,__zpabi_f2__p1,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3,__zpabi_f2__p3 locals=__local_f2__t0,__local_f2__0,__local_f2__1,__local_f2__it_1,__local_f2__it_0,__local_f2__l1_3,__local_f2__l1_2,__local_f2__l1_1,__local_f2__l1_0,__local_f2__box4,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8 indirect=false in_cycle=false param_regs=,A,,,,,
; def f3 params=__zpabi_f3__p0,__zpabi_f3__p1,__zpabi_f3__p2 locals=__local_f3__compound_literal,__local_f3__0,__local_f3__1,__local_f3__p2,__local_f3__box4,__local_f3__3 indirect=false in_cycle=false param_regs=A,,X changes=__zpabi_f3__p1
; def f4 params=__zpabi_f4__p0,__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__py locals=__local_f4__0,__local_f4__1,__local_f4__2 indirect=false in_cycle=false param_regs=A,,, preserves=Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__m_1,__local_main__m_0 indirect=false in_cycle=false
; call f2 -> f3
; call f2 -> f4
; call f3 -> f4
; call main -> f0
; item f4 section=.text local=true zero=false
; item f3 section=.text local=true zero=false
; item f2@in section=.text local=false zero=false into=f2
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f3 count=6 weights=3:2,5:2
; branches f2 count=23 weights=6:1,7:1,8:1,9:1,10:1,11:2
; branches f0 count=21 weights=2:2,10:1,11:1,12:1,13:1,14:2
; zp g0 size=2 at=auto def=true init=$B0,$00 weight=17
; runtime hargs_size=32 hargs_need=9
; @zp-link-meta-end

f4:
   SUBROUTINE

   TYA
   PHA
   LDY   #$01
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__1
   LDA   #$E7
   CMP   g1
   LDA   #$03
   SBC   g1+1
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   DEY
   LDA   (__zpabi_f4__pp_0),Y
   ADC   #$00
   BCC   .carry_inc@0
   INC   __local_f4__1
.carry_inc@0:
   STA   (__zpabi_f4__pp_0),Y
   LDA   __local_f4__1
   INY
   STA   (__zpabi_f4__pp_0),Y
   LDA   g0
   LDX   g0+1
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
   RTS

f3:
   SUBROUTINE

   STX   __zpabi_f4__py
   LDA   __zpabi_f3__p1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f3__0
   LDA   g2
   AND   #$07
   TAY
   TAX
   BEQ   .shift_done@3
.shift_loop@2:
   LSR   __local_f3__0
   ROR   __zpabi_f3__p1
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDA   __zpabi_f3__p1
   ORA   #$01
   STA   __local_f3__1
   LDA   __zpabi_f4__py
   STA   __local_f3__box4
   LDA   #$00
   STA   __local_f3__box4+1
   TYA
   TAX
   BEQ   .shift_done@5
.shift_loop@4:
   LSR   __local_f3__1
   DEX
   BNE   .shift_loop@4
.shift_done@5:
   LDA   #>__local_f3__box4
   STA   __zpabi_f4__pp_1
   LDA   #<__local_f3__box4
   STA   __zpabi_f4__pp_0
   LDA   __local_f3__1
   JSR   f4
   LDA   #$00
   RTS

f2@in:
   SUBROUTINE

   STA   HARGS
   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$04
   LDA   (DPTR),Y
   STA   __zpabi_f2__p2_3
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p2_2
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p2_1
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p2_0
   LDA   DPTR
   CLC
   ADC   #$04
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA
   LDA   HARGS

f2:
   SUBROUTINE

   LDA   g0+1
   CMP   #$7F
   BNE   .thread@0
   LDA   g0
   CMP   #$FF
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   STA   __local_f2__t0
   LDA   __zpabi_f2__p0
   CMP   __local_f2__t0
   BNE   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   TAY
   LDA   __zpabi_f2__p2_0
   STA   __local_f2__l1_0
   LDA   __zpabi_f2__p2_1
   AND   #$7F
   STA   __local_f2__l1_1
   TYA
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__l1_2
   STA   __local_f2__l1_3
   STA   __local_f2__box4+1
   STA   __local_f2__it_0
   STA   __local_f2__it_1
.loop@0_start:
   LDA   __local_f2__it_0
   CMP   #$03
   LDA   __local_f2__it_1
   EOR   #$80
   SBC   #$80
   BCS   .loop@0_break
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@2
   LDA   __local_f2__l1_0
   ORA   __local_f2__l1_1
   ORA   __local_f2__l1_2
   ORA   __local_f2__l1_3
   BEQ   .and_false@2
   LDA   #$01
   BNE   .and_end@3
.and_false@2:
.and_end@3:
   STA   __local_f2__1
   LDA   #>__local_f2__box4
   STA   __zpabi_f4__pp_1
   LDA   #<__local_f2__box4
   STA   __zpabi_f4__pp_0
   LDA   #$00
   STA   __zpabi_f4__py
   LDA   __local_f2__1
   JSR   f4
   CLC
   ADC   __local_f2__it_0
   STA   __local_f2__0
   TXA
   ADC   __local_f2__it_1
   STA   __local_f2__t0
   LDA   __local_f2__l1_0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l1_0
   LDA   __local_f2__l1_1
   ADC   __local_f2__t0
   STA   __local_f2__l1_1
   BCC   .carry_inc@1
   INC   __local_f2__l1_2
   BNE   .carry_inc@1
   INC   __local_f2__l1_3
.carry_inc@1:
   INC   __local_f2__it_0
   BNE   .loop@0_start
   INC   __local_f2__it_1
   JMP   .loop@0_start
.loop@0_break:
   LDA   __local_f2__box4
   STA   __local_f2__it_1
   LDA   __local_f2__box4+1
   STA   __local_f2__1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f2__0
   STA   __local_f2__t0
   LDA   __local_f2__l1_0
   CLC
   ADC   __local_f2__it_1
   STA   __local_f2__it_0
   LDA   __local_f2__l1_1
   ADC   __local_f2__1
   STA   __local_f2__it_1
   LDA   __local_f2__l1_2
   ADC   __local_f2__0
   STA   __local_f2__1
   LDA   __local_f2__l1_3
   ADC   __local_f2__t0
   STA   __local_f2__0
   LDA   g0+1
   CMP   g0+1
   BNE   .cmp_true@13
   LDA   g0
   LDX   #$00
   CMP   g0
   BEQ   .cmp_end@14
.cmp_true@13:
   LDX   #$01
.cmp_end@14:
   STX   __local_f2__t0
   LDA   __zpabi_f2__p0
   CMP   g0
   LDA   #$00
   SBC   g0+1
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   ASL
   LDA   #$00
   ROL
   TAX
   LDA   #$07
   STA   __zpabi_f3__p1
   LDA   __local_f2__t0
   JSR   f3
   EOR   __local_f2__it_0
   STA   __local_f2__l1_1
   LDA   __local_f2__it_1
   STA   __local_f2__l1_2
   LDA   __local_f2__1
   STA   __local_f2__l1_3
   LDA   __local_f2__0
   STA   __local_f2__it_0
   LDA   g2+3
   CMP   __zpabi_f2__p2_3
   BNE   .thread@1
   LDA   g2+2
   CMP   __zpabi_f2__p2_2
   BNE   .thread@1
   LDA   g2+1
   CMP   __zpabi_f2__p2_1
   BNE   .thread@1
   LDA   g2
   CMP   __zpabi_f2__p2_0
   BEQ   .cmp_true@17
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@18
.cmp_true@17:
   LDA   #$01
.cmp_end@18:
   TAY
   LDA   __local_f2__l1_1
   CMP   #$04
   LDA   __local_f2__l1_2
   SBC   #$00
   LDA   __local_f2__l1_3
   SBC   #$00
   LDA   __local_f2__it_0
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f2__t0
   TYA
   CMP   __local_f2__t0
   BNE   .cmp_true@20
   LDA   #$00
   RTS
.cmp_true@20:
   LDA   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__py
   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__3
   INC   __local_f0__ps
   BNE   .pull@22
   INC   __local_f0__3
.pull@22:
   LDA   g2
   AND   #$07
   TAX
   LDA   g0
   STA   __local_f0__1
   LDA   g0+1
   STA   __local_f0__2
   CPX   #$00
   BEQ   .shift_done@24
.shift_loop@23:
   LDA   __local_f0__2
   ASL
   ROR   __local_f0__2
   ROR   __local_f0__1
   DEX
   BNE   .shift_loop@23
.shift_done@24:
   LDA   __local_f0__2
   BMI   .sx_neg@25
   TXA
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   __local_f0__l0_2
   STA   __local_f0__l0_3
   LDA   g0+1
   BMI   .sx_neg@27
   TXA
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   TAY
   PHA
   LDA   g0
   CLC
   SBC   __local_f0__1
   LDA   g0+1
   SBC   __local_f0__2
   TYA
   SBC   __local_f0__l0_2
   PLA
   SBC   __local_f0__l0_3
   LDA   __local_f0__py
   ADC   #$00
   STA   __local_f0__l0_1
   TXA
   ADC   #$00
   STA   __local_f0__r
   LDA   __local_f0__1
   CLC
   ADC   __local_f0__l0_1
   STA   __local_f0__l0_0
   LDA   __local_f0__2
   ADC   __local_f0__r
   STA   __local_f0__l0_1
   BCC   .loop@2_start
   INC   __local_f0__l0_2
   BNE   .loop@2_start
   INC   __local_f0__l0_3
   BCS   .loop@2_start
.f0@rot@0:
   CLC
   ADC   __local_f0__l0_0
   STA   __local_f0__l0_0
   BCC   .carry_inc@3
   INC   __local_f0__l0_1
   BNE   .carry_inc@3
   INC   __local_f0__l0_2
   BNE   .carry_inc@3
   INC   __local_f0__l0_3
.carry_inc@3:
   INC   __local_f0__ps
   BNE   .loop@2_start
   INC   __local_f0__3
.loop@2_start:
   LDY   #$00
   LDA   (__local_f0__ps),Y
   BNE   .f0@rot@0
   LDA   g1+3
   CMP   __local_f0__l0_3
   BNE   .cmp_true@29
   LDA   g1+2
   CMP   __local_f0__l0_2
   BNE   .cmp_true@29
   LDA   g1+1
   CMP   __local_f0__l0_1
   BNE   .cmp_true@29
   LDA   g1
   CMP   __local_f0__l0_0
   BNE   .cmp_true@29
   TXA
   BEQ   .cmp_end@30
.cmp_true@29:
   LDA   #$01
.cmp_end@30:
   STA   __local_f0__l0_1
   CPX   g2
   TXA
   SBC   g2+1
   TXA
   SBC   g2+2
   TXA
   SBC   g2+3
   BVC   .cmp_novf@32
   EOR   #$80
.cmp_novf@32:
   ASL
   TXA
   ROL
   EOR   #$01
   ORA   #$01
   STA   HARGS+1
   LDA   __local_f0__l0_1
   STA   HARGS
   JSR   udivmod8
   LDX   #$00
   LDA   __local_f0__3
   PHA
   LDA   __local_f0__ps
   PHA
   LDA   HARGS+2
   RTS

main:
   SUBROUTINE

   LDA   #$48
   JSR   f0
   DC.B  $48, $45, $4C, $4C, $4F, $00
   STA   __local_main__m_0
   TXA
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_main__9
   STA   __local_main__8
   LDA   g0+1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   TAY
   PHA
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   TYA
   EOR   g1+2
   STA   __local_main__1
   PLA
   EOR   g1+3
   TAY
   LDA   __local_main__3
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__2
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__1
   EOR   g2+2
   STA   __local_main__1
   TYA
   EOR   g2+3
   STA   __local_main__0
   LDA   __local_main__m_0
   EOR   __local_main__3
   STA   __local_main__3
   TXA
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
   TAY
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   TYA
   RTS

g1:
   DC.L  $000000A6

g2:
   DC.L  $00000007

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   LDA   #$B0
   STA   g0
   RTS
