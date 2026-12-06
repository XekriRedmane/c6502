SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__local_f5__compound_literal_2	EQU	$80
__zpabi_f0__p0_0	EQU	$80
__local_f5__compound_literal_1	EQU	$81
__zpabi_f0__p0_1	EQU	$81
__local_f5__compound_literal_0	EQU	$82
__zpabi_f0__p0_2	EQU	$82
__local_f5__0	EQU	$83
__zpabi_f0__p0_3	EQU	$83
__local_f5__1	EQU	$84
__zpabi_f3__p0_0	EQU	$84
__local_f5__2	EQU	$85
__zpabi_f3__p0_1	EQU	$85
__local_f5__3	EQU	$86
__zpabi_f3__p0_2	EQU	$86
__local_f5__4	EQU	$87
__zpabi_f3__p0_3	EQU	$87
__local_f5__5	EQU	$88
__local_main__0	EQU	$88
__local_main__1	EQU	$89
__local_sfwd__k	EQU	$89
__local_main__2	EQU	$8A
__local_ssum__t_1	EQU	$8A
__local_main__3	EQU	$8B
__local_ssum__t_0	EQU	$8B
__local_main__4	EQU	$8C
__local_ssum__0	EQU	$8C
__local_main__5	EQU	$8D
__local_ssum__1	EQU	$8D
__local_main__6	EQU	$8E
__local_ssum__2	EQU	$8E
__local_main__7	EQU	$8F
__local_ssum__s_0	EQU	$8F
__local_main__8	EQU	$90
__local_ssum__s_1	EQU	$90
__local_main__9	EQU	$91
__local_main__10	EQU	$92
__local_main__11	EQU	$93
__local_main__m	EQU	$94
__local_f0__r_6	EQU	$9D
__local_f0__r_5	EQU	$9E
__local_f0__l0_0	EQU	$9F
__local_f0__0	EQU	$A0
__local_f0__r_4	EQU	$A1
__local_f0__r_1	EQU	$A4
__local_f0__r_0	EQU	$A5
__local_f0__l0_1	EQU	$A6
__local_f0__1	EQU	$A7
__local_f0__2	EQU	$A8

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3 locals=__local_f0__r_6,__local_f0__r_5,__local_f0__l0_0,__local_f0__0,__local_f0__r_4,__local_f0__r_3,__local_f0__r_2,__local_f0__r_1,__local_f0__r_0,__local_f0__l0_1,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6 indirect=false in_cycle=false param_regs=A,X,,,,
; def f1 params= locals= indirect=false in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false carry=true
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1,__zpabi_f3__p2 locals=__local_f3__p1 indirect=false in_cycle=false param_regs=,,,,A,X carry=true
; def f4 params= locals= indirect=true in_cycle=false carry=true
; def f5 params= locals=__local_f5__compound_literal_2,__local_f5__compound_literal_1,__local_f5__compound_literal_0,__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__m,__local_main__13,__local_main__14,__local_main__15,__local_main__16,__local_main__17,__local_main__18,__local_main__19,__local_main__20 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> f3
; call f1 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> f3
; call f2 -> sfwd
; call f2 -> ssum
; call f4 -> sfwd
; call f4 -> ssum
; call f5 -> sfwd
; call f5 -> ssum
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$5D weight=16
; zp g0 size=4 at=auto def=true init=$1A,$00,$00,$00 weight=19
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
   BNE   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_sfwd__k
   JMP   ssum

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

   LDY   #$05
   LDA   (FP),Y
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f5__5
   LDA   g1
   STA   __local_f5__compound_literal_1
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_f5__compound_literal_2
   LDY   #$05
   LDA   (FP),Y
   EOR   __local_f5__compound_literal_1
   STA   __local_f5__4
   LDA   __local_f5__5
   EOR   __local_f5__compound_literal_2
   STA   __local_f5__3
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __local_f5__2
   STA   __local_f5__1
   LDA   g0
   STA   __local_f5__0
   LDA   g0+1
   STA   __local_f5__compound_literal_0
   LDA   g0+2
   STA   __local_f5__compound_literal_1
   LDA   g0+3
   STA   __local_f5__compound_literal_2
   LDA   g0
   SEC
   SBC   __local_f5__4
   LDA   g0+1
   SBC   __local_f5__3
   LDA   g0+2
   SBC   __local_f5__2
   LDA   g0+3
   SBC   __local_f5__1
   LDA   #$00
   ROL
   STA   __local_f5__1
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f5__0
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f5__compound_literal_0
   LDY   #$05
   LDA   (FP),Y
   ORA   __local_f5__1
   STA   __local_f5__compound_literal_1
   LDA   __local_f5__5
   STA   __local_f5__compound_literal_2
   LDA   __local_f5__0
   CLC
   ADC   __local_f5__compound_literal_1
   STA   __local_f5__compound_literal_1
   LDA   __local_f5__compound_literal_0
   ADC   __local_f5__compound_literal_2
   STA   __local_f5__compound_literal_2
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_2
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   HARGS+1
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   __local_f5__1
   CLC
   LDY   #$0C
   ADC   (FP),Y
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   JSR   ssum
   DC.B  $C1, $FF, $00
   LDA   g1
   STA   __local_f5__compound_literal_2
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   LDY   #$06
   LDA   (FP),Y
   STA   __local_f5__compound_literal_0
   LDA   #$FF
   STA   __local_f5__compound_literal_1
   LDA   #$00
   STA   __local_f5__compound_literal_2
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__compound_literal_0
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$FF
   INY
   STA   (DPTR),Y
   LDA   #$00
   INY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f4:
   SUBROUTINE

   ; prologue: 16 arg bytes, 11 local bytes, 6 callee-saved bytes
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

   LDA   g1
   STA   $82
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $83
   LDY   #$1A
   LDA   (FP),Y
   AND   #$07
   TAX
   BEQ   .shift_done@9
