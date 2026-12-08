SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_f3__0	EQU	$80
__zpabi_f0__p1_0	EQU	$80
__local_f3__1	EQU	$81
__zpabi_f0__p1_1	EQU	$81
__zpabi_f1__p1_0	EQU	$82
__zpabi_f1__p1_1	EQU	$83
__zpabi_f1__p3_0	EQU	$84
__zpabi_f1__p3_1	EQU	$85
__zpabi_f1__p3_2	EQU	$86
__zpabi_f1__p3_3	EQU	$87
__local_main__0	EQU	$88
__local_main__1	EQU	$89
__local_main__4	EQU	$8C
__local_main__5	EQU	$8D
__local_f0__0	EQU	$8E
__local_f0__p0_0	EQU	$8F
__local_f0__p0_1	EQU	$90
__local_f0__l0	EQU	$91
__local_f0__3	EQU	$94
__local_f0__4	EQU	$95
__local_f0__5	EQU	$96
__local_f0__ps	EQU	$97
__local_f0__6	EQU	$98
__local_f1__p2	EQU	$99

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__p0_0,__local_f0__p0_1,__local_f0__l0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__ps,__local_f0__6 indirect=false in_cycle=false param_regs=A,X,,,S,S
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2,__zpabi_f1__p3_0,__zpabi_f1__p3_1,__zpabi_f1__p3_2,__zpabi_f1__p3_3 locals=__local_f1__p2,__local_f1__0 indirect=false in_cycle=false param_regs=A,,,X,,,,
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params= locals=__local_f3__0,__local_f3__1 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5 indirect=false in_cycle=false
; call f0 -> f1
; call main -> f0
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1@in section=.text local=false zero=false into=f1
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=2 at=auto def=true init=$4D,$00 weight=8
; runtime hargs_size=32 hargs_need=20
; soft_stack
; @zp-link-meta-end

f3:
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

   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f3__1
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f3__0
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f3__1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f3__0
   LDY   #$01
   STA   (DPTR),Y
   LDA   g0
   LDX   g0+1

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

f2:
   SUBROUTINE

   ; prologue: 5 arg bytes, 4 local bytes, 2 callee-saved bytes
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

   LDA   g0
   CMP   g0
   LDA   g0+1
   SBC   g0+1
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $80
   SEC
   LDA   #$00
   SBC   $80
   STA   $83
   LDA   #$00
   SBC   #$00
   STA   $82
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@2
   LDY   #$07
   LDA   (FP),Y
   BEQ   .and_false@2
   LDA   #$01
   STA   $81
   LDA   #$00
   BEQ   .and_end@3
.and_false@2:
   LDA   #$00
   STA   $81
.and_end@3:
   STA   $80
   LDY   #$08
   LDA   (FP),Y
   ORA   #$01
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
   LDA   $81
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+12
   STA   $C1
   LDA   HARGS+13
   STA   $C0
   LDA   $83
   LDY   #$03
   STA   (FP),Y
   LDA   $82
   INY
   STA   (FP),Y
   LDA   #<f3
   STA   $86
   LDA   #>f3
   STA   $87
   CLC
   LDA   FP
   ADC   #$03
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDY   #$07
   LDA   (FP),Y
   CMP   (FP),Y
   BEQ   .cmp_true@1
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@1:
   LDA   #$01
.cmp_end@2:
   STA   $83
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   $82
   STA   $81
   LDA   #$64
   AND   (FP),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $86
   STA   DPTR
   LDA   $87
   STA   DPTR+1
   JSR   icall
   LDA   $C1
   ORA   $C0
   BEQ   .and_false@4
   LDY   #$08
   LDA   (FP),Y
   AND   #$07
   TAX
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   CPX   #$00
   BEQ   .shift_done@6
.shift_loop@5:
   LSR   $C1
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   $C1
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
   LDX   #$00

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
   CLC
   LDA   FP
   ADC   #$0B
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
   PLA
   TAX
   PLA
   RTS

f1@in:
   SUBROUTINE

   STA   HARGS
   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$02
   LDA   (DPTR),Y
   STA   __zpabi_f1__p1_1
   DEY
   LDA   (DPTR),Y
   STA   __zpabi_f1__p1_0
   LDA   DPTR
   CLC
   ADC   #$02
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA
   LDA   HARGS

