SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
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
__local_f1__r	EQU	$85
__local_f4__5	EQU	$85
__zpabi_f2__p1_0	EQU	$85
__zpabi_f2__p1_1	EQU	$86
__zpabi_f2__p1_2	EQU	$87
__zpabi_f2__p1_3	EQU	$88
__zpabi_f2__py	EQU	$89
__local_main__0	EQU	$8A
__local_main__2	EQU	$8C
__local_main__3	EQU	$8D
__local_f0__p0_1	EQU	$92
__local_f0__p0_0	EQU	$93
__local_f0__3	EQU	$97
__local_f0__4	EQU	$98
__local_f0__5	EQU	$99
__local_f2__p0_1	EQU	$9A
__local_f2__p0_0	EQU	$9B
__local_f2__0	EQU	$9C
__local_sfwd__k	EQU	$9F
__local_ssum__t_1	EQU	$A0
__local_ssum__t_0	EQU	$A1
__local_ssum__0	EQU	$A2
__local_ssum__1	EQU	$A3
__local_ssum__2	EQU	$A4
__local_ssum__s_0	EQU	$A5
__local_ssum__s_1	EQU	$A6

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2 locals=__local_f0__p0_1,__local_f0__p0_0,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5 indirect=false in_cycle=false param_regs=A,X,,,,,
; def f1 params= locals=__local_f1__r,__local_f1__0,__local_f1__1,__local_f1__2 indirect=false in_cycle=false
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2,__zpabi_f2__p1_3,__zpabi_f2__py locals=__local_f2__p0_1,__local_f2__p0_0,__local_f2__0,__local_f2__1,__local_f2__2 indirect=false in_cycle=false param_regs=A,X,,,,,
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f1
; call f0 -> f2
; call f0 -> sfwd
; call f0 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call f4 -> sfwd
; call f4 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=2 at=auto def=true init=$8D,$00 weight=17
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
   BCC   .carry_inc@1
   INC   g0+1
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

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
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f4__5
   LDA   g0
   AND   #$07
   TAX
   LDY   #$03
   LDA   (FP),Y
   STA   __local_f4__0
   LDA   __local_f4__5
   STA   __local_f4__1
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   LDA   __local_f4__1
   ASL
   ROR   __local_f4__1
   ROR   __local_f4__0
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDY   #$03
   LDA   (FP),Y
   EOR   __local_f4__0
   STA   __local_f4__3
   LDA   __local_f4__5
   EOR   __local_f4__1
   STA   __local_f4__2
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f4__1
   STA   __local_f4__0
   LDA   g0
   ORA   g0+1
   BEQ   .and_false@0
   LDA   __local_f4__3
   ORA   __local_f4__2
   ORA   __local_f4__1
   ORA   __local_f4__0
   BNE   .and_end@1
.and_false@0:
.and_end@1:
   LDY   #$03
   LDA   (FP),Y
   BNE   .or_true@2
   LDA   g0
   ORA   g0+1
   BEQ   .or_end@3
.or_true@2:
.or_end@3:
   LDY   #$03
   LDA   (FP),Y
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_f4__4
   LDY   #$03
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
   SBC   __local_f4__5
   LDA   #$00
   ROL
   JSR   sfwd
   DC.B  $00
   STA   __local_f4__0
   STX   __local_f4__1
   LDA   __local_f4__3
   EOR   __local_f4__0
   STA   __local_f4__0
   LDA   __local_f4__2
   EOR   __local_f4__1
   STA   __local_f4__1
   LDY   #$03
   LDA   (FP),Y
   CLC
   ADC   __local_f4__0
   STA   __local_f4__0
   LDA   __local_f4__4
   ADC   __local_f4__1
   TAX
   LDA   __local_f4__0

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
   STA   $C3
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $C2
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $C1
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $C0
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
   LDA   $C3
   STA   HARGS
   LDA   $C2
   STA   HARGS+1
   LDA   $C1
   STA   HARGS+2
   LDA   $C0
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
   BNE   .cmp_true@8
   LDY   #$0C
   LDA   (FP),Y
   CMP   g0
   BNE   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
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
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@11
   EOR   #$80