.shift_loop@8:
   ASL   $82
   ROL   $83
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   $83
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   STA   $81
   STA   $80
   LDY   #$0E
   LDA   (FP),Y
   SEC
   SBC   $82
   INY
   LDA   (FP),Y
   SBC   $83
   INY
   LDA   (FP),Y
   SBC   $81
   INY
   LDA   (FP),Y
   SBC   $80
   LDA   #$00
   ROL
   STA   $C4
   LDA   #$00
   BPL   .sx_done@13
   LDA   #$FF
.sx_done@13:
   STA   $C3
   STA   $C2
   LDY   #$1B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $C1
   LDY   #$1B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $C0
   LDA   g1
   STA   $81
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   $80
   LDA   $81
   ORA   #$01
   STA   $81
   LDA   $80
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$12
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
   LDA   $81
   STA   HARGS+4
   LDA   $80
   STA   HARGS+5
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $81
   LDA   HARGS+9
   STA   $80
   LDA   $C1
   CLC
   ADC   $81
   STA   $81
   LDA   $C0
   ADC   $80
   STA   $80
   LDY   #$1B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$1A
   LDA   (FP),Y
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   $C4
   ORA   #$01
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDA   $C3
   STA   HARGS+6
   LDA   $C2
   STA   HARGS+7
   LDY   #$1A
   LDA   (FP),Y
   STA   HARGS
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $81
   LDA   HARGS+11
   STA   $80
   LDY   #$1D
   LDA   (FP),Y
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
   LDA   $C4
   CLC
   ADC   $83
   STA   $C5
   LDA   #$00
   ADC   $82
   STA   $C4
   LDA   $C3
   ADC   $81
   STA   $C3
   LDA   $C2
   ADC   $80
   STA   $C2
   LDY   #$12
   LDA   (FP),Y
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   $C1
   STX   $C0
   LDY   #$12
   LDA   (FP),Y
   JSR   sfwd
   DC.B  $41, $00
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $83
   LDA   $C0
   EOR   $80
   STA   $80
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   $82
   STA   $81
   LDA   $C5
   CLC
   ADC   $83
   STA   $C0
   LDA   $C4
   ADC   $80
   STA   $80
   LDA   $C3
   ADC   $82
   LDA   $C2
   ADC   $81
   LDA   $C0
   LDY   #$07
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $87
   LDA   #>f5
   STA   $88
   LDY   #$16
   LDA   (FP),Y
   LDY   #$1A
   ORA   (FP),Y
   STA   $86
   LDY   #$13
   LDA   (FP),Y
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $85
   STA   $84
   CLC
   LDA   FP
   ADC   #$07
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   CLC
   LDA   FP
   ADC   #$09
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
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDA   $87
   STA   DPTR
   LDA   $88
   STA   DPTR+1
   JSR   icall
   LDY   #$09
   LDA   (FP),Y
   STA   $82
   INY
   LDA   (FP),Y
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   LDA   $82
   CLC
   ADC   $80
   STA   $80
   LDA   $C0
   EOR   $80
   CLC
   ADC   $81
   CLC
   ADC   g1
   STA   g1
   LDY   #$12
   LDA   (FP),Y
   SEC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   BCS   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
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
   ADC   #$1D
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