f1:
   SUBROUTINE

   STX   __local_f1__p2
   LDA   #$00
   SEC
   SBC   __local_f1__p2
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   PHA
   LDA   __zpabi_f1__p1_0
   ORA   #$01
   STA   HARGS+2
   LDA   __zpabi_f1__p1_1
   STA   HARGS+3
   LDA   #$02
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod16
   LDX   HARGS+5
   PLA
   ORA   HARGS+4
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   PLA
   STA   __local_f0__ps
   PLA
   STA   __local_f0__6
   INC   __local_f0__ps
   BNE   .pull@8
   INC   __local_f0__6
.pull@8:
   CPX   __local_f0__p0_1
   BNE   .thread@0
   LDA   __local_f0__p0_0
   CMP   __local_f0__p0_0
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __zpabi_f1__p1_1
   LDA   g0
   ORA   g0+1
   BNE   .or_true@6
   LDA   __local_f0__p0_0
   ORA   __local_f0__p0_1
   BNE   .or_true@6
   LDA   #$00
   STA   __local_f0__l0
   BEQ   .vthread@0
.or_true@6:
   LDA   #$01
   STA   __local_f0__l0
   LDA   #$00
   BNE   .cmp_true@12
.vthread@0:
   LDA   __zpabi_f1__p1_1
   CMP   __local_f0__l0
   BNE   .cmp_true@12
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   STA   __local_f0__l0
   EOR   #$FF
   STA   __zpabi_f1__p1_1
   LDA   #$01
   EOR   __zpabi_f0__p1_0
   STA   __local_f0__5
   LDA   #$00
   EOR   __zpabi_f0__p1_1
   STA   __local_f0__4
   LDY   #$00
   BEQ   .loop@0_start
.f0@rot@0:
   LDA   __local_f0__l0
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l0
   INC   __local_f0__ps
   BNE   .loop@0_start
   INC   __local_f0__6
.loop@0_start:
   LDA   (__local_f0__ps),Y
   STA   __local_f0__0
   BNE   .f0@rot@0
   LDA   g0
   CMP   __zpabi_f1__p1_1
   LDA   g0+1
   SBC   #$00
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   TYA
   ROL
   EOR   #$01
   STA   __local_f0__3
   LDA   __local_f0__5
   CLC
   ADC   #$64
   STA   __zpabi_f1__p1_0
   LDA   __local_f0__4
   ADC   #$00
   STA   __zpabi_f1__p1_1
   LDA   __local_f0__l0
   EOR   __local_f0__p0_0
   TAX
   LDA   g0+1
   BMI   .sx_neg@18
   TYA
   JMP   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __zpabi_f1__p3_2
   STA   __zpabi_f1__p3_3
   LDA   g0
   STA   __zpabi_f1__p3_0
   LDA   g0+1
   STA   __zpabi_f1__p3_1
   LDA   __local_f0__3
   JSR   f1
   STA   __local_f0__0
   STX   __local_f0__l0
   LDA   __local_f0__5
   EOR   __local_f0__0
   STA   __local_f0__0
   LDA   __local_f0__4
   EOR   __local_f0__l0
   STA   __zpabi_f1__p1_1
   LDA   __local_f0__0
   LSR
   LDA   #$00
   ROR
   TAY
   LDA   #$00
   SEC
   SBC   __local_f0__0
   STA   __local_f0__0
   TYA
   SBC   __zpabi_f1__p1_1
   STA   __local_f0__l0
   LDX   #$03
.shift_loop@20:
   LDA   __local_f0__p0_1
   ASL
   ROR   __local_f0__p0_1
   ROR   __local_f0__p0_0
   DEX
   BNE   .shift_loop@20
   LDA   __local_f0__0
   AND   __local_f0__p0_0
   STA   __local_f0__0
   LDA   __local_f0__l0
   AND   __local_f0__p0_1
   TAX
   LDA   __local_f0__6
   PHA
   LDA   __local_f0__ps
   PHA
   LDA   __local_f0__0
   RTS

main:
   SUBROUTINE

   LDA   #$09
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   LDX   #$00
   LDA   #$41
   JSR   f0
   DC.B  $00
   STA   __local_main__5
   STX   __local_main__4
   LDA   g0+1
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__5
   EOR   g0
   STA   HARGS
   TXA
   EOR   g0+1
   STA   HARGS+1
   LDA   #$00
   EOR   __local_main__1
   STA   HARGS+2
   LDA   #$00
   EOR   __local_main__0
   STA   HARGS+3
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__5
   EOR   g0
   TAY
   LDA   __local_main__4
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   LDA   #$4D
   STA   g0
   RTS
