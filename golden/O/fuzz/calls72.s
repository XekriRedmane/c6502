SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g2	EQU	$28
g1	EQU	$2A
__local_f2__0	EQU	$80
__local_main__0	EQU	$80
__local_f2__1	EQU	$81
__local_main__1	EQU	$81
__local_f2__2	EQU	$82
__local_main__2	EQU	$82
__local_f2__3	EQU	$83
__local_main__3	EQU	$83
__local_f2__4	EQU	$84
__local_main__4	EQU	$84
__local_f2__5	EQU	$85
__local_main__5	EQU	$85
__local_f2__6	EQU	$86
__local_main__6	EQU	$86
__local_f2__7	EQU	$87
__local_main__7	EQU	$87
__local_f2__8	EQU	$88
__local_main__8	EQU	$88
__local_sfwd__k	EQU	$8B
__local_ssum__t_1	EQU	$8C
__local_ssum__t_0	EQU	$8D
__local_ssum__0	EQU	$8E
__local_ssum__1	EQU	$8F
__local_ssum__2	EQU	$90
__local_ssum__s_0	EQU	$91
__local_ssum__s_1	EQU	$92

; @zp-link-meta-begin
; def f1 params= locals= indirect=true in_cycle=false carry=true
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call main -> sfwd
; call main -> ssum
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item ssum@str0 section=.text local=true zero=false merge=true
; item sfwd@str0 section=.text local=true zero=false merge=true
; item f1 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=2 at=auto def=true init=$58,$00 weight=16
; zp g2 size=2 at=auto def=true init=$B3,$00 weight=13
; zp g1 size=4 at=auto def=true init=$4E,$00,$00,$00 weight=15
; runtime hargs_size=32 hargs_need=20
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
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

f2:
   SUBROUTINE

   ; prologue: 18 arg bytes, 0 local bytes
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

   LDA   #$64
   ORA   g2
   STA   __local_f2__8
   LDA   g2+1
   STA   __local_f2__7
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__6
   STA   __local_f2__5
   LDA   g2
   STA   __local_f2__3
   LDA   g2+1
   STA   __local_f2__2
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f2__1
   STA   __local_f2__0
   LDA   __local_f2__3
   SEC
   LDY   #$03
   SBC   (FP),Y
   LDA   __local_f2__2
   INY
   SBC   (FP),Y
   LDA   __local_f2__1
   INY
   SBC   (FP),Y
   LDA   __local_f2__0
   INY
   SBC   (FP),Y
   LDA   #$00
   ROL
   STA   __local_f2__0
   JSR   ssum@str0
   STA   __local_f2__4
   LDA   #$64
   JSR   sfwd@str0
   STA   __local_f2__3
   LDY   #$07
   LDA   (FP),Y
   AND   #$07
   TAX
   LDA   g0
   STA   __local_f2__2
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   __local_f2__8
   INY
   LDA   (FP),Y
   SBC   __local_f2__7
   INY
   LDA   (FP),Y
   SBC   __local_f2__6
   INY
   LDA   (FP),Y
   SBC   __local_f2__5
   LDA   #$00
   ROL
   STA   __local_f2__0
   CLC
   LDY   #$14
   ADC   (FP),Y
   STA   __local_f2__1
   LDA   __local_f2__4
   EOR   __local_f2__3
   CLC
   ADC   __local_f2__1
   CLC
   ADC   #$03
   STA   __local_f2__1
   CPX   #$00
   BEQ   .shift_done@7
.shift_loop@6:
   ASL   __local_f2__1
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDA   __local_f2__2
   EOR   g1
   ORA   __local_f2__1

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$14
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

ssum@str0:
   SUBROUTINE

   JSR   ssum
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   RTS

sfwd@str0:
   SUBROUTINE

   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   RTS

f1:
   SUBROUTINE

   ; prologue: 10 arg bytes, 19 local bytes, 19 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$15
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$14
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

   LDA   g1
   STA   $82
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   $81
   LDA   g2+1
   BNE   .thread@0
   LDA   g2
   LDY   #$1F
   CMP   (FP),Y
   BEQ   .cmp_true@10
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   $80
   LDA   $82
   EOR   $80
   STA   $D2
   LDA   $81
   STA   $D1
   LDY   #$16
   LDA   (FP),Y
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   $D0
   LDY   #$16
   LDA   (FP),Y
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   $86
   STA   $85
   STA   $84
   STA   $83
   STA   $82
   STA   $81
   STA   $80
   LDY   #$17
   LDA   (FP),Y
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   SBC   $86
   INY
   LDA   (FP),Y
   SBC   $85
   INY
   LDA   (FP),Y
   SBC   $84
   INY
   LDA   (FP),Y
   SBC   $83
   INY
   LDA   (FP),Y
   SBC   $82
   INY
   LDA   (FP),Y
   SBC   $81
   INY
   LDA   (FP),Y
   SBC   $80
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   STA   $81
   LDY   #$1E
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@18
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   AND   $81
   STA   $CF
   LDA   #$00
   STA   $CE
   BPL   .sx_done@22
   LDA   #$FF
