SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_f1__0	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f1__1	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__local_f1__it_1	EQU	$82
__zpabi_f0__p0_2	EQU	$82
__local_f1__it_0	EQU	$83
__zpabi_f0__p0_3	EQU	$83
__local_f1__l0	EQU	$84
__zpabi_f0__p1_0	EQU	$84
__local_f1__box4	EQU	$85
__zpabi_f0__p1_1	EQU	$85
__zpabi_f0__p1_2	EQU	$86
__zpabi_f0__p1_3	EQU	$87
__zpabi_f0__p3_0	EQU	$88
__zpabi_f0__p3_1	EQU	$89
__zpabi_f0__p3_2	EQU	$8A
__zpabi_f0__p3_3	EQU	$8B
__zpabi_f0__pp_0	EQU	$8C
__zpabi_f0__pp_1	EQU	$8D
__zpabi_f0__py	EQU	$8E
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_main__mbox	EQU	$94
__local_f0__0	EQU	$98
__local_f0__1	EQU	$99
__local_f0__2	EQU	$9A
__local_f0__3	EQU	$9B
__local_f0__4	EQU	$9C
__local_f0__5	EQU	$9D
__local_f0__it_1	EQU	$9E
__local_f0__it_0	EQU	$9F
__local_f0__l0_1	EQU	$A0
__local_f0__l0_0	EQU	$A1
__local_f0__l0_3	EQU	$A2
__local_f0__l0_2	EQU	$A3
__local_f0__pc	EQU	$A4
__local_f0__p2	EQU	$A5
__local_f0__box4	EQU	$A6
__local_f4__0	EQU	$AC
__local_f4__1	EQU	$AD
__local_f4__2	EQU	$AE
__local_f4__3	EQU	$AF
__local_f4__pp	EQU	$B4
__local_f4__8	EQU	$B5
__local_rec__0	EQU	$B6
__local_rec__1	EQU	$B7
__local_rec__2	EQU	$B8
__local_rec__3	EQU	$B9
__local_rec__4	EQU	$BA

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__p3_2,__zpabi_f0__p3_3,__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__py,__zpabi_f0__pc locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__it_1,__local_f0__it_0,__local_f0__l0_1,__local_f0__l0_0,__local_f0__l0_3,__local_f0__l0_2,__local_f0__pc,__local_f0__p2,__local_f0__box4,__local_f0__7,__local_f0__8,__local_f0__9,__local_f0__10,__local_f0__11 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,,,C carry=true
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__it_1,__local_f1__it_0,__local_f1__l0,__local_f1__box4,__local_f1__3,__local_f1__4,__local_f1__5 indirect=false in_cycle=false carry=true
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__py locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__pp,__local_f4__8 indirect=false in_cycle=false param_regs=A,X,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__mbox,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> f4
; call f1 -> f4
; call f4 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f1 section=.text local=false zero=false into=f1@tail0
; item f1@tail0 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$27,$00,$00,$00 weight=19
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

f4:
   SUBROUTINE

   STA   __local_f4__pp
   STX   __local_f4__8
   LDA   g0+3
   CMP   g0+3
   BNE   .thread@0
   LDA   g0+2
   CMP   g0+2
   BNE   .thread@0
   LDA   g0+1
   CMP   g0+1
   BNE   .thread@0
   LDA   g0
   CMP   g0
   BEQ   .cmp_true@1
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@1:
   LDA   #$01
.cmp_end@2:
   AND   #$03
   STA   __local_f4__3
   LDA   __local_f4__pp
   STA   DPTR
   LDY   #$00
   LDA   (__local_f4__pp),Y
   STA   __local_f4__2
   INY
   LDA   (__local_f4__pp),Y
   STA   __local_f4__1
   LDA   __local_f4__3
   CMP   __local_f4__3
   BNE   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   CLC
   ADC   __local_f4__2
   BCC   .carry_inc@1
   INC   __local_f4__1
