SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g2	EQU	$27
g0	EQU	$29
__local_sfwd__k	EQU	$80
__zpabi_f4__p0	EQU	$80
__local_ssum__t_1	EQU	$81
__zpabi_f4__py	EQU	$81
__local_ssum__t_0	EQU	$82
__local_ssum__0	EQU	$83
__local_ssum__1	EQU	$84
__local_ssum__2	EQU	$85
__local_ssum__s_0	EQU	$86
__local_ssum__s_1	EQU	$87

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=false
; def f1 params= locals= indirect=true in_cycle=false carry=true
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params=__zpabi_f4__p0,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__py locals= indirect=false in_cycle=false param_regs=,A,X,
; def f5 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> rec
; call f1 -> f2
; call f1 -> rec
; call f3 -> f4
; call f3 -> rec
; call f5 -> rec
; call main -> f0
; call rec -> rec
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item rec section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$17 weight=10
; zp g2 size=2 at=auto def=true init=$25,$00 weight=15
; zp g0 size=4 at=auto def=true init=$5A,$00,$00,$00 weight=21
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   JSR   inline_str_arg
   STA   __local_ssum__s_0
   STX   __local_ssum__s_1
   LDY   #$00
   STY   __local_ssum__t_1
   BEQ   .loop@0_continue
.ssum@rot@0:
   LDA   __local_ssum__t_0
   ASL
   STA   __local_ssum__0
   LDA   __local_ssum__t_1
   ROL
   STA   __local_ssum__1
   LDA   __local_ssum__0
   CLC
   ADC   __local_ssum__t_0
   STA   __local_ssum__t_0
   LDA   __local_ssum__1
   ADC   __local_ssum__t_1
   STA   __local_ssum__t_1
   INC   __local_ssum__s_0
   BNE   .inc_done@0
   INC   __local_ssum__s_1
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDY   #$00
   LDA   (__local_ssum__s_0),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   JSR   inline_str_ret
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

sfwd:
   SUBROUTINE

   STA   __local_sfwd__k
   CLC
   ADC   g0
   STA   g0
   BCC   .carry_inc@1
   INC   g0+1
   BNE   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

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

   LDY   #$04
   LDA   (FP),Y
   BMI   .jcmp_neg@0
   DEY
   ORA   (FP),Y
   BNE   .if_end@0
.jcmp_neg@0:
   LDY   #$05
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
   LDX   #$00
   LDA   $80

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
   STA   $82
   INY
   LDA   (FP),Y
   ROL
   STA   $83
   LDA   $82
   CLC
   DEY
   ADC   (FP),Y
   STA   $81
   LDA   $83
   INY
   ADC   (FP),Y
   STA   $80
   LDA   $81
   CLC
   LDY   #$03
   ADC   (FP),Y
   STA   $81
   LDA   $80
   INY
   ADC   (FP),Y
   STA   $80
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $83
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   $82
   LDA   $80
   AND   #$03
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   STA   $80
   INC   $80
   BNE   .inc_done@1
   INX
.inc_done@1:
   LDA   $80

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

f5:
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
   CLC
   ADC   g0
   STA   $84
   LDA   g0+1
   ADC   g0+1
   STA   $83
   LDA   g0+2
   ADC   g0+2
   STA   $82
   LDA   g0+3
   ADC   g0+3
   STA   $81
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BEQ   .and_false@1
   LDA   #$01
   STA   $80
   BNE   .and_end@2
.and_false@1:
   LDA   #$00
   STA   $80
.and_end@2:
   LDA   $84
   STA   HARGS
   LDA   $83
   STA   HARGS+1
   LDA   $82
   STA   HARGS+2
   LDA   $81
   STA   HARGS+3
   LDA   $80
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   STA   $C0
   LDA   HARGS+6
   STA   $84
   LDA   HARGS+7
   STA   $83
   LDA   HARGS+8
   STA   $82
   LDA   $C0
   AND   #$07
   TAX
   LDA   g2
   STA   $80
   LDA   g2+1
   STA   $81
   CPX   #$00
   BEQ   .shift_done@2
.shift_loop@1:
   LDA   $81
   ASL
   ROR   $81
   ROR   $80
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   $80
   ORA   $81
   BEQ   .and_false@3
   LDA   $C0
   ORA   $84
   ORA   $83
   ORA   $82
   BEQ   .and_false@3
   LDA   #$01
   STA   $84
   BNE   .and_end@4
.and_false@3:
   LDA   #$00
   STA   $84