.sx_done@22:
   STA   $CD
   STA   $CC
   LDA   g0
   CLC
   ADC   g2
   STA   $81
   LDA   g0+1
   ADC   g2+1
   STA   $80
   LDA   $81
   SEC
   SBC   #$03
   LDA   $80
   SBC   #$00
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   STA   $C8
   LDA   #$00
   BPL   .sx_done@25
   LDA   #$FF
.sx_done@25:
   STA   $C7
   STA   $C6
   STA   $C5
   STA   $C4
   STA   $C3
   STA   $C2
   LDA   $C8
   JSR   ssum@str0
   STA   $C1
   STX   $C0
   LDY   #$1F
   LDA   (FP),Y
   STA   HARGS
   LDA   $D2
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   $80
   JSR   sfwd@str0
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $87
   LDA   $C0
   EOR   $80
   STA   $86
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   $85
   STA   $84
   STA   $83
   STA   $82
   STA   $81
   STA   $80
   LDA   $C8
   CLC
   ADC   $87
   STA   $87
   LDA   #$00
   ADC   $86
   STA   $86
   LDA   $C7
   ADC   $85
   STA   $85
   LDA   $C6
   ADC   $84
   STA   $84
   LDA   $C5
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
   AND   #$01
   STA   $80
   LDA   $87
   STA   $C9
   LDA   $86
   STA   $C8
   LDA   $85
   STA   $C7
   LDA   $84
   STA   $C6
   LDA   $83
   STA   $C5
   LDA   $82
   STA   $C4
   LDA   $81
   STA   $C3
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   STA   $C2
   LDA   #<f2
   STA   $CA
   LDA   #>f2
   STA   $CB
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
   BVC   .jcmp_novf@28
   EOR   #$80
.jcmp_novf@28:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   $D2
   SEC
   LDY   #$16
   SBC   (FP),Y
   LDA   $D1
   SBC   $D0
   BVC   .cmp_novf@29
   EOR   #$80
.cmp_novf@29:
   ASL
   LDA   #$00
   ROL
   STA   $8B
   LDA   #$00
   BPL   .sx_done@31
   LDA   #$FF
.sx_done@31:
   STA   $8A
   STA   $89
   LDA   g2
   STA   $88
   LDA   g1
   STA   $87
   LDA   g1+1
   STA   $86
   LDA   g1+2
   STA   $85
   LDA   g1+3
   STA   $84
   LDY   #$1F
   LDA   (FP),Y
   CLC
   SBC   #$00
   LDA   #$00
   ROL
   STA   $83
   LDA   #$00
   BPL   .sx_done@33
   LDA   #$FF
.sx_done@33:
   STA   $82
   STA   $81
   LDA   g0
   STA   $80
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8B
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $8A
   INY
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
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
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
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $CA
   STA   DPTR
   LDA   $CB
   STA   DPTR+1
   JSR   icall
   CLC
   ADC   $C1
   STA   $87
   LDA   #$00
   ADC   $C0
   STA   $86
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   $85
   STA   $84
   STA   $83
   STA   $82
   STA   $81
   STA   $80
   LDA   $C9
   CLC
   ADC   $87
   STA   $87
   LDA   $C8
   ADC   $86
   STA   $86
   LDA   $C7
   ADC   $85
   STA   $85
   LDA   $C6
   ADC   $84
   STA   $84
   LDA   $C5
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
   AND   #$01
   STA   $80
   LDA   $87
   STA   $C9
   LDA   $86
   STA   $C8
   LDA   $85
   STA   $C7
   LDA   $84
   STA   $C6
   LDA   $83
   STA   $C5
   LDA   $82
   STA   $C4
   LDA   $81
   STA   $C3
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   STA   $C2
   INC   $C1
   BEQ   .lb_skip@0
   JMP   .loop@1_start
.lb_skip@0:
   INC   $C0
   JMP   .loop@1_start
