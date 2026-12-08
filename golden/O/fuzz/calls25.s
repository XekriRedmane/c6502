SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29
__local_f5__0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__local_f5__1	EQU	$81
__local_ssum__t_1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__local_ssum__t_0	EQU	$82
__zpabi_f2__p0_2	EQU	$82
__zpabi_f2__p0_3	EQU	$83
__zpabi_f2__p1_0	EQU	$84
__local_ssum__2	EQU	$85
__zpabi_f2__p1_1	EQU	$85
__local_ssum__s	EQU	$86
__zpabi_f2__p1_2	EQU	$86
__local_ssum__3	EQU	$87
__zpabi_f2__p1_3	EQU	$87
__zpabi_f2__p3_0	EQU	$88
__zpabi_f2__p3_1	EQU	$89
__zpabi_f2__p3_2	EQU	$8A
__zpabi_f2__p3_3	EQU	$8B
__local_f2__0	EQU	$8C
__local_f2__l0	EQU	$8D
__local_f2__ps	EQU	$8E
__local_f2__1	EQU	$8F

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__p2,__zpabi_f2__p3_0,__zpabi_f2__p3_1,__zpabi_f2__p3_2,__zpabi_f2__p3_3,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__0,__local_f2__l0,__local_f2__ps,__local_f2__1 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,S,S nz=true
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals= indirect=true in_cycle=false
; def f5 params= locals=__local_f5__0,__local_f5__1 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f1 -> f3
; call f1 -> sfwd
; call f1 -> ssum
; call f4 -> sfwd
; call f4 -> ssum
; call main -> f2
; call main -> f3
; call main -> sfwd
; call main -> ssum
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call sfwd -> ssum
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f5 section=.text local=true zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item ssum@str0 section=.text local=true zero=false merge=true
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$4E weight=53
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; soft_stack
; @zp-link-meta-end

sfwd:
   SUBROUTINE

   TAY
   CLC
   ADC   g0
   STA   g0
   TYA

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   PLA
   STA   __local_ssum__s
   PLA
   STA   __local_ssum__3
   INC   __local_ssum__s
   BNE   .pull@0
   INC   __local_ssum__3
.pull@0:
   LDA   #$00
   STA   __local_ssum__t_1
   LDY   #$00
   BEQ   .loop@0_continue
.ssum@rot@0:
   LDA   __local_ssum__t_0
   ASL
   TAX
   LDA   __local_ssum__t_1
   ROL
   PHA
   TXA
   CLC
   ADC   __local_ssum__t_0
   STA   __local_ssum__t_0
   PLA
   ADC   __local_ssum__t_1
   STA   __local_ssum__t_1
   INC   __local_ssum__s
   BNE   .inc_done@0
   INC   __local_ssum__3
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDA   (__local_ssum__s),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   LDA   __local_ssum__3
   PHA
   LDA   __local_ssum__s
   PHA
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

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
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f5__1
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f5__0
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__0
   LDY   #$01
   STA   (DPTR),Y
   LDX   #$00
   TXA

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$0C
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

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$93
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$28
   INY
   STA   (SSP),Y
   LDA   #$DE
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #<tbox
   INY
   STA   (SSP),Y
   LDA   #>tbox
   INY
   STA   (SSP),Y
   LDA   #$1F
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
   LDA   #$93
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$28
   INY
   STA   (SSP),Y
   LDA   #$DE
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #<tbox
   INY
   STA   (SSP),Y
   LDA   #>tbox
   INY
   STA   (SSP),Y
   LDA   #$1F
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

f4:
   SUBROUTINE

   ; prologue: 10 arg bytes, 3 local bytes, 1 callee-saved bytes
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

   LDY   #$07
   LDA   (FP),Y
   AND   #$07
   TAX
   LDA   (FP),Y
   STA   $C0
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   $C0
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   #$00
   JSR   ssum
   DC.B  $00
   LDY   #$0F
   LDA   (FP),Y
   SEC
   LDY   #$06
   SBC   (FP),Y
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $80
   JSR   sfwd
   DC.B  $C1, $FF, $00
   LDA   $C0
   LDY   #$02
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $85
   LDA   #>f5
   STA   $86
   LDA   $C0
   AND   #$07
   TAX
   LDA   g0
   STA   $84
   CPX   #$00
   BEQ   .shift_done@5
.shift_loop@4:
   LSR   $84
   DEX
   BNE   .shift_loop@4
