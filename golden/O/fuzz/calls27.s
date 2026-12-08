SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g2	EQU	$28
g0	EQU	$29
tcount	EQU	$2D
__zpabi_f3__p1_0	EQU	$80
__zpabi_f3__p1_1	EQU	$81
__zpabi_f3__p1_2	EQU	$82
__zpabi_f3__p1_3	EQU	$83
__local_f2__1	EQU	$85
__local_f2__it_1	EQU	$86
__local_f2__it_0	EQU	$87
__local_f2__l0_1	EQU	$88
__local_f2__l0_0	EQU	$89

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f2 params=__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__it_1,__local_f2__it_0,__local_f2__l0_1,__local_f2__l0_0,__local_f2__2,__local_f2__3 indirect=false in_cycle=false param_regs=A carry=true
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p1_2,__zpabi_f3__p1_3 locals= indirect=false in_cycle=false param_regs=A,X,,,,
; def f4 params= locals= indirect=true in_cycle=false carry=true
; def f5 params= locals=__local_f5__0 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f2 -> f3
; call main -> f4
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f5 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g2 size=1 at=auto def=true init=$41 weight=19
; zp g0 size=4 at=auto def=true init=$49,$00,$00,$00 weight=18
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=12
; soft_stack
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

   LDY   #$0A
   LDA   (FP),Y
   SEC
   LDY   #$04
   SBC   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$0C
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
   RTS

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$1F
   LDY   #$01
   STA   (SSP),Y
   LDA   #$4C
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$D8
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$69
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$5C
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
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$1F
   DEY
   STA   (SSP),Y
   LDA   #$4C
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$D8
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$69
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$5C
   INY
   STA   (SSP),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall

   ; epilogue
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

   ; prologue: 12 arg bytes, 2 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$03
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

   LDA   #$64
   LDY   #$07
   CMP   (FP),Y
   LDA   #$00
   ROL
   STA   HARGS+2
   LDA   #$64
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $84
   LDA   HARGS+5
   STA   $83
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   $82
   STA   $81
   LDA   $84
   STA   $91
   LDA   $83
   STA   $90
   LDA   $82
   STA   $8F
   STA   $8E
   AND   #$01
   STA   $8D
   LDY   #$0E
   LDA   (FP),Y
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   $C1
   STA   $C0
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BNE   .or_true@2
   LDA   #$00
   STA   $8C
   BEQ   .or_end@3
.or_true@2:
   LDA   #$01
   STA   $8C
   LDA   #$00
.or_end@3:
   STA   $8B
   LDA   #<f5
   STA   $89
   LDA   #>f5
   STA   $8A
   LDA   g2
   STA   $80
   LDY   #$05
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   $80
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $83
   LDA   HARGS+5
   STA   $82
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   $81
   LDA   $83
   STA   $88
   LDA   $82
   STA   $87
   LDA   $81
   STA   $86
   AND   #$1F
   STA   $85
   LDY   #$06
   LDA   (FP),Y
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $84
   STA   $81
   DEY
   LDA   (FP),Y
   STA   $83
   INY
   LDA   (FP),Y
   STA   $82
   LDA   $84
   AND   #$01
   STA   $80
   LDA   $83
   SEC
   SBC   $91
   STA   $83
   LDA   $82
   SBC   $90
   STA   $82
   LDA   $84
   SBC   $8F
   STA   $84
   LDA   $81
   SBC   $8E
   LDA   $80
   SBC   $8D
   LDY   #$10
   LDA   (FP),Y
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   $81
   LDY   #$0D
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$64
   LDY   #$01
   STA   (SSP),Y
   LDA   $8C
   INY
   STA   (SSP),Y
   LDA   $8B
   INY
   STA   (SSP),Y
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $89
   STA   DPTR
   LDA   $8A
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   #$07
   EOR   $80
   CLC
   ADC   g2
   STA   g2
   LDA   $C0
   ORA   $C1
   LDY   #$0E
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_end@10
   LDA   #$01
.cmp_end@10:
   CMP   #$01

   ; epilogue
   PHP
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$10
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
   PLP
   RTS

