SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
g0	EQU	$27
g1	EQU	$29
__local_main__0	EQU	$80
__zpabi_f2__py	EQU	$80
__zpabi_f3__p0_0	EQU	$80
__local_f1__0	EQU	$81
__local_main__1	EQU	$81
__zpabi_f3__p0_1	EQU	$81
__local_f1__1	EQU	$82
__local_main__2	EQU	$82
__zpabi_f3__p0_2	EQU	$82
__local_f1__it_1	EQU	$83
__local_main__3	EQU	$83
__zpabi_f3__p0_3	EQU	$83
__local_f1__it_0	EQU	$84
__local_main__4	EQU	$84
__zpabi_f3__p1_0	EQU	$84
__local_f1__l0	EQU	$85
__local_main__5	EQU	$85
__zpabi_f3__p1_1	EQU	$85
__local_f1__2	EQU	$86
__local_main__6	EQU	$86
__zpabi_f3__p1_2	EQU	$86
__local_f1__3	EQU	$87
__local_main__7	EQU	$87
__zpabi_f3__p1_3	EQU	$87
__local_f1__4	EQU	$88
__zpabi_f3__p2_0	EQU	$88
__local_f1__box5	EQU	$89
__local_main__m	EQU	$89
__zpabi_f3__p2_1	EQU	$89
__zpabi_f3__p2_2	EQU	$8A
__local_f1__t0	EQU	$8B
__zpabi_f3__p2_3	EQU	$8B
__local_f3__0	EQU	$8C
__local_f3__1	EQU	$8D
__local_f3__2	EQU	$8E
__local_f3__3	EQU	$8F
__local_f2__r_2	EQU	$90
__local_f3__4	EQU	$90
__local_f2__r_1	EQU	$91
__local_f3__5	EQU	$91
__local_f0__r_6	EQU	$92
__local_f3__6	EQU	$92
__local_f0__p0	EQU	$93
__local_f3__7	EQU	$93
__local_f0__it_1	EQU	$94
__local_f2__1	EQU	$94
__local_f3__8	EQU	$94
__local_f0__r_3	EQU	$95
__local_f2__2	EQU	$95
__local_f3__9	EQU	$95
__local_f0__r_2	EQU	$96
__local_f2__ps	EQU	$96
__local_f3__box5	EQU	$96
__local_f0__r_1	EQU	$97
__local_f2__3	EQU	$97
__local_f0__r_0	EQU	$98
__local_f2__4	EQU	$98
__local_f0__l0_1	EQU	$99
__local_f2__5	EQU	$99
__local_f0__l0_0	EQU	$9A
__local_f0__0	EQU	$9B
__local_f0__1	EQU	$9C
__local_f0__2	EQU	$9D
__local_f4__box5	EQU	$A4
__local_f5__1	EQU	$A7
__local_f5__2	EQU	$A8
__local_f5__3	EQU	$A9
__local_f5__4	EQU	$AA
__local_f5__pp	EQU	$AC
__local_f5__6	EQU	$AD

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__pc,__zpabi_f0__p0 locals=__local_f0__r_6,__local_f0__p0,__local_f0__it_1,__local_f0__r_3,__local_f0__r_2,__local_f0__r_1,__local_f0__r_0,__local_f0__l0_1,__local_f0__l0_0,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6 indirect=false in_cycle=false param_regs=A,X,C,Y
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__it_1,__local_f1__it_0,__local_f1__l0,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__box5,__local_f1__6,__local_f1__t0,__local_f1__8,__local_f1__9,__local_f1__10,__local_f1__11 indirect=false in_cycle=false carry=true
; def f2 params=__zpabi_f2__0_0,__zpabi_f2__0_1,__zpabi_f2__py,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__r_2,__local_f2__r_1,__local_f2__r_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__ps,__local_f2__3,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=A,X,,S,S
; def f3 params=__zpabi_f3__ps_0,__zpabi_f3__ps_1,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p1_2,__zpabi_f3__p1_3,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p2_2,__zpabi_f3__p2_3 locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__6,__local_f3__7,__local_f3__8,__local_f3__9,__local_f3__box5,__local_f3__11,__local_f3__12,__local_f3__13 indirect=false in_cycle=false param_regs=S,S,,,,,,,,,,,,
; def f4 params= locals=__local_f4__0,__local_f4__1,__local_f4__box5,__local_f4__3 indirect=false in_cycle=false
; def f5 params=__zpabi_f5__pp_0,__zpabi_f5__pp_1,__zpabi_f5__ps_0,__zpabi_f5__ps_1 locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5,__local_f5__pp,__local_f5__6,__local_f5__7,__local_f5__8,__local_f5__9 indirect=false in_cycle=false param_regs=A,X,S,S
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__m,__local_main__10,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17 indirect=false in_cycle=false
; call f0 -> f4
; call f1 -> f2
; call f1 -> f5
; call f3 -> f5
; call f4 -> f5
; call main -> f0
; item f5 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f2@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g2 size=1 at=auto def=true init=$2F weight=17
; zp g0 size=2 at=auto def=true init=$73,$00 weight=19
; zp g1 size=4 at=auto def=true init=$96,$00,$00,$00 weight=14
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f5:
   SUBROUTINE

   STA   __local_f5__pp
   STX   __local_f5__6
   LDA   g2
   ORA   #$01
   STA   HARGS+4
   LDX   #$03