.shift_done@5:
   STA   $83
   CLC
   LDA   FP
   ADC   #$02
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$07
   AND   (FP),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$0A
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
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   $83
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
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $85
   STA   DPTR
   LDA   $86
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $C0
   EOR   $80
   STA   $81
   LDY   #$02
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $80
   CLC
   ADC   g0
   STA   g0
   LDA   $80
   CLC
   SBC   g0
   LDA   #$00
   ROL
   LDX   #$00

   ; epilogue
   PHA
   TXA
   PHA
   DEY
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0F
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
   TAX
   PLA
   RTS

f3:
   SUBROUTINE

   ; prologue: 6 arg bytes, 3 local bytes, 1 callee-saved bytes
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

   LDA   g0
   EOR   #$FF
   STA   $84
   LDA   #$00
   EOR   #$FF
   STA   $83
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $82
   STA   $81
   LDA   #$01
   LDY   #$06
   CMP   (FP),Y
   BNE   .cmp_true@8
   LDA   #$00
.cmp_true@8:
   STA   $80
   LDA   (FP),Y
   AND   $80
   STA   $88
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   $88
   STA   $80
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   $80
   STA   $C0
   LDY   #$02
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $86
   LDA   #>f5
   STA   $87
   LDA   $84
   CMP   #$03
   LDA   $83
   SBC   #$00
   LDA   $82
   SBC   #$00
   LDA   $81
   SBC   #$00
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $85
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   STA   $84
   STA   $83
   CLC
   LDA   FP
   ADC   #$02
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDY   #$06
   LDA   (FP),Y
   BEQ   .and_false@2
   LDA   $88
   BEQ   .and_false@2
   LDA   #$01
   BNE   .and_end@3
.and_false@2:
   LDA   #$00
.and_end@3:
   STA   $80
   SEC
   LDA   SSP
   SBC   #$0A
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
   LDA   #$07
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $86
   STA   DPTR
   LDA   $87
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $C0
   EOR   $80
   STA   $81
   LDY   #$02
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $80
   CLC
   ADC   g0
   STA   g0
   LDA   $80
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   $80
   STA   HARGS
   LDY   #$07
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
   LDA   HARGS+8
   STA   $87
   LDA   HARGS+9
   STA   $86
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   g0
   LDY   #$07
   AND   (FP),Y
   STA   $83
   LDA   #$00
   INY
   AND   (FP),Y
   STA   $82
   LDA   #$00
   INY
   AND   (FP),Y
   STA   $81
   LDA   #$00
   INY
   AND   (FP),Y
   STA   $80
   LDA   $87
   CMP   $83
   LDA   $86
   SBC   $82
   LDA   $85
   SBC   $81
   LDA   $84
   SBC   $80
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $80
   LDA   #$00
   BPL   .sx_done@19
   LDA   #$FF
.sx_done@19:
   STA   HARGS+10
   STA   HARGS+11
   LDA   $80
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0B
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
   RTS

f2:
   SUBROUTINE

   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__1
   INC   __local_f2__ps
   BNE   .pull@20
   INC   __local_f2__1
.pull@20:
   LDA   __zpabi_f2__p0_0
   CLC
   SBC   #$03
   LDA   __zpabi_f2__p0_1
   SBC   #$00
   LDA   __zpabi_f2__p0_2
   SBC   #$00
   LDA   __zpabi_f2__p0_3
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f2__0
   LDA   #$00
   BNE   .cmp_true@21
   LDA   g0
   CMP   __local_f2__0
   BNE   .cmp_true@21
   LDA   #$00
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   STA   __local_f2__l0
   LDX   #$00
   LDY   #$00
   BEQ   .loop@1_start
.f2@rot@1:
   LDA   __local_f2__l0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l0
   BCC   .carry_inc@1
   INX
.carry_inc@1:
   INC   __local_f2__ps
   BNE   .loop@1_start
   INC   __local_f2__1
.loop@1_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__0
   BNE   .f2@rot@1
   LDA   __zpabi_f2__p0_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f2__p0_1
   STA   HARGS+5
   LDA   __zpabi_f2__p0_2
   STA   HARGS+6
   LDA   __zpabi_f2__p0_3
   STA   HARGS+7
   LDA   __zpabi_f2__p3_0
   STA   HARGS
   LDA   __zpabi_f2__p3_1
   STA   HARGS+1
   LDA   __zpabi_f2__p3_2
   STA   HARGS+2
   LDA   __zpabi_f2__p3_3
   STA   HARGS+3
   JSR   udivmod32
   LDX   #$03
