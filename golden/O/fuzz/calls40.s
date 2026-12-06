SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g2	EQU	$27
g1	EQU	$29
__local_f5__1	EQU	$81
__local_sfwd__k	EQU	$82
__local_ssum__t_1	EQU	$83
__local_ssum__t_0	EQU	$84
__local_ssum__0	EQU	$85
__local_ssum__1	EQU	$86
__local_ssum__2	EQU	$87
__local_ssum__s_0	EQU	$88
__local_ssum__s_1	EQU	$89

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=false carry=true
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def f4 params= locals= indirect=true in_cycle=false
; def f5 params= locals=__local_f5__0,__local_f5__1 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f1
; call f0 -> f4
; call f1 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call f5 -> sfwd
; call f5 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$3E weight=18
; zp g2 size=2 at=auto def=true init=$20,$00 weight=28
; zp g1 size=4 at=auto def=true init=$AA,$00,$00,$00 weight=28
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
   JMP   .loop@0_continue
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
   LDA   __local_sfwd__k
   JMP   ssum

f5:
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

   LDA   g1+3
   BNE   .thread@0
   LDA   g1+2
   BNE   .thread@0
   LDA   g1+1
   BNE   .thread@0
   LDA   g1
   CMP   #$64
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   STA   __local_f5__1
   LDY   #$07
   LDA   (FP),Y
   SEC
   SBC   __local_f5__1
   INY
   LDA   (FP),Y
   SBC   #$00
   LDA   #$00
   ROL
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   LDY   #$03
   LDA   (FP),Y
   EOR   __local_f5__1
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   g2

   ; epilogue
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
   RTS

f4:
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

   LDA   #$E8
   ORA   g2
   STA   $81
   LDA   g0
   ORA   #$E8
   AND   $81
   STA   $81
   LDA   g2
   STA   $80
   LDY   #$05
   LDA   (FP),Y
   CLC
   ADC   $80
   CLC
   ADC   $81
   STA   $C0
   LDA   #<f5
   STA   $85
   LDA   #>f5
   STA   $86
   DEY
   LDA   (FP),Y
   SEC
   SBC   g1
   LDA   #$00
   SBC   g1+1
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $84
   LDA   #$00
   BPL   .sx_done@5
   LDA   #$FF
.sx_done@5:
   STA   $83
   STA   $82
   LDA   g0
   STA   $81
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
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
   LDA   $81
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
   CLC
   ADC   g2
   STA   g2
   BCC   .carry_inc@1
   INC   g2+1
.carry_inc@1:
   AND   #$07
   TAX
   LDA   #$FF
   STA   $82
   LDA   #$7F
   STA   $83
   CPX   #$00
   BEQ   .shift_done@9
.shift_loop@8:
   ASL   $82
   ROL   $83
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   g0
   STA   $81
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   $80
   LDY   #$04
   LDA   (FP),Y
   SEC
   SBC   $81
   LDA   #$00
   SBC   $80
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   AND   #$07
   TAX
   BEQ   .shift_done@14
.shift_loop@13:
   LDA   $83
   ASL
   ROR   $83
   ROR   $82
   DEX
   BNE   .shift_loop@13
.shift_done@14:
   LDA   g2
   CLC
   SBC   #$07
   LDA   g2+1
   SBC   #$00
   LDA   #$00
   ROL
   TAX
   LDA   $82

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f2:
   SUBROUTINE

   ; prologue: 2 arg bytes, 10 local bytes, 10 callee-saved bytes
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
   STA   $C1
   LDA   g1+1
   STA   $C0
   LDA   g0
   STA   $80
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   HARGS+1
   LDA   g2
   ORA   #$01
   STA   HARGS+2
   LDA   g2+1
   STA   HARGS+3
   LDA   $80
   STA   HARGS
   JSR   udivmod16
   LDA   HARGS+4
   STA   $81
   LDA   HARGS+5
   STA   $80
   LDA   $81
   CLC
   SBC   #$FF
   LDA   $80
   SBC   #$00
   LDA   #$00
   ROL
   STA   $C9
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   $81
   CLC
   ADC   $C1
   STA   $81
   LDA   $80
   ADC   $C0
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   g1
   STA   $80
   JSR   ssum
   DC.B  $C1, $FF, $00
   LDA   $C1
   AND   #$07
   TAX
   BEQ   .shift_done@18
