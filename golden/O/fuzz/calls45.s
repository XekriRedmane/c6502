SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__local_f4__compound_literal	EQU	$80
__local_main__0	EQU	$80
__local_f4__0	EQU	$81
__local_main__1	EQU	$81
__local_f4__1	EQU	$82
__local_main__2	EQU	$82
__local_f4__2	EQU	$83
__local_main__3	EQU	$83
__local_f4__3	EQU	$84
__local_main__4	EQU	$84
__local_f4__4	EQU	$85
__local_main__5	EQU	$85
__local_main__6	EQU	$86
__local_main__7	EQU	$87
__local_main__8	EQU	$88
__local_main__9	EQU	$89
__local_main__m	EQU	$8A
__local_f0__pc	EQU	$93
__local_f0__r_5	EQU	$94
__local_f0__l0_1	EQU	$95
__local_f0__l0_0	EQU	$96
__local_f0__ps_0	EQU	$97
__local_f0__r_3	EQU	$98
__local_f0__r_2	EQU	$99
__local_f0__r_1	EQU	$9A
__local_f0__0	EQU	$9C
__local_f0__1	EQU	$9D
__local_f0__box2	EQU	$9E
__local_f2__0	EQU	$A5
__local_rec__0	EQU	$A5
__local_f2__1	EQU	$A6
__local_rec__1	EQU	$A6
__local_f2__2	EQU	$A7
__local_rec__2	EQU	$A7
__local_f2__3	EQU	$A8
__local_rec__3	EQU	$A8
__local_f2__pp	EQU	$A9
__local_rec__4	EQU	$A9
__local_f2__4	EQU	$AA

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__pc locals=__local_f0__pc,__local_f0__r_5,__local_f0__l0_1,__local_f0__l0_0,__local_f0__ps_0,__local_f0__r_3,__local_f0__r_2,__local_f0__r_1,__local_f0__r_0,__local_f0__0,__local_f0__1,__local_f0__box2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8 indirect=false in_cycle=false param_regs=A,X,S,S,C
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params=__zpabi_f2__ps_0,__zpabi_f2__ps_1,__zpabi_f2__pp_0,__zpabi_f2__pp_1 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__pp,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=S,S,A,X
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals=__local_f4__compound_literal,__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__m,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__18 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> f2
; call f0 -> rec
; call f1 -> f2
; call f1 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2@str0 section=.text local=true zero=false merge=true
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$4D weight=17
; zp g0 size=2 at=auto def=true init=$41,$00 weight=15
; runtime hargs_size=32 hargs_need=20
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

   LDY   #$0A
   LDA   (FP),Y
   LDY   #$06
   CMP   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$07
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   STA   __local_f4__compound_literal
   AND   #$07
   TAX
   LDA   #$01
   STA   __local_f4__3
   LDA   #$00
   STA   __local_f4__4
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   ASL   __local_f4__3
   ROL   __local_f4__4
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f4__2
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f4__1
   LDA   g0
   CLC
   LDY   #$0A
   ADC   (FP),Y
   STA   __local_f4__0
   LDA   g0+1
   INY
   ADC   (FP),Y
   STA   __local_f4__compound_literal
   LDA   __local_f4__2
   CLC
   ADC   __local_f4__0
   STA   __local_f4__0
   LDA   __local_f4__1
   ADC   __local_f4__compound_literal
   STA   __local_f4__compound_literal
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f4__0
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f4__compound_literal
   LDY   #$01
   STA   (DPTR),Y
   LDA   __local_f4__4
   LSR
   LDA   __local_f4__3
   ROR
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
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

f3:
   SUBROUTINE

   ; prologue: 1 arg bytes, 4 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$05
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

   LDY   #$07
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<f4
   STA   $C0
   LDA   #>f4
   STA   $C1
   PHP
   SEI
   CLC
   LDA   FP
   ADC   #$03
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   LDA   g0
   STA   $81
   LDA   g0+1
   STA   $80
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   LDY   #$01
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $81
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
   PLP
   LDA   g0
   STA   $81
   LDA   g0+1
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   LDA   $81
   STA   HARGS+4
   LDA   $80
   STA   HARGS+5
   TYA
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$07
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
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

   STA   __local_f2__pp
   STX   __local_f2__4
   LDY   #$00
   LDA   (__local_f2__pp),Y
   STA   __local_f2__3
   INY
   LDA   (__local_f2__pp),Y
   STA   __local_f2__2
   LDA   g1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_f2__0
   LDA   __local_f2__3
   CLC
   ADC   g1
   STA   __local_f2__1
   LDA   __local_f2__2
   ADC   __local_f2__0
   STA   (__local_f2__pp),Y
   LDA   __local_f2__1
   DEY
   STA   (__local_f2__pp),Y
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   #$65
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDA   g1
   BEQ   .and_false@5
   LDY   #$01
   LDA   (__local_f2__pp),Y
   DEY
   ORA   (__local_f2__pp),Y
   BEQ   .and_false@5
   LDA   #$01
   BNE   .and_end@6
