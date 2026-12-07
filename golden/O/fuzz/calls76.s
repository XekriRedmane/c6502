SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
__local_f4__compound_literal_2	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f4__compound_literal_1	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__local_f4__compound_literal_0	EQU	$82
__zpabi_f0__p0_2	EQU	$82
__local_f4__0	EQU	$83
__zpabi_f0__p1_0	EQU	$83
__local_f4__1	EQU	$84
__zpabi_f0__p1_1	EQU	$84
__local_f4__2	EQU	$85
__local_main__0	EQU	$85
__local_f4__3	EQU	$86
__local_main__1	EQU	$86
__local_main__2	EQU	$87
__local_main__3	EQU	$88
__local_main__4	EQU	$89
__local_main__5	EQU	$8A
__local_main__m_0	EQU	$8C
__local_f0__r	EQU	$8F
__local_f0__l0_3	EQU	$90
__local_f0__l0_1	EQU	$91
__local_f0__l0_0	EQU	$92
__local_f0__ps	EQU	$95
__local_f0__2	EQU	$96

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__r,__local_f0__l0_3,__local_f0__l0_1,__local_f0__l0_0,__local_f0__0,__local_f0__1,__local_f0__ps,__local_f0__2 indirect=false in_cycle=false param_regs=,,,,,A,S,S
; def f1 params= locals= indirect=false in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals=__local_f4__compound_literal_2,__local_f4__compound_literal_1,__local_f4__compound_literal_0,__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__m_1,__local_main__m_0,__local_main__6,__local_main__7 indirect=false in_cycle=false
; call f1 -> f2
; call f1 -> f3
; call f2 -> f3
; call main -> f0
; item f4 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=4 at=auto def=true init=$0D,$00,$00,$00 weight=18
; runtime hargs_size=32 hargs_need=23
; @zp-link-meta-end

f4:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   LDA   g1
   STA   __local_f4__3
   LDA   g1+1
   STA   __local_f4__2
   LDA   g1+2
   STA   __local_f4__1
   LDA   g1+3
   STA   __local_f4__0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   CMP   g0+6
   BNE   .cmp_true@2
   CMP   g0+5
   BNE   .cmp_true@2
   CMP   g0+4
   BNE   .cmp_true@2
   LDA   __local_f4__0
   CMP   g0+3
   BNE   .cmp_true@2
   LDA   __local_f4__1
   CMP   g0+2
   BNE   .cmp_true@2
   LDA   __local_f4__2
   CMP   g0+1
   BNE   .cmp_true@2
   LDA   __local_f4__3
   CMP   g0
   BNE   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   AND   #$01
   STA   __local_f4__compound_literal_0
   LDA   g1
   STA   __local_f4__compound_literal_1
   LDA   g1+1
   STA   __local_f4__compound_literal_2
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f4__compound_literal_0
   LDY   #$00
   STA   (DPTR),Y
   LDA   __local_f4__compound_literal_1
   INY
   STA   (DPTR),Y
   LDA   __local_f4__compound_literal_2
   INY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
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

f3:
   SUBROUTINE

   ; prologue: 5 arg bytes, 5 local bytes, 2 callee-saved bytes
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

   LDA   g1
   SEC
   SBC   g1
   STA   $83
   LDA   g1+1
   SBC   g1+1
   STA   $82
   LDA   g1+2
   SBC   g1+2
   STA   $81
   LDA   g1+3
   SBC   g1+3
   STA   $80
   LDA   g1+3
   CMP   $80
   BNE   .cmp_true@5
   LDA   g1+2
   CMP   $81
   BNE   .cmp_true@5
   LDA   g1+1
   CMP   $82
   BNE   .cmp_true@5
   LDA   g1
   CMP   $83
   BNE   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   $8C
   LDA   #$00
   BPL   .sx_done@9
   LDA   #$FF
