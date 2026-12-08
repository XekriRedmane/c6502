SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
__zpabi_f0__p1_0	EQU	$80
__zpabi_f4__p1_0	EQU	$80
__zpabi_f0__p1_1	EQU	$81
__zpabi_f4__p1_1	EQU	$81
__zpabi_f0__p1_2	EQU	$82
__zpabi_f0__p1_3	EQU	$83
__zpabi_f0__py	EQU	$84
__zpabi_f3__p0_0	EQU	$85
__zpabi_f3__p0_1	EQU	$86
__zpabi_f3__p0_2	EQU	$87
__zpabi_f3__p0_3	EQU	$88
__zpabi_f3__p1_0	EQU	$89
__zpabi_f3__p1_1	EQU	$8A
__zpabi_f3__p1_2	EQU	$8B
__zpabi_f3__p1_3	EQU	$8C
__zpabi_f3__p3_0	EQU	$8D
__zpabi_f3__p3_1	EQU	$8E
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_main__mbox	EQU	$97
__local_f0__2	EQU	$9D
__local_f0__3	EQU	$9E
__local_f0__4	EQU	$9F
__local_f0__pc	EQU	$A0
__local_f0__pp	EQU	$A1
__local_f0__5	EQU	$A2
__local_f0__6	EQU	$A3
__local_f0__7	EQU	$A4
__local_f0__8	EQU	$A5
__local_f0__9	EQU	$A6
__local_f0__10	EQU	$A7
__local_f0__11	EQU	$A8
__local_f0__p0	EQU	$A9
__local_f3__0	EQU	$B0
__local_f3__4	EQU	$B4
__local_f3__5	EQU	$B5

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__pc,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__pc,__local_f0__pp,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11,__local_f0__p0,__local_f0__12,__local_f0__13,__local_f0__14,__local_f0__15,__local_f0__16,__local_f0__17 indirect=false in_cycle=false param_regs=A,X,Y,,,,,C,
; def f3 params=__zpabi_f3__pc,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p1_2,__zpabi_f3__p1_3,__zpabi_f3__p2,__zpabi_f3__p3_0,__zpabi_f3__p3_1 locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__5 indirect=false in_cycle=false param_regs=C,,,,,,,,,Y,, carry=true
; def f4 params=__zpabi_f4__p0,__zpabi_f4__p1_0,__zpabi_f4__p1_1 locals=__local_f4__0 indirect=false in_cycle=false param_regs=A,, carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__mbox,__local_main__9,__local_main__10,__local_main__11 indirect=false in_cycle=false
; call f0 -> f3
; call main -> f0
; item f4 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=2 at=auto def=true init=$3A,$00 weight=8
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

f4:
   SUBROUTINE

   LDA   __zpabi_f4__p1_1
   ORA   __zpabi_f4__p1_0
   BEQ   .cmp_end@0
   SEC
   RTS
.cmp_end@0:
   CMP   #$01
   RTS

f3:
   SUBROUTINE

   LDA   g1
   ASL
   TAY
   LDA   g1+1
   ROL
   TAX
   TYA
   CLC
   ADC   g1
   STA   __local_f3__5
   TXA
   ADC   g1+1
   STA   __local_f3__4
   LDA   __zpabi_f3__p0_0
   SEC
   SBC   #$01
   TAY
   LDA   __zpabi_f3__p0_1
   SBC   #$00
   TAX
   LDA   __zpabi_f3__p0_2
   SBC   #$00
   PHA
   LDA   __zpabi_f3__p0_3
   SBC   #$00
   STA   __local_f3__0
   TYA
   CMP   __local_f3__5
   TXA
   SBC   __local_f3__4
   PLA
   SBC   #$00
   LDA   __local_f3__0
   SBC   #$00
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__pp
   STX   __local_f0__5
   STY   __local_f0__p0
   LDA   #$00
   ROL
   STA   __local_f0__pc
   LDA   g1
   AND   #$07
   TAX
   LDA   g0
   STA   __zpabi_f3__p3_0
   LDA   g0+1
   STA   __zpabi_f3__p3_1
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   LSR   __zpabi_f3__p3_1
   ROR   __zpabi_f3__p3_0
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   CPY   __zpabi_f3__p3_0
   LDA   #$00
   SBC   __zpabi_f3__p3_1
   LDA   #$00
   ROL
   STA   __local_f0__11
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   __local_f0__4
   STA   __local_f0__3
   LDY   #$00
   LDA   (__local_f0__pp),Y
   STA   __local_f0__2
   INY
   LDA   (__local_f0__pp),Y
   STA   __zpabi_f3__p3_1
   LDA   #$07
   CMP   __zpabi_f0__p1_0
   LDA   #$00
   SBC   __zpabi_f0__p1_1
   LDA   #$00
   SBC   __zpabi_f0__p1_2
   LDA   #$00
   SBC   __zpabi_f0__p1_3
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   __local_f0__2
   BCC   .carry_inc@0
   INC   __zpabi_f3__p3_1