.and_false@5:
   LDA   #$00
.and_end@6:
   STA   __local_f2__0
   LDA   HARGS+6
   CMP   __local_f2__0
   BEQ   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   STA   __local_f2__2
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
   STA   __local_f2__1
   STA   __local_f2__0
   JSR   inline_str_ret
   LDA   __local_f2__2
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   __local_f2__1
   STA   HARGS+10
   LDA   __local_f2__0
   STA   HARGS+11
   RTS

f1:
   SUBROUTINE

   ; prologue: 10 arg bytes, 11 local bytes, 7 callee-saved bytes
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

   LDA   g1
   STA   $81
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   $80
   LDA   $81
   ORA   #$01
   STA   $81
   LDA   $80
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$14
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
   JSR   udivmod32
   LDA   HARGS+12
   STA   $82
   LDA   g0
   STA   $81
   LDA   g0+1
   STA   $80
   LDA   $81
   CLC
   LDY   #$10
   SBC   (FP),Y
   LDA   $80
   INY
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   ROL
   STA   $80
   LDA   $82
   SEC
   SBC   $80
   STA   $C0
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $83
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDA   g1
   STA   $81
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   $80
   LDA   $83
   CLC
   ADC   $81
   STA   $81
   LDA   $82
   ADC   $80
   STA   $80
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   $C0
   LDY   #$08
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$08
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   LDX   $81
   LDA   $80
   JSR   f2@str0
   LDA   $C0
   EOR   HARGS+8
   STA   $81
   LDY   #$08
   LDA   (FP),Y
   STA   $80
   CLC
   ADC   $81
   STA   $C6
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   $C0
   LDA   g1
   CLC
   ADC   $C6
   STA   g1
   LDA   $C6
   LDY   #$0A
   STA   (FP),Y
   LDA   $C0
   INY
   STA   (FP),Y
   LDA   #<f4
   STA   $C4
   LDA   #>f4
   STA   $C5
   CLC
   LDA   FP
   ADC   #$0A
   STA   $C2
   LDA   FP+1
   ADC   #$00
   STA   $C3
   LDY   #$10
   LDA   (FP),Y
   AND   #$07
   STA   $C1
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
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
   LDA   $C1
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   STA   $85
   LDA   $C6
   AND   $C6
   STA   $84
   LDA   $C0
   AND   $C0
   STA   $83
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $82
   STA   $81
   LDA   #$01
   LDY   #$14
   CMP   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   #$00
   ROL
   STA   $80
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C2
   LDY   #$01
   STA   (SSP),Y
   LDA   $C3
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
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
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $C4
   STA   DPTR
   LDA   $C5
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $C6
   EOR   $80
   STA   $81
   LDY   #$0A
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $C0
   LDA   g1
   STA   $81
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   $80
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   CLC
   ADC   $C0
   STA   $83
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   $82
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   $81
   CMP   $83
   LDA   $80
   SBC   $82
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDX   $C1
   BEQ   .shift_done@30
.shift_loop@29:
   ASL
   DEX
   BNE   .shift_loop@29
.shift_done@30:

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
   CLC
   LDA   FP
   ADC   #$17
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0C
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

f2@str0:
   SUBROUTINE

   JSR   f2
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__0
   STX   __local_f0__1
   LDA   #$00
   ROL
   STA   __local_f0__pc
   JSR   inline_str_arg
   STA   __local_f0__ps_0
   STX   __local_f0__r_3
   LDA   g0
   STA   __local_f0__r_1
   LDA   g0+1
   STA   __local_f0__r_2
   LDA   __local_f0__pc
   BEQ   .cond_else@7
   LDA   g1
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   __local_f0__l0_1
   LDA   g1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   TAY
   LDA   g1
   ORA   #$01
   STA   HARGS+2
   TYA
   STA   HARGS+3
   LDA   g1
   STA   HARGS
   LDA   __local_f0__l0_1
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+6
   STA   __local_f0__r_5
   LDA   HARGS+7
   JMP   .cond_end@8
