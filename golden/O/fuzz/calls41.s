SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$2A
__local_f5__0	EQU	$80
__local_f5__1	EQU	$81
__local_f5__2	EQU	$82
__local_f5__3	EQU	$83
__local_f5__4	EQU	$84
__local_f5__5	EQU	$85

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params= locals= indirect=true in_cycle=false preserves=Y
; def f2 params= locals= indirect=false in_cycle=false
; def f4 params= locals= indirect=true in_cycle=false preserves=Y
; def f5 params= locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5,__local_f5__6,__local_f5__7 indirect=false in_cycle=false preserves=Y
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f2 -> f4
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f5 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=2 at=auto def=true init=$2A,$00 weight=8
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=26
; soft_stack
; @zp-link-meta-end

f5:
   SUBROUTINE

   TYA
   PHA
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

   INY
   LDA   (FP),Y
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f5__4
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f5__3
   STA   __local_f5__2
   STA   __local_f5__1
   STA   __local_f5__0
   LDA   (FP),Y
   STA   __local_f5__5
   LDA   __local_f5__3
   AND   #$03
   STA   __local_f5__0
   LDA   g1
   SEC
   SBC   __local_f5__5
   STA   __local_f5__5
   LDA   g1+1
   SBC   __local_f5__4
   STA   __local_f5__4
   LDA   g1+2
   SBC   __local_f5__3
   STA   __local_f5__3
   LDA   g1+3
   SBC   __local_f5__2
   STA   __local_f5__2
   LDA   g1+4
   SBC   __local_f5__1
   STA   __local_f5__1
   LDA   g1+5
   SBC   __local_f5__0
   LDX   __local_f5__5
   STX   HARGS
   LDX   __local_f5__4
   STX   HARGS+1
   LDX   __local_f5__3
   STX   HARGS+2
   LDX   __local_f5__2
   STX   HARGS+3
   LDX   __local_f5__1
   STX   HARGS+4
   AND   #$03
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$00
   STY   HARGS+8
   STY   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   STY   HARGS+12
   STY   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+21
   AND   #$03
   STA   __local_f5__2
   LDA   HARGS+16
   ORA   #$01
   STA   HARGS+8
   LDX   #$03
.f5@reroll@0:
   LDA   HARGS+17,X
   STA   HARGS+9,X
   DEX
   BPL   .f5@reroll@0
   LDA   __local_f5__2
   STA   HARGS+13
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   LDY   #$00
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDX   HARGS+25
   LDA   HARGS+24
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$04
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
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
   RTS

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$6A
   LDY   #$01
   STA   (SSP),Y
   LDA   #$89
   INY
   STA   (SSP),Y
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   JMP   (DPTR)

tail_p:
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

   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$6A
   DEY
   STA   (SSP),Y
   LDA   #$89
   INY
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$04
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

bump_v:
   SUBROUTINE

   LDA   tcount
   CLC
   ADC   #$07
   STA   tcount
   RTS

tail_v:
   SUBROUTINE

   JMP   (gv)

f4:
   SUBROUTINE

   TYA
   PHA
   ; prologue: 3 arg bytes, 4 local bytes, 4 callee-saved bytes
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
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y

   LDA   g1
   STA   $86
   LDA   g1+1
   STA   $85
   LDA   g1+2
   STA   $84
   LDA   g1+3
   STA   $83
   LDA   g1
   STA   $82
   LDA   g1+1
   STA   $81
   LDA   g1
   CMP   #$07
   LDA   g1+1
   SBC   #$00
   LDA   g1+2
   SBC   #$00
   LDA   g1+3
   SBC   #$00
   LDA   g1+4
   SBC   #$00
   LDA   g1+5
   SBC   #$00
   LDA   #$00
   ROL
   EOR   $82
   STA   $C3
   ORA   $81
   BEQ   .and_false@0
   LDA   #$01
.and_false@0:
.and_end@1:
   STA   $82
   LDA   g0
   STA   $81
   LDA   g0+1
   STA   $80
   LDA   $83
   BNE   .cmp_true@4
   LDA   $84
   BNE   .cmp_true@4
   LDA   $85
   CMP   $80
   BNE   .cmp_true@4
   LDA   $86
   CMP   $81
   BNE   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   $80
   LDA   $82
   CMP   $80
   BNE   .cmp_true@7
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
   STA   $C2
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDA   $80
   CLC
   ADC   $C2
   BCC   .carry_inc@0
   INC   $82
   CLC