.carry_inc@0:
   DEY
   STA   (__local_f0__pp),Y
   LDA   __zpabi_f3__p3_1
   INY
   STA   (__local_f0__pp),Y
   LDA   __local_f0__11
   CMP   g0
   LDA   #$00
   SBC   g0+1
   LDA   __local_f0__4
   SBC   #$00
   LDA   __local_f0__3
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__10
   LDA   #$00
   ADC   #$00
   STA   __local_f0__9
   LDA   __local_f0__pc
   BEQ   .cond_else@10
   LDA   __zpabi_f0__p1_0
   ORA   __zpabi_f0__p1_1
   ORA   __zpabi_f0__p1_2
   ORA   __zpabi_f0__p1_3
   BEQ   .and_false@12
   LDA   #$01
   BNE   .cond_end@11
.and_false@12:
   LDA   #$00
   STA   __local_f0__8
   BEQ   .sink@0
.cond_else@10:
   LDA   #$07
.cond_end@11:
   STA   __local_f0__8
   LDA   #$00
.sink@0:
   STA   __local_f0__7
   PHP
   SEI
   LDA   __zpabi_f0__p1_0
   CLC
   SBC   #$E8
   LDA   __zpabi_f0__p1_1
   SBC   #$03
   LDA   __zpabi_f0__p1_2
   SBC   #$00
   LDA   __zpabi_f0__p1_3
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f0__6
   LDA   #$00
   BPL   .sx_done@8
   LDA   #$FF
.sx_done@8:
   STA   __local_f0__5
   STA   __local_f0__pp
   LDA   g1
   AND   #$07
   TAX
   LDA   #$E8
   STA   __local_f0__4
   LDA   #$03
   STA   __local_f0__pc
   CPX   #$00
   BEQ   .shift_done@10
.shift_loop@9:
   ASL   __local_f0__4
   ROL   __local_f0__pc
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   LDA   __local_f0__pc
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f0__3
   STA   __local_f0__2
   LDA   g1
   STA   HARGS
   LDA   g1+1
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDY   HARGS+6
   LDA   __zpabi_f0__p1_0
   AND   #$07
   TAX
   LDA   #$FF
   STA   __zpabi_f3__p3_0
   LDA   #$00
   STA   __zpabi_f3__p3_1
   CPX   #$00
   BEQ   .shift_done@14
.shift_loop@13:
   ASL   __zpabi_f3__p3_0
   ROL   __zpabi_f3__p3_1
   DEX
   BNE   .shift_loop@13
.shift_done@14:
   LDA   __local_f0__6
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   LDA   __local_f0__5
   STA   __zpabi_f3__p0_2
   LDA   __local_f0__pp
   STA   __zpabi_f3__p0_3
   LDA   __local_f0__4
   STA   __zpabi_f3__p1_0
   LDA   __local_f0__pc
   STA   __zpabi_f3__p1_1
   LDA   __local_f0__3
   STA   __zpabi_f3__p1_2
   LDA   __local_f0__2
   STA   __zpabi_f3__p1_3
   SEC
   JSR   f3
   LDA   #$00
   ROL
   STA   __local_f0__2
   PLP
   LDA   __local_f0__11
   CLC
   ADC   __local_f0__10
   STA   __zpabi_f3__p3_1
   LDA   #$00
   ADC   __local_f0__9
   STA   __zpabi_f3__p3_0
   LDA   __zpabi_f3__p3_1
   CLC
   ADC   __local_f0__8
   STA   __zpabi_f3__p3_1
   LDA   __zpabi_f3__p3_0
   ADC   __local_f0__7
   STA   __zpabi_f3__p3_0
   LDA   __zpabi_f3__p3_1
   EOR   __local_f0__2
   CLC
   ADC   g1
   STA   g1
   LDA   g1+1
   ADC   __zpabi_f3__p3_0
   STA   g1+1
   LDA   __zpabi_f0__p1_0
   ORA   #$07
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f0__p1_1
   STA   HARGS+5
   LDA   __zpabi_f0__p1_2
   STA   HARGS+6
   LDA   __zpabi_f0__p1_3
   STA   HARGS+7
   LDA   __local_f0__p0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JMP   udivmod32

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDA   #$FE
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDA   #$FA
   STA   __zpabi_f0__py
   LDA   #<__local_main__mbox
   LDX   #>__local_main__mbox
   LDY   #$3D
   SEC
   JSR   f0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   LDA   HARGS+8
   EOR   __local_main__3
   STA   __local_main__3
   LDA   HARGS+9
   EOR   __local_main__2
   STA   __local_main__2
   LDA   HARGS+10
   STA   HARGS+2
   LDA   HARGS+11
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
   DC.W  $0048

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   LDA   #$3A
   STA   g1
   RTS