.cond_else@7:
   LDA   #$05
   STA   __local_f0__r_5
   LDA   #$00
.cond_end@8:
   STA   __local_f0__pc
   LDA   __local_f0__r_1
   CLC
   ADC   __local_f0__r_5
   STA   __local_f0__l0_0
   LDA   __local_f0__r_2
   ADC   __local_f0__pc
   STA   __local_f0__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__pc
   STA   __local_f0__l0_0
   BCC   .carry_inc@1
   INC   __local_f0__l0_1
.carry_inc@1:
   INC   __local_f0__ps_0
   BNE   .loop@1_start
   INC   __local_f0__r_3
.loop@1_start:
   LDA   (__local_f0__ps_0),Y
   STA   __local_f0__pc
   BNE   .f0@rot@0
   LDA   __local_f0__l0_0
   STA   __local_f0__box2
   LDA   __local_f0__l0_1
   STA   __local_f0__box2+1
   LDX   #>__local_f0__box2
   LDA   #<__local_f0__box2
   JSR   f2@str0
   LDA   __local_f0__l0_0
   EOR   HARGS+8
   TAY
   LDA   __local_f0__l0_1
   EOR   HARGS+9
   TAX
   TYA
   CLC
   ADC   __local_f0__box2
   STA   __local_f0__l0_0
   TXA
   ADC   __local_f0__box2+1
   STA   __local_f0__l0_1
   LDA   g0
   CLC
   ADC   __local_f0__l0_0
   STA   g0
   LDA   g0+1
   ADC   __local_f0__l0_1
   STA   g0+1
   LDA   g1
   STA   __local_f0__r_5
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_f0__pc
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
   LDA   __local_f0__r_5
   INY
   STA   (SSP),Y
   LDA   __local_f0__pc
   INY
   STA   (SSP),Y
   JSR   rec
   CLC
   ADC   __local_f0__l0_0
   STA   __local_f0__l0_0
   TXA
   ADC   __local_f0__l0_1
   STA   __local_f0__l0_1
   LDA   g1
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_f0__r_1
   LDA   g0
   CMP   g0
   LDA   g0+1
   SBC   g0+1
   LDA   #$00
   ROL
   STA   __local_f0__ps_0
   LDA   g1
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   TAY
   LDA   g1
   AND   __local_f0__l0_0
   STA   __local_f0__l0_0
   TYA
   AND   __local_f0__l0_1
   STA   __local_f0__l0_1
   LDA   g1
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __local_f0__pc
   LDA   __local_f0__l0_0
   AND   g1
   STA   __local_f0__r_5
   LDA   __local_f0__l0_1
   AND   __local_f0__pc
   STA   __local_f0__pc
   LDA   g1
   LDY   #$00
   STA   (__local_f0__0),Y
   LDA   __local_f0__r_1
   INY
   STA   (__local_f0__0),Y
   INY
   STA   (__local_f0__0),Y
   INY
   STA   (__local_f0__0),Y
   LDA   __local_f0__ps_0
   INY
   STA   (__local_f0__0),Y
   LDA   __local_f0__r_5
   INY
   STA   (__local_f0__0),Y
   LDA   __local_f0__pc
   INY
   STA   (__local_f0__0),Y
   JSR   inline_str_ret
   RTS

main:
   SUBROUTINE

   LDX   #>__local_main__m
   LDA   #<__local_main__m
   CLC
   JSR   f0
   DC.B  $C1, $FF, $00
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
   BCC   .carry_inc@2
   INC   __local_main__7
   BNE   .carry_inc@2
   INC   __local_main__6
   BNE   .carry_inc@2
   INC   __local_main__5
.carry_inc@2:
   LDA   __local_main__m+5
   STA   __local_main__3
   LDA   __local_main__m+6
   STA   __local_main__2
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__4
   CLC
   ADC   __local_main__3
   STA   __local_main__9
   LDA   __local_main__7
   ADC   __local_main__2
   STA   __local_main__8
   LDA   __local_main__6
   ADC   __local_main__1
   STA   __local_main__7
   LDA   __local_main__5
   ADC   __local_main__0
   STA   __local_main__6
   LDA   g1
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   __local_main__2
   STA   __local_main__2
   LDA   #$00
   EOR   __local_main__1
   STA   __local_main__1
   LDA   #$00
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__9
   EOR   __local_main__3
   STA   __local_main__3
   LDA   __local_main__8
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__7
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__6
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
   LDA   #$41
   STA   g0
   LDA   #$4D
   STA   g1
   RTS
