SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
g1	EQU	$28
__local_f5__0	EQU	$80
__local_main__0	EQU	$80
__local_rec__0	EQU	$80
__zpabi_f1__p0_0	EQU	$80
__local_f5__1	EQU	$81
__local_main__1	EQU	$81
__local_rec__1	EQU	$81
__zpabi_f1__p0_1	EQU	$81
__local_f5__2	EQU	$82
__local_main__2	EQU	$82
__local_rec__2	EQU	$82
__zpabi_f1__p0_2	EQU	$82
__local_f5__3	EQU	$83
__local_main__3	EQU	$83
__local_rec__3	EQU	$83
__zpabi_f1__p0_3	EQU	$83
__local_main__4	EQU	$84
__local_rec__4	EQU	$84
__zpabi_f1__p1_0	EQU	$84
__local_main__5	EQU	$85
__zpabi_f1__p1_1	EQU	$85
__local_main__6	EQU	$86
__zpabi_f1__p1_2	EQU	$86
__local_main__mbox	EQU	$87
__zpabi_f1__p1_3	EQU	$87
__local_f1__0	EQU	$88
__local_f0__0	EQU	$8B
__local_f0__1	EQU	$8C
__local_f0__2	EQU	$8D
__local_f0__3	EQU	$8E
__local_f0__4	EQU	$8F
__local_f0__5	EQU	$90
__local_f0__6	EQU	$91
__local_f0__pp	EQU	$92
__local_f0__7	EQU	$93
__local_sfwd__k	EQU	$94
__local_ssum__t_1	EQU	$95
__local_ssum__t_0	EQU	$96
__local_ssum__0	EQU	$97
__local_ssum__1	EQU	$98
__local_ssum__2	EQU	$99
__local_ssum__s_0	EQU	$9A
__local_ssum__s_1	EQU	$9B

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__pp,__local_f0__7 indirect=false in_cycle=false param_regs=A,X,Y carry=true
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3 locals=__local_f1__0,__local_f1__1 indirect=false in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def f4 params= locals= indirect=true in_cycle=false
; def f5 params= locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__mbox,__local_main__8,__local_main__9,__local_main__10 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> sfwd
; call f0 -> ssum
; call f2 -> f4
; call f2 -> rec
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call rec -> rec saved
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item rec section=.text local=false zero=false
; item f5 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g2 size=2 at=auto def=true init=$39,$00 weight=18
; zp g1 size=1 at=auto def=true init=$2D weight=6
; runtime hargs_size=32 hargs_need=12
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

   LDY   #$05
   LDA   (FP),Y
   ASL
   ASL
   ASL
   STA   __local_rec__0
   SEC
   SBC   (FP),Y
   STA   __local_rec__4
   DEY
   LDA   (FP),Y
   BMI   .jcmp_neg@0
   DEY
   ORA   (FP),Y
   BNE   .if_end@0
.jcmp_neg@0:
   LDY   #$05
   LDA   (FP),Y
   STA   __local_rec__0
   INY
   LDA   (FP),Y
   LDX   #$00
   LDA   __local_rec__0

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
   STA   __local_rec__2
   INY
   LDA   (FP),Y
   ROL
   STA   __local_rec__3
   LDA   __local_rec__2
   CLC
   DEY
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__3
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   LDA   __local_rec__1
   PHA
   LDA   __local_rec__0
   PHA
   LDA   __local_rec__1
   CLC
   LDY   #$03
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__0
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   __local_rec__3
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   __local_rec__2
   LDA   __local_rec__0
   AND   #$03
   STA   __local_rec__0
   LDA   __local_rec__4
   PHA
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   __local_rec__3
   LDY   #$01
   STA   (SSP),Y
   LDA   __local_rec__2
   INY
   STA   (SSP),Y
   LDA   __local_rec__1
   INY
   STA   (SSP),Y
   LDA   __local_rec__0
   INY
   STA   (SSP),Y
   JSR   rec
   STA   __local_rec__4
   STX   __local_rec__3
   PLA
   STA   __local_rec__2
   PLA
   PLA
   STA   __local_rec__0
   LDA   __local_rec__4
   CLC
   ADC   __local_rec__2
   STA   __local_rec__2
   BCC   .carry_inc@2
   INC   __local_rec__3
