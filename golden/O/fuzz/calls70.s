SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__zpabi_f0__p2_0	EQU	$80
__zpabi_f2__p2	EQU	$80
__zpabi_f0__p2_1	EQU	$81
__zpabi_f2__pp_0	EQU	$81
__zpabi_f0__p2_2	EQU	$82
__zpabi_f2__pp_1	EQU	$82
__local_f2__0	EQU	$83
__zpabi_f0__p2_3	EQU	$83
__local_f2__p1	EQU	$84
__zpabi_f0__p3_0	EQU	$84
__local_f2__1	EQU	$85
__zpabi_f0__p3_1	EQU	$85
__local_f2__2	EQU	$86
__zpabi_f1__p2_0	EQU	$86
__local_f2__3	EQU	$87
__zpabi_f1__p2_1	EQU	$87
__local_f2__4	EQU	$88
__zpabi_f1__p2_2	EQU	$88
__local_f2__5	EQU	$89
__zpabi_f1__p2_3	EQU	$89
__zpabi_f0__p1_0	EQU	$8A
__zpabi_f1__p0_0	EQU	$8A
__zpabi_f0__p1_1	EQU	$8B
__zpabi_f1__p0_1	EQU	$8B
__zpabi_f0__p1_2	EQU	$8C
__zpabi_f1__p0_2	EQU	$8C
__zpabi_f0__p1_3	EQU	$8D
__zpabi_f1__p0_3	EQU	$8D
__local_main__2	EQU	$90
__local_main__3	EQU	$91
__local_f0__t0_0	EQU	$9A
__local_f0__q	EQU	$9B
__local_f0__t0_1	EQU	$9C
__local_f0__it_1	EQU	$9D
__local_f0__it_0	EQU	$9E
__local_f0__l1_1	EQU	$9F
__local_f0__l1_0	EQU	$A0
__local_f0__0	EQU	$A1
__local_f0__1	EQU	$A2
__local_f0__l0_1	EQU	$A3
__local_f0__l0_0	EQU	$A4
__local_f0__2	EQU	$A5
__local_f0__p0	EQU	$A6
__local_rec__0	EQU	$A8
__local_rec__1	EQU	$A9
__local_rec__2	EQU	$AA
__local_rec__3	EQU	$AB
__local_rec__4	EQU	$AC

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1 locals=__local_f0__t0_0,__local_f0__q,__local_f0__t0_1,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_1,__local_f0__l1_0,__local_f0__0,__local_f0__1,__local_f0__l0_1,__local_f0__l0_0,__local_f0__2,__local_f0__p0,__local_f0__3 indirect=false in_cycle=false param_regs=S,S,A,,,,,,,,,,
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3,__zpabi_f1__p1,__zpabi_f1__pc,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__p2_2,__zpabi_f1__p2_3 locals=__local_f1__r indirect=false in_cycle=false param_regs=,,,,A,C,,,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1,__zpabi_f2__p2,__zpabi_f2__pp_0,__zpabi_f2__pp_1 locals=__local_f2__0,__local_f2__p1,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=A,X,Y,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> f1
; call f0 -> rec
; call main -> f0
; call rec -> rec saved
; share member=f0:__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3 member=f1:__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3 live=f0:f1 forward=f0>f1
; item rec section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$75,$00,$00,$00 weight=15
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