.f2@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .f2@reroll@0
   LDA   __zpabi_f2__p1_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f2__p1_1
   STA   HARGS+5
   LDA   __zpabi_f2__p1_2
   STA   HARGS+6
   LDA   __zpabi_f2__p1_3
   STA   HARGS+7
   JSR   udivmod32
   LDA   __local_f2__1
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   HARGS+8
   RTS

f1:
   SUBROUTINE

   ; prologue: 0 arg bytes, 11 local bytes, 9 callee-saved bytes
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

   LDA   g0
   BNE   .and_false@4
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
   STA   $C8
   SEC
   LDA   #$00
   SBC   $C8
   STA   $81
   LDA   #$00
   SBC   #$00
   ORA   $81
   BNE   .or_true@6
   LDA   $C8
   BNE   .or_true@6
   LDA   #$00
   STA   $C7
   BEQ   .or_end@7
.or_true@6:
   LDA   #$01
   STA   $C7
   LDA   #$00
.or_end@7:
   STA   $C6
   LDA   g0
   STA   $80
   LDA   $C7
   CLC
   SBC   $80
   LDA   #$00
   ROL
   STA   $C2
   LDA   g0
   JSR   ssum@str0
   STA   $C1
   STX   $C0
   LDA   #$FF
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $81
   LDA   $C0
   EOR   $80
   STA   $80
   LDA   $C2
   CLC
   ADC   $81
   STA   $C1
   LDA   #$00
   ADC   $80
   STA   $C0
   LDA   $C7
   AND   #$07
   TAX
   LDA   $C7
   STA   $83
   CPX   #$00
   BEQ   .shift_done@25
.shift_loop@24:
   ASL   $83
   DEX
   BNE   .shift_loop@24
.shift_done@25:
   LDA   $C8
   CMP   $C1
   LDA   #$00
   SBC   $C0
   BVC   .cmp_novf@26
   EOR   #$80
.cmp_novf@26:
   ASL
   LDA   #$00
   ROL
   STA   $82
   LDA   #$00
   BPL   .sx_done@28
   LDA   #$FF
.sx_done@28:
   STA   $81
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   LDY   #$01
   STA   (SSP),Y
   LDA   $82
   INY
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
   LDA   $C7
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+8
   STA   $81
   LDA   HARGS+9
   STA   $80
   LDA   $C1
   EOR   $81
   STA   $C3
   LDA   $C0
   EOR   $80
   STA   $C2
   LDA   g0
   CLC
   ADC   $C3
   STA   g0
   LDA   $C8
   LDY   #$0A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $C4
   LDA   #>f5
   STA   $C5
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@2_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@29
   EOR   #$80
.jcmp_novf@29:
   BMI   .f1@reach@0
.loop@2_break:
   LDA   #$64
   SEC
   SBC   $C7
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
   CLC
   LDA   FP
   ADC   #$0D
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
   TAX
   PLA
   RTS
.f1@reach@0:
   LDA   $C3
   CMP   $C7
   LDA   $C2
   SBC   $C6
   BVC   .cmp_novf@30
   EOR   #$80
.cmp_novf@30:
   ASL
   LDA   #$00
   ROL
   STA   $84
   LDA   g0
   SEC
   SBC   g0
   STA   $83
   LDA   $C8
   CLC
   ADC   #$02
   STA   $82
   CLC
   LDA   FP
   ADC   #$0A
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
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $C7
   INY
   STA   (SSP),Y
   LDA   $C4
   STA   DPTR
   LDA   $C5
   STA   DPTR+1
   JSR   icall
   CLC
   ADC   $C1
   STA   $81
   TXA
   ADC   $C0
   STA   $80
   LDA   $C3
   CLC
   ADC   $81
   STA   $C3
   LDA   $C2
   ADC   $80
   STA   $C2
   INC   $C1
   BNE   .lb_skip@0
   INC   $C0
.lb_skip@0:
   JMP   .loop@2_start

ssum@str0:
   SUBROUTINE

   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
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
   LDA   g0
   CMP   g0
   BEQ   .cmp_true@31
   LDA   #$00
   BEQ   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   STA   $C3
   LDA   g0
   AND   g0
   AND   #$07
   TAX
   LDA   #$00
   STA   $C4
   CPX   #$00
   BEQ   .shift_done@34
