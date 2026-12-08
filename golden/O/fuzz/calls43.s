SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_f2__0	EQU	$80
__zpabi_f0__p0	EQU	$80
__local_f2__1	EQU	$81
__zpabi_f0__p1_0	EQU	$81
__local_f2__2	EQU	$82
__zpabi_f0__p1_1	EQU	$82
__local_f2__3	EQU	$83
__zpabi_f0__p1_2	EQU	$83
__zpabi_f0__p2_0	EQU	$84
__zpabi_f0__p2_1	EQU	$85
__zpabi_f0__p2_2	EQU	$86
__zpabi_f0__p2_3	EQU	$87
__zpabi_f0__p3_0	EQU	$88
__zpabi_f0__p3_1	EQU	$89
__zpabi_f0__p3_2	EQU	$8A
__local_main__0	EQU	$8B
__local_main__1	EQU	$8C
__local_main__2	EQU	$8D
__local_main__3	EQU	$8E
__local_main__8	EQU	$93

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__p3_2,__zpabi_f0__py locals=__local_f0__0 indirect=false in_cycle=false param_regs=,,,,,,,,,,,Y
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; call main -> f0
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item g1 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 0 local bytes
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

   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f2__3
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f2__2
   LDA   g1
   STA   __local_f2__1
   LDA   g1+1
   STA   __local_f2__0
   LDA   __local_f2__3
   CLC
   ADC   __local_f2__1
   STA   __local_f2__1
   LDA   __local_f2__2
   ADC   __local_f2__0
   STA   __local_f2__0
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f2__1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f2__0
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$00
   STA   HARGS+8
   DEY
   STY   HARGS+9
   STA   HARGS+10

   ; epilogue
   CLC
   LDA   FP
   ADC   #$05
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f1:
   SUBROUTINE

   ; prologue: 0 arg bytes, 5 local bytes, 3 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$06
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y

   LDA   g0
   STA   $81
   LDA   g1+3
   CMP   g1+3
   BNE   .thread@0
   LDA   g1+2
   CMP   g1+2
   BNE   .thread@0
   LDA   g1+1
   CMP   g1+1
   BNE   .thread@0
   LDA   g1
   CMP   g1
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   STA   $80
   LDA   $81
   SEC
   SBC   $80
   AND   #$07
   EOR   #$04
   STA   $80
   SEC
   SBC   #$04
   STA   $C2
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   INY
   STA   (FP),Y
   LDA   #<f2
   STA   $C0
   LDA   #>f2
   STA   $C1
   PHP
   SEI
   CLC
   LDA   FP
   ADC   #$04
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDA   g0
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $C0
   STA   DPTR
   LDA   $C1
   STA   DPTR+1
   JSR   icall
   LDA   HARGS+8
   STA   $85
   LDA   HARGS+9
   STA   $84
   LDA   HARGS+10
   STA   $83
   LDA   $C2
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   $82
   LDA   $C2
   EOR   $85
   AND   #$07
   EOR   #$04
   SEC
   SBC   #$04
   STA   $81
   LDY   #$04
   LDA   (FP),Y
   CLC
   ADC   $81
   AND   #$07
   EOR   #$04
   STA   $80
   SEC
   SBC   #$04
   STA   $C0
   PLP
   LDA   $C0
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   $82
   STA   $81
   STA   $80
   LDA   g1
   CMP   $C0
   LDA   g1+1
   SBC   $82
   LDA   g1+2
   SBC   $81
   LDA   g1+3
   SBC   $80
   LDA   #$00
   ROL
   ORA   $C0

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   CLC
   LDA   FP
   ADC   #$07
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$06
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

f0:
   SUBROUTINE

   LDA   __zpabi_f0__p1_2
   ORA   __zpabi_f0__p1_1
   ORA   __zpabi_f0__p1_0
   BEQ   .cmp_end@9
   LDA   #$01
.cmp_end@9:
   RTS

main:
   SUBROUTINE

   LDA   #$21
   STA   __zpabi_f0__p0
   LDA   #$D4
   STA   __zpabi_f0__p1_0
   LDA   #$66
   STA   __zpabi_f0__p2_0
   LDA   #$C0
   STA   __zpabi_f0__p3_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p3_1
   STA   __zpabi_f0__p3_2
   LDY   #$EF
   JSR   f0
   STA   __local_main__8
   LDA   g0+1
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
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
   LDA   __local_main__8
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
   DC.W  $0076

g1:
   DC.L  $000000AB