.shift_loop@17:
   ASL   $C1
   DEX
   BNE   .shift_loop@17
.shift_done@18:
   LDA   $C1
   JSR   sfwd
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   #<f5
   STA   $C7
   LDA   #>f5
   STA   $C8
   LDA   $C9
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   $C6
   STA   $C5
   STA   $C4
   LDA   $C9
   STA   $C3
   LDA   #$00
   STA   $C2
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@1_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@21
   EOR   #$80
.jcmp_novf@21:
   BPL   .loop@1_break
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C9
   LDY   #$01
   STA   (SSP),Y
   LDA   $C6
   INY
   STA   (SSP),Y
   LDA   $C5
   INY
   STA   (SSP),Y
   LDA   $C4
   INY
   STA   (SSP),Y
   LDA   g2
   INY
   STA   (SSP),Y
   LDA   g2+1
   INY
   STA   (SSP),Y
   LDA   $C7
   STA   DPTR
   LDA   $C8
   STA   DPTR+1
   JSR   icall
   STA   $81
   ORA   #$00
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $80
   LDA   $81
   CLC
   ADC   $C1
   STA   $81
   LDA   $80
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
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $81
   LDA   g1
   AND   #$07
   TAX
   BEQ   .shift_done@25
.shift_loop@24:
   LDA   $81
   ASL
   ROR   $81
   ROR   $80
   DEX
   BNE   .shift_loop@24
.shift_done@25:
   LDA   $81
   ORA   $80
   BEQ   .cmp_end@26
   LDA   #$01
.cmp_end@26:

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
   ADC   #$0E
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

f1:
   SUBROUTINE

   ; prologue: 0 arg bytes, 7 local bytes, 5 callee-saved bytes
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

   LDA   g0
   STA   $82
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   $81
   LDA   g0
   STA   $80
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   HARGS+3
   LDA   $82
   STA   HARGS
   STA   HARGS+2
   LDA   $81
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   STA   $82
   LDA   HARGS+5
   STA   $81
   LDA   g2
   ORA   g2+1
   BEQ   .lnot_true@31
   LDA   #$00
   BEQ   .lnot_end@32
.lnot_true@31:
   LDA   #$01
.lnot_end@32:
   STA   $80
   LDA   $81
   BNE   .cmp_true@33
   LDA   $82
   CMP   $80
   BNE   .cmp_true@33
   LDA   #$00
   BEQ   .cmp_end@34
.cmp_true@33:
   LDA   #$01
.cmp_end@34:
   STA   $C4
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   g2
   STA   HARGS+2
   LDA   g2+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $83
   LDA   HARGS+5
   STA   $82
   LDA   #$FF
   STA   $81
   LDA   g2+1
   STA   $80
   LDA   #$FF
   CLC
   SBC   $83
   LDA   $80
   SBC   $82
   LDA   #$00
   ROL
   STA   $C3
   LDA   #$00
   BPL   .sx_done@37
   LDA   #$FF
.sx_done@37:
   STA   $C1
   STA   $C0
   LDA   g2
   ORA   #$01
   STA   HARGS+2
   LDA   g2+1
   STA   HARGS+3
   LDA   #$01
   STA   HARGS
   LDA   #$FF
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   STA   $80
   LDA   HARGS+7
   STA   $83
   LDA   $C4
   ORA   $80
   STA   $82
   EOR   #$FF
   STA   $C2
   LDA   g2
   STA   $81
   LDA   g2+1
   STA   $80
   LDA   $C3
   SEC
   SBC   $81
   LDA   #$00
   SBC   $80
   LDA   $C1
   SBC   #$00
   LDA   $C0
   SBC   #$00
   BVC   .cmp_novf@38
   EOR   #$80