.and_end@4:
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $83
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDA   g2
   EOR   #$FF
   STA   $81
   LDA   g2+1
   EOR   #$FF
   STA   $80
   LDA   $83
   CLC
   ADC   $81
   STA   $81
   LDA   $82
   ADC   $80
   STA   $80
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   g0
   STA   $81
   STA   HARGS
   LDA   g0+1
   STA   $80
   STA   HARGS+1
   LDA   $84
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $81
   LDA   HARGS+5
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
   STA   $80
   LDA   g1
   STA   $81
   LDA   $C0
   CLC
   ADC   $80
   ORA   $81

   ; epilogue
   PHA
   LDY   #$01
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

f4:
   SUBROUTINE

   LDX   g2+1
   LDA   g2
   RTS

f3:
   SUBROUTINE

   ; prologue: 4 arg bytes, 12 local bytes, 10 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0D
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

   LDA   g1
   STA   $85
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   $84
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   $83
   STA   $82
   LDA   g0
   SEC
   SBC   $85
   LDA   g0+1
   SBC   $84
   LDA   g0+2
   SBC   $83
   LDA   g0+3
   SBC   $82
   BCC   .or_true@5
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   BNE   .or_true@5
   LDA   #$00
   STA   $C6
   STA   $C1
   BEQ   .or_end@6
.or_true@5:
   LDA   #$01
   STA   $C6
   LDA   #$00
   STA   $C1
.or_end@6:
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   LDA   #$03
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+8
   STA   $C0
   LDA   $C1
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   $83
   STA   $82
   LDA   $C6
   EOR   g0
   STA   $87
   LDA   $C1
   EOR   g0+1
   STA   $86
   LDA   $83
   EOR   g0+2
   STA   $85
   LDA   $82
   EOR   g0+3
   STA   $84
   LDA   g1
   STA   $83
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   $82
   LDA   g2
   CLC
   ADC   $83
   STA   $83
   LDA   g2+1
   ADC   $82
   STA   $82
   LDA   $83
   ORA   #$01
   STA   $83
   LDA   $82
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   HARGS+6
   STA   HARGS+7
   LDA   $87
   STA   HARGS
   LDA   $86
   STA   HARGS+1
   LDA   $85
   STA   HARGS+2
   LDA   $84
   STA   HARGS+3
   LDA   $83
   STA   HARGS+4
   LDA   $82
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+12
   STA   $C5
   LDA   HARGS+13
   STA   $C4
   LDA   HARGS+14
   STA   $C3
   LDA   HARGS+15
   STA   $C2
   LDY   #$0F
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
   LDA   #$E9
   STA   HARGS+4
   LDA   #$03
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+12
   STA   $82
   LDX   HARGS+13
   LDA   g2+1
   BNE   .thread@0
   LDA   g2
   CMP   $C0
   BEQ   .cmp_true@15
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   STA   __zpabi_f4__py
   LDY   #$0F
   LDA   (FP),Y
   STA   __zpabi_f4__p0
   LDA   $82
   JSR   f4
   STA   $83
   STX   $82
   LDA   $C6
   EOR   $83
   STA   $C9
   LDA   $C1
   EOR   $82
   STA   $C8
   LDA   g2
   CLC
   ADC   $C9
   STA   g2
   LDA   g2+1
   ADC   $C8
   STA   g2+1
   LDA   $C9
   LDY   #$0B
   STA   (FP),Y
   LDA   $C8
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $C6
   LDA   #>f5
   STA   $C7
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@1_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@18
   EOR   #$80
.jcmp_novf@18:
   BPL   .loop@1_break
   CLC
   LDA   FP
   ADC   #$0B
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   SEC
   LDA   SSP
   SBC   #$02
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
   LDA   $C6
   STA   DPTR
   LDA   $C7
   STA   DPTR+1
   JSR   icall
   STA   $83
   ORA   #$00
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   $82
   LDA   $83
   CLC
   ADC   $C1
   STA   $85
   LDA   $82
   ADC   $C0
   STA   $84
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   $83
   STA   $82
   LDA   $C5
   CLC
   ADC   $85
   STA   $C5
   LDA   $C4
   ADC   $84
   STA   $C4
   LDA   $C3
   ADC   $83
   STA   $C3
   LDA   $C2
   ADC   $82
   STA   $C2
   INC   $C1
   BEQ   .lb_skip@0
   JMP   .loop@1_start
.lb_skip@0:
   INC   $C0
   JMP   .loop@1_start