.carry_inc@0:
   ADC   #$FF
   STA   $81
   LDA   $82
   ADC   #$7F
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<f5
   STA   $C0
   LDA   #>f5
   STA   $C1
   PHP
   SEI
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   $80
   AND   $C3
   STA   $81
   LDA   g1
   STA   $80
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $C0
   STA   DPTR
   LDA   $C1
   STA   DPTR+1
   JSR   icall
   STA   $80
   EOR   $C2
   STA   $C0
   PLP
   LDA   g1
   CLC
   ADC   $C0
   STA   $85
   LDA   g1+1
   ADC   #$00
   STA   $84
   LDA   g1+2
   ADC   #$00
   STA   $83
   LDA   g1+3
   ADC   #$00
   STA   $82
   LDA   g1+4
   ADC   #$00
   STA   $81
   LDA   g1+5
   ADC   #$00
   STA   $80
   LDA   $85
   STA   g1
   LDA   $84
   STA   g1+1
   LDA   $83
   STA   g1+2
   LDA   $82
   STA   g1+3
   LDA   $81
   STA   g1+4
   LDA   $80
   AND   #$03
   STA   g1+5
   LDA   $C0
   LDX   g1
   PHA
   TXA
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
   CLC
   LDA   FP
   ADC   #$09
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
   PLA
   TAX
   PLA
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
   RTS

f2:
   SUBROUTINE

   ; prologue: 1 arg bytes, 3 local bytes, 1 callee-saved bytes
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
   LDA   $C0
   LDY   #$01
   STA   (FP),Y

   LDA   g1
   STA   $81
   LDA   g0
   ORA   #$01
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   LDA   $81
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   DEY
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   STA   $80
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   $80
   CLC
   ADC   $81
   STA   $C0
   LDY   #$02
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$02
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDA   #$07
   CLC
   SBC   $C0
   LDA   #$00
   ROL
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
   JSR   f4
   EOR   $C0
   STA   $81
   LDY   #$02
   LDA   (FP),Y
   CLC
   ADC   $81
   LDY   #$00
   EOR   g1
   STA   $87
   TYA
   EOR   g1+1
   STA   $86
   TYA
   EOR   g1+2
   STA   $85
   TYA
   EOR   g1+3
   STA   $84
   TYA
   EOR   g1+4
   STA   $83
   TYA
   EOR   g1+5
   STA   $82
   LDA   g0
   STA   $81
   LDA   g0+1
   STA   $80
   LDA   $81
   CLC
   SBC   $87
   LDA   $80
   SBC   $86
   TYA
   SBC   $85
   TYA
   SBC   $84
   TYA
   SBC   $83
   TYA
   SBC   $82
   TYA
   ROL

   ; epilogue
   PHA
   INY
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$06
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

f0:
   SUBROUTINE

   TYA
   PHA
   ; prologue: 4 arg bytes, 23 local bytes, 23 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$19
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$18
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
   LDA   $CB
   INY
   STA   (FP),Y
   LDA   $CC
   INY
   STA   (FP),Y
   LDA   $CD
   INY
   STA   (FP),Y
   LDA   $CE
   INY
   STA   (FP),Y
   LDA   $CF
   INY
   STA   (FP),Y
   LDA   $D0
   INY
   STA   (FP),Y
   LDA   $D1
   INY
   STA   (FP),Y
   LDA   $D2
   INY
   STA   (FP),Y
   LDA   $D3
   INY
   STA   (FP),Y
   LDA   $D4
   INY
   STA   (FP),Y
   LDA   $D5
   INY
   STA   (FP),Y
   LDA   $D6
   INY
   STA   (FP),Y

   LDY   #$1A
   LDA   (FP),Y
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   $86
   LDY   #$1D
   LDA   (FP),Y
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   $C1
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   $83
   STA   $82
   STA   $81
   LDA   (FP),Y
   STA   $85
   LDA   $C1
   STA   $84
   LDA   $83
   AND   #$03
   STA   $80
   LDA   g1+5
   CMP   $80
   BNE   .cmp_true@15
   LDA   g1+4
   CMP   $81
   BNE   .cmp_true@15
   LDA   g1+3
   CMP   $82
   BNE   .cmp_true@15
   LDA   g1+2
   CMP   $83
   BNE   .cmp_true@15
   LDA   g1+1
   CMP   $84
   BNE   .cmp_true@15
   LDA   g1
   CMP   $85
   BNE   .cmp_true@15
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   STA   $80
   LDY   #$1A
   LDA   (FP),Y
   ORA   $80
   STA   $85
   LDA   $86
   STA   $84
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   $83
   LDA   $85
   STA   $D6
   LDA   $84
   STA   $D5
   LDA   $83
   STA   $D4
   STA   $D3
   STA   $D2
   AND   #$03
   STA   $D1
   INY
   LDA   (FP),Y
   STA   $C7
   LDA   #$7F
   INY
   AND   (FP),Y
   STA   $C6
   LDY   #$1A
   LDA   (FP),Y
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   $C7
   AND   $C7
   STA   $83
   LDA   $C6
   AND   $C6
   STA   $82
   LDA   #$00
   STA   $81
   STA   $80
   LDA   $83
   ORA   #$01
   STA   HARGS+4
   LDA   $82
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   LDA   (FP),Y
   STA   HARGS
   JSR   udivmod32
   LDA   HARGS+12
   STA   $D0
   LDA   HARGS+13
   STA   $CF
   LDA   HARGS+14
   STA   $CE
   LDA   HARGS+15
   STA   $CD
   LDY   #$1A
   LDA   (FP),Y
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $CC
   STA   $CB
   STA   $CA
   LDA   #<f5
   STA   $C8
   LDA   #>f5
   STA   $C9
   LDA   #$00
   STA   $C5
   STA   $C4
   STA   $C3
   LDY   #$00
   STY   $C2