.cmp_novf@38:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $80
   JSR   ssum
   DC.B  $00
   STA   $C1
   STX   $C0
   LDA   $C2
   JSR   sfwd
   DC.B  $41, $00
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $C1
   LDA   $C0
   EOR   $80
   STA   $C0
   LDA   #<f5
   STA   $82
   LDA   #>f5
   STA   $83
   LDA   g2
   AND   #$E8
   STA   $81
   LDA   g2+1
   AND   #$03
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$E8
   INY
   STA   (SSP),Y
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   STA   $83
   LDA   $C3
   CLC
   ADC   $C1
   STA   $81
   LDA   #$00
   ADC   $C0
   STA   $82
   LDA   $83
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   $80
   LDA   $81
   EOR   $83
   STA   $81
   LDA   $82
   EOR   $80
   STA   $80
   LDA   g2
   CLC
   ADC   $81
   STA   g2
   LDA   g2+1
   ADC   $80
   STA   g2+1
   LDA   $C4
   LDY   #$06
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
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
   JSR   f2
   LDA   g1
   AND   #$07
   TAX
   LDA   #$00
   STA   $80
   STA   $81
   CPX   #$00
   BEQ   .shift_done@42
.shift_loop@41:
   ASL   $80
   ROL   $81
   DEX
   BNE   .shift_loop@41
.shift_done@42:
   LDX   $81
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
   CLC
   LDA   FP
   ADC   #$09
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
   PLA
   TAX
   PLA
   RTS

f0:
   SUBROUTINE

   ; prologue: 1 arg bytes, 6 local bytes, 6 callee-saved bytes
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

   LDA   g1
   ORA   #$01
   STA   HARGS+4
   LDA   g1+1
   STA   HARGS+5
   STA   HARGS+1
   LDA   g1+2
   STA   HARGS+6
   STA   HARGS+2
   LDA   g1
   STA   HARGS
   LDA   g1+3
   STA   HARGS+7
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $84
   LDY   #$09
   LDA   (FP),Y
   STA   $81
   LDA   $84
   AND   g2
   CLC
   ADC   $81
   STA   $83
   LDA   #$00
   ADC   #$00
   STA   $82
   LDA   #$00
   ADC   #$00
   STA   $81
   LDA   #$00
   ADC   #$00
   AND   #$03
   STA   $80
   LDA   $84
   CLC
   ADC   $83
   STA   $83
   LDA   #$00
   ADC   $82
   STA   $82
   LDA   #$00
   ADC   $81
   STA   $81
   LDA   #$00
   ADC   $80
   STA   $80
   LDA   $83
   STA   $C5
   LDA   $82
   STA   $C4
   LDA   $81
   STA   $C3
   LDA   $80
   AND   #$03
   STA   $C2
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
   BVC   .jcmp_novf@43
   EOR   #$80
.jcmp_novf@43:
   BPL   .loop@2_break
   JSR   f1
   STA   $83
   TXA
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   $85
   STA   $84
   LDA   $C0
   BMI   .sx_neg@46
   LDA   #$00
   BEQ   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   STA   $81
   STA   $80
   LDA   $83
   CLC
   ADC   $C1
   STA   $83
   TXA
   ADC   $C0
   STA   $82
   LDA   $85
   ADC   $81
   STA   $81
   LDA   $84
   ADC   $80
   STA   $80
   LDA   $C5
   CLC
   ADC   $83
   STA   $83
   LDA   $C4
   ADC   $82
   STA   $82
   LDA   $C3
   ADC   $81
   STA   $81
   LDA   $C2
   ADC   $80
   STA   $80
   LDA   $83
   STA   $C5
   LDA   $82
   STA   $C4
   LDA   $81
   STA   $C3
   LDA   $80
   AND   #$03
   STA   $C2
   INC   $C1
   BNE   .loop@2_start
   INC   $C0
   JMP   .loop@2_start
.loop@2_break:
   LDA   g1
   CLC
   ADC   $C5
   STA   g1
   LDA   g1+1
   ADC   $C4
   STA   g1+1
   LDA   g1+2
   ADC   $C3
   STA   g1+2
   LDA   g1+3
   ADC   $C2
   STA   g1+3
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
   BVC   .jcmp_novf@48
   EOR   #$80
