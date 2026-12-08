SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_f0__py	EQU	$80
__local_main__0	EQU	$81
__local_main__1	EQU	$82
__local_main__4	EQU	$85
__local_main__5	EQU	$86
__local_main__6	EQU	$87
__local_main__7	EQU	$88
__local_f0__0	EQU	$89
__local_f0__1	EQU	$8A
__local_f0__l0_1	EQU	$8B
__local_f0__l0_0	EQU	$8C
__local_f0__pc	EQU	$8D
__local_f0__p0_1	EQU	$8E
__local_f0__p0_0	EQU	$8F
__local_rec__0	EQU	$90
__local_rec__1	EQU	$91
__local_rec__2	EQU	$92
__local_rec__3	EQU	$93
__local_rec__4	EQU	$94

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__pc,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__l0_1,__local_f0__l0_0,__local_f0__pc,__local_f0__p0_1,__local_f0__p0_0 indirect=false in_cycle=false param_regs=A,X,C,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=11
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

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   LDA   #$00
   ROL
   STA   __local_f0__pc
   LDA   g0
   CMP   __local_f0__p0_0
   LDA   g0+1
   SBC   __local_f0__p0_1
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__1
   LDA   #$00
   ADC   #$00
   STA   __local_f0__0
   LDA   g0
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   g0+1
   ADC   __local_f0__0
   AND   #$3F
   LDX   __local_f0__1
   STX   __local_f0__l0_0
   EOR   #$20
   SEC
   SBC   #$20
   STA   __local_f0__l0_1
   LDA   __local_f0__pc
   BEQ   .cond_else@13
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_end@3
   LDA   #$FF
   CMP   g0
   BEQ   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   JMP   .cond_end@14
.cond_else@13:
   LDA   #$02
.cond_end@14:
   STA   __local_f0__1
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__l0_1
   ADC   #$00
   AND   #$3F
   EOR   #$20
   SEC
   SBC   #$20
   STA   __local_f0__0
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
   LDA   __local_f0__1
   INY
   STA   (SSP),Y
   LDA   __local_f0__0
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   __local_f0__p0_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__p0_1
   STA   HARGS+3
   LDA   #$03
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+6
   ORA   #$07
   TAY
   LDA   HARGS+7
   AND   #$3F
   EOR   #$20
   SEC
   SBC   #$20
   TAX
   TYA
   RTS

main:
   SUBROUTINE

   LDA   #$0D
   STA   __zpabi_f0__py
   LDX   #$00
   LDA   #$F4
   SEC
   JSR   f0
   STA   __local_main__7
   STX   __local_main__6
   TXA
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_main__5
   STA   __local_main__4
   LDA   g0+1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__7
   EOR   g0
   STA   HARGS
   TXA
   EOR   g0+1
   STA   HARGS+1
   LDA   __local_main__5
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__4
   EOR   __local_main__0
   STA   HARGS+3
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__7
   EOR   g0
   TAY
   LDA   __local_main__6
   EOR   g0+1
   TAX
   TYA
   EOR   HARGS+5
   TAY
   TXA
   EOR   HARGS+6
   TAX
   TYA
   RTS

g0:
   DC.W  $0055
