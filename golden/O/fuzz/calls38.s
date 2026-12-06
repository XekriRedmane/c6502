SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__local_f5__compound_literal_2	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f5__compound_literal_1	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__local_f5__compound_literal_0	EQU	$82
__zpabi_f0__p0_2	EQU	$82
__local_f5__0	EQU	$83
__zpabi_f0__p0_3	EQU	$83
__local_f5__1	EQU	$84
__zpabi_f3__p0_0	EQU	$84
__local_f5__2	EQU	$85
__zpabi_f3__p0_1	EQU	$85
__local_f5__3	EQU	$86
__zpabi_f3__p0_2	EQU	$86
__local_f5__4	EQU	$87
__zpabi_f3__p0_3	EQU	$87
__local_f5__5	EQU	$88
__local_main__m_4	EQU	$88
__local_main__m_0	EQU	$89
__local_main__0	EQU	$8A
__local_main__m_6	EQU	$8B
__local_main__m_5	EQU	$8C
__local_main__m_3	EQU	$8D
__local_main__m_2	EQU	$8E
__local_main__m_1	EQU	$8F
__local_main__1	EQU	$90
__local_main__2	EQU	$91
__local_main__3	EQU	$92
__local_main__4	EQU	$93
__local_main__addr_%200	EQU	$94
__local_f0__r_6	EQU	$9D
__local_f0__r_5	EQU	$9E
__local_f0__l0_0	EQU	$9F
__local_f0__0	EQU	$A0
__local_f0__r_4	EQU	$A1
__local_f0__r_1	EQU	$A4
__local_f0__r_0	EQU	$A5
__local_f0__l0_1	EQU	$A6
__local_f0__1	EQU	$A7
__local_f0__2	EQU	$A8

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3 locals=__local_f0__r_6,__local_f0__r_5,__local_f0__l0_0,__local_f0__0,__local_f0__r_4,__local_f0__r_3,__local_f0__r_2,__local_f0__r_1,__local_f0__r_0,__local_f0__l0_1,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6 indirect=false in_cycle=false param_regs=A,X,,,,
; def f1 params= locals= indirect=false in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false carry=true
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1,__zpabi_f3__p2 locals=__local_f3__p1 indirect=false in_cycle=false param_regs=,,,,A,X carry=true
; def f4 params= locals= indirect=true in_cycle=false carry=true
; def f5 params= locals=__local_f5__compound_literal_2,__local_f5__compound_literal_1,__local_f5__compound_literal_0,__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5 indirect=false in_cycle=false
; def main params= locals=__local_main__m_4,__local_main__m_0,__local_main__0,__local_main__m_6,__local_main__m_5,__local_main__m_3,__local_main__m_2,__local_main__m_1,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__addr_%200,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; call f0 -> f3
; call f1 -> f2
; call f2 -> f3
; call main -> f0
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$5D weight=15
; zp g0 size=4 at=auto def=true init=$1A,$00,$00,$00 weight=15
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

f5:
   SUBROUTINE

   ; prologue: 10 arg bytes, 0 local bytes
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
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f5__5
   LDA   g1
   STA   __local_f5__compound_literal_1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f5__compound_literal_2
   LDY   #$05
   LDA   (FP),Y
   EOR   __local_f5__compound_literal_1
   STA   __local_f5__4
   LDA   __local_f5__5
   EOR   __local_f5__compound_literal_2
   STA   __local_f5__3
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f5__2
   STA   __local_f5__1
   LDA   g0
   STA   __local_f5__0
   LDA   g0+1
   STA   __local_f5__compound_literal_0
   LDA   g0+2
   STA   __local_f5__compound_literal_1
   LDA   g0
   SEC
   SBC   __local_f5__4
   LDA   g0+1
   SBC   __local_f5__3
   LDA   g0+2
   SBC   __local_f5__2
   LDA   g0+3
   SBC   __local_f5__1
   LDA   #$00
   ROL
   STA   __local_f5__compound_literal_2
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f5__0
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f5__compound_literal_0
   LDY   #$05
   LDA   (FP),Y
   ORA   __local_f5__compound_literal_2
   STA   __local_f5__compound_literal_1
   LDA   __local_f5__5
   STA   __local_f5__compound_literal_2
   LDA   __local_f5__0
   CLC
   ADC   __local_f5__compound_literal_1
   STA   __local_f5__compound_literal_1
   LDA   __local_f5__compound_literal_0
   ADC   __local_f5__compound_literal_2
   STA   __local_f5__compound_literal_2
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_2
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$06
   LDA   (FP),Y
   STA   __local_f5__compound_literal_0
   LDA   #$FF
   STA   __local_f5__compound_literal_1
   LDA   #$00
   STA   __local_f5__compound_literal_2
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_0
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$FF
   INY
   STA   (DPTR),Y
   LDA   #$00
   INY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f4:
   SUBROUTINE

   ; prologue: 16 arg bytes, 10 local bytes, 5 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0B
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
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   $C4
   INY
   STA   (FP),Y

   LDA   g1
   STA   $82
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $83
   LDY   #$19
   LDA   (FP),Y
   AND   #$07
   TAX
   BEQ   .shift_done@9
