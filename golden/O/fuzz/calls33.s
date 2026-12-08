SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
__zpabi_f0__p0_0	EQU	$80
__zpabi_f2__p2_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f2__p2_1	EQU	$81
__zpabi_f0__p1_0	EQU	$82
__zpabi_f2__p2_2	EQU	$82
__zpabi_f0__p1_1	EQU	$83
__zpabi_f2__p2_3	EQU	$83
__zpabi_f0__p1_2	EQU	$84
__zpabi_f2__p3_0	EQU	$84
__zpabi_f0__p1_3	EQU	$85
__zpabi_f2__p3_1	EQU	$85
__zpabi_f0__p2_0	EQU	$86
__zpabi_f2__p3_2	EQU	$86
__zpabi_f0__p2_1	EQU	$87
__zpabi_f2__p3_3	EQU	$87
__local_f1__0	EQU	$88
__zpabi_f0__p2_2	EQU	$88
__local_f1__q	EQU	$89
__zpabi_f0__p2_3	EQU	$89
__local_f1__ps_1	EQU	$8A
__local_main__0	EQU	$8A
__local_main__1	EQU	$8B
__local_f1__2	EQU	$8C
__local_main__2	EQU	$8C
__local_f1__l0_2	EQU	$8D
__local_main__3	EQU	$8D
__local_f1__l0_1	EQU	$8E
__local_f1__l0_0	EQU	$8F
__local_f1__l0_3	EQU	$90
__local_f2__p0_0	EQU	$92
__local_f2__p0_1	EQU	$93
__local_f2__0	EQU	$94
__local_f2__p1	EQU	$95
__local_rec__0	EQU	$97
__local_rec__1	EQU	$98
__local_rec__2	EQU	$99
__local_rec__3	EQU	$9A
__local_rec__4	EQU	$9B

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1 locals= indirect=false in_cycle=false param_regs=,,,,,,,,,,A,X
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1 locals=__local_f1__0,__local_f1__q,__local_f1__ps_1,__local_f1__1,__local_f1__2,__local_f1__l0_2,__local_f1__l0_1,__local_f1__l0_0,__local_f1__l0_3,__local_f1__3 indirect=false in_cycle=false param_regs=S,S
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3,__zpabi_f2__p3_0,__zpabi_f2__p3_1,__zpabi_f2__p3_2,__zpabi_f2__p3_3 locals=__local_f2__p0_0,__local_f2__p0_1,__local_f2__0,__local_f2__p1,__local_f2__1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,, carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f1 -> f2
; call f1 -> rec
; call f2 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f2@in section=.text local=false zero=false into=f2
; item f2 section=.text local=false zero=false
; item f2@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g2 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$46 weight=9
; zp g1 size=2 at=auto def=true init=$A6,$00 weight=6
; runtime hargs_size=32 hargs_need=12
; soft_stack
; @zp-link-meta-end

rec:
   SUBROUTINE

   ; prologue: 4 arg bytes, 0 local bytes
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$01
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$05
   LDA   (FP),Y
   ASL
   ASL
   ASL
   STA   __local_rec__0
   SEC
   SBC   (FP),Y
   STA   __local_rec__4
   DEY
   LDA   (FP),Y
   BMI   .jcmp_neg@0
   DEY
   ORA   (FP),Y
   BNE   .if_end@0
.jcmp_neg@0:
   LDY   #$05
   LDA   (FP),Y
   STA   __local_rec__0
   INY
   LDA   (FP),Y
   LDX   #$00
   LDA   __local_rec__0

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$06
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$01
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS
.if_end@0:
   LDY   #$05
   LDA   (FP),Y
   ASL
   STA   __local_rec__2
   INY
   LDA   (FP),Y
   ROL
   STA   __local_rec__3
   LDA   __local_rec__2
   CLC
   DEY
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__3
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   LDA   __local_rec__1
   PHA
   LDA   __local_rec__0
   PHA
   LDA   __local_rec__1
   CLC
   LDY   #$03
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__0
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   __local_rec__3
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   __local_rec__2
   LDA   __local_rec__0
   AND   #$03
   STA   __local_rec__0
   LDA   __local_rec__4
   PHA
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   __local_rec__3
   LDY   #$01
   STA   (SSP),Y
   LDA   __local_rec__2
   INY
   STA   (SSP),Y
   LDA   __local_rec__1
   INY
   STA   (SSP),Y
   LDA   __local_rec__0
   INY
   STA   (SSP),Y
   JSR   rec
   STA   __local_rec__4
   STX   __local_rec__3
   PLA
   STA   __local_rec__2
   PLA
   PLA
   STA   __local_rec__0
   LDA   __local_rec__4
   CLC
   ADC   __local_rec__2
   STA   __local_rec__2
   BCC   .carry_inc@0
   INC   __local_rec__3
.carry_inc@0:
   LDA   __local_rec__0
   AND   #$0F
   CLC
   ADC   __local_rec__2
   TAY
   LDA   __local_rec__3
   ADC   #$00
   AND   #$03
   TAX
   TYA

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$06
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$01
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS

f2@in:
   SUBROUTINE

   STA   HARGS
   STY   HARGS+1
   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$04
   LDA   (DPTR),Y
   STA   __zpabi_f2__p3_3
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p3_2
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p3_1
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f2__p3_0
   LDA   DPTR
   CLC
   ADC   #$04
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA
   LDY   HARGS+1
   LDA   HARGS