.loop@1_break:
   LDY   #$0B
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   $83
   STA   $82
   LDA   $C5
   CLC
   ADC   $85
   STA   $85
   LDA   $C4
   ADC   $84
   STA   $84
   LDA   $C3
   ADC   $83
   STA   $83
   LDA   $C2
   ADC   $82
   STA   $82
   LDA   g0
   CLC
   ADC   $85
   STA   g0
   LDA   g0+1
   ADC   $84
   STA   g0+1
   LDA   g0+2
   ADC   $83
   STA   g0+2
   LDA   g0+3
   ADC   $82
   STA   g0+3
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
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   #$07
   SEC
   SBC   $C9
   STA   $89
   LDA   #$00
   SBC   $C8
   STA   $88
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   $87
   STA   $86
   LDA   g2
   STA   $85
   LDA   g2+1
   STA   $84
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   $83
   STA   $82
   LDY   #$0F
   LDA   (FP),Y
   SEC
   SBC   $85
   STA   $85
   INY
   LDA   (FP),Y
   SBC   $84
   STA   $84
   INY
   LDA   (FP),Y
   SBC   $83
   STA   $83
   INY
   LDA   (FP),Y
   SBC   $82
   STA   $82
   LDA   $85
   SEC
   SBC   $89
   LDA   $84
   SBC   $88
   LDA   $83
   SBC   $87
   LDA   $82
   SBC   $86
   BVC   .cmp_novf@29
   EOR   #$80
.cmp_novf@29:
   ASL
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
   INY
   LDA   (FP),Y
   STA   $C7
   INY
   LDA   (FP),Y
   STA   $C8
   INY
   LDA   (FP),Y
   STA   $C9
   CLC
   LDA   FP
   ADC   #$12
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0D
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

   ; prologue: 1 arg bytes, 7 local bytes, 5 callee-saved bytes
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

   LDA   g1
   SEC
   SBC   #$64
   BVC   .cmp_novf@30
   EOR   #$80
.cmp_novf@30:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   EOR   #$01
   STA   $C2
   LDY   #$06
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   LDY   #$07
   STA   (FP),Y
   LDA   #<f5
   STA   $C3
   LDA   #>f5
   STA   $C4
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@2_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@33
   EOR   #$80
.jcmp_novf@33:
   BPL   .loop@2_break
   CLC
   LDA   FP
   ADC   #$06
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
   LDA   $C3
   STA   DPTR
   LDA   $C4
   STA   DPTR+1
   JSR   icall
   CLC
   ADC   $C1
   CLC
   ADC   $C2
   STA   $C2
   INC   $C1
   BNE   .loop@2_start
   INC   $C0
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   $C2
   STA   $81
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   $80
   LDA   g2
   CLC
   ADC   $81
   STA   g2
   LDA   g2+1
   ADC   $80
   STA   g2+1
   LDY   #$0A
   LDA   (FP),Y
   EOR   (FP),Y
   SEC
   SBC   #$17
   LDA   #$00
   SBC   #$FC
   BVC   .cmp_novf@36
   EOR   #$80
.cmp_novf@36:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $80
   LDA   #$00
   BPL   .sx_done@38
   LDA   #$FF
.sx_done@38:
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
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$08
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

   ; prologue: 6 arg bytes, 11 local bytes, 9 callee-saved bytes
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

   LDA   #$64
   SEC
   SBC   g2
   LDA   #$00
   SBC   g2+1
   BVC   .cmp_novf@39
   EOR   #$80
.cmp_novf@39:
   ASL
   LDA   #$00
   ROL
   STA   $81
   LDY   #$13
   LDA   (FP),Y
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   $80
   LDA   $81
   LDY   #$13
   AND   (FP),Y
   STA   $81
   LDA   #$00
   AND   $80
   STA   $80
   LDA   g0
   STA   $C5
   LDA   g0+1
   STA   $C4
   LDA   g0+2
   STA   $C3
   LDA   g0+3
   STA   $C2
   LDA   g0
   STA   $C8
   LDA   $81
   LDY   #$0A
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $C6
   LDA   #>f5
   STA   $C7
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@3_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@42
   EOR   #$80
.jcmp_novf@42:
   BPL   .loop@3_break
   CLC
   LDA   FP
   ADC   #$0A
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
   LDA   $C6
   STA   DPTR
   LDA   $C7
   STA   DPTR+1
   JSR   icall
   STA   $81
   ORA   #$00
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   $80
   LDA   $81
   CLC
   ADC   $C1
   STA   $83
   LDA   $80
   ADC   $C0
   STA   $82
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   $81
   STA   $80
   LDA   $C5
   CLC
   ADC   $83
   STA   $C5
   LDA   $C4
   ADC   $82
   STA   $C4
   LDA   $C3
   ADC   $81
   STA   $C3
   LDA   $C2
   ADC   $80
   STA   $C2
   INC   $C1
   BEQ   .lb_skip@1
   JMP   .loop@3_start
.lb_skip@1:
   INC   $C0
   JMP   .loop@3_start
.loop@3_break:
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C8
   LDY   #$01
   STA   (SSP),Y
   JSR   f2
   LDA   g1
   STA   $81
   BMI   .sx_neg@47
   LDA   #$00
   BEQ   .sx_done@48
.sx_neg@47:
   LDA   #$FF
.sx_done@48:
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
   LDY   #$13
   LDA   (FP),Y
   BEQ   .cmp_end@49
   LDA   #$01