.jcmp_novf@11:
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

   CPX   #$7F
   BNE   .cmp_true@12
   CMP   #$FF
   BEQ   .cmp_end@13
.cmp_true@12:
.cmp_end@13:
   LDA   #$00
   BPL   .sx_done@16
   LDA   #$FF
.sx_done@16:
   STA   __local_f2__p0_0
   STA   __local_f2__p0_1
   SEC
   LDA   #$00
   SBC   #$80
   LDA   __local_f2__p0_0
   SBC   #$00
   LDA   __local_f2__p0_1
   SBC   #$00
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f2__0
   ASL
   LDA   #$00
   ROL
   EOR   #$FF
   STA   __local_f2__p0_0
   LDA   #$02
   JSR   ssum
   DC.B  $C1, $FF, $00
   LDA   #$03
   SEC
   SBC   __local_f2__0
   LDA   #$00
   ROL
   CLC
   ADC   __zpabi_f2__py
   STA   __local_f2__p0_1
   LDA   #$01
   CLC
   ADC   __local_f2__p0_1
   JSR   sfwd
   DC.B  $41, $00
   LDA   __local_f2__p0_0
   BNE   .or_true@6
   LDA   g0
   ORA   g0+1
   BNE   .or_true@6
   LDA   #$00
   RTS
.or_true@6:
   LDA   #$01
   RTS

f1:
   SUBROUTINE

   LDA   g0+1
   CMP   g0+1
   BNE   .thread@0
   LDA   g0
   CMP   g0
   BEQ   .cmp_true@18
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   STA   __local_f1__r
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   TAX
   LDA   __local_f1__r
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   SEC
   LDA   #$00
   SBC   __local_f0__p0_0
   STA   __local_f0__5
   LDA   __zpabi_f0__p2
   BEQ   .lnot_true@23
   LDA   #$00
   BEQ   .lnot_end@24
.lnot_true@23:
   LDA   #$01
.lnot_end@24:
   STA   __local_f0__p0_1
   LDA   #$00
   CMP   g0+1
   BNE   .cmp_true@25
   LDA   __local_f0__p0_1
   CMP   g0
   BNE   .cmp_true@25
   LDA   #$00
   BEQ   .cmp_end@26
.cmp_true@25:
   LDA   #$01
.cmp_end@26:
   STA   __local_f0__p0_1
   LDA   #$01
   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   __local_f0__p0_1
   AND   #$07
   TAX
   LDA   __zpabi_f0__p2
   CPX   #$00
   BEQ   .shift_done@29
.shift_loop@28:
   ASL
   DEX
   BNE   .shift_loop@28
.shift_done@29:
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   JSR   f1
   LDA   __zpabi_f0__p1_0
   EOR   __zpabi_f0__p1_0
   STA   __local_f0__4
   LDA   __zpabi_f0__p1_1
   EOR   __zpabi_f0__p1_1
   STA   __local_f0__3
   LDA   __zpabi_f0__p2
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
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
   LDA   __zpabi_f0__p1_0
   STA   __local_f0__p0_1
   CPX   #$00
   BEQ   .shift_done@33
.shift_loop@32:
   ASL   __local_f0__p0_1
   DEX
   BNE   .shift_loop@32
.shift_done@33:
   LDA   HARGS+8
   STA   __zpabi_f2__p1_0
   LDA   HARGS+9
   STA   __zpabi_f2__p1_1
   LDA   HARGS+10
   STA   __zpabi_f2__p1_2
   LDA   HARGS+11
   STA   __zpabi_f2__p1_3
   LDA   __local_f0__p0_1
   STA   __zpabi_f2__py
   LDX   __local_f0__3
   LDA   __local_f0__4
   JSR   f2
   LDA   __local_f0__5
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

main:
   SUBROUTINE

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
   EOR   g0
   STA   __local_main__3
   LDA   HARGS+9
   EOR   g0+1
   STA   __local_main__2
   LDA   HARGS+10
   STA   HARGS+2
   LDA   HARGS+11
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   LDA   #$8D
   STA   g0
   RTS
