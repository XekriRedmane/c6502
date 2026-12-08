SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$2A
__local_f4__0	EQU	$80
__zpabi_f0__p1_0	EQU	$80
__local_f4__1	EQU	$81
__zpabi_f0__p1_1	EQU	$81
__local_f4__2	EQU	$82
__zpabi_f0__p1_2	EQU	$82
__local_f4__3	EQU	$83
__zpabi_f0__p1_3	EQU	$83
__local_f4__4	EQU	$84
__zpabi_f0__p2	EQU	$84
__zpabi_f2__p1_0	EQU	$85
__zpabi_f2__p1_1	EQU	$86
__zpabi_f2__p1_2	EQU	$87
__zpabi_f2__p1_3	EQU	$88
__zpabi_f2__py	EQU	$89
__local_f0__0	EQU	$8A
__local_f0__1	EQU	$8B
__local_f0__7	EQU	$91
__local_f0__8	EQU	$92
__local_f0__p0_0	EQU	$93
__local_f0__p0_1	EQU	$94
__local_f0__9	EQU	$95
__local_f2__pc	EQU	$97
__local_sfwd__k	EQU	$9B
__local_ssum__t_1	EQU	$9C
__local_ssum__t_0	EQU	$9D
__local_ssum__2	EQU	$A0
__local_ssum__s	EQU	$A1
__local_ssum__3	EQU	$A2

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__p0_0,__local_f0__p0_1,__local_f0__9,__local_f0__10 indirect=false in_cycle=false param_regs=A,X,,,,, changes=__zpabi_f0__p1_0 preserves=X
; def f1 params=__zpabi_f1__pc locals=__local_f1__r,__local_f1__0,__local_f1__1,__local_f1__2 indirect=false in_cycle=false param_regs=C
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__py,__zpabi_f2__pc locals=__local_f2__pc,__local_f2__p0_1,__local_f2__p0_0,__local_f2__0 indirect=false in_cycle=false param_regs=A,X,,,,,,C
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call f0 -> f2
; call f0 -> sfwd
; call f0 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call f4 -> sfwd
; call f4 -> ssum
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call sfwd -> ssum
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=2 at=auto def=true init=$8D,$00 weight=17
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=22
; soft_stack
; @zp-link-meta-end

sfwd:
   SUBROUTINE

   STA   __local_sfwd__k
   CLC
   ADC   g0
   STA   g0
   BCC   .carry_inc@1
   INC   g0+1
.carry_inc@1:
   LDA   __local_sfwd__k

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

f4:
   SUBROUTINE

   ; prologue: 1 arg bytes, 0 local bytes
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
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f4__1
   LDA   (FP),Y
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_f4__4
   LDA   (FP),Y
   EOR   (FP),Y
   STA   __local_f4__0
   JSR   ssum
   DC.B  $C1, $FF, $00
   STA   __local_f4__3
   STX   __local_f4__2
   LDY   #$03
   LDA   (FP),Y
   CLC
   SBC   (FP),Y
   LDA   __local_f4__4
   SBC   __local_f4__1
   LDA   #$00
   ROL
   JSR   sfwd
   DC.B  $00
   EOR   __local_f4__3
   STA   __local_f4__0
   TXA
   EOR   __local_f4__2
   STA   __local_f4__1
   LDY   #$03
   LDA   (FP),Y
   CLC
   ADC   __local_f4__0
   TAY
   LDA   __local_f4__4
   ADC   __local_f4__1
   TAX
   TYA

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$03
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
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$D8
   LDY   #$01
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
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$D8
   DEY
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

f3:
   SUBROUTINE

   ; prologue: 9 arg bytes, 7 local bytes, 7 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$08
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

   LDY   #$0E
   LDA   (FP),Y
   CLC
   ADC   #$64
   STA   $84
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $83
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $82
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $81
   LDY   #$0C
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+1
   LDA   (FP),Y
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+3
   STA   $80
   ORA   #$01
   STA   HARGS+4
   LDA   $84
   STA   HARGS
   LDA   $83
   STA   HARGS+1
   LDA   $82
   STA   HARGS+2
   LDA   $81
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   SEC
   LDA   #$00
   SBC   $83
   STA   $81
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@5
   LDY   #$0C
   LDA   (FP),Y
   CMP   g0
   BNE   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   $80
   ORA   $81
   STA   $C6
   SEC
   SBC   $83
   STA   $C3
   LDA   #$00
   SBC   $82
   STA   $C2
   LDA   #<f4
   STA   $C4
   LDA   #>f4
   STA   $C5
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@1_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@8
   EOR   #$80
.jcmp_novf@8:
   BPL   .loop@1_break
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$01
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
   BNE   .loop@1_start
   INC   $C0
   JMP   .loop@1_start
.loop@1_break:
   LDA   #$01
   CLC
   SBC   $C6
   LDA   #$00
   ROL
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
   PLA
   TAX
   PLA
   RTS

f2:
   SUBROUTINE

   BCC   .cond_else@6
   CMP   #$FF
   TXA
   SBC   #$7F
   LDA   #$00
   ROL
   JMP   .cond_end@7