.shift_loop@8:
   ASL   $82
   ROL   $83
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   $83
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   $81
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   SEC
   SBC   $82
   INY
   LDA   (FP),Y
   SBC   $83
   INY
   LDA   (FP),Y
   SBC   $81
   INY
   LDA   (FP),Y
   SBC   $80
   LDA   #$00
   ROL
   STA   $C4
   LDA   #$00
   BPL   .sx_done@13
   LDA   #$FF
.sx_done@13:
   STA   $C3
   STA   $C2
   LDY   #$1A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $C1
   LDY   #$1A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $C0
   LDA   g1
   STA   $81
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   $80
   LDA   $81
   ORA   #$01
   STA   $81
   LDA   $80
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$11
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   INY
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   LDA   $81
   STA   HARGS+4
   LDA   $80
   STA   HARGS+5
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $81
   LDA   HARGS+9
   STA   $80
   LDA   $C1
   CLC
   ADC   $81
   STA   $81
   LDA   $C0
   ADC   $80
   STA   $80
   LDY   #$1A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$19
   LDA   (FP),Y
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   $C4
   ORA   #$01
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDA   $C3
   STA   HARGS+6
   LDA   $C2
   STA   HARGS+7
   LDY   #$19
   LDA   (FP),Y
   STA   HARGS
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $80
   LDA   HARGS+10
   STA   $82
   LDA   HARGS+11
   STA   $81
   LDY   #$1C
   LDA   (FP),Y
   CLC
   ADC   $83
   STA   $83
   LDA   #$00
   ADC   $80
   STA   $80
   LDA   #$00
   ADC   $82
   STA   $82
   LDA   #$00
   ADC   $81
   STA   $81
   LDA   $C4
   CLC
   ADC   $83
   STA   $C0
   LDA   #$00
   ADC   $80
   STA   $80
   LDA   $C3
   ADC   $82
   LDA   $C2
   ADC   $81
   LDA   $C0
   LDY   #$06
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $87
   LDA   #>f5
   STA   $88
   LDY   #$15
   LDA   (FP),Y
   LDY   #$19
   ORA   (FP),Y
   STA   $86
   LDY   #$12
   LDA   (FP),Y
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   $85
   STA   $84
   CLC
   LDA   FP
   ADC   #$06
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   CLC
   LDA   FP
   ADC   #$08
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDA   $87
   STA   DPTR
   LDA   $88
   STA   DPTR+1
   JSR   icall
   LDY   #$08
   LDA   (FP),Y
   STA   $82
   INY
   LDA   (FP),Y
   STA   $80
   LDY   #$06
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   LDA   $82
   CLC
   ADC   $80
   STA   $80
   LDA   $C0
   EOR   $80
   CLC
   ADC   $81
   CLC
   ADC   g1
   STA   g1
   LDY   #$11
   LDA   (FP),Y
   SEC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   BCS   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   CMP   #$01

   ; epilogue
   PHP
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
   CLC
   LDA   FP
   ADC   #$1C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0B
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLP
   RTS

f3:
   SUBROUTINE

   CLC
   RTS

f2:
   SUBROUTINE

   ; prologue: 6 arg bytes, 9 local bytes, 4 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0A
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
   LDA   $C3
   INY
   STA   (FP),Y

   LDY   #$0C
   LDA   (FP),Y
   STA   $80
   AND   #$07
   TAX
   INY
   LDA   (FP),Y
   CPX   #$00
   BEQ   .shift_done@25
.shift_loop@24:
   LSR
   DEX
   BNE   .shift_loop@24
.shift_done@25:
   STA   $C1
   STA   $C0
   LDX   g0
   LDA   #$01
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   STA   __zpabi_f3__p0_2
   STA   __zpabi_f3__p0_3
   LDA   $C1
   JSR   f3
   BCC   .if_else@7
   LDA   $C0
   CLC
   ADC   #$03
   STA   $C3
   LDA   #$00
   ADC   #$00
   STA   $C2
   LDA   #$00
   ADC   #$00
   STA   $C1
   LDA   #$00
   ADC   #$00
   STA   $C0
   JMP   .if_end@6