f3:
   SUBROUTINE

   CLC
   RTS

f2:
   SUBROUTINE

   ; prologue: 6 arg bytes, 9 local bytes, 4 callee-saved bytes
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
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y

   LDY   #$0C
   LDA   (FP),Y
   AND   #$07
   TAX
   INY
   LDA   (FP),Y
   STA   $C2
   CPX   #$00
   BEQ   .shift_done@27
.shift_loop@26:
   LSR   $C2
   DEX
   BNE   .shift_loop@26
.shift_done@27:
   LDY   #$0C
   LDA   (FP),Y
   AND   #$07
   TAX
   LDA   #$02
   STA   $80
   CPX   #$00
   BEQ   .shift_done@29
.shift_loop@28:
   LSR   $80
   DEX
   BNE   .shift_loop@28
.shift_done@29:
   LDA   $80
   JSR   ssum
   DC.B  $C1, $FF, $00
   STA   $C1
   STX   $C0
   LDA   g0
   STA   $80
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $83
   LDA   $C0
   EOR   $80
   STA   $82
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   $81
   STA   $80
   LDA   $C2
   CLC
   ADC   $83
   STA   $C0
   LDA   #$00
   ADC   $82
   STA   $C3
   LDA   #$00
   ADC   $81
   STA   $C2
   LDA   #$00
   ADC   $80
   STA   $C1
   LDX   g0
   LDA   #$01
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   STA   __zpabi_f3__p0_2
   STA   __zpabi_f3__p0_3
   LDA   $C0
   JSR   f3
   BCC   .if_else@7
   LDA   $C0
   CLC
   ADC   #$03
   STA   $C0
   BCC   .if_end@6
   INC   $C3
   BNE   .if_end@6
   INC   $C2
   BNE   .if_end@6
   INC   $C1
   JMP   .if_end@6
.if_else@7:
   LDA   $C0
   EOR   #$05
   STA   $C0