.sx_done@9:
   STA   $84
   STA   $83
   STA   $82
   STA   $81
   STA   $80
   LDY   #$0C
   LDA   (FP),Y
   CLC
   ADC   g0
   STA   $86
   LDA   #$00
   ADC   g0+1
   STA   $85
   LDA   $84
   ADC   g0+2
   STA   $84
   LDA   $83
   ADC   g0+3
   STA   $83
   LDA   $82
   ADC   g0+4
   STA   $82
   LDA   $81
   ADC   g0+5
   STA   $81
   LDA   $80
   ADC   g0+6
   AND   #$01
   STA   $80
   LDA   $84
   STA   $8B
   LDA   $83
   STA   $8A
   LDA   $82
   STA   $89
   LDA   $81
   STA   $88
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   STA   $87
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
   STA   $84
   STA   $83
   STA   $82
   STA   $81
   STA   $80
   LDA   $8C
   CLC
   ADC   $86
   STA   $86
   LDA   #$00
   ADC   $85
   STA   $85
   LDA   $84
   ADC   $8B
   STA   $84
   LDA   $83
   ADC   $8A
   LDA   $82
   ADC   $89
   LDA   $81
   ADC   $88
   STA   $81
   LDA   $80
   ADC   $87
   AND   #$01
   STA   $80
   LDA   $86
   STA   $C1
   LDA   $85
   STA   $C0
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   LDA   #<f4
   STA   $82
   LDA   #>f4
   STA   $83
   CLC
   LDA   FP
   ADC   #$03
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$02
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
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   LDY   #$03
   LDA   (FP),Y
   STA   $82
   INY
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   $82
   CLC
   ADC   $81
   STA   $81
   LDA   #$00
   ADC   $80
   STA   $80
   LDA   $C1
   EOR   $81
   STA   $83
   LDA   $C0
   EOR   $80
   STA   $82
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   $81
   STA   $80
   LDA   g1
   CLC
   ADC   $83
   STA   g1
   LDA   g1+1
   ADC   $82
   STA   g1+1
   LDA   g1+2
   ADC   $81
   STA   g1+2
   LDA   g1+3
   ADC   $80
   STA   g1+3
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   LDY   #$08
   LDA   (FP),Y
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   INY
   LDA   (FP),Y
   STA   HARGS+6
   INY
   LDA   (FP),Y
   STA   HARGS+7
   JSR   mul32
   LDX   #$03
.f3@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS+16,X
   DEX
   BPL   .f3@reroll@0
   LDA   #$00
   STA   HARGS+20
   LDY   #$00
   STY   HARGS+21
   STA   HARGS+22

   ; epilogue
   INY
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$0C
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
   RTS

f2:
   SUBROUTINE

   ; prologue: 0 arg bytes, 3 local bytes
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$04
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   EOR   g0
   STA   $86
   LDA   g0+1
   EOR   g0+1
   STA   $85
   LDA   g0+2
   EOR   g0+2
   STA   $84
   LDA   g0+3
   EOR   g0+3
   STA   $83
   LDA   g0+4
   EOR   g0+4
   STA   $82
   LDA   g0+5
   EOR   g0+5
   STA   $81
   LDA   g0+6
   EOR   g0+6
   STA   $80
   LDA   $86
   ORA   $85
   ORA   $84
   ORA   $83
   ORA   $82
   ORA   $81
   ORA   $80
   BEQ   .and_false@2
   LDA   g1
   AND   g1
   STA   $83
   LDA   g1+1
   AND   g1+1
   STA   $82
   LDA   g1+2
   AND   g1+2
   STA   $81
   LDA   g1+3
   AND   g1+3
   STA   $80
   LDA   $83
   ORA   $82
   ORA   $81
   ORA   $80
   BNE   .and_end@3
.and_false@2:
.and_end@3:
   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   BEQ   .lnot_true@14
   LDA   #$00
   BEQ   .lnot_end@15
.lnot_true@14:
   LDA   #$01