f2:
   SUBROUTINE

   STA   __local_f2__p0_0
   STX   __local_f2__p0_1
   STY   __local_f2__p1
   LDA   #$FF
   JSR   f2@run0
   STA   __local_f2__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   __local_f2__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   __local_f2__p1
   AND   #$07
   TAX
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_f2__p0_0
   ROL   __local_f2__p0_1
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   __local_f2__p0_0
   STA   HARGS
   LDA   __local_f2__p0_1
   STA   HARGS+1
   LDA   __zpabi_f2__p3_0
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+5
   ORA   HARGS+4
   BEQ   .cmp_end@3
   SEC
   RTS
.cmp_end@3:
   CMP   #$01
   RTS

f2@run0:
   SUBROUTINE

   CLC
   SBC   g1
   LDA   #$00
   SBC   g1+1
   LDA   #$00
   ROL
   RTS

f1:
   SUBROUTINE

   JSR   inline_str_arg
   STA   __local_f1__q
   STX   __local_f1__ps_1
   LDA   g0
   ORA   #$01
   STA   HARGS+1
   LDA   g0
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   CLC
   SBC   HARGS+3
   LDA   #$00
   ROL
   STA   __local_f1__l0_0
   LDA   #$00
   BPL   .sx_done@5
   LDA   #$FF
.sx_done@5:
   STA   __local_f1__l0_2
   STA   __local_f1__l0_3
   LDA   #$00
   STA   __local_f1__l0_1
   LDY   #$00
   BEQ   .loop@0_start
.f1@rot@0:
   LDA   __local_f1__l0_0
   CLC
   ADC   __local_f1__0
   STA   __local_f1__l0_0
   BCC   .carry_inc@1
   INC   __local_f1__l0_1
   BNE   .carry_inc@1
   INC   __local_f1__l0_2
   BNE   .carry_inc@1
   INC   __local_f1__l0_3
.carry_inc@1:
   INY
   BNE   .loop@0_start
   INC   __local_f1__ps_1
.loop@0_start:
   LDA   (__local_f1__q),Y
   STA   __local_f1__0
   BNE   .f1@rot@0
   LDA   g0
   JSR   f2@run0
   TAY
   LDA   g0
   STA   __local_f1__ps_1
   LDA   g1
   AND   #$07
   TAX
   LDA   #$00
   STA   __zpabi_f2__p2_1
   CPX   #$00
   BEQ   .shift_done@7
.shift_loop@6:
   ASL   __local_f1__ps_1
   ROL   __zpabi_f2__p2_1
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDA   __zpabi_f2__p2_1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __zpabi_f2__p2_2
   STA   __zpabi_f2__p2_3
   LDA   g1
   STA   __local_f1__q
   STA   __zpabi_f2__p3_0
   LDA   __local_f1__ps_1
   STA   __zpabi_f2__p2_0
   LDA   g1+1
   STA   __zpabi_f2__p3_1
   LDA   #$00
   STA   __zpabi_f2__p3_2
   STA   __zpabi_f2__p3_3
   LDA   g0
   LDX   #$00
   JSR   f2
   LDA   #$00
   ROL
   STA   __local_f1__0
   LDA   __local_f1__l0_0
   EOR   __local_f1__0
   STA   __local_f1__l0_0
   LDA   __local_f1__l0_3
   STA   __local_f1__2
   LDA   g0
   AND   g2
   STA   __local_f1__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   __local_f1__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   STA   __zpabi_f2__p2_1
   STX   __local_f1__ps_1
   TXA
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   __local_f1__q
   STA   __local_f1__0
   LDA   __local_f1__l0_0
   CLC
   ADC   __zpabi_f2__p2_1
   STA   HARGS
   LDA   __local_f1__l0_1
   ADC   __local_f1__ps_1
   STA   HARGS+1
   LDA   __local_f1__l0_2
   ADC   __local_f1__q
   STA   HARGS+2
   LDA   __local_f1__2
   ADC   __local_f1__0
   STA   HARGS+3
   LDA   g2
   AND   #$07
   STA   HARGS+4
   JSR   asl32
   LDA   g1
   CMP   HARGS+5
   LDA   g1+1
   SBC   HARGS+6
   LDA   #$00
   SBC   HARGS+7
   LDA   #$00
   SBC   HARGS+8
   LDA   #$00
   ROL
   STA   __local_f1__ps_1
   LDA   #$00
   BPL   .sx_done@13
   LDA   #$FF
.sx_done@13:
   STA   __local_f1__q
   STA   __local_f1__0
   JSR   inline_str_ret
   LDA   __local_f1__ps_1
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   __local_f1__q
   STA   HARGS+10
   LDA   __local_f1__0
   STA   HARGS+11
   RTS

f0:
   SUBROUTINE

   LDA   #$FF
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

main:
   SUBROUTINE

   LDA   #$91
   STA   __zpabi_f0__p0_0
   LDA   #$90
   STA   __zpabi_f0__p1_0
   LDA   #$C4
   STA   __zpabi_f0__p2_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   LDX   #$00
   LDA   #$9F
   JSR   f0
   LDA   g0
   EOR   g1
   TAY
   LDA   #$00
   EOR   g1+1
   TAX
   TYA
   EOR   g2
   STA   __local_main__3
   TXA
   EOR   g2+1
   STA   __local_main__2
   LDA   #$00
   EOR   g2+2
   STA   __local_main__1
   LDA   #$00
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
   DC.L  $00000087

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   LDA   #$46
   STA   g0
   LDA   #$A6
   STA   g1
   RTS