.if_end@6:
   LDY   #$05
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   #<f5
   STA   $8A
   LDA   #>f5
   STA   $8B
   LDY   #$11
   LDA   (FP),Y
   SEC
   SBC   g1
   STA   $83
   CLC
   LDA   FP
   ADC   #$05
   STA   $88
   LDA   FP+1
   ADC   #$00
   STA   $89
   LDA   g1
   STA   $81
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   $80
   LDA   $81
   SEC
   LDY   #$0C
   SBC   (FP),Y
   LDA   $80
   SBC   #$00
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $82
   CLC
   LDA   FP
   ADC   #$07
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
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $8A
   STA   DPTR
   LDA   $8B
   STA   DPTR+1
   JSR   icall
   LDY   #$07
   LDA   (FP),Y
   STA   $80
   LDA   $C0
   EOR   $80
   STA   $8B
   LDA   $C3
   STA   $8A
   LDA   $C2
   STA   $89
   LDA   $C1
   STA   $88
   LDY   #$05
   LDA   (FP),Y
   STA   $83
   INY
   LDA   (FP),Y
   STA   $82
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   $81
   STA   $80
   LDA   $8B
   CLC
   ADC   $83
   STA   HARGS+4
   LDA   $8A
   ADC   $82
   STA   HARGS+5
   LDA   $89
   ADC   $81
   STA   HARGS+6
   LDA   $88
   ADC   $80
   STA   HARGS+7
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   JSR   mul32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $81
   LDA   HARGS+11
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   CLC
   ADC   $83
   STA   $83
   INY
   LDA   (FP),Y
   ADC   $82
   STA   $82
   INY
   LDA   (FP),Y
   ADC   $81
   STA   $81
   INY
   LDA   (FP),Y
   ADC   $80
   ORA   $81
   ORA   $82
   ORA   $83
   BEQ   .cmp_end@37
   LDA   #$01
.cmp_end@37:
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
   CLC
   LDA   FP
   ADC   #$11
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
   PLP
   RTS

f1:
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
   JSR   ssum
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDY   #$07
   LDA   (FP),Y
   CLC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   LDA   #$00
   ROL
   STA   $80
   JSR   sfwd
   DC.B  $41, $00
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
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$07
   LDA   (FP),Y
   LDY   #$01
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
   LDY   #$07
   LDA   (FP),Y
   DEY
   STA   (SSP),Y
   JSR   f2
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   LDA   #$00
   ROL
   STA   $81
   LDA   #$00
   CMP   g0+3
   BNE   .cmp_end@39
   CMP   g0+2
   BNE   .cmp_end@39
   CMP   g0+1
   BNE   .cmp_end@39
   LDA   #$03
   CMP   g0
   BEQ   .cmp_true@38
   LDA   #$00
   BEQ   .cmp_end@39
.cmp_true@38:
   LDA   #$01
.cmp_end@39:
   AND   $81
   LDX   #$00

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

f0:
   SUBROUTINE

   STA   __local_f0__1
   STX   __local_f0__2
   LDA   g1
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   __local_f0__r_6
   LDA   __zpabi_f0__p0_0
   CLC
   ADC   g1
   STA   __local_f0__r_5
   LDA   __zpabi_f0__p0_1
   ADC   __local_f0__r_6
   STA   __local_f0__r_6
   LDA   g0
   AND   __local_f0__r_5
   STA   __local_f0__r_4
   LDA   g0+1
   AND   __local_f0__r_6
   STA   __local_f0__l0_1
   BNE   .cmp_true@43
   LDA   __local_f0__r_4
   CMP   #$01
   BNE   .cmp_true@43
   LDA   #$00
   BEQ   .cmp_end@44
.cmp_true@43:
   LDA   #$01
.cmp_end@44:
   STA   __local_f0__0
   LDA   #$00
   BPL   .sx_done@47
   LDA   #$FF
.sx_done@47:
   STA   __local_f0__l0_0
   STA   __local_f0__r_5
   LDA   g0
   ORA   #$01
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   LDA   g0+2
   STA   HARGS+6
   LDA   g0+3
   STA   HARGS+7
   LDA   __zpabi_f0__p0_0
   STA   HARGS
   LDA   __zpabi_f0__p0_1
   STA   HARGS+1
   LDA   __zpabi_f0__p0_2
   STA   HARGS+2
   LDA   __zpabi_f0__p0_3
   STA   HARGS+3
   JSR   udivmod32
   LDA   #$FF
   SEC
   SBC   __local_f0__r_4
   TAX
   LDA   __local_f0__0
   STA   __zpabi_f3__p0_0
   LDA   #$00
   STA   __zpabi_f3__p0_1
   LDA   __local_f0__l0_0
   STA   __zpabi_f3__p0_2
   LDA   __local_f0__r_5
   STA   __zpabi_f3__p0_3
   LDA   HARGS+8
   JSR   f3
   BCC   .if_else@9
   LDA   __local_f0__r_4
   CLC
   ADC   #$03
   STA   __local_f0__l0_0
   BCC   .if_end@8
   INC   __local_f0__l0_1
   JMP   .if_end@8