.lnot_end@15:
   STA   $80
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$FF
   LDY   #$01
   STA   (SSP),Y
   LDA   #$7F
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+16
   STA   $80
   LDA   HARGS+17
   STA   $86
   LDA   HARGS+18
   STA   $85
   LDA   HARGS+19
   STA   $84
   LDA   HARGS+22
   STA   $81
   LDA   #$07
   EOR   $80
   CLC
   ADC   g1
   STA   g1
   LDA   g1+1
   ADC   #$00
   STA   g1+1
   LDA   g1+2
   ADC   #$00
   STA   g1+2
   LDA   g1+3
   ADC   #$00
   STA   g1+3
   LDA   #<f4
   STA   $82
   LDA   #>f4
   STA   $83
   CLC
   LDA   FP
   ADC   #$01
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$02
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
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   LDA   #$00

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$05
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$04
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

f1:
   SUBROUTINE

   ; prologue: 5 arg bytes, 11 local bytes, 11 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0C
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
   LDA   $C5
   INY
   STA   (FP),Y
   LDA   $C6
   INY
   STA   (FP),Y
   LDA   $C7
   INY
   STA   (FP),Y
   LDA   $C8
   INY
   STA   (FP),Y
   LDA   $C9
   INY
   STA   (FP),Y
   LDA   $CA
   INY
   STA   (FP),Y

   LDA   g0
   STA   $82
   LDA   g0+1
   STA   $81
   LDY   #$0E
   LDA   (FP),Y
   CLC
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   LDA   #$00
   ROL
   STA   $80
   ORA   #$01
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   LDA   $82
   STA   HARGS
   LDA   $81
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   STA   $CA
   BNE   .f1@jthread@0
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   ORA   g0+4
   ORA   g0+5
   ORA   g0+6
   BEQ   .and_false@4
.f1@jthread@0:
   LDA   g1
   STA   $83
   LDA   g1+1
   STA   $82
   LDA   g1+2
   STA   $81
   LDA   g1+3
   LDY   #$11
   CMP   (FP),Y
   BNE   .and_false@4
   LDA   $81
   DEY
   CMP   (FP),Y
   BNE   .and_false@4
   LDA   $82
   DEY
   CMP   (FP),Y
   BNE   .and_false@4
   LDA   $83
   DEY
   CMP   (FP),Y
   BNE   .and_false@4
   LDA   #$01
   STA   $82
   LDA   #$00
   STA   $81
   BEQ   .and_end@5
.and_false@4:
   LDA   #$00
   STA   $82
   LDY   #$00
   STY   $81
.and_end@5:
   ORA   #$00
   BPL   .sx_done@17
   LDA   #$FF
.sx_done@17:
   STA   $80
   LDA   $82
   STA   $C9
   LDA   #$00
   STA   $C8
   LDA   $80
   AND   #$03
   STA   $C7
   LDA   g0
   STA   $C6
   LDA   g0+1
   STA   $C5
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   $C4
   STA   $C3
   STA   $C2
   STA   $C1
   STA   $C0
   LDA   g1
   AND   #$07
   STA   HARGS+8
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   LDA   g0+4
   STA   HARGS+4
   LDA   g0+5
   STA   HARGS+5
   LDA   g0+6
   STA   HARGS+6
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+7
   JSR   asr64
   LDA   HARGS+9
   STA   $86
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   HARGS+12
   STA   $83
   LDA   HARGS+13
   STA   $82
   LDA   HARGS+14
   STA   $81
   LDA   $C0
   CMP   HARGS+15
   BNE   .thread@0
   LDA   $C1
   CMP   $81
   BNE   .thread@0
   LDA   $C2
   CMP   $82
   BNE   .thread@0
   LDA   $C3
   CMP   $83
   BNE   .thread@0
   LDA   $C4
   CMP   $84
   BNE   .thread@0
   LDA   $C5
   CMP   $85
   BNE   .thread@0
   LDA   $C6
   CMP   $86
   BEQ   .cmp_true@20
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   STA   $C0
   ASL
   STA   $85
   LDA   #$00
   STA   $86
   ROL   $86
   ASL   $85
   ROL   $86
   ASL   $85
   ROL   $86
   LDA   $85
   SEC
   SBC   $C0
   STA   $84
   BCS   .carry_inc@0
   DEC   $86
