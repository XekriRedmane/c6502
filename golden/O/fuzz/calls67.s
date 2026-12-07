SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_f2__0	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f2__p0	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_f0__p1_0	EQU	$84
__zpabi_f0__p1_1	EQU	$85
__zpabi_f1__pp_0	EQU	$86
__zpabi_f1__pp_1	EQU	$87
__local_main__0	EQU	$88
__local_main__1	EQU	$89
__local_main__2	EQU	$8A
__local_main__m_1	EQU	$8B
__local_main__m_0	EQU	$8C
__local_main__3	EQU	$8D
__local_f0__compound_literal	EQU	$90
__local_f0__0	EQU	$91
__local_f0__1	EQU	$92
__local_f0__2	EQU	$93
__local_f0__it_1	EQU	$96
__local_f0__it_0	EQU	$97
__local_f0__l0_3	EQU	$98
__local_f0__l0_2	EQU	$99
__local_f0__l0_1	EQU	$9A
__local_f0__l0_0	EQU	$9B
__local_f0__ps	EQU	$9C
__local_f0__5	EQU	$9D
__local_f0__box1	EQU	$9E
__local_f1__0	EQU	$A0
__local_f1__1	EQU	$A1
__local_f1__2	EQU	$A2
__local_f1__3	EQU	$A3
__local_f1__4	EQU	$A4
__local_f1__5	EQU	$A5
__local_f1__6	EQU	$A6
__local_f1__7	EQU	$A7
__local_f1__p0_1	EQU	$A8
__local_f1__p0_0	EQU	$A9

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2 locals=__local_f0__compound_literal,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__it_1,__local_f0__it_0,__local_f0__l0_3,__local_f0__l0_2,__local_f0__l0_1,__local_f0__l0_0,__local_f0__ps,__local_f0__5,__local_f0__box1,__local_f0__7 indirect=false in_cycle=false param_regs=S,S,,,,,,,Y
; def f1 params=__zpabi_f1__pp_0,__zpabi_f1__pp_1,__zpabi_f1__p0_0,__zpabi_f1__p0_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__p0_1,__local_f1__p0_0 indirect=false in_cycle=false param_regs=,,A,X
; def f2 params=__zpabi_f2__p0 locals=__local_f2__0,__local_f2__p0 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__m_1,__local_main__m_0,__local_main__3,__local_main__4,__local_main__5 indirect=false in_cycle=false
; call f0 -> f1
; call main -> f0
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=2 at=auto def=true init=$77,$00 weight=6
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f2:
   SUBROUTINE

   STA   __local_f2__p0
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__0
   LDA   __local_f2__p0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f2__0
   STA   HARGS+3
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   ORA   HARGS+7
   BEQ   .lnot_true@2
   LDA   #$00
   BEQ   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   LDX   #$00
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0_0
   STX   __local_f1__p0_1
   TXA
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f1__7
   STA   __local_f1__6
   LDA   __local_f1__p0_0
   CMP   __local_f1__p0_0
   TXA
   SBC   __local_f1__p0_1
   LDA   __local_f1__7
   SBC   __local_f1__7
   LDA   __local_f1__6
   SBC   __local_f1__6
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   g0
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   __local_f1__5
   LDA   HARGS+5
   STA   __local_f1__4
   LDY   #$00
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__3
   INY
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__2
   LDA   __local_f1__p0_0
   ORA   __local_f1__p0_1
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   STA   __local_f1__1
   LDA   __local_f1__3
   CLC
   ADC   __local_f1__1
   STA   __local_f1__1
   LDA   __local_f1__2
   ADC   #$00
   STA   (__zpabi_f1__pp_0),Y
   LDA   __local_f1__1
   DEY
   STA   (__zpabi_f1__pp_0),Y
   LDA   __local_f1__p0_0
   BEQ   .and_false@2
   LDA   __local_f1__5
   ORA   __local_f1__4
   BEQ   .and_false@2
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__1
   INY
   LDA   (__zpabi_f1__pp_0),Y
   STA   __local_f1__0
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_f1__1
   STA   HARGS
   LDA   __local_f1__0
   STA   HARGS+1
   LDA   __local_f1__p0_0
   STA   HARGS+4
   LDA   __local_f1__p0_1
   STA   HARGS+5
   LDA   __local_f1__7
   STA   HARGS+6
   LDA   __local_f1__6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   ORA   HARGS+9
   ORA   HARGS+10
   ORA   HARGS+11
   BEQ   .and_false@2
   LDA   #$01
   STA   __local_f1__1
   LDA   #$00
   BEQ   .and_end@3
.and_false@2:
   LDA   #$00
   STA   __local_f1__1
.and_end@3:
   ORA   #$00
   BPL   .sx_done@10
   LDA   #$FF
.sx_done@10:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f1__1
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f0:
   SUBROUTINE

   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__5
   INC   __local_f0__ps
   BNE   .pull@11
   INC   __local_f0__5