.loop@2_start:
   LDA   $C3
   CMP   #$03
   LDA   $C2
   SBC   #$00
   BVC   .jcmp_novf@24
   EOR   #$80
.jcmp_novf@24:
   BMI   .lb_skip@1
   JMP   .loop@2_break
.lb_skip@1:
   LDA   $D6
   LDY   #$1B
   CMP   (FP),Y
   LDA   $D5
   INY
   SBC   (FP),Y
   LDA   $D4
   SBC   #$00
   LDA   $D3
   SBC   #$00
   LDA   $D2
   SBC   #$00
   LDA   $D1
   SBC   #$00
   LDA   #$00
   ROL
   STA   $80
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $C8
   STA   DPTR
   LDA   $C9
   STA   DPTR+1
   JSR   icall
   CLC
   ADC   $C3
   STA   $83
   TXA
   ADC   $C2
   STA   $82
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   $81
   STA   $80
   LDA   $C7
   CLC
   ADC   $83
   STA   $C7
   LDA   $C6
   ADC   $82
   STA   $C6
   LDA   $C5
   ADC   $81
   STA   $C5
   LDA   $C4
   ADC   $80
   STA   $C4
   INC   $C3
   BNE   .lb_skip@0
   INC   $C2
.lb_skip@0:
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$1A
   LDA   (FP),Y
   ORA   $D0
   AND   #$07
   TAX
   LDY   #$1D
   LDA   (FP),Y
   STA   $C0
   CPX   #$00
   BEQ   .shift_done@28
.shift_loop@27:
   LDA   $C1
   ASL
   ROR   $C1
   ROR   $C0
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   LDA   $C1
   ORA   $C0
   BEQ   .cmp_end@29
   LDA   #$01
.cmp_end@29:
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
   INY
   LDA   (FP),Y
   STA   $CB
   INY
   LDA   (FP),Y
   STA   $CC
   INY
   LDA   (FP),Y
   STA   $CD
   INY
   LDA   (FP),Y
   STA   $CE
   INY
   LDA   (FP),Y
   STA   $CF
   INY
   LDA   (FP),Y
   STA   $D0
   INY
   LDA   (FP),Y
   STA   $D1
   INY
   LDA   (FP),Y
   STA   $D2
   INY
   LDA   (FP),Y
   STA   $D3
   INY
   LDA   (FP),Y
   STA   $D4
   INY
   LDA   (FP),Y
   STA   $D5
   INY
   LDA   (FP),Y
   STA   $D6
   CLC
   LDA   FP
   ADC   #$1D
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
   PLA
   TAX
   PLA
   TAY
   TXA
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes, 8 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$09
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

   LDA   #<f5
   STA   gp
   LDA   #>f5
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$2A
   LDY   #$01
   STA   (SSP),Y
   LDA   #$B2
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$04
   INY
   STA   (SSP),Y
   JSR   f0
   STA   $86
   LDA   g0
   STA   $85
   LDA   g0+1
   STA   $84
   LDA   g1
   STA   $83
   LDA   g1+1
   STA   $82
   LDA   g1+2
   STA   $81
   LDA   g1+3
   STA   $80
   LDA   $85
   EOR   $83
   STA   $83
   LDA   $84
   EOR   $82
   STA   $82
   LDA   #$00
   EOR   $81
   STA   $81
   LDA   #$00
   EOR   $80
   STA   $80
   LDA   $86
   EOR   $83
   STA   $C7
   LDA   #$00
   EOR   $82
   STA   $C6
   LDA   #$00
   EOR   $81
   STA   $C5
   LDA   #$00
   EOR   $80
   STA   $C4
   JSR   tail_g
   STA   $C3
   STX   $C2
   TXA
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   $C1
   STA   $C0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<f5
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f5
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $83
   STX   $82
   TXA
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   $81
   STA   $80
   LDA   $C3
   EOR   $83
   STA   $83
   LDA   $C2
   EOR   $82
   STA   $82
   LDA   $C1
   EOR   $81
   STA   $81
   LDA   $C0
   EOR   $80
   STA   $84
   LDA   $83
   EOR   tcount
   STA   $83
   LDA   $84
   STA   $80
   LDA   $C7
   EOR   $83
   STA   $83
   LDA   $C6
   EOR   $82
   STA   $82
   LDA   $C5
   EOR   $81
   STA   HARGS+2
   LDA   $C4
   EOR   $80
   STA   HARGS+3
   LDA   $83
   STA   HARGS
   LDA   $82
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $80
   LDA   HARGS+6
   STA   $81
   LDA   $83
   EOR   $80
   STA   $80
   LDA   $82
   EOR   $81
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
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
   INY
   LDA   (FP),Y
   STA   $C7
   CLC
   LDA   FP
   ADC   #$0A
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
   PLA
   TAX
   PLA
   RTS

g1:
   DC.B  $93
   DS.B  5

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$2A
   STA   g0
   RTS