f3:
   SUBROUTINE

   LDA   #$07
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__it_0
   LDA   #$00
   CMP   g0+3
   BNE   .vthread@0
   CMP   g0+2
   BNE   .vthread@0
   CMP   g0+1
   BNE   .vthread@0
   LDA   #$01
   CMP   g0
   BEQ   .cmp_true@11
   LDA   #$00
.vthread@0:
.cmp_true@11:
   TAY
   LDA   g1
   CLC
   ADC   g1
   STA   __local_f2__1
   LDA   g1+1
   ADC   g1+1
   STA   __zpabi_f3__p1_0
   LDA   __local_f2__it_0
   CLC
   ADC   __local_f2__1
   STA   __local_f2__1
   LDA   #$00
   ADC   __zpabi_f3__p1_0
   STA   __zpabi_f3__p1_0
   TYA
   CLC
   ADC   __local_f2__1
   STA   __local_f2__l0_0
   LDA   #$00
   ADC   __zpabi_f3__p1_0
   STA   __local_f2__l0_1
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@0_start:
   LDA   __local_f2__it_0
   CMP   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@14
   EOR   #$80
.jcmp_novf@14:
   BPL   .loop@0_break
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BEQ   .lnot_true@15
   LDA   #$00
   BEQ   .lnot_end@16
.lnot_true@15:
   LDA   #$01
.lnot_end@16:
   STA   __zpabi_f3__p1_0
   LDA   #$00
   BPL   .sx_done@18
   LDA   #$FF
.sx_done@18:
   STA   __zpabi_f3__p1_2
   STA   __zpabi_f3__p1_3
   LDA   #$00
   STA   __zpabi_f3__p1_1
   LDX   #$00
   LDA   g2
   JSR   f3
   LDA   HARGS+8
   CLC
   ADC   __local_f2__it_0
   STA   __local_f2__1
   LDA   HARGS+9
   ADC   __local_f2__it_1
   STA   __zpabi_f3__p1_0
   LDA   __local_f2__l0_0
   CLC
   ADC   __local_f2__1
   STA   __local_f2__l0_0
   LDA   __local_f2__l0_1
   ADC   __zpabi_f3__p1_0
   STA   __local_f2__l0_1
   INC   __local_f2__it_0
   BNE   .loop@0_start
   INC   __local_f2__it_1
   JMP   .loop@0_start
.loop@0_break:
   LDA   g2
   AND   #$02
   BEQ   .cmp_end@19
   SEC
   RTS
.cmp_end@19:
   CMP   #$01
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
   LDA   g1
   ORA   g1+1
   BEQ   .lnot_true@20
   LDA   #$00
   BEQ   .lnot_end@21
.lnot_true@20:
   LDA   #$01
.lnot_end@21:
   STA   $84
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
   SBC   #$0C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$54
   INY
   STA   (SSP),Y
   LDA   #$53
   INY
   STA   (SSP),Y
   LDA   #$80
   INY
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$01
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
   JSR   f4
   BCC   .i0_if_else@9
   LDA   #$AB
   BNE   .i0_if_end@8
.i0_if_else@9:
   LDA   #$A5
.i0_if_end@8:
   CLC
   ADC   g2
   STA   $83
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
   STA   $88
   LDA   $82
   STA   $87
   LDA   $81
   STA   $86
   LDA   $80
   AND   #$1F
   STA   $85
   LDA   g1
   STA   $81
   LDA   g1+1
   STA   $80
   LDA   g0
   EOR   $81
   STA   $83
   LDA   g0+1
   EOR   $80
   STA   $82
   LDA   g0+2
   STA   $81
   LDA   g0+3
   STA   $84
   LDA   $83
   EOR   g2
   STA   $83
   LDA   $84
   STA   $80
   LDA   $88
   EOR   $83
   STA   $C7
   LDA   $87
   EOR   $82
   STA   $C6
   LDA   $86
   EOR   $81
   STA   $C5
   LDA   $85
   EOR   $80
   STA   $C4
   JSR   tail_g
   STA   $C3
   ORA   #$00
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $C2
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
   ORA   #$00
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   $82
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
   DC.W  $0012

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$49
   STA   g0
   LDA   #$41
   STA   g2
   RTS