.jcmp_novf@48:
   BMI   .lb_skip@1
   JMP   .loop@3_break
.lb_skip@1:
   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   BNE   .or_true@2
   LDA   #$00
   STA   $81
   JMP   .or_end@3
.or_true@2:
   LDA   #$01
   STA   $81
.or_end@3:
   LDA   g0
   STA   $80
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $84
   STX   $83
   TXA
   BMI   .sx_neg@49
   LDA   #$00
   BEQ   .sx_done@50
.sx_neg@49:
   LDA   #$FF
.sx_done@50:
   STA   $82
   STA   $81
   STA   $80
   LDA   $84
   CLC
   ADC   $83
   STA   $83
   LDA   #$00
   ADC   $82
   STA   $82
   LDA   #$00
   ADC   $81
   STA   $85
   LDA   #$00
   ADC   $80
   STA   $84
   LDA   $C0
   BMI   .sx_neg@51
   LDA   #$00
   BEQ   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   STA   $81
   STA   $80
   LDA   $83
   CLC
   ADC   $C1
   STA   $83
   LDA   $82
   ADC   $C0
   STA   $82
   LDA   $85
   ADC   $81
   STA   $81
   LDA   $84
   ADC   $80
   STA   $80
   LDA   $C5
   CLC
   ADC   $83
   STA   $83
   LDA   $C4
   ADC   $82
   STA   $82
   LDA   $C3
   ADC   $81
   STA   $81
   LDA   $C2
   ADC   $80
   STA   $80
   LDA   $83
   STA   $C5
   LDA   $82
   STA   $C4
   LDA   $81
   STA   $C3
   LDA   $80
   AND   #$03
   STA   $C2
   INC   $C1
   BEQ   .lb_skip@0
   JMP   .loop@3_start
.lb_skip@0:
   INC   $C0
   JMP   .loop@3_start
.loop@3_break:
   LDA   g2
   STA   $81
   LDA   g2+1
   STA   $80
   LDA   g1
   AND   $81
   STA   $87
   LDA   g1+1
   AND   $80
   STA   $86
   LDA   $81
   EOR   $C5
   STA   $83
   LDA   $80
   EOR   $C4
   STA   $82
   LDA   #$00
   EOR   $C3
   STA   $81
   LDA   #$00
   EOR   $C2
   STA   $80
   LDA   $87
   ORA   $83
   STA   $83
   LDA   $86
   ORA   $82
   STA   $82
   LDA   $80
   ORA   $81
   ORA   $82
   ORA   $83
   BEQ   .cmp_end@53
   LDA   #$01
.cmp_end@53:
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
   PLP
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 2 local bytes, 2 callee-saved bytes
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

   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$0F
   DEY
   STA   (SSP),Y
   JSR   f0
   LDA   #$00
   ROL
   STA   $86
   LDA   g0
   STA   $83
   BMI   .sx_neg@54
   LDA   #$00
   BEQ   .sx_done@55
.sx_neg@54:
   LDA   #$FF
.sx_done@55:
   STA   $82
   STA   $81
   STA   $80
   LDA   $83
   EOR   g1
   STA   $83
   LDA   $82
   EOR   g1+1
   STA   $82
   LDA   $81
   EOR   g1+2
   STA   $85
   LDA   $80
   EOR   g1+3
   STA   $84
   LDA   g2
   STA   $81
   LDA   g2+1
   STA   $80
   LDA   $83
   EOR   $81
   STA   $83
   LDA   $82
   EOR   $80
   STA   $82
   LDA   $85
   STA   $81
   LDA   $84
   STA   $80
   LDA   $86
   EOR   $83
   STA   $C1
   LDA   #$00
   EOR   $82
   STA   $C0
   LDA   #$00
   EOR   $81
   STA   HARGS+2
   LDA   #$00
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
   ADC   #$04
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   STA   g1+2
   STA   g1+3
   STA   g2+1
   LDA   #$3E
   STA   g0
   LDA   #$AA
   STA   g1
   LDA   #$20
   STA   g2
   RTS