f2:
   SUBROUTINE

   LDA   g0
   CMP   g0
   LDA   g0+1
   SBC   g0+1
   LDA   g0+2
   SBC   g0+2
   LDA   g0+3
   SBC   g0+3
   LDA   #$00
   ROL
   AND   #$07
   TAX
   LDA   g1
   STA   __local_f2__4
   LDA   g1+1
   STA   __local_f2__5
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_f2__4
   ROL   __local_f2__5
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   TYA
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   HARGS+3
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   STY   HARGS+2
   JSR   mul16
   LDA   HARGS+4
   STA   __local_f2__3
   LDA   HARGS+5
   STA   __local_f2__2
   LDY   #$00
   LDA   (__zpabi_f2__pp_0),Y
   STA   __local_f2__p1
   INY
   LDA   (__zpabi_f2__pp_0),Y
   STA   __local_f2__1
   LDA   __zpabi_f2__p2
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_f2__0
   LDA   __local_f2__p1
   CLC
   ADC   __zpabi_f2__p2
   STA   __local_f2__p1
   LDA   __local_f2__1
   ADC   __local_f2__0
   STA   (__zpabi_f2__pp_0),Y
   LDA   __local_f2__p1
   DEY
   STA   (__zpabi_f2__pp_0),Y
   LDA   (__zpabi_f2__pp_0),Y
   STA   __local_f2__0
   INY
   LDA   (__zpabi_f2__pp_0),Y
   STA   __local_f2__p1
   LDA   __local_f2__3
   SEC
   SBC   __local_f2__0
   TAY
   LDA   __local_f2__2
   SBC   __local_f2__p1
   TAX
   TYA
   EOR   __local_f2__4
   TAY
   TXA
   EOR   __local_f2__5
   TAX
   TYA
   RTS

f1:
   SUBROUTINE

   LDA   g0
   LDX   g0+1
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0
   JSR   inline_str_arg
   STA   __local_f0__q
   STX   __local_f0__t0_1
   LDA   g0
   STA   __local_f0__l0_0
   LDA   g0+1
   STA   __local_f0__l0_1
   LDA   __zpabi_f1__p0_0
   EOR   #$FF
   STA   __local_f0__2
   LDA   __zpabi_f1__p0_1
   EOR   #$FF
   STA   __local_f0__1
   LDA   __zpabi_f1__p0_2
   EOR   #$FF
   STA   __local_f0__0
   LDA   __zpabi_f1__p0_3
   EOR   #$FF
   STA   __local_f0__l1_0
   LDA   g0
   ORA   #$01
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   LDA   __local_f0__p0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_f0__it_1
   STA   __local_f0__t0_0
   LDA   __local_f0__l1_0
   CMP   __local_f0__t0_0
   BNE   .thread@0
   LDA   __local_f0__0
   CMP   __local_f0__it_1
   BNE   .thread@0
   LDA   __local_f0__1
   CMP   HARGS+7
   BNE   .thread@0
   LDA   __local_f0__2
   CMP   HARGS+6
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __local_f0__l1_0
   LDA   __zpabi_f1__p0_0
   AND   #$07
   TAX
   LDA   __local_f0__l0_0
   STA   __local_f0__it_0
   LDA   __local_f0__l0_1
   STA   __local_f0__l1_1
   CPX   #$00
   BEQ   .shift_done@13
.shift_loop@12:
   LDA   __local_f0__l1_1
   ASL
   ROR   __local_f0__l1_1
   ROR   __local_f0__it_0
   DEX
   BNE   .shift_loop@12
.shift_done@13:
   LDA   __local_f0__l1_0
   EOR   #$01
   STA   __local_f0__it_1
   LDA   __local_f0__it_0
   SEC
   SBC   __local_f0__it_1
   STA   __local_f0__2
   LDY   #$00
   BEQ   .loop@0_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__t0_0
   STA   __local_f0__l0_0
   BCC   .carry_inc@1
   INC   __local_f0__l0_1
.carry_inc@1:
   INC   __local_f0__q
   BNE   .loop@0_start
   INC   __local_f0__t0_1
.loop@0_start:
   LDA   __local_f0__q
   STA   DPTR
   LDA   __local_f0__t0_1
   STA   DPTR+1
   LDA   (__local_f0__q),Y
   STA   __local_f0__t0_0
   BNE   .f0@rot@0
   LDA   __local_f0__l0_1
   BMI   .sx_neg@14
   TYA
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   #$00
   STA   __local_f0__l1_1
   STA   __local_f0__it_0
   STY   __local_f0__it_1
.loop@1_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@16
   EOR   #$80