.carry_inc@1:
   DEY
   STA   (__local_f4__pp),Y
   LDA   __local_f4__1
   INY
   STA   (__local_f4__pp),Y
   DEY
   LDA   (__local_f4__pp),Y
   STA   __local_f4__1
   STX   DPTR+1
   CMP   __local_f4__3
   INY
   LDA   (__local_f4__pp),Y
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f4__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   __local_f4__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   #$E8
   STA   HARGS+8
   LDA   #$03
   STA   HARGS+9
   LDA   #$00
   STA   HARGS+10
   STA   HARGS+11
   RTS

f1:
   SUBROUTINE

   LDA   g0
   AND   #$07
   TAX
   LDA   #$07
   STA   __local_f1__l0
   CPX   #$00
   BEQ   .shift_done@8
.shift_loop@7:
   ASL   __local_f1__l0
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   __local_f1__l0
   STA   __local_f1__box4
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   __local_f1__box4+1
   LDA   #$00
   STA   __local_f1__it_0
   LDY   #$00
   STY   __local_f1__it_1
.loop@1_start:
   LDA   __local_f1__it_0
   CMP   #$03
   LDA   __local_f1__it_1
   SBC   #$00
   BVC   .jcmp_novf@11
   EOR   #$80
.jcmp_novf@11:
   BPL   .loop@1_break
   LDA   __local_f1__l0
   BNE   .or_true@5
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BNE   .or_true@5
   LDY   #$00
   BEQ   .or_end@6
.or_true@5:
   LDY   #$01
.or_end@6:
   LDA   #<__local_f1__box4
   LDX   #>__local_f1__box4
   JSR   f4
   LDA   HARGS+8
   CLC
   ADC   __local_f1__it_0
   CLC
   ADC   __local_f1__l0
   STA   __local_f1__l0
   INC   __local_f1__it_0
   BNE   .loop@1_start
   INC   __local_f1__it_1
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f1__l0
   CLC
   ADC   __local_f1__box4
   STA   __local_f1__it_0
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f1__it_1
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   g0
   CLC
   ADC   __local_f1__it_0
   STA   g0
   LDA   g0+1
   ADC   __local_f1__it_1
   STA   g0+1
   LDA   g0+2
   ADC   __local_f1__1
   STA   g0+2
   LDA   g0+3
   ADC   __local_f1__0
   STA   g0+3
   ORA   g0+2
   ORA   g0+1
   ORA   g0

f1@tail0:
   SUBROUTINE

   BEQ   .cmp_end@14
   SEC
   RTS
.cmp_end@14:
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__p2
   LDA   #$00
   ROL
   STA   __local_f0__pc
   LDA   __zpabi_f0__p1_0
   CLC
   ADC   __zpabi_f0__p1_0
   STA   __local_f0__l0_0
   LDA   __zpabi_f0__p1_1
   ADC   __zpabi_f0__p1_1
   STA   __local_f0__l0_1
   LDA   __zpabi_f0__p1_2
   ADC   __zpabi_f0__p1_2
   STA   __local_f0__it_0
   LDA   __zpabi_f0__p1_3
   ADC   __zpabi_f0__p1_3
   STA   __local_f0__it_1
   TYA
   CLC
   SBC   g0
   LDA   #$00
   SBC   g0+1
   LDA   #$00
   SBC   g0+2
   LDA   #$00
   SBC   g0+3
   LDA   #$00
   ROL
   STA   __local_f0__2
   LDA   #$00
   BPL   .sx_done@16
   LDA   #$FF
.sx_done@16:
   STA   __local_f0__5
   STA   __local_f0__4
   LDY   #$01
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__1
   DEY
   LDA   (__zpabi_f0__pp_0),Y
   CLC
   ADC   #$03
   BCC   .carry_inc@2
   INC   __local_f0__1