.if_else@9:
   LDA   __local_f0__r_4
   EOR   #$05
   STA   __local_f0__l0_0
.if_end@8:
   LDA   g1
   CLC
   ADC   __local_f0__l0_0
   STA   g1
   EOR   #$FF
   STA   __local_f0__r_0
   BMI   .sx_neg@50
   LDA   #$00
   BEQ   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   STA   __local_f0__r_1
   LDA   g0
   STA   __local_f0__r_4
   LDA   __local_f0__l0_0
   ORA   __local_f0__l0_0
   STA   __local_f0__r_5
   LDA   __local_f0__l0_1
   ORA   __local_f0__l0_1
   ORA   __local_f0__r_5
   BEQ   .and_false@10
   LDA   #$FF
   EOR   g0
   STA   __local_f0__0
   LDA   #$00
   EOR   g0+1
   STA   __local_f0__l0_0
   LDA   #$00
   EOR   g0+2
   STA   __local_f0__r_5
   LDA   #$00
   EOR   g0+3
   STA   __local_f0__r_6
   LDA   __local_f0__0
   ORA   __local_f0__l0_0
   ORA   __local_f0__r_5
   ORA   __local_f0__r_6
   BEQ   .and_false@10
   LDA   #$01
   STA   __local_f0__r_5
   LDA   #$00
   BEQ   .and_end@11
.and_false@10:
   LDA   #$00
   STA   __local_f0__r_5
.and_end@11:
   STA   __local_f0__r_6
   LDA   __local_f0__r_0
   LDY   #$00
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_1
   INY
   STA   (__local_f0__1),Y
   INY
   STA   (__local_f0__1),Y
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_4
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_5
   INY
   STA   (__local_f0__1),Y
   LDA   __local_f0__r_6
   INY
   STA   (__local_f0__1),Y
   RTS

main:
   SUBROUTINE

   LDA   #$20
   STA   __zpabi_f0__p0_0
   LDA   #$01
   STA   __zpabi_f0__p0_1
   LDA   #$00
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDX   #>__local_main__m
   LDA   #<__local_main__m
   JSR   f0
   LDA   __local_main__m+1
   STA   __local_main__7
   LDA   __local_main__m+2
   STA   __local_main__6
   LDA   __local_main__m+3
   STA   __local_main__5
   LDA   __local_main__m
   CLC
   ADC   __local_main__m+4
   STA   __local_main__4
   BCC   .carry_inc@4
   INC   __local_main__7
   BNE   .carry_inc@4
   INC   __local_main__6
   BNE   .carry_inc@4
   INC   __local_main__5
.carry_inc@4:
   LDA   __local_main__m+5
   STA   __local_main__3
   LDA   __local_main__m+6
   STA   __local_main__2
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__4
   CLC
   ADC   __local_main__3
   STA   __local_main__11
   LDA   __local_main__7
   ADC   __local_main__2
   STA   __local_main__10
   LDA   __local_main__6
   ADC   __local_main__1
   STA   __local_main__9
   LDA   __local_main__5
   ADC   __local_main__0
   STA   __local_main__8
   LDA   g1
   BMI   .sx_neg@54
   LDA   #$00
   BEQ   .sx_done@55
.sx_neg@54:
   LDA   #$FF
.sx_done@55:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   __local_main__2
   STA   __local_main__2
   LDA   g0+2
   EOR   __local_main__1
   STA   __local_main__1
   LDA   g0+3
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__11
   EOR   __local_main__3
   STA   __local_main__3
   LDA   __local_main__10
   EOR   __local_main__2
   STA   __local_main__2
   LDA   __local_main__9
   EOR   __local_main__1
   STA   HARGS+2
   LDA   __local_main__8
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$1A
   STA   g0
   LDA   #$5D
   STA   g1
   RTS