.carry_inc@0:
   LDA   $86
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   HARGS+2
   STA   HARGS+3
   LDA   g1
   STA   $83
   LDA   g1+1
   STA   $82
   LDA   g1+2
   STA   $81
   LDA   g1+3
   STA   $80
   LDA   $83
   SEC
   LDY   #$0E
   SBC   (FP),Y
   STA   HARGS+4
   LDA   $82
   INY
   SBC   (FP),Y
   STA   HARGS+5
   LDA   $81
   INY
   SBC   (FP),Y
   STA   HARGS+6
   LDA   $80
   INY
   SBC   (FP),Y
   STA   HARGS+7
   LDA   $84
   STA   HARGS
   LDA   $86
   STA   HARGS+1
   JSR   mul32
   LDA   HARGS+8
   STA   $C4
   LDA   HARGS+9
   STA   $C3
   LDA   HARGS+10
   STA   $C2
   LDA   HARGS+11
   STA   $C1
   LDA   $C0
   SEC
   SBC   #$07
   STA   $80
   LDY   #$12
   LDA   (FP),Y
   CLC
   ADC   $80
   CLC
   ADC   $CA
   STA   $C0
   LDA   g0
   STA   $80
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   $C0
   EOR   HARGS+16
   CLC
   ADC   g0
   STA   $86
   LDA   g0+1
   ADC   #$00
   STA   $85
   LDA   g0+2
   ADC   #$00
   STA   $84
   LDA   g0+3
   ADC   #$00
   STA   $83
   LDA   g0+4
   ADC   #$00
   STA   $82
   LDA   g0+5
   ADC   #$00
   STA   $81
   LDA   g0+6
   ADC   #$00
   AND   #$01
   EOR   #$01
   STA   $80
   LDA   $86
   STA   g0
   LDA   $85
   STA   g0+1
   LDA   $84
   STA   g0+2
   LDA   $83
   STA   g0+3
   LDA   $82
   STA   g0+4
   LDA   $81
   STA   g0+5
   LDA   $80
   SEC
   SBC   #$01
   STA   g0+6
   JSR   f2
   ORA   #$00
   BEQ   .if_else@9
   LDA   $C4
   CLC
   ADC   #$03
   STA   $83
   LDA   $C3
   ADC   #$00
   STA   $C3
   LDA   $C2
   ADC   #$00
   STA   $C2
   LDA   $C1
   ADC   #$00
   STA   $C1
   LDA   #$00
   ADC   #$00
   STA   $82
   LDA   #$00
   ADC   #$00
   STA   $81
   LDA   #$00
   ADC   #$00
   STA   $80
   LDA   $83
   STA   $86
   LDA   $C3
   STA   $85
   LDA   $C2
   STA   $84
   LDA   $C1
   STA   $83
   LDA   $80
   AND   #$01
   STA   $80
   LDA   $86
   STA   $8D
   LDA   $85
   STA   $8C
   LDA   $84
   STA   $8B
   LDA   $83
   STA   $8A
   LDA   $82
   STA   $89
   LDA   $81
   STA   $88
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   JMP   .if_end@8
.if_else@9:
   LDA   $C4
   EOR   #$05
   STA   $8D
   LDA   $C3
   STA   $8C
   LDA   $C2
   STA   $8B
   LDA   $C1
   STA   $8A
   LDA   #$00
   STA   $89
   LDY   #$00
   STY   $88
.if_end@8:
   STA   $87
   LDA   g0
   CLC
   ADC   $8D
   STA   $86
   LDA   g0+1
   ADC   $8C
   STA   $85
   LDA   g0+2
   ADC   $8B
   STA   $84
   LDA   g0+3
   ADC   $8A
   STA   $83
   LDA   g0+4
   ADC   $89
   STA   $82
   LDA   g0+5
   ADC   $88
   STA   $81
   LDA   g0+6
   ADC   $87
   AND   #$01
   EOR   #$01
   STA   $80
   LDA   $86
   STA   g0
   LDA   $85
   STA   g0+1
   LDA   $84
   STA   g0+2
   LDA   $83
   STA   g0+3
   LDA   $82
   STA   g0+4
   LDA   $81
   STA   g0+5
   LDA   $80
   SEC
   SBC   #$01
   STA   g0+6
   LDA   $8D
   CMP   $C9
   LDA   $8C
   SBC   $C8
   LDA   $8B
   SBC   $C7
   LDA   $8A
   SBC   #$00
   LDA   $89
   SBC   #$00
   LDA   $88
   SBC   #$00
   LDA   $87
   SBC   #$00
   BVC   .jcmp_novf@25
   EOR   #$80