.f5@reroll@0:
   LDA   g1,X
   STA   HARGS,X
   DEX
   BPL   .f5@reroll@0
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   ORA   g0
   STA   __local_f5__4
   LDA   HARGS+9
   ORA   g0+1
   TAY
   LDA   __local_f5__4
   CMP   g0
   TYA
   SBC   #$00
   LDA   HARGS+10
   SBC   #$00
   LDA   HARGS+11
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   g1
   TAX
   LDA   #$00
   ADC   g1+1
   PHA
   LDY   #$00
   LDA   (__local_f5__pp),Y
   STA   __local_f5__3
   INY
   LDA   (__local_f5__pp),Y
   STA   __local_f5__2
   TXA
   ORA   #$01
   STA   HARGS+2
   PLA
   STA   HARGS+3
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   JSR   udivmod16
   LDA   __local_f5__3
   CLC
   ADC   HARGS+4
   STA   __local_f5__1
   LDA   __local_f5__2
   ADC   HARGS+5
   LDY   #$01
   STA   (__local_f5__pp),Y
   LDA   __local_f5__1
   DEY
   STA   (__local_f5__pp),Y
   JSR   inline_str_ret
   LDA   __local_f5__4
   RTS

f4:
   SUBROUTINE

   LDA   g0
   CLC
   SBC   g0
   LDA   g0+1
   SBC   g0+1
   LDA   #$00
   ROL
   STA   __local_f4__box5
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f4__box5+1
   PHP
   SEI
   LDX   #>__local_f4__box5
   LDA   #<__local_f4__box5
   JSR   f5
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   PLP
   LDA   #$00
   STA   HARGS+8
   LDY   #$00
   STY   HARGS+9
   STY   HARGS+10
   STA   HARGS+11
   RTS

f3:
   SUBROUTINE

   LDA   __zpabi_f3__p1_0
   CLC
   ADC   #$03
   STA   __local_f3__9
   LDA   __zpabi_f3__p1_1
   ADC   #$00
   STA   __local_f3__8
   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   BEQ   .and_false@2
   LDA   g0
   EOR   #$FF
   STA   __local_f3__1
   LDA   g0+1
   EOR   #$FF
   ORA   __local_f3__1
   BEQ   .and_false@2
   LDA   #$01
   STA   __local_f3__2
   LDA   #$00
   BEQ   .and_end@3
.and_false@2:
   LDA   #$00
   STA   __local_f3__2
.and_end@3:
   STA   __local_f3__3
   LDX   #$03