.cond_else@6:
   LDA   #$07
.cond_end@7:
   STA   __local_f2__pc
   LDA   #$02
   JSR   ssum
   DC.B  $C1, $FF, $00
   LDA   __local_f2__pc
   CLC
   ADC   __zpabi_f2__py
   CLC
   ADC   #$02
   JSR   sfwd
   DC.B  $41, $00
   LDA   #$01
   RTS

f1:
   SUBROUTINE

   LDA   g0+1
   CMP   g0+1
   BNE   .thread@0
   LDA   g0
   CMP   g0
   BEQ   .cmp_true@9
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   LDX   #$00
   RTS

f0:
   SUBROUTINE

   TAY
   TXA
   PHA
   TYA
   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   SEC
   LDA   #$00
   SBC   __local_f0__p0_0
   STA   __local_f0__9
   AND   #$07
   TAX
   BEQ   .shift_done@13
.shift_loop@12:
   ASL   __local_f0__p0_0
   ROL   __local_f0__p0_1
   DEX
   BNE   .shift_loop@12
.shift_done@13:
   LDA   __zpabi_f0__p2
   BEQ   .lnot_true@14
   LDA   #$00
   BEQ   .lnot_end@15
.lnot_true@14:
   LDA   #$01
.lnot_end@15:
   STA   __local_f0__0
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@16
   LDA   __local_f0__0
   CMP   g0
   BNE   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   PHA
   LDA   #$01
   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
   PLA
   AND   #$07
   TAX
   LDA   __zpabi_f0__p2
   CPX   #$00
   BEQ   .shift_done@20
.shift_loop@19:
   ASL
   DEX
   BNE   .shift_loop@19
.shift_done@20:
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   CLC
   JSR   f1
   LDA   __zpabi_f0__p1_0
   EOR   __zpabi_f0__p1_0
   STA   __local_f0__8
   LDA   __zpabi_f0__p1_1
   EOR   __zpabi_f0__p1_1
   STA   __local_f0__7
   LDA   __zpabi_f0__p2
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f0__p2
   STA   HARGS
   LDA   __zpabi_f0__p1_0
   STA   HARGS+4
   LDA   __zpabi_f0__p1_1
   STA   HARGS+5
   LDA   __zpabi_f0__p1_2
   STA   HARGS+6
   LDA   __zpabi_f0__p1_3
   STA   HARGS+7
   JSR   mul32
   LDA   __zpabi_f0__p2
   AND   #$07
   TAX
   BEQ   .shift_done@24
.shift_loop@23:
   ASL   __zpabi_f0__p1_0
   DEX
   BNE   .shift_loop@23
.shift_done@24:
   LDA   __local_f0__9
   SEC
   SBC   __local_f0__p0_0
   STA   __local_f0__1
   LDA   #$00
   SBC   __local_f0__p0_1
   STA   __local_f0__0
   LDA   #$15
   CMP   __local_f0__1
   LDA   #$00
   SBC   __local_f0__0
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   ASL
   LDA   HARGS+8
   STA   __zpabi_f2__p1_0
   LDA   HARGS+9
   STA   __zpabi_f2__p1_1
   LDA   HARGS+10
   STA   __zpabi_f2__p1_2
   LDA   HARGS+11
   STA   __zpabi_f2__p1_3
   LDA   __zpabi_f0__p1_0
   STA   __zpabi_f2__py
   LDX   __local_f0__7
   LDA   __local_f0__8
   JSR   f2
   LDA   __local_f0__9
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   PLA
   TAX
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 6 local bytes, 6 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$07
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

   LDA   #<f4
   STA   gp
   LDA   #>f4
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   LDA   #$B1
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDA   #$2E
   STA   __zpabi_f0__p2
   LDX   #$00
   LDA   #$70
   JSR   f0
   LDA   HARGS+8
   STA   $8A
   LDA   HARGS+9
   STA   $89
   LDA   HARGS+10
   STA   $88
   LDA   HARGS+11
   STA   $87
   LDA   g0
   STA   $86
   LDA   g0+1
   STA   $85
   LDA   $8A
   EOR   $86
   STA   $C5
   LDA   $89
   EOR   $85
   STA   $C4
   LDA   $88
   STA   $C3
   LDA   $87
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
   LDA   #<f4
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f4
   INY
   STA   (SSP),Y
   JSR   tail_p
   EOR   $C1
   STA   $88
   TXA
   EOR   $C0
   STA   $87
   LDA   #$00
   STA   $89
   LDA   $88
   EOR   tcount
   STA   $88
   LDA   #$00
   STA   $86
   STA   $85
   LDA   $C5
   EOR   $88
   STA   $88
   LDA   $C4
   EOR   $87
   STA   $87
   LDA   $C3
   STA   HARGS+2
   LDA   $C2
   STA   HARGS+3
   LDA   $88
   STA   HARGS
   LDA   $87
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $85
   LDA   HARGS+6
   STA   $86
   LDA   $88
   EOR   $85
   STA   $85
   LDA   $87
   EOR   $86
   TAX
   LDA   $85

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
   ADC   #$08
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
   STA   g0+1
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$8D
   STA   g0
   RTS
