SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_f0__p1_0	EQU	$80
__zpabi_f1__p0_0	EQU	$80
__zpabi_f0__p1_1	EQU	$81
__zpabi_f1__p0_1	EQU	$81
__zpabi_f0__p1_2	EQU	$82
__zpabi_f1__p0_2	EQU	$82
__zpabi_f0__p1_3	EQU	$83
__zpabi_f1__p0_3	EQU	$83
__zpabi_f0__pp_0	EQU	$84
__zpabi_f1__p1_0	EQU	$84
__zpabi_f0__pp_1	EQU	$85
__zpabi_f1__p1_1	EQU	$85
__local_main__0	EQU	$86
__zpabi_f1__p2_0	EQU	$86
__local_main__1	EQU	$87
__zpabi_f1__p2_1	EQU	$87
__local_main__2	EQU	$88
__zpabi_f1__p2_2	EQU	$88
__local_main__3	EQU	$89
__zpabi_f1__p2_3	EQU	$89
__local_main__4	EQU	$8A
__zpabi_f1__p3_0	EQU	$8A
__local_main__5	EQU	$8B
__zpabi_f1__p3_1	EQU	$8B
__local_f1__0	EQU	$8C
__local_main__6	EQU	$8C
__local_f1__1	EQU	$8D
__local_main__7	EQU	$8D
__local_main__8	EQU	$8E
__local_main__9	EQU	$8F
__local_f1__3	EQU	$90
__local_main__10	EQU	$90
__local_main__11	EQU	$91
__local_main__mbox	EQU	$92
__local_f0__0	EQU	$94
__local_f0__1	EQU	$95
__local_f0__2	EQU	$96
__local_f0__3	EQU	$97
__local_f0__4	EQU	$98
__local_f0__p0	EQU	$99
__local_rec__0	EQU	$9A
__local_rec__1	EQU	$9B
__local_rec__2	EQU	$9C
__local_rec__3	EQU	$9D
__local_rec__4	EQU	$9E

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2,__zpabi_f0__pp_0,__zpabi_f0__pp_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__p0 indirect=false in_cycle=false param_regs=A,,,,,X,, preserves=X
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__p2_2,__zpabi_f1__p2_3,__zpabi_f1__p3_0,__zpabi_f1__p3_1 locals=__local_f1__0,__local_f1__1,__local_f1__r,__local_f1__2,__local_f1__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__mbox,__local_main__13 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f1@in section=.text local=false zero=false into=f1
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item g1 section=.data local=false zero=false
; item g2 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=9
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

f1@in:
   SUBROUTINE

   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$04
   LDA   (DPTR),Y
   STA   __zpabi_f1__p2_3
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f1__p2_2
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f1__p2_1
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f1__p2_0
   LDA   DPTR
   CLC
   ADC   #$04
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA

f1:
   SUBROUTINE

   LDA   g1
   CLC
   SBC   __zpabi_f1__p2_0
   LDA   g1+1
   SBC   __zpabi_f1__p2_1
   LDA   g1+2
   SBC   __zpabi_f1__p2_2
   LDA   g1+3
   SBC   __zpabi_f1__p2_3
   LDA   #$00
   ROL
   STA   __local_f1__3
   LDA   __zpabi_f1__p1_0
   EOR   __zpabi_f1__p0_0
   TAY
   LDA   __zpabi_f1__p1_1
   EOR   __zpabi_f1__p0_1
   TAX
   LDA   #$00
   EOR   __zpabi_f1__p0_2
   PHA
   LDA   #$00
   EOR   __zpabi_f1__p0_3
   STA   __local_f1__0
   TYA
   CMP   __zpabi_f1__p2_0
   TXA
   SBC   __zpabi_f1__p2_1
   PLA
   SBC   __zpabi_f1__p2_2
   LDA   __local_f1__0
   SBC   __zpabi_f1__p2_3
   LDA   #$00
   ROL
   TAY
   LDA   #$01
   CMP   __zpabi_f1__p1_0
   LDA   #$00
   SBC   __zpabi_f1__p1_1
   LDA   #$00
   ROL
   STA   __local_f1__1
   LDA   __zpabi_f1__p1_0
   EOR   __local_f1__3
   EOR   #$FF
   SEC
   ADC   __local_f1__1
   TAX
   TYA
   RTS

f0:
   SUBROUTINE

   TAY
   TXA
   PHA
   TYA
   STA   __local_f0__p0
   ORA   #$00
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f0__4
   LDA   __zpabi_f0__pp_0
   STA   DPTR
   LDA   __zpabi_f0__pp_1
   STA   DPTR+1
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__3
   INY
   LDA   (__zpabi_f0__pp_0),Y
   STA   __local_f0__2
   SEC
   LDA   #$00
   SBC   g1
   STA   __local_f0__1
   LDA   #$00
   SBC   g1+1
   STA   __local_f0__0
   LDA   __local_f0__3
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__2
   ADC   __local_f0__0
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   DEY
   STA   (__zpabi_f0__pp_0),Y
   CPX   g1
   LDA   #$00
   SBC   g1+1
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   LDA   #$00
   ROL
   STA   __local_f0__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   __local_f0__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   g2
   AND   g2
   STA   __local_f0__1
   LDA   g2+1
   AND   g2+1
   STA   __local_f0__0
   LDA   __local_f0__p0
   CMP   __local_f0__1
   LDA   __local_f0__4
   SBC   __local_f0__0
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   TAY
   PLA
   TAX
   TYA
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDA   #$51
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDA   #<__local_main__mbox
   STA   __zpabi_f0__pp_0
   LDA   #>__local_main__mbox
   STA   __zpabi_f0__pp_1
   LDX   #$DD
   LDA   #$29
   JSR   f0
   STA   __local_main__11
   ORA   #$00
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_main__10
   STA   __local_main__9
   STA   __local_main__8
   LDA   g0
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   TAY
   TAX
   PHA
   LDA   g0
   EOR   g1
   STA   __local_main__7
   TYA
   EOR   g1+1
   STA   __local_main__6
   TXA
   EOR   g1+2
   STA   __local_main__5
   PLA
   EOR   g1+3
   STA   __local_main__4
   LDA   g2+1
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__7
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__6
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   __local_main__1
   LDA   __local_main__4
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__11
   EOR   __local_main__3
   STA   __local_main__3
   LDA   __local_main__10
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

g0:
   DC.B  $9F

g1:
   DC.L  $00000035

g2:
   DC.W  $000C