.f3@reroll@0:
   LDA   g1,X
   STA   HARGS,X
   DEX
   BPL   .f3@reroll@0
   LDA   #$00
   STA   HARGS+4
   LDY   #$00
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDX   #$03
.f3@reroll@1:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .f3@reroll@1
   LDA   __zpabi_f3__p1_0
   SEC
   SBC   g2
   TAY
   LDA   __zpabi_f3__p1_1
   SBC   #$00
   TAX
   LDA   __zpabi_f3__p1_2
   SBC   #$00
   PHA
   LDA   __zpabi_f3__p1_3
   SBC   #$00
   STA   __local_f3__0
   TYA
   ORA   #$01
   STA   HARGS+4
   TXA
   STA   HARGS+5
   PLA
   STA   HARGS+6
   LDA   __local_f3__0
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   STA   __local_f3__7
   LDA   HARGS+13
   STA   __local_f3__6
   LDA   #$00
   CMP   __zpabi_f3__p0_0
   SBC   __zpabi_f3__p0_1
   LDA   #$00
   SBC   __zpabi_f3__p0_2
   LDA   #$00
   SBC   __zpabi_f3__p0_3
   LDA   #$00
   ROL
   STA   __local_f3__0
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f3__p1_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f3__p1_1
   STA   HARGS+5
   LDA   __zpabi_f3__p1_2
   STA   HARGS+6
   LDA   __zpabi_f3__p1_3
   STA   HARGS+7
   LDA   __local_f3__0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod32
   LDA   HARGS+8
   STA   __local_f3__5
   LDA   HARGS+9
   STA   __local_f3__4
   LDA   __local_f3__9
   STA   __local_f3__box5
   LDA   __local_f3__8
   STA   __local_f3__box5+1
   LDX   #>__local_f3__box5
   LDA   #<__local_f3__box5
   JSR   f5
   DC.B  $00
   STA   __local_f3__1
   ORA   #$00
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_f3__0
   LDA   __local_f3__5
   EOR   __local_f3__1
   TAY
   LDA   __local_f3__4
   EOR   __local_f3__0
   TAX
   TYA
   CLC
   ADC   __local_f3__box5
   STA   __local_f3__1
   TXA
   ADC   __local_f3__box5+1
   STA   __local_f3__0
   LDA   g2
   CLC
   ADC   __local_f3__1
   STA   g2
   LDA   __local_f3__2
   AND   #$07
   TAX
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_f3__2
   ROL   __local_f3__3
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_f3__7
   STA   HARGS
   LDA   __local_f3__6
   STA   HARGS+1
   LDA   __local_f3__1
   STA   HARGS+2
   LDA   __local_f3__0
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   CLC
   ADC   __local_f3__2
   STA   __local_f3__1
   LDA   HARGS+5
   ADC   __local_f3__3
   STA   __local_f3__0
   JSR   inline_str_ret
   LDX   __local_f3__0
   LDA   __local_f3__1
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__4
   STX   __local_f2__5
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__3
   INC   __local_f2__ps
   BNE   .pull@9
   INC   __local_f2__3
.pull@9:
   LDA   g2
   STA   __local_f2__2
   CMP   g1
   LDA   #$00
   SBC   g1+1
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f2__1
   LDA   #$00
   BPL   .sx_done@12
   LDA   #$FF
.sx_done@12:
   STA   HARGS+2
   STA   HARGS+3
   LDA   g1
   ORA   __local_f2__2
   ORA   #$01
   STA   HARGS+4
   LDX   #$02
.f2@reroll@0:
   LDA   g1+1,X
   STA   HARGS+5,X
   DEX
   BPL   .f2@reroll@0
   LDA   __local_f2__1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod32
   LDA   g1
   CMP   __local_f2__2
   LDA   g1+1
   SBC   #$00
   JSR   f2@run0
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   __zpabi_f2__py
   ADC   #$00
   STA   __local_f2__r_1
   LDA   #$00
   ADC   #$00
   STA   __local_f2__r_2
   LDA   __local_f2__2
   CLC
   ADC   __local_f2__r_1
   STA   __local_f2__r_1
   LDA   #$00
   ADC   __local_f2__r_2
   TAX
   LDY   #$00
   BEQ   .loop@1_start
.f2@rot@0:
   LDA   __local_f2__r_1
   CLC
   ADC   __local_f2__r_2
   STA   __local_f2__r_1
   BCC   .carry_inc@0
   INX
.carry_inc@0:
   INC   __local_f2__ps
   BNE   .loop@1_start
   INC   __local_f2__3
.loop@1_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__r_2
   BNE   .f2@rot@0
   LDA   g2
   CLC
   ADC   HARGS+12
   STA   HARGS
   TYA
   ADC   #$00
   STA   HARGS+1
   LDA   g2
   SEC
   SBC   g1
   TAX
   TYA
   SBC   g1+1
   PHA
   TYA
   SBC   g1+2
   STA   __local_f2__r_1
   TYA
   SBC   g1+3
   STA   __local_f2__r_2
   TXA
   ORA   #$01
   STA   HARGS+4
   PLA
   STA   HARGS+5
   LDA   __local_f2__r_1
   STA   HARGS+6
   LDA   __local_f2__r_2
   STA   HARGS+7
   TYA
   STA   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_f2__4),Y
   LDA   #$00
   INY
   STA   (__local_f2__4),Y
   INY
   STA   (__local_f2__4),Y
   LDA   __local_f2__3
   PHA
   LDA   __local_f2__ps
   PHA
   RTS