.shift_loop@33:
   ASL   $C3
   ROL   $C4
   DEX
   BNE   .shift_loop@33
.shift_done@34:
   LDA   g0
   CLC
   SBC   g0
   LDA   $C3
   ADC   #$00
   STA   $8C
   BCC   .carry_inc@2
   INC   $C4
   CLC
.carry_inc@2:
   ADC   #$E9
   STA   $C2
   BCC   .carry_inc@3
   INC   $C4
.carry_inc@3:
   LDA   #$03
   JSR   ssum@str0
   STA   $C1
   STX   $C0
   LDA   $C2
   JSR   sfwd
   DC.B  $00
   STA   $8D
   STX   $8C
   LDA   $C1
   EOR   $8D
   STA   $8D
   LDA   $C0
   EOR   $8C
   STA   $8C
   LDA   $C2
   CLC
   ADC   $8D
   STA   $C1
   LDA   $C4
   ADC   $8C
   STA   $C0
   LDA   g0
   ORA   #$01
   STA   HARGS+1
   LDA   g0
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   STA   $8D
   LDA   g0
   ASL
   ASL
   ASL
   SEC
   SBC   g0
   STA   $8C
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C1
   LDY   #$01
   STA   (SSP),Y
   LDA   $8D
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $8C
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+8
   STA   $8D
   LDA   HARGS+9
   STA   $8C
   LDA   $C1
   EOR   $8D
   STA   $C1
   LDA   $C0
   EOR   $8C
   STA   $C0
   LDA   g0
   STA   $8D
   STA   $8C
   STA   __zpabi_f2__p0_0
   LDA   #$00
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   LDA   $C1
   STA   __zpabi_f2__p1_0
   LDA   $C0
   STA   __zpabi_f2__p1_1
   LDA   #$00
   STA   __zpabi_f2__p1_2
   STA   __zpabi_f2__p1_3
   LDA   $8C
   STA   __zpabi_f2__p3_0
   LDA   #$00
   STA   __zpabi_f2__p3_1
   STA   __zpabi_f2__p3_2
   STA   __zpabi_f2__p3_3
   LDY   #$01
   JSR   f2
   DC.B  $C1, $FF, $00
   STA   $8D
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   $8C
   LDA   $C1
   EOR   $8D
   STA   $8D
   LDA   $C0
   EOR   $8C
   STA   $8C
   LDA   $8D
   CLC
   ADC   $8D
   STA   HARGS
   LDA   $8C
   ADC   $8C
   STA   HARGS+1
   LDA   g0
   CLC
   ADC   #$03
   STA   $8D
   LDA   #$00
   ADC   #$00
   STA   $8C
   LDA   $8D
   ORA   #$01
   STA   HARGS+2
   LDA   $8C
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+4
   STA   $90
   LDA   HARGS+5
   STA   $8F
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   $8E
   STA   $8D
   LDA   g0
   STA   $8C
   LDA   $90
   EOR   $8C
   STA   $C7
   LDA   $8F
   STA   $C6
   LDA   $8E
   STA   $C5
   STA   $C4
   JSR   tail_g
   STA   $C3
   STX   $C2
   TXA
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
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
   STA   $8F
   STX   $8E
   TXA
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   $8D
   STA   $8C
   LDA   $C3
   EOR   $8F
   STA   $8F
   LDA   $C2
   EOR   $8E
   STA   $8E
   LDA   $C1
   EOR   $8D
   STA   $8D
   LDA   $C0
   EOR   $8C
   STA   $90
   LDA   $8F
   EOR   tcount
   STA   $8F
   LDA   $90
   STA   $8C
   LDA   $C7
   EOR   $8F
   STA   $8F
   LDA   $C6
   EOR   $8E
   STA   $8E
   LDA   $C5
   EOR   $8D
   STA   HARGS+2
   LDA   $C4
   EOR   $8C
   STA   HARGS+3
   LDA   $8F
   STA   HARGS
   LDA   $8E
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $8C
   LDA   HARGS+6
   STA   $8D
   LDA   $8F
   EOR   $8C
   STA   $8C
   LDA   $8E
   EOR   $8D
   TAX
   LDA   $8C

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
   LDA   #$4E
   STA   g0
   RTS
