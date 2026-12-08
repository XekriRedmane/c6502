SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_f2__0	EQU	$80
__zpabi_f0__pp_0	EQU	$80
__zpabi_f3__py	EQU	$80
__local_f2__l0_3	EQU	$81
__local_f3__p0	EQU	$81
__zpabi_f0__pp_1	EQU	$81
__local_f2__l0_2	EQU	$82
__local_f3__r_6	EQU	$82
__zpabi_f0__py	EQU	$82
__local_f2__l0_0	EQU	$83
__local_main__0	EQU	$83
__local_f2__py	EQU	$84
__local_main__1	EQU	$84
__local_f2__1	EQU	$85
__local_f3__r_4	EQU	$85
__local_main__2	EQU	$85
__local_f2__2	EQU	$86
__local_f3__r_3	EQU	$86
__local_main__3	EQU	$86
__local_f2__3	EQU	$87
__local_f3__r_2	EQU	$87
__local_main__4	EQU	$87
__local_f2__ps	EQU	$88
__local_f3__r_1	EQU	$88
__local_main__mbox	EQU	$88
__local_f2__4	EQU	$89
__local_f3__r_0	EQU	$89
__local_f2__p0_1	EQU	$8A
__local_f3__2	EQU	$8A
__local_f2__p0_0	EQU	$8B
__local_f3__3	EQU	$8B
__local_f0__0	EQU	$8C
__local_f0__1	EQU	$8D
__local_f0__p1	EQU	$8E
__local_f0__2	EQU	$8F
__local_f0__3	EQU	$90
__local_f0__4	EQU	$91
__local_f0__p0_1	EQU	$92
__local_f0__5	EQU	$93
__local_f0__p0_0	EQU	$94

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1,__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__py,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__1,__local_f0__p1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__p0_1,__local_f0__5,__local_f0__p0_0,__local_f0__6 indirect=false in_cycle=false param_regs=A,X,Y,,,,S,S carry=true
; def f2 params=__zpabi_f2__ps_0,__zpabi_f2__ps_1,__zpabi_f2__pc,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__py locals=__local_f2__0,__local_f2__l0_3,__local_f2__l0_2,__local_f2__l0_0,__local_f2__py,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__ps,__local_f2__4,__local_f2__p0_1,__local_f2__p0_0 indirect=false in_cycle=false param_regs=S,S,C,A,X,Y carry=true
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__p0,__zpabi_f3__py locals=__local_f3__p0,__local_f3__r_6,__local_f3__0,__local_f3__1,__local_f3__r_4,__local_f3__r_3,__local_f3__r_2,__local_f3__r_1,__local_f3__r_0,__local_f3__2,__local_f3__3,__local_f3__4 indirect=false in_cycle=false param_regs=A,X,Y,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__mbox,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; call main -> f0
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item g1 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f3:
   SUBROUTINE

   STA   __local_f3__2
   STX   __local_f3__3
   STY   __local_f3__p0
   LDA   #$00
   SEC
   SBC   __local_f3__p0
   STA   __local_f3__r_0
   LDA   #$00
   SBC   #$00
   STA   __local_f3__r_1
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f3__r_2
   STA   __local_f3__r_3
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   STA   __local_f3__r_4
   LDA   __local_f3__p0
   CMP   #$02
   LDA   #$00
   ROL
   STA   __local_f3__p0
   LDA   #$02
   SEC
   SBC   g0
   AND   #$07
   TAX
   LDA   #$00
   STA   __local_f3__r_6
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   LDA   __local_f3__r_6
   ASL
   ROR   __local_f3__r_6
   ROR   __local_f3__p0
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDA   __local_f3__r_0
   LDY   #$00
   STA   (__local_f3__2),Y
   LDA   __local_f3__r_1
   INY
   STA   (__local_f3__2),Y
   LDA   __local_f3__r_2
   INY
   STA   (__local_f3__2),Y
   LDA   __local_f3__r_3
   INY
   STA   (__local_f3__2),Y
   LDA   __local_f3__r_4
   INY
   STA   (__local_f3__2),Y
   LDA   __local_f3__p0
   INY
   STA   (__local_f3__2),Y
   LDA   __local_f3__r_6
   INY
   STA   (__local_f3__2),Y
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p0_0
   STX   __local_f2__p0_1
   LDA   #$00
   ROL
   STA   __local_f2__l0_0
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__4
   INC   __local_f2__ps
   BNE   .pull@4
   INC   __local_f2__4
.pull@4:
   LDA   __local_f2__p0_0
   AND   #$03
   STA   __local_f2__l0_3
   LDA   g1
   CMP   __local_f2__l0_3
   LDA   g1+1
   SBC   #$00
   LDA   g1+2
   SBC   #$00
   LDA   g1+3
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   STA   __local_f2__l0_2
   LDA   #$00
   BPL   .sx_done@7
   LDA   #$FF