f2@run0:
   SUBROUTINE

   LDA   g1+2
   SBC   #$00
   LDA   g1+3
   SBC   #$00
   RTS

f1:
   SUBROUTINE

   LDA   g0
   AND   #$07
   BNE   .or_true@4
   LDA   g1
   CMP   g0
   LDA   g1+1
   SBC   g0+1
   JSR   f2@run0
   BVC   .jcmp_novf@14
   EOR   #$80
.jcmp_novf@14:
   BMI   .or_true@4
   LDA   #$00
   BEQ   .or_end@5
.or_true@4:
   LDA   #$01
.or_end@5:
   STA   __local_f1__l0
   LDA   g0
   ASL
   STA   __local_f1__3
   LDA   g0+1
   ROL
   STA   __local_f1__4
   LDA   __local_f1__l0
   STA   __local_f1__box5
   LDA   #$00
   STA   __local_f1__box5+1
   STA   __local_f1__it_0
   LDY   #$00
   STY   __local_f1__it_1
.loop@2_start:
   LDA   __local_f1__it_0
   CMP   #$03
   LDA   __local_f1__it_1
   SBC   #$00
   BVC   .jcmp_novf@15
   EOR   #$80
.jcmp_novf@15:
   BPL   .loop@2_break
   LDX   #>__local_f1__box5
   LDA   #<__local_f1__box5
   JSR   f5
   DC.B  $00
   CLC
   ADC   __local_f1__it_0
   CLC
   ADC   __local_f1__l0
   STA   __local_f1__l0
   INC   __local_f1__it_0
   BNE   .loop@2_start
   INC   __local_f1__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   __local_f1__l0
   CLC
   ADC   __local_f1__box5
   STA   __local_f1__2
   STA   __zpabi_f2__py
   LDX   #>__local_f1__t0
   LDA   #<__local_f1__t0
   JSR   f2
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   __local_f1__t0
   STA   __local_f1__l0
   LDA   __local_f1__t0+1
   STA   __local_f1__it_0
   LDA   __local_f1__t0+2
   STA   __local_f1__it_1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __local_f1__l0
   CLC
   ADC   __local_f1__it_0
   STA   __local_f1__it_0
   LDA   #$00
   ADC   __local_f1__it_1
   STA   __local_f1__it_1
   LDA   #$00
   ADC   __local_f1__1
   STA   __local_f1__1
   LDA   #$00
   ADC   __local_f1__0
   STA   __local_f1__0
   LDA   __local_f1__3
   EOR   __local_f1__it_0
   STA   __local_f1__it_0
   LDA   __local_f1__4
   EOR   __local_f1__it_1
   STA   __local_f1__it_1
   LDA   #$00
   EOR   __local_f1__1
   STA   __local_f1__1
   LDA   #$00
   EOR   __local_f1__0
   STA   __local_f1__0
   LDA   g1
   CLC
   ADC   __local_f1__it_0
   STA   g1
   LDA   g1+1
   ADC   __local_f1__it_1
   STA   g1+1
   LDA   g1+2
   ADC   __local_f1__1
   STA   g1+2
   LDA   g1+3
   ADC   __local_f1__0
   STA   g1+3
   LDA   __local_f1__2
   BNE   .or_true@8
   LDA   g2
   BNE   .or_true@8
   CLC
   RTS
.or_true@8:
   SEC
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__1
   STX   __local_f0__2
   STY   __local_f0__p0
   LDA   #$00
   ROL
   STA   __local_f0__l0_1
   LDA   g0+1
   LSR
   LDA   g0
   ROR
   STA   __local_f0__r_2
   LDA   #$00
   ROR
   STA   __local_f0__r_3
   TYA
   BNE   .or_true@10
   LDA   #$00
   BEQ   .or_end@11
.or_true@10:
   LDA   #$01
.or_end@11:
   STA   __local_f0__it_1
   LDA   __local_f0__r_3
   SEC
   SBC   __local_f0__it_1
   STA   __local_f0__0
   LDA   __local_f0__r_2
   SBC   #$00
   STA   __local_f0__r_0
   TYA
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_f0__r_6
   TYA
   AND   #$07
   TAX
   LDA   g0
   STA   __local_f0__it_1
   LDA   g0+1
   STA   __local_f0__r_3
   CPX   #$00
   BEQ   .shift_done@21
.shift_loop@20:
   ASL   __local_f0__it_1
   ROL   __local_f0__r_3
   DEX
   BNE   .shift_loop@20