.loop@1_break:
   LDA   $CF
   ORA   $CE
   ORA   $CD
   ORA   $CC
   BNE   .or_true@0
   LDY   #$17
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@0
   LDA   #$00
   STA   $83
   BEQ   .or_end@1
.or_true@0:
   LDA   #$01
   STA   $83
   LDA   #$00
.or_end@1:
   ORA   #$00
   BPL   .sx_done@39
   LDA   #$FF
.sx_done@39:
   STA   $81
   STA   $80
   LDA   $CF
   SEC
   SBC   $83
   LDA   $CE
   SBC   #$00
   LDA   $CD
   SBC   $81
   LDA   $CC
   SBC   $80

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
   CLC
   LDA   FP
   ADC   #$1F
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

   JSR   main@run0
   BEQ   .lnot_true@40
   LDA   #$00
   BEQ   .lnot_end@41
.lnot_true@40:
   LDA   #$01
.lnot_end@41:
   STA   __local_main__8
   LDA   g0+1
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   HARGS+6
   STA   HARGS+7
   LDA   g1
   STA   HARGS
   LDA   g1+1
   STA   HARGS+1
   LDA   g1+2
   STA   HARGS+2
   LDA   g1+3
   STA   HARGS+3
   LDA   g0
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   JSR   mul32
   LDA   g0+1
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   __local_main__1
   LDA   g0
   ORA   #$02
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   LDA   __local_main__1
   STA   HARGS+6
   STA   HARGS+7
   LDA   HARGS+8
   STA   HARGS
   LDA   HARGS+9
   STA   HARGS+1
   LDA   HARGS+10
   STA   HARGS+2
   LDA   HARGS+11
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+8
   AND   #$07
   TAX
   LDA   #$02
   STA   __local_main__0
   CPX   #$00
   BEQ   .shift_done@47
.shift_loop@46:
   LSR   __local_main__0
   DEX
   BNE   .shift_loop@46
.shift_done@47:
   LDA   __local_main__0
   JSR   ssum@str0
   LDA   g0
   SEC
   SBC   __local_main__8
   LDA   g0+1
   SBC   #$00
   BVC   .cmp_novf@48
   EOR   #$80
.cmp_novf@48:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   JSR   sfwd
   DC.B  $41, $00
   LDA   g1
   ASL
   STA   __local_main__4
   LDA   g1+1
   ROL
   STA   __local_main__5
   LDA   g1+2
   ROL
   STA   __local_main__6
   LDA   g1+3
   ROL
   ASL   __local_main__4
   ROL   __local_main__5
   ROL   __local_main__6
   ROL
   STA   __local_main__7
   JSR   main@run0
   BEQ   .i0_and_false@2
   LDA   #$01
   STA   __local_main__3
   LDA   #$00
   BEQ   .i0_and_end@3
.i0_and_false@2:
   LDA   #$00
   STA   __local_main__3
.i0_and_end@3:
   ORA   #$00
   BPL   .sx_done@50
   LDA   #$FF
.sx_done@50:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__3
   SEC
   SBC   __local_main__4
   LDA   #$00
   SBC   __local_main__5
   LDA   __local_main__1
   SBC   __local_main__6
   LDA   __local_main__0
   SBC   __local_main__7
   LDA   #$00
   ROL
   STA   __local_main__8
   LDA   g0+1
   BMI   .sx_neg@51
   LDA   #$00
   BEQ   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   STA   __local_main__5
   STA   __local_main__4
   LDA   g0
   EOR   g1
   STA   __local_main__7
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__6
   LDA   __local_main__5
   EOR   g1+2
   STA   __local_main__5
   LDA   __local_main__4
   EOR   g1+3
   STA   __local_main__4
   LDA   g2+1
   BMI   .sx_neg@53
   LDA   #$00
   BEQ   .sx_done@54
.sx_neg@53:
   LDA   #$FF
.sx_done@54:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__7
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__6
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   __local_main__1
   LDA   __local_main__4
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__8
   EOR   __local_main__3
   STA   __local_main__3
   LDA   #$00
   EOR   __local_main__2
   STA   __local_main__2
   LDA   #$00
   EOR   __local_main__1
   STA   HARGS+2
   LDA   #$00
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

main@run0:
   SUBROUTINE

   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g1+1
   STA   g1+2
   STA   g1+3
   STA   g2+1
   LDA   #$58
   STA   g0
   LDA   #$4E
   STA   g1
   LDA   #$B3
   STA   g2
   RTS