.carry_inc@2:
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   INY
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__p2
   ORA   __local_f0__2
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__3
   LDA   #$00
   ADC   #$00
   STA   __local_f0__2
   LDA   #$00
   ADC   __local_f0__5
   STA   __local_f0__1
   LDA   #$00
   ADC   __local_f0__4
   STA   __local_f0__0
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__3
   STA   __local_f0__3
   LDA   __local_f0__l0_1
   ADC   __local_f0__2
   STA   __local_f0__2
   LDA   __local_f0__it_0
   ADC   __local_f0__1
   STA   __local_f0__l0_2
   LDA   __local_f0__it_1
   ADC   __local_f0__0
   STA   __local_f0__l0_3
   LDA   __local_f0__pc
   BEQ   .cond_else@7
   LDA   __local_f0__3
   STA   __local_f0__1
   LDA   __local_f0__2
   JMP   .cond_end@8
.cond_else@7:
   LDA   #$03
   STA   __local_f0__1
   LDA   #$00
.cond_end@8:
   STA   __local_f0__0
   LDA   __local_f0__3
   CLC
   ADC   __local_f0__1
   STA   __local_f0__l0_0
   LDA   __local_f0__2
   ADC   __local_f0__0
   STA   __local_f0__l0_1
   BCC   .carry_inc@3
   INC   __local_f0__l0_2
   BNE   .carry_inc@3
   INC   __local_f0__l0_3
.carry_inc@3:
   STA   __local_f0__box4+1
   LDA   __local_f0__l0_0
   STA   __local_f0__box4
   LDA   #$00
   STA   __local_f0__it_0
   DEY
   STY   __local_f0__it_1
.loop@2_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@17
   EOR   #$80
.jcmp_novf@17:
   BPL   .loop@2_break
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   EOR   __zpabi_f0__p3_0
   TAY
   LDA   #<__local_f0__box4
   LDX   #>__local_f0__box4
   JSR   f4
   LDA   __local_f0__it_1
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   HARGS+8
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__3
   LDA   HARGS+9
   ADC   __local_f0__it_1
   STA   __local_f0__2
   LDA   HARGS+10
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   HARGS+11
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__3
   STA   __local_f0__l0_0
   LDA   __local_f0__l0_1
   ADC   __local_f0__2
   STA   __local_f0__l0_1
   LDA   __local_f0__l0_2
   ADC   __local_f0__1
   STA   __local_f0__l0_2
   LDA   __local_f0__l0_3
   ADC   __local_f0__0
   STA   __local_f0__l0_3
   INC   __local_f0__it_0
   BNE   .loop@2_start
   INC   __local_f0__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   __local_f0__box4
   STA   __local_f0__3
   LDA   __local_f0__box4+1
   STA   __local_f0__2
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__3
   STA   __local_f0__3
   LDA   __local_f0__l0_1
   ADC   __local_f0__2
   STA   __local_f0__2
   LDA   __local_f0__l0_2
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__l0_3
   ADC   __local_f0__0
   STA   __local_f0__0
   LDA   g0
   CLC
   ADC   __local_f0__3
   STA   g0
   LDA   g0+1
   ADC   __local_f0__2
   STA   g0+1
   LDA   g0+2
   ADC   __local_f0__1
   STA   g0+2
   LDA   g0+3
   ADC   __local_f0__0
   STA   g0+3
   LDA   __local_f0__p2
   JMP   f1@tail0

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDY   #$AF
   STY   __zpabi_f0__p0_0
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   STA   __zpabi_f0__p3_1
   STA   __zpabi_f0__p3_2
   STA   __zpabi_f0__p3_3
   LDA   #$67
   STA   __zpabi_f0__p1_0
   LDA   #$05
   STA   __zpabi_f0__p3_0
   LDA   #<__local_main__mbox
   STA   __zpabi_f0__pp_0
   LDA   #>__local_main__mbox
   STA   __zpabi_f0__pp_1
   LDA   #$B1
   STA   __zpabi_f0__py
   LDY   #$2C
   CLC
   JSR   f0
   LDA   #$00
   ROL
   EOR   g0
   STA   __local_main__3
   LDA   #$00
   EOR   g0+1
   STA   __local_main__2
   LDA   #$00
   EOR   g0+2
   STA   HARGS+2
   LDA   #$00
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$27
   STA   g0
   RTS