.shift_done@21:
   LDA   __local_f0__it_1
   SEC
   SBC   __local_f0__p0
   STA   __local_f0__r_1
   LDA   __local_f0__r_3
   SBC   __local_f0__r_6
   STA   __local_f0__r_2
   LDA   __local_f0__l0_1
   BNE   .cond_end@13
   LDA   #$09
   STA   __local_f0__p0
   LDA   #$00
   STA   __local_f0__r_6
.cond_end@13:
   LDA   __local_f0__0
   CLC
   ADC   __local_f0__p0
   STA   __local_f0__l0_0
   LDA   __local_f0__r_0
   ADC   __local_f0__r_6
   STA   __local_f0__l0_1
   LDA   #$00
   STA   __local_f0__r_3
   LDY   #$00
   STY   __local_f0__it_1
.loop@3_start:
   LDA   __local_f0__r_3
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BPL   .loop@3_break
   JSR   f4
   LDA   HARGS+8
   CLC
   ADC   __local_f0__r_3
   STA   __local_f0__p0
   LDA   HARGS+9
   ADC   __local_f0__it_1
   STA   __local_f0__r_6
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__p0
   STA   __local_f0__l0_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__r_6
   STA   __local_f0__l0_1
   INC   __local_f0__r_3
   BNE   .loop@3_start
   INC   __local_f0__it_1
   JMP   .loop@3_start
.loop@3_break:
   LDA   g2
   CLC
   ADC   __local_f0__l0_0
   STA   g2
   LDA   __local_f0__r_1
   ORA   __local_f0__r_2
   BEQ   .and_false@14
   LDA   #$01
   BNE   .and_end@15
.and_false@14:
   LDA   #$00
.and_end@15:
   STA   __local_f0__p0
   LDA   g0
   AND   __local_f0__p0
   STA   __local_f0__r_0
   LDA   #$00
   STA   __local_f0__r_1
   LDA   __local_f0__0
   CMP   g2
   BNE   .cmp_true@23
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   STA   __local_f0__p0
   LDA   __local_f0__l0_0
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   TAY
   LDA   __local_f0__l0_0
   CMP   __local_f0__p0
   TYA
   SBC   #$00
   BVC   .cmp_novf@27
   EOR   #$80
.cmp_novf@27:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__it_1
   LDA   __local_f0__l0_0
   ORA   g0
   STA   __local_f0__p0
   LDA   __local_f0__l0_1
   ORA   g0+1
   STA   __local_f0__r_6
   LDA   __local_f0__r_0
   LDY   #$00
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_1
   INY
   STA   (__local_f0__1),Y
   INY
   STA   (__local_f0__1),Y
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__it_1
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__p0
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_6
   INY
   STA   (__local_f0__1),Y
   RTS

main:
   SUBROUTINE

   LDA   #<__local_main__m
   LDX   #>__local_main__m
   LDY   #$13
   SEC
   JSR   f0
   LDA   __local_main__m+1
   STA   __local_main__7
   LDA   __local_main__m+2
   STA   __local_main__6
   LDA   __local_main__m+3
   STA   __local_main__5
   LDA   __local_main__m
   CLC
   ADC   __local_main__m+4
   STA   __local_main__4
   BCC   .carry_inc@1
   INC   __local_main__7
   BNE   .carry_inc@1
   INC   __local_main__6
   BNE   .carry_inc@1
   INC   __local_main__5
.carry_inc@1:
   LDA   __local_main__m+5
   STA   __local_main__3
   LDA   __local_main__m+6
   STA   __local_main__2
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__4
   CLC
   ADC   __local_main__3
   TAY
   LDA   __local_main__7
   ADC   __local_main__2
   TAX
   LDA   __local_main__6
   ADC   __local_main__1
   PHA
   LDA   __local_main__5
   ADC   __local_main__0
   STA   __local_main__5
   LDA   g0
   EOR   g1
   PHA
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   LDA   #$00
   EOR   g1+2
   STA   __local_main__1
   LDA   #$00
   EOR   g1+3
   STA   __local_main__4
   PLA
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__4
   STA   __local_main__0
   TYA
   EOR   __local_main__3
   STA   __local_main__3
   TXA
   EOR   __local_main__2
   STA   __local_main__2
   PLA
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
   STA   g1+1
   STA   g1+2
   STA   g1+3
   LDA   #$73
   STA   g0
   LDA   #$96
   STA   g1
   LDA   #$2F
   STA   g2
   RTS