.jcmp_novf@25:
   BMI   .or_true@10
   LDA   #$00
   STA   $81
   BEQ   .or_end@11
.or_true@10:
   LDA   #$01
   STA   $81
   LDA   #$00
.or_end@11:
   ORA   #$00
   BPL   .sx_done@27
   LDA   #$FF
.sx_done@27:
   STA   HARGS+10
   STA   HARGS+11
   LDA   $81
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9

   ; epilogue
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
   INY
   LDA   (FP),Y
   STA   $C5
   INY
   LDA   (FP),Y
   STA   $C6
   INY
   LDA   (FP),Y
   STA   $C7
   INY
   LDA   (FP),Y
   STA   $C8
   INY
   LDA   (FP),Y
   STA   $C9
   INY
   LDA   (FP),Y
   STA   $CA
   CLC
   LDA   FP
   ADC   #$12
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

f0:
   SUBROUTINE

   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__2
   INC   __local_f0__ps
   BNE   .pull@28
   INC   __local_f0__2
.pull@28:
   LDA   g1
   ORA   #$01
   STA   HARGS+4
   LDX   #$02
.f0@reroll@0:
   LDA   g1+1,X
   STA   HARGS+5,X
   DEX
   BPL   .f0@reroll@0
   LDA   #$02
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   __zpabi_f0__p1_0
   AND   __zpabi_f0__p1_0
   STA   __local_f0__l0_3
   LDA   __zpabi_f0__p1_1
   AND   __zpabi_f0__p1_1
   STA   __local_f0__r
   LDA   HARGS+12
   CMP   __local_f0__l0_3
   LDA   HARGS+13
   SBC   __local_f0__r
   LDA   HARGS+14
   SBC   #$00
   LDA   HARGS+15
   SBC   #$00
   BVC   .cmp_novf@29
   EOR   #$80
.cmp_novf@29:
   ASL
   LDA   #$00
   ROL
   STA   __local_f0__l0_0
   LDA   #$00
   BPL   .sx_done@31
   LDA   #$FF
.sx_done@31:
   TAX
   STA   __local_f0__l0_3
   LDA   #$00
   STA   __local_f0__l0_1
   LDY   #$00
   BEQ   .loop@0_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__r
   STA   __local_f0__l0_0
   BCC   .carry_inc@1
   INC   __local_f0__l0_1
   BNE   .carry_inc@1
   INX
   BNE   .carry_inc@1
   INC   __local_f0__l0_3
.carry_inc@1:
   INC   __local_f0__ps
   BNE   .loop@0_start
   INC   __local_f0__2
.loop@0_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__r
   BNE   .f0@rot@0
   LDX   __zpabi_f0__p0_1
   LDA   __local_f0__2
   PHA
   LDA   __local_f0__ps
   PHA
   LDA   __zpabi_f0__p0_0
   RTS

main:
   SUBROUTINE

   LDA   #$28
   STA   __zpabi_f0__p0_0
   LDA   #$00
   STA   __zpabi_f0__p0_2
   LDA   #$0C
   STA   __zpabi_f0__p1_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p1_1
   LDA   #$58
   JSR   f0
   DC.B  $C1, $FF, $00
   STA   __local_main__m_0
   TXA
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_main__5
   STA   __local_main__4
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   LDA   g0+2
   EOR   g1+2
   STA   __local_main__1
   LDA   g0+3
   EOR   g1+3
   STA   __local_main__0
   LDA   __local_main__m_0
   EOR   __local_main__3
   STA   __local_main__3
   TXA
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__4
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
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
   RTS

g0:
   DC.B  $33
   DS.B  6

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   STA   g1+2
   STA   g1+3
   LDA   #$0D
   STA   g1
   RTS