.if_else@7:
   LDA   $C1
   EOR   #$05
   STA   $C3
   LDA   #$00
   STA   $C2
   STA   $C1
   STA   $C0
.if_end@6:
   LDA   $C3
   LDY   #$05
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $8A
   LDA   #>f5
   STA   $8B
   LDY   #$11
   LDA   (FP),Y
   SEC
   SBC   g1
   STA   $83
   CLC
   LDA   FP
   ADC   #$05
   STA   $88
   LDA   FP+1
   ADC   #$00
   STA   $89
   LDA   g1
   STA   $81
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   $80
   LDA   $81
   SEC
   LDY   #$0C
   SBC   (FP),Y
   LDA   $80
   SBC   #$00
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $82
   CLC
   LDA   FP
   ADC   #$07
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $8A
   STA   DPTR
   LDA   $8B
   STA   DPTR+1
   JSR   icall
   LDY   #$07
   LDA   (FP),Y
   STA   $80
   LDA   $C3
   EOR   $80
   STA   $8B
   LDA   $C2
   STA   $8A
   LDA   $C1
   STA   $89
   LDA   $C0
   STA   $88
   LDY   #$05
   LDA   (FP),Y
   STA   $83
   INY
   LDA   (FP),Y
   STA   $82
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   $81
   STA   $80
   LDA   $8B
   CLC
   ADC   $83
   STA   HARGS+4
   LDA   $8A
   ADC   $82
   STA   HARGS+5
   LDA   $89
   ADC   $81
   STA   HARGS+6
   LDA   $88
   ADC   $80
   STA   HARGS+7
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $81
   LDA   HARGS+11
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   CLC
   ADC   $83
   STA   $83
   INY
   LDA   (FP),Y
   ADC   $82
   STA   $82
   INY
   LDA   (FP),Y
   ADC   $81
   STA   $81
   INY
   LDA   (FP),Y
   ADC   $80
   ORA   $81
   ORA   $82
   ORA   $83
   BEQ   .cmp_end@31
   LDA   #$01
.cmp_end@31:
   CMP   #$01

   ; epilogue
   PHP
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   CLC
   LDA   FP
   ADC   #$11
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0A
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLP
   RTS

f1:
   SUBROUTINE

   ; prologue: 9 arg bytes, 0 local bytes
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

   LDA   g0
   STA   $83
   LDA   g0+1
   STA   $82
   LDA   g0+2
   STA   $81
   LDA   g0+3
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$07
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDY   #$07
   LDA   (FP),Y
   DEY
   STA   (SSP),Y
   JSR   f2
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   LDA   #$00
   ROL
   STA   $81
   LDA   #$00
   CMP   g0+3
   BNE   .cmp_end@33
   CMP   g0+2
   BNE   .cmp_end@33
   CMP   g0+1
   BNE   .cmp_end@33
   LDA   #$03
   CMP   g0
   BEQ   .cmp_true@32
   LDA   #$00
   BEQ   .cmp_end@33
.cmp_true@32:
   LDA   #$01
.cmp_end@33:
   AND   $81
   LDX   #$00

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$0B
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

   STA   __local_f0__1
   STX   __local_f0__2
   LDA   g1
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_f0__r_6
   LDA   __zpabi_f0__p0_0
   CLC
   ADC   g1
   STA   __local_f0__r_5
   LDA   __zpabi_f0__p0_1
   ADC   __local_f0__r_6
   STA   __local_f0__r_6
   LDA   g0
   AND   __local_f0__r_5
   STA   __local_f0__r_4
   LDA   g0+1
   AND   __local_f0__r_6
   STA   __local_f0__l0_1
   BNE   .cmp_true@37
   LDA   __local_f0__r_4
   CMP   #$01
   BNE   .cmp_true@37
   LDA   #$00
   BEQ   .cmp_end@38
.cmp_true@37:
   LDA   #$01
.cmp_end@38:
   STA   __local_f0__0
   LDA   #$00
   BPL   .sx_done@41
   LDA   #$FF
.sx_done@41:
   STA   __local_f0__l0_0
   STA   __local_f0__r_5
   LDA   g0
   ORA   #$01
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   LDA   g0+2
   STA   HARGS+6
   LDA   g0+3
   STA   HARGS+7
   LDA   __zpabi_f0__p0_0
   STA   HARGS
   LDA   __zpabi_f0__p0_1
   STA   HARGS+1
   LDA   __zpabi_f0__p0_2
   STA   HARGS+2
   LDA   __zpabi_f0__p0_3
   STA   HARGS+3
   JSR   udivmod32
   LDA   #$FF
   SEC
   SBC   __local_f0__r_4
   TAX
   LDA   __local_f0__0
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   LDA   __local_f0__l0_0
   STA   __zpabi_f3__p0_2
   LDA   __local_f0__r_5
   STA   __zpabi_f3__p0_3
   LDA   HARGS+8
   JSR   f3
   BCC   .if_else@9
   LDA   __local_f0__r_4
   CLC
   ADC   #$03
   STA   __local_f0__l0_0
   BCC   .if_end@8
   INC   __local_f0__l0_1
   JMP   .if_end@8