.pull@11:
   LDA   __zpabi_f0__p1_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f0__l0_2
   STA   __local_f0__l0_3
   LDA   __zpabi_f0__p1_0
   STA   __local_f0__l0_0
   LDA   __zpabi_f0__p1_1
   STA   __local_f0__l0_1
   LDY   #$00
   BEQ   .loop@0_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__compound_literal
   STA   __local_f0__l0_0
   BCC   .carry_inc@0
   INC   __local_f0__l0_1
   BNE   .carry_inc@0
   INC   __local_f0__l0_2
   BNE   .carry_inc@0
   INC   __local_f0__l0_3
.carry_inc@0:
   INC   __local_f0__ps
   BNE   .loop@0_start
   INC   __local_f0__5
.loop@0_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__compound_literal
   BNE   .f0@rot@0
   LDA   __local_f0__l0_0
   STA   __local_f0__box1
   LDA   __local_f0__l0_1
   STA   __local_f0__box1+1
   LDA   #$00
   STA   __local_f0__it_0
   STY   __local_f0__it_1
.loop@1_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@14
   EOR   #$80
.jcmp_novf@14:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   __local_f0__l0_0
   SEC
   SBC   #$07
   STA   __local_f0__compound_literal
   LDA   __local_f0__l0_1
   SBC   #$00
   TAX
   LDA   #<__local_f0__box1
   STA   __zpabi_f1__pp_0
   LDA   #>__local_f0__box1
   STA   __zpabi_f1__pp_1
   LDA   __local_f0__compound_literal
   JSR   f1
   LDA   __local_f0__it_1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__0
   STA   __local_f0__compound_literal
   LDA   HARGS+8
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__2
   LDA   HARGS+9
   ADC   __local_f0__it_1
   STA   __local_f0__1
   LDA   HARGS+10
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   HARGS+11
   ADC   __local_f0__compound_literal
   STA   __local_f0__compound_literal
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__2
   STA   __local_f0__l0_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__1
   STA   __local_f0__l0_1
   LDA   __local_f0__l0_2
   ADC   __local_f0__0
   STA   __local_f0__l0_2
   LDA   __local_f0__l0_3
   ADC   __local_f0__compound_literal
   STA   __local_f0__l0_3
   INC   __local_f0__it_0
   BNE   .lb_skip@0
   INC   __local_f0__it_1
.lb_skip@0:
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__box1
   STA   __local_f0__0
   LDA   __local_f0__l0_1
   ADC   __local_f0__box1+1
   STA   __local_f0__compound_literal
   LDA   g0
   CLC
   ADC   __local_f0__0
   STA   g0
   LDA   g0+1
   ADC   __local_f0__compound_literal
   STA   g0+1
   LDA   __zpabi_f0__p1_0
   ORA   #$01
   STA   __local_f0__0
   LDA   __zpabi_f0__p1_1
   STA   __local_f0__compound_literal
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_f0__p0_0
   STA   HARGS
   LDA   __zpabi_f0__p0_1
   STA   HARGS+1
   LDA   __zpabi_f0__p0_2
   STA   HARGS+2
   LDA   __zpabi_f0__p0_3
   STA   HARGS+3
   LDA   __local_f0__0
   STA   HARGS+4
   LDA   __local_f0__compound_literal
   STA   HARGS+5
   JSR   sdivmod32
   LDA   HARGS+8
   STA   __local_f0__0
   LDA   __zpabi_f0__p1_0
   STA   HARGS
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   ORA   __local_f0__0
   STA   __local_f0__compound_literal
   LDX   __zpabi_f0__p0_0
   LDA   __local_f0__5
   PHA
   LDA   __local_f0__ps
   PHA
   LDA   __local_f0__compound_literal
   RTS

main:
   SUBROUTINE

   LDA   #$F5
   STA   __zpabi_f0__p0_0
   LDA   #$33
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   STA   __zpabi_f0__p1_1
   LDY   #$30
   JSR   f0
   DC.B  $7F, $05, $78, $00
   STA   __local_main__m_0
   STX   __local_main__m_1
   TXA
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__m_0
   CLC
   ADC   __local_main__m_1
   STA   __local_main__m_1
   LDA   #$00
   ADC   __local_main__2
   STA   __local_main__2
   LDA   #$00
   ADC   __local_main__1
   STA   __local_main__3
   LDA   #$00
   ADC   __local_main__0
   STA   __local_main__m_0
   LDA   __local_main__m_1
   EOR   g0
   STA   __local_main__m_1
   LDA   __local_main__2
   EOR   g0+1
   STA   __local_main__2
   LDA   __local_main__3
   STA   HARGS+2
   LDA   __local_main__m_0
   STA   HARGS+3
   LDA   __local_main__m_1
   STA   HARGS
   LDA   __local_main__2
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__m_1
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
   LDA   #$77
   STA   g0
   RTS
