SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29
__local_f2__0	EQU	$80
__zpabi_f1__p1_0	EQU	$80
__local_f2__1	EQU	$81
__zpabi_f1__p1_1	EQU	$81
__local_f2__2	EQU	$82
__zpabi_f1__p1_2	EQU	$82
__local_f2__3	EQU	$83
__zpabi_f1__p1_3	EQU	$83
__local_f2__4	EQU	$84
__zpabi_f1__py	EQU	$84
__local_f1__0	EQU	$85

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params= locals= indirect=true in_cycle=false
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3,__zpabi_f1__py locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4 indirect=false in_cycle=false param_regs=A,,,,, carry=true
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f2 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$4D weight=14
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=9
; soft_stack
; @zp-link-meta-end

f2:
   SUBROUTINE

   ; prologue: 6 arg bytes, 0 local bytes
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

   LDY   #$07
   LDA   (FP),Y
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__4
   LDY   #$03
   LDA   (FP),Y
   AND   (FP),Y
   STA   __local_f2__3
   INY
   LDA   (FP),Y
   AND   (FP),Y
   STA   __local_f2__2
   INY
   LDA   (FP),Y
   AND   (FP),Y
   STA   __local_f2__1
   INY
   LDA   (FP),Y
   AND   (FP),Y
   STA   __local_f2__0
   LDA   __local_f2__4
   CMP   __local_f2__0
   BNE   .thread@0
   CMP   __local_f2__1
   BNE   .thread@0
   CMP   __local_f2__2
   BNE   .thread@0
   INY
   LDA   (FP),Y
   CMP   __local_f2__3
   BEQ   .cmp_true@2
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   LDX   #$00

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$08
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

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$C0
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$7B
   INY
   STA   (SSP),Y
   LDA   #$A5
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
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$C0
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$7B
   INY
   STA   (SSP),Y
   LDA   #$A5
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

f1:
   SUBROUTINE

   LDA   #$03
   EOR   __zpabi_f1__p1_0
   TAY
   LDA   #$00
   EOR   __zpabi_f1__p1_1
   TAX
   LDA   #$00
   EOR   __zpabi_f1__p1_2
   PHA
   LDA   #$00
   EOR   __zpabi_f1__p1_3
   STA   __local_f1__0
   TYA
   CMP   g0
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_f1__0
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   ; prologue: 2 arg bytes, 1 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$02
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

   LDA   g0
   EOR   g0
   STA   $86
   LDA   g0
   CLC
   SBC   g0
   LDA   #$00
   ROL
   STA   $85
   LDA   $86
   CMP   $85
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $C0
   LDA   #$00
   BPL   .sx_done@8
   LDA   #$FF
.sx_done@8:
   STA   $87
   STA   $86
   LDA   g0
   BEQ   .lnot_true@9
   LDA   #$00
   BEQ   .lnot_end@10
.lnot_true@9:
   LDA   #$01
.lnot_end@10:
   STA   $85
   LDA   $C0
   ORA   $87
   ORA   $86
   BEQ   .and_false@0
   LDA   $C0
   ORA   $87
   ORA   $86
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   STA   $8D
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $88
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $87
   LDA   $85
   EOR   $C0
   CLC
   ADC   $88
   STA   $86
   LDA   $87
   ADC   #$00
   STA   $85
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $86
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $85
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<f2
   STA   $8B
   LDA   #>f2
   STA   $8C
   LDA   g0
   STA   $8A
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   $89
   STA   $88
   STA   $87
   LDA   g0
   ORA   #$01
   STA   HARGS+1
   LDA   g0
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   STA   $86
   LDA   #$00
   STA   HARGS
   LDA   $8D
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   $85
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8A
   LDY   #$01
   STA   (SSP),Y
   LDA   $89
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
   LDA   $8B
   STA   DPTR
   LDA   $8C
   STA   DPTR+1
   JSR   icall
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __zpabi_f1__py
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   #$00
   STA   __zpabi_f1__p1_0
   STA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p1_2
   STA   __zpabi_f1__p1_3
   LDA   $C0
   JSR   f1
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $86
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   ORA   $86
   BNE   .or_true@4
   LDA   g0
   BNE   .or_true@4
   LDA   #$00
   BEQ   .or_end@5
.or_true@4:
   LDA   #$01
.or_end@5:
   STA   $89
   LDA   g0
   STA   $87
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $86
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $85
   LDA   $87
   EOR   $86
   STA   $86
   LDA   #$00
   EOR   $85
   STA   $85
   LDA   $86
   CMP   $89
   LDA   $85
   SBC   #$00
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   EOR   #$01

   ; epilogue
   PHA
   LDA   (FP),Y
   STA   $C0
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
   PLA
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes, 6 callee-saved bytes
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

   LDA   #<f2
   STA   gp
   LDA   #>f2
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   LDA   #$05
   LDY   #$07
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$07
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
   JSR   f0
   STA   $84
   ORA   #$00
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   $83
   STA   $82
   STA   $81
   LDA   g0
   STA   $80
   LDA   $84
   EOR   $80
   STA   $C5
   LDA   $83
   STA   $C4
   STA   $C3
   STA   $C2
   JSR   tail_g
   STA   $C1
   STX   $C0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<f2
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f2
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $83
   LDA   $C0
   EOR   $80
   STA   $82
   LDA   #$00
   STA   $84
   LDA   $83
   EOR   tcount
   STA   $83
   LDA   #$00
   STA   $81
   STA   $80
   LDA   $C5
   EOR   $83
   STA   $83
   LDA   $C4
   EOR   $82
   STA   $82
   LDA   $C3
   STA   HARGS+2
   LDA   $C2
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
   CLC
   LDA   FP
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$09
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

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$4D
   STA   g0
   RTS