.if_else@9:
   LDA   __local_f0__r_4
   EOR   #$05
   STA   __local_f0__l0_0
.if_end@8:
   LDA   g1
   CLC
   ADC   __local_f0__l0_0
   STA   g1
   EOR   #$FF
   STA   __local_f0__r_0
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   __local_f0__r_1
   LDA   g0
   STA   __local_f0__r_4
   LDA   __local_f0__l0_0
   ORA   __local_f0__l0_0
   STA   __local_f0__r_5
   LDA   __local_f0__l0_1
   ORA   __local_f0__l0_1
   ORA   __local_f0__r_5
   BEQ   .and_false@10
   LDA   #$FF
   EOR   g0
   STA   __local_f0__0
   LDA   #$00
   EOR   g0+1
   STA   __local_f0__l0_0
   LDA   #$00
   EOR   g0+2
   STA   __local_f0__r_5
   LDA   #$00
   EOR   g0+3
   STA   __local_f0__r_6
   LDA   __local_f0__0
   ORA   __local_f0__l0_0
   ORA   __local_f0__r_5
   ORA   __local_f0__r_6
   BEQ   .and_false@10
   LDA   #$01
   STA   __local_f0__r_5
   LDA   #$00
   BEQ   .and_end@11
.and_false@10:
   LDA   #$00
   STA   __local_f0__r_5
.and_end@11:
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
   LDA   __local_f0__r_4
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_5
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_6
   INY
   STA   (__local_f0__1),Y
   RTS

main:
   SUBROUTINE

   LDA   #$20
   STA   __zpabi_f0__p0_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   LDA   #$00
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDX   #>__local_main__addr_%200
   LDA   #<__local_main__addr_%200
   JSR   f0
   LDA   __local_main__addr_%200+1
   STA   __local_main__m_1
   LDA   __local_main__addr_%200+2
   STA   __local_main__m_2
   LDA   __local_main__addr_%200+3
   STA   __local_main__m_3
   LDA   __local_main__addr_%200+4
   STA   __local_main__m_4
   LDA   __local_main__addr_%200+5
   STA   __local_main__m_5
   LDA   __local_main__addr_%200+6
   STA   __local_main__m_6
   LDA   __local_main__addr_%200
   CLC
   ADC   __local_main__m_4
   STA   __local_main__0
   BCC   .carry_inc@1
   INC   __local_main__m_1
   BNE   .carry_inc@1
   INC   __local_main__m_2
   BNE   .carry_inc@1
   INC   __local_main__m_3
.carry_inc@1:
   LDA   __local_main__m_6
   BMI   .sx_neg@46
   LDA   #$00
   BEQ   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   STA   __local_main__m_0
   STA   __local_main__m_4
   LDA   __local_main__0
   CLC
   ADC   __local_main__m_5
   STA   __local_main__4
   LDA   __local_main__m_1
   ADC   __local_main__m_6
   STA   __local_main__3
   LDA   __local_main__m_2
   ADC   __local_main__m_0
   STA   __local_main__2
   LDA   __local_main__m_3
   ADC   __local_main__m_4
   STA   __local_main__1
   LDA   g1
   BMI   .sx_neg@48
   LDA   #$00
   BEQ   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   STA   __local_main__0
   STA   __local_main__m_0
   STA   __local_main__m_4
   LDA   g0
   EOR   g1
   STA   __local_main__m_6
   LDA   g0+1
   EOR   __local_main__0
   STA   __local_main__0
   LDA   g0+2
   EOR   __local_main__m_0
   STA   __local_main__m_0
   LDA   g0+3
   EOR   __local_main__m_4
   STA   __local_main__m_4
   LDA   __local_main__4
   EOR   __local_main__m_6
   STA   __local_main__m_6
   LDA   __local_main__3
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__2
   EOR   __local_main__m_0
   STA   HARGS+2
   LDA   __local_main__1
   EOR   __local_main__m_4
   STA   HARGS+3
   LDA   __local_main__m_6
   STA   HARGS
   LDA   __local_main__0
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__m_6
   EOR   HARGS+5
   STA   __local_main__m_4
   LDA   __local_main__0
   EOR   HARGS+6
   TAX
   LDA   __local_main__m_4
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$1A
   STA   g0
   LDA   #$5D
   STA   g1
   RTS