.cmp_end@49:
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
   ADC   #$13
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
   PLP
   RTS

f0:
   SUBROUTINE

   ; prologue: 13 arg bytes, 6 local bytes, 6 callee-saved bytes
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

   LDY   #$0B
   LDA   (FP),Y
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   $C5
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
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   g1
   STA   $C4
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   STA   $C3
   STA   $C2
   STA   $C1
   LDA   g0
   LDY   #$0C
   EOR   (FP),Y
   STA   $80
   LDA   #$FF
   EOR   $80
   STA   $C0
   DEY
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+2
   LDA   $C5
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+6
   STA   $82
   LDA   HARGS+7
   STA   $81
   LDY   #$14
   LDA   (FP),Y
   BMI   .sx_neg@54
   LDA   #$00
   BEQ   .sx_done@55
.sx_neg@54:
   LDA   #$FF
.sx_done@55:
   STA   $80
   LDA   $81
   CMP   $80
   BNE   .thread@1
   LDA   $82
   LDY   #$14
   CMP   (FP),Y
   BEQ   .cmp_true@56
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@57
.cmp_true@56:
   LDA   #$01
.cmp_end@57:
   STA   $81
   LDA   #$00
   STA   $80
   LDY   #$09
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $C4
   LDY   #$00
   STA   (DPTR),Y
   LDA   $C3
   INY
   STA   (DPTR),Y
   LDA   $C2
   INY
   STA   (DPTR),Y
   LDA   $C1
   INY
   STA   (DPTR),Y
   LDA   $C0
   INY
   STA   (DPTR),Y
   LDA   $81
   INY
   STA   (DPTR),Y
   LDA   $80
   INY
   STA   (DPTR),Y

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
   CLC
   LDA   FP
   ADC   #$15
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

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 9 local bytes, 2 callee-saved bytes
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

   CLC
   LDA   FP
   ADC   #$03
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   DEY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   #$02
   INY
   STA   (SSP),Y
   LDA   #$1D
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$DA
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$0D
   INY
   STA   (SSP),Y
   LDA   #$9A
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$03
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   INY
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $84
   BCC   .carry_inc@2
   INC   $87
   BNE   .carry_inc@2
   INC   $86
   BNE   .carry_inc@2
   INC   $85
.carry_inc@2:
   LDY   #$08
   LDA   (FP),Y
   STA   $83
   INY
   LDA   (FP),Y
   STA   $82
   BMI   .sx_neg@59
   LDA   #$00
   BEQ   .sx_done@60
.sx_neg@59:
   LDA   #$FF
.sx_done@60:
   STA   $81
   STA   $80
   LDA   $84
   CLC
   ADC   $83
   STA   $8B
   LDA   $87
   ADC   $82
   STA   $8A
   LDA   $86
   ADC   $81
   STA   $89
   LDA   $85
   ADC   $80
   STA   $88
   LDA   g0
   STA   $87
   LDA   g0+1
   STA   $86
   LDA   g0+2
   STA   $85
   LDA   g0+3
   STA   $84
   LDA   g1
   STA   $83
   BMI   .sx_neg@61
   LDA   #$00
   BEQ   .sx_done@62
.sx_neg@61:
   LDA   #$FF
.sx_done@62:
   STA   $82
   STA   $81
   STA   $80
   LDA   $87
   EOR   $83
   STA   $87
   LDA   $86
   EOR   $82
   STA   $86
   LDA   $85
   EOR   $81
   STA   $85
   LDA   $84
   EOR   $80
   STA   $84
   LDA   g2
   STA   $83
   LDA   g2+1
   STA   $82
   BMI   .sx_neg@63
   LDA   #$00
   BEQ   .sx_done@64
.sx_neg@63:
   LDA   #$FF
.sx_done@64:
   STA   $81
   STA   $80
   LDA   $87
   EOR   $83
   STA   $83
   LDA   $86
   EOR   $82
   STA   $82
   LDA   $85
   EOR   $81
   STA   $81
   LDA   $84
   EOR   $80
   STA   $80
   LDA   $8B
   EOR   $83
   STA   $C1
   LDA   $8A
   EOR   $82
   STA   $C0
   LDA   $89
   EOR   $81
   STA   HARGS+2
   LDA   $88
   EOR   $80
   STA   HARGS+3
   LDA   $C1
   STA   HARGS
   LDA   $C0
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $80
   LDA   HARGS+6
   STA   $81
   LDA   $C1
   EOR   $80
   STA   $80
   LDA   $C0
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
   CLC
   LDA   FP
   ADC   #$0B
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
   PLA
   TAX
   PLA
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   STA   g2+1
   LDA   #$5A
   STA   g0
   LDA   #$17
   STA   g1
   LDA   #$25
   STA   g2
   RTS