.carry_inc@2:
   LDA   __local_rec__0
   AND   #$0F
   CLC
   ADC   __local_rec__2
   STA   __local_rec__0
   LDA   __local_rec__3
   ADC   #$00
   AND   #$03
   TAX
   LDA   __local_rec__0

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

   LDA   g2
   CLC
   ADC   g0
   STA   __local_f5__3
   LDA   g2+1
   ADC   g0+1
   STA   __local_f5__2
   LDA   #$00
   ADC   g0+2
   STA   __local_f5__1
   LDA   #$00
   ADC   g0+3
   STA   __local_f5__0
   LDA   __local_f5__3
   ORA   __local_f5__2
   ORA   __local_f5__1
   ORA   __local_f5__0
   BNE   .or_true@1
   LDA   g2
   ORA   g2+1
   BNE   .or_true@1
   LDA   #$00
   BEQ   .vthread@1
.or_true@1:
   LDA   #$01
.vthread@1:
   CLC
   ADC   g1
   AND   #$07
   STA   HARGS+4
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   JSR   asr32
   LDX   HARGS+6
   LDA   HARGS+5
   RTS

f4:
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

   LDA   #<f5
   STA   $80
   LDA   #>f5
   STA   $81
   LDA   #<f5
   STA   DPTR
   LDA   #>f5
   STA   DPTR+1
   JSR   icall
   LDA   g0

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

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 9 local bytes, 9 callee-saved bytes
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

   LDA   g2
   STA   $C5
   LDA   g2+1
   STA   $C4
   LDY   #$0E
   LDA   (FP),Y
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   $C8
   LDA   $C5
   LDY   #$0E
   EOR   (FP),Y
   STA   $81
   LDA   $C4
   EOR   $C8
   STA   $80
   LDA   #$01
   AND   $81
   STA   $C3
   LDA   #$00
   AND   $80
   STA   $C2
   LDA   (FP),Y
   JSR   ssum
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   STA   $C1
   STX   $C0
   LDA   $C5
   AND   #$07
   TAX
   LDA   $C5
   STA   $80
   LDA   $C4
   STA   $81
   CPX   #$00
   BEQ   .shift_done@6
.shift_loop@5:
   LSR   $81
   ROR   $80
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   $80
   JSR   sfwd
   DC.B  $C1, $FF, $00
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $81
   LDA   $C0
   EOR   $80
   STA   $80
   LDA   $C3
   CLC
   ADC   $81
   STA   $C7
   LDA   $C2
   ADC   $80
   STA   $C6
   LDA   #<f5
   STA   $80
   LDA   #>f5
   STA   $81
   LDA   #<f5
   STA   DPTR
   LDA   #>f5
   STA   DPTR+1
   JSR   icall
   STA   $81
   STX   $80
   LDA   $C5
   EOR   $81
   STA   $C3
   LDA   $C4
   EOR   $80
   STA   $C2
   LDA   g1
   CLC
   ADC   $C3
   STA   g1
   LDY   #$0D
   LDA   (FP),Y
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   $C5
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
   BVC   .jcmp_novf@9
   EOR   #$80
.jcmp_novf@9:
   BPL   .loop@2_break
   LDA   g2
   STA   $81
   LDA   #$03
   SEC
   SBC   $C3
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
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   $C5
   INY
   STA   (SSP),Y
   LDA   $C4
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f4
   CLC
   ADC   $C1
   STA   $81
   LDA   #$00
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
   BNE   .loop@2_start
   INC   $C0
   JMP   .loop@2_start
.loop@2_break:
   LDA   g2
   CLC
   ADC   $C3
   STA   g2
   LDA   g2+1
   ADC   $C2
   STA   g2+1
   LDA   $C7
   STA   HARGS
   LDA   $C6
   STA   HARGS+1
   LDA   $C3
   STA   HARGS+2
   LDA   $C2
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
   LDY   #$0E
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+2
   LDA   $C8
   STA   HARGS+3
   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   ORA   HARGS+5
   BNE   .or_true@3
   LDY   #$0E
   LDA   (FP),Y
   BNE   .or_true@3
   LDA   #$00
   LDX   #$00
   BEQ   .or_end@4