.sx_done@7:
   STA   __local_f2__3
   STA   __local_f2__2
   TYA
   CLC
   ADC   #$EB
   STA   __local_f2__l0_3
   LDA   #$00
   ADC   #$00
   STA   __local_f2__0
   LDA   __local_f2__l0_2
   CLC
   ADC   __local_f2__l0_3
   STA   __local_f2__1
   LDA   #$00
   ADC   __local_f2__0
   STA   __local_f2__py
   BCC   .carry_inc@0
   INC   __local_f2__3
   BNE   .carry_inc@0
   INC   __local_f2__2
.carry_inc@0:
   LDA   __local_f2__l0_0
   BEQ   .cond_else@0
   LDA   __local_f2__1
   STA   __local_f2__l0_0
   LDA   __local_f2__py
   STA   __local_f2__l0_2
   LDA   __local_f2__3
   STA   __local_f2__l0_3
   LDA   __local_f2__2
   JMP   .cond_end@1
.cond_else@0:
   LDA   #$01
   STA   __local_f2__l0_0
   LDA   #$00
   STA   __local_f2__l0_2
   STA   __local_f2__l0_3
.cond_end@1:
   STA   __local_f2__0
   LDA   __local_f2__1
   CLC
   ADC   __local_f2__l0_0
   STA   __local_f2__l0_0
   LDA   __local_f2__py
   ADC   __local_f2__l0_2
   TAX
   LDA   __local_f2__3
   ADC   __local_f2__l0_3
   STA   __local_f2__l0_2
   LDA   __local_f2__2
   ADC   __local_f2__0
   STA   __local_f2__l0_3
   LDY   #$00
   BEQ   .loop@0_start
.f2@rot@0:
   LDA   __local_f2__l0_0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l0_0
   BCC   .carry_inc@1
   INX
   BNE   .carry_inc@1
   INC   __local_f2__l0_2
   BNE   .carry_inc@1
   INC   __local_f2__l0_3
.carry_inc@1:
   INC   __local_f2__ps
   BNE   .loop@0_start
   INC   __local_f2__4
.loop@0_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__0
   BNE   .f2@rot@0
   LDA   __local_f2__p0_1
   ORA   __local_f2__p0_0
   BEQ   .cmp_end@8
   LDA   #$01
.cmp_end@8:
   STA   __local_f2__0
   LDA   __local_f2__4
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   __local_f2__0
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   STY   __local_f0__p1
   TXA
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_f0__4
   STA   __local_f0__3
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   CLC
   ADC   __local_f0__p0_0
   STA   __local_f0__1
   INY
   LDA   (__zpabi_f0__pp_0),Y
   ADC   __local_f0__p0_1
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   DEY
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__p1
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f0__0
   LDA   __local_f0__p1
   CLC
   ADC   __local_f0__p1
   STA   __local_f0__1
   LDA   __local_f0__0
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   __zpabi_f0__py
   CLC
   ADC   __local_f0__1
   STA   __local_f0__2
   LDA   #$00
   ADC   __local_f0__0
   STA   __local_f0__p1
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__p0_0
   CLC
   ADC   __local_f0__2
   STA   __local_f0__5
   TXA
   ADC   __local_f0__p1
   STA   __local_f0__p0_1
   LDA   __local_f0__4
   ADC   __local_f0__1
   STA   __local_f0__4
   LDA   __local_f0__3
   ADC   __local_f0__0
   STA   __local_f0__3
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__2
   INY
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__p1
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__3
   CMP   __local_f0__0
   BNE   .thread@0
   LDA   __local_f0__4
   CMP   __local_f0__1
   BNE   .thread@0
   LDA   __local_f0__p0_1
   CMP   __local_f0__p1
   BNE   .thread@0
   LDA   __local_f0__5
   CMP   __local_f0__2
   BEQ   .cmp_true@17
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@18
.cmp_true@17:
   LDA   #$01
.cmp_end@18:
   AND   #$07
   TAX
   BEQ   .shift_done@21
.shift_loop@20:
   LSR   __local_f0__p0_0
   DEX
   BNE   .shift_loop@20
.shift_done@21:
   LDA   __local_f0__p0_0
   BEQ   .cmp_end@22
   LDA   #$01
.cmp_end@22:
   STA   __local_f0__0
   JSR   inline_str_ret
   LDA   __local_f0__0
   CMP   #$01
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDA   #<__local_main__mbox
   STA   __zpabi_f0__pp_0
   LDA   #>__local_main__mbox
   STA   __zpabi_f0__pp_1
   LDA   #$5A
   STA   __zpabi_f0__py
   LDX   #$00
   LDY   #$C4
   LDA   #$D8
   JSR   f0
   DC.B  $41, $00
   LDA   #$00
   ROL
   STA   __local_main__4
   LDA   g0+1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   TAY
   TAX
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   TYA
   EOR   g1+2
   STA   __local_main__1
   TXA
   EOR   g1+3
   STA   __local_main__0
   LDA   __local_main__4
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
   TAY
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   TYA
   RTS

g0:
   DC.W  $000D

g1:
   DC.L  $00000005