.jcmp_novf@16:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   __local_f0__p0
   CLC
   SBC   __zpabi_f1__p0_0
   LDA   #$00
   SBC   __zpabi_f1__p0_1
   LDA   #$00
   SBC   __zpabi_f1__p0_2
   LDA   #$00
   SBC   __zpabi_f1__p0_3
   LDA   #$00
   ROL
   STA   __local_f0__t0_0
   LDA   #$2C
   CMP   __local_f0__t0_0
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__q
   LDA   g0+3
   CMP   __local_f0__0
   BNE   .thread@1
   LDA   g0+2
   CMP   __local_f0__1
   BNE   .thread@1
   LDA   g0+1
   CMP   __local_f0__l0_1
   BNE   .thread@1
   LDA   g0
   CMP   __local_f0__l0_0
   BEQ   .cmp_true@18
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   STA   __local_f0__t0_0
   LDA   #$00
   BPL   .sx_done@22
   LDA   #$FF
.sx_done@22:
   STA   __zpabi_f1__p2_2
   STA   __zpabi_f1__p2_3
   LDA   __local_f0__t0_0
   STA   __zpabi_f1__p2_0
   LDA   #$00
   STA   __zpabi_f1__p2_1
   LDA   __local_f0__q
   LSR
   LDA   __local_f0__2
   JSR   f1
   STA   __local_f0__t0_0
   STX   __local_f0__t0_1
   CLC
   ADC   __local_f0__t0_0
   BCC   .carry_inc@2
   INC   __local_f0__t0_1
   CLC
.carry_inc@2:
   ADC   __local_f0__it_0
   STA   __local_f0__q
   LDA   __local_f0__t0_1
   ADC   __local_f0__it_1
   STA   __local_f0__t0_0
   LDA   __local_f0__l1_0
   CLC
   ADC   __local_f0__q
   STA   __local_f0__l1_0
   LDA   __local_f0__l1_1
   ADC   __local_f0__t0_0
   STA   __local_f0__l1_1
   INC   __local_f0__it_0
   BNE   .lb_skip@0
   INC   __local_f0__it_1
.lb_skip@0:
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f0__l1_1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_f0__q
   STA   __local_f0__t0_0
   LDA   g0
   CLC
   ADC   __local_f0__l1_0
   STA   g0
   LDA   g0+1
   ADC   __local_f0__l1_1
   STA   g0+1
   LDA   g0+2
   ADC   __local_f0__q
   STA   g0+2
   LDA   g0+3
   ADC   __local_f0__t0_0
   STA   g0+3
   LDA   __zpabi_f1__p0_0
   STA   __local_f0__q
   LDA   __zpabi_f1__p0_1
   STA   __local_f0__t0_0
   LDA   __zpabi_f0__p2_0
   EOR   __local_f0__q
   STA   __local_f0__q
   LDA   __zpabi_f0__p2_1
   EOR   __local_f0__t0_0
   STA   __local_f0__t0_0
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
   LDA   __local_f0__q
   INY
   STA   (SSP),Y
   LDA   __local_f0__t0_0
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   __zpabi_f0__p3_0
   STA   __local_f0__q
   LDA   #$7F
   AND   __zpabi_f0__p3_1
   STA   __local_f0__t0_0
   LDA   #$01
   CLC
   SBC   __local_f0__q
   LDA   #$00
   SBC   __local_f0__t0_0
   LDA   #$00
   ROL
   STA   __local_f0__t0_1
   LDA   #$00
   BPL   .sx_done@26
   LDA   #$FF
.sx_done@26:
   STA   __local_f0__q
   STA   __local_f0__t0_0
   JSR   inline_str_ret
   LDA   __local_f0__t0_1
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   __local_f0__q
   STA   HARGS+10
   LDA   __local_f0__t0_0
   STA   HARGS+11
   RTS

main:
   SUBROUTINE

   LDA   #$61
   STA   __zpabi_f0__p1_0
   LDA   #$42
   STA   __zpabi_f0__p2_0
   LDA   #$A6
   STA   __zpabi_f0__p3_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p3_1
   LDA   #$3C
   JSR   f0
   DC.B  $C1, $FF, $00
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
   EOR   g0+2
   STA   HARGS+2
   LDA   HARGS+11
   EOR   g0+3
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
   DC.W  $0022

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$75
   STA   g0
   RTS