.or_true@3:
   LDA   #$01
   LDX   #$00
.or_end@4:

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
   TAX
   PLA
   RTS

f1:
   SUBROUTINE

   LDA   #$00
   CMP   g2+1
   BNE   .vthread@0
   LDA   #$01
   CMP   g2
   BEQ   .cmp_true@15
   LDA   #$00
.vthread@0:
.cmp_true@15:
   STA   __local_f1__0
   LDA   #$00
   BPL   .sx_done@19
   LDA   #$FF
.sx_done@19:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f1__0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__pp
   STX   __local_f0__7
   LDA   g0
   AND   g2
   STA   __local_f0__2
   LDA   g0+1
   AND   g2+1
   STA   __local_f0__4
   LDA   __local_f0__2
   EOR   #$FF
   STA   __local_f0__2
   LDA   __local_f0__4
   EOR   #$FF
   STA   __local_f0__3
   ORA   __local_f0__2
   BNE   .or_true@5
   LDA   g1
   BNE   .or_true@5
   LDA   #$00
   STA   __local_f0__4
   JMP   .or_end@6
.or_true@5:
   LDA   #$01
   STA   __local_f0__4
.or_end@6:
   LDA   g2+1
   CMP   g2+1
   BNE   .thread@1
   LDA   g2
   CMP   g2
   BEQ   .cmp_true@20
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   STA   __local_f0__0
   LDA   #$00
   BNE   .cmp_true@23
   LDA   __local_f0__4
   CMP   __local_f0__0
   BNE   .cmp_true@23
   LDA   #$00
   BEQ   .cmp_end@24
.cmp_true@23:
   LDA   #$01
.cmp_end@24:
   STA   __local_f0__6
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_f0__5
   LDA   g0
   STA   __local_f0__4
   LDY   #$00
   LDA   (__local_f0__pp),Y
   STA   __local_f0__1
   INY
   LDA   (__local_f0__pp),Y
   STA   __local_f0__0
   LDA   __local_f0__2
   AND   #$07
   TAX
   BEQ   .shift_done@29
.shift_loop@28:
   ASL   __local_f0__2
   ROL   __local_f0__3
   DEX
   BNE   .shift_loop@28
.shift_done@29:
   LDA   __local_f0__1
   CLC
   ADC   __local_f0__2
   STA   __local_f0__1
   LDA   __local_f0__0
   ADC   __local_f0__3
   LDY   #$01
   STA   (__local_f0__pp),Y
   LDA   __local_f0__1
   DEY
   STA   (__local_f0__pp),Y
   LDA   (__local_f0__pp),Y
   STA   __local_f0__1
   INY
   LDA   (__local_f0__pp),Y
   CMP   __local_f0__5
   BNE   .cmp_true@30
   LDA   __local_f0__1
   CMP   __local_f0__6
   BNE   .cmp_true@30
   LDA   #$00
   BEQ   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   LDA   __local_f0__4
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   LDA   g0+3
   ORA   g0+2
   ORA   g0+1
   ORA   g0
   BEQ   .cmp_end@33
   SEC
   RTS
.cmp_end@33:
   CMP   #$01
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDA   #<__local_main__mbox
   LDX   #>__local_main__mbox
   LDY   #$45
   JSR   f0
   LDA   #$00
   ROL
   STA   __local_main__6
   LDA   g1
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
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
   STA   __local_main__5
   LDA   g0+3
   EOR   __local_main__0
   STA   __local_main__4
   LDA   __local_main__3
   EOR   g2
   STA   __local_main__3
   LDA   __local_main__2
   EOR   g2+1
   STA   __local_main__2
   LDA   __local_main__5
   STA   __local_main__1
   LDA   __local_main__4
   STA   __local_main__0
   LDA   __local_main__6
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

g0:
   DC.L  $000000B3

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2+1
   LDA   #$2D
   STA   g1
   LDA   #$39
   STA   g2
   RTS
