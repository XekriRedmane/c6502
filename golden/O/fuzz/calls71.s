SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
g2	EQU	$29
__local_f1__0	EQU	$80
__zpabi_f0__p0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__zpabi_f3__p1	EQU	$80
__zpabi_f4__p0_0	EQU	$80
__local_f1__1	EQU	$81
__zpabi_f0__p1_0	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__zpabi_f3__p2_0	EQU	$81
__zpabi_f4__p0_1	EQU	$81
__local_f1__2	EQU	$82
__zpabi_f0__p1_1	EQU	$82
__zpabi_f2__p2_0	EQU	$82
__zpabi_f3__p2_1	EQU	$82
__zpabi_f4__p0_2	EQU	$82
__local_f1__3	EQU	$83
__zpabi_f0__p1_2	EQU	$83
__zpabi_f2__p2_1	EQU	$83
__zpabi_f3__py	EQU	$83
__zpabi_f4__p0_3	EQU	$83
__local_f1__4	EQU	$84
__local_f3__compound_literal_2	EQU	$84
__local_f4__0	EQU	$84
__zpabi_f0__p1_3	EQU	$84
__zpabi_f2__p2_2	EQU	$84
__local_f1__5	EQU	$85
__local_f3__compound_literal_1	EQU	$85
__local_f4__1	EQU	$85
__zpabi_f0__p2_0	EQU	$85
__zpabi_f2__p2_3	EQU	$85
__local_f1__6	EQU	$86
__local_f2__0	EQU	$86
__local_f3__0	EQU	$86
__zpabi_f0__p2_1	EQU	$86
__local_f1__7	EQU	$87
__local_f2__1	EQU	$87
__local_f3__1	EQU	$87
__zpabi_f0__p2_2	EQU	$87
__local_f1__8	EQU	$88
__local_f2__2	EQU	$88
__local_f3__2	EQU	$88
__zpabi_f0__p2_3	EQU	$88
__local_f1__9	EQU	$89
__local_f2__3	EQU	$89
__local_f3__compound_literal_0	EQU	$89
__zpabi_f0__p2_4	EQU	$89
__local_f1__10	EQU	$8A
__local_f2__4	EQU	$8A
__local_f3__3	EQU	$8A
__zpabi_f0__p2_5	EQU	$8A
__local_f1__11	EQU	$8B
__local_f2__5	EQU	$8B
__local_f3__4	EQU	$8B
__zpabi_f0__p2_6	EQU	$8B
__local_f2__6	EQU	$8C
__local_f3__5	EQU	$8C
__zpabi_f0__p2_7	EQU	$8C
__local_f2__7	EQU	$8D
__local_f3__6	EQU	$8D
__zpabi_f0__py	EQU	$8D
__local_f2__8	EQU	$8E
__local_f3__7	EQU	$8E
__local_main__0	EQU	$8E
__local_f2__9	EQU	$8F
__local_f3__8	EQU	$8F
__local_main__1	EQU	$8F
__local_f2__10	EQU	$90
__local_f3__9	EQU	$90
__local_main__2	EQU	$90
__local_f2__11	EQU	$91
__local_main__3	EQU	$91
__local_f2__12	EQU	$92
__local_main__4	EQU	$92
__local_f2__13	EQU	$93
__local_main__5	EQU	$93
__local_f2__14	EQU	$94
__local_main__6	EQU	$94
__local_f2__15	EQU	$95
__local_f2__16	EQU	$96
__local_main__8	EQU	$96
__local_f2__17	EQU	$97
__local_f2__18	EQU	$98
__local_f0__0	EQU	$99
__local_f0__1	EQU	$9A
__local_f0__2	EQU	$9B
__local_sfwd__k	EQU	$9B
__local_f0__3	EQU	$9C
__local_ssum__t_1	EQU	$9C
__local_rec__0	EQU	$9D
__local_ssum__t_0	EQU	$9D
__local_rec__1	EQU	$9E
__local_ssum__0	EQU	$9E
__local_rec__2	EQU	$9F
__local_ssum__1	EQU	$9F
__local_rec__3	EQU	$A0
__local_ssum__2	EQU	$A0
__local_rec__4	EQU	$A1
__local_ssum__s_0	EQU	$A1
__local_ssum__s_1	EQU	$A2

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__p2_4,__zpabi_f0__p2_5,__zpabi_f0__p2_6,__zpabi_f0__p2_7,__zpabi_f0__p3_0,__zpabi_f0__p3_1,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3 indirect=false in_cycle=false param_regs=,,,,,,,,,,,,,A,X, carry=true
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__9,__local_f1__10,__local_f1__11 indirect=false in_cycle=false
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p2_2,__zpabi_f2__p2_3 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__14,__local_f2__15,__local_f2__16,__local_f2__17,__local_f2__18,__local_f2__19,__local_f2__20 indirect=false in_cycle=false param_regs=,,A,X,,,, carry=true
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__ps_0,__zpabi_f3__ps_1,__zpabi_f3__p0,__zpabi_f3__p1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__py locals=__local_f3__compound_literal_2,__local_f3__compound_literal_1,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__compound_literal_0,__local_f3__3,__local_f3__4,__local_f3__5,__local_f3__6,__local_f3__7,__local_f3__8,__local_f3__9,__local_f3__10,__local_f3__11 indirect=false in_cycle=false param_regs=A,X,S,S,Y,,,,
; def f4 params=__zpabi_f4__ps_0,__zpabi_f4__ps_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p0_2,__zpabi_f4__p0_3 locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3 indirect=false in_cycle=false param_regs=S,S,,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10 indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f0 -> rec
; call f1 -> rec
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> sfwd
; call f2 -> ssum
; call f4 -> rec
; call main -> f0
; call rec -> rec saved
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item rec section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f2@tail0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$43 weight=9
; zp g1 size=2 at=auto def=true init=$C1,$00 weight=9
; zp g2 size=2 at=auto def=true init=$43,$00 weight=8
; runtime hargs_size=32 hargs_need=21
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
   BCC   .carry_inc@1
   INC   __local_rec__3
.carry_inc@1:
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

f4:
   SUBROUTINE

   LDA   __zpabi_f4__p0_0
   EOR   g2
   STA   __local_f4__1
   LDA   __zpabi_f4__p0_1
   EOR   g2+1
   STA   __local_f4__0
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
   LDA   __local_f4__1
   INY
   STA   (SSP),Y
   LDA   __local_f4__0
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   g0
   STA   __local_f4__1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f4__0
   JSR   inline_str_ret
   LDX   __local_f4__0
   LDA   __local_f4__1
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__8
   STX   __local_f3__9
   LDA   g1+1
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   LDX   g1
   STX   __local_f3__7
   LDX   g1+1
   STX   __local_f3__6
   STA   __local_f3__5
   STA   __local_f3__4
   AND   #$07
   STA   __local_f3__3
   LDA   g1+1
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_f3__0
   STA   __local_f3__compound_literal_1
   AND   #$07
   STA   __local_f3__compound_literal_2
   LDA   g1
   SEC
   SBC   __local_f3__7
   LDA   g1+1
   SBC   __local_f3__6
   LDA   __local_f3__0
   SBC   __local_f3__5
   LDA   __local_f3__compound_literal_1
   SBC   __local_f3__4
   LDA   __local_f3__compound_literal_2
   SBC   __local_f3__3
   LDA   #$00
   ROL
   STA   HARGS
   LDA   __zpabi_f3__p2_0
   SEC
   SBC   __zpabi_f3__p2_0
   STA   HARGS+2
   LDA   __zpabi_f3__p2_1
   SBC   __zpabi_f3__p2_1
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   STA   __local_f3__1
   LDA   HARGS+5
   STA   __local_f3__0
   LDA   __zpabi_f3__p2_0
   ORA   #$01
   STA   HARGS+2
   LDA   __zpabi_f3__p2_1
   STA   HARGS+3
   LDA   #$FF
   STA   HARGS
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   STA   __local_f3__compound_literal_0
   LDA   __zpabi_f3__p1
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_f3__compound_literal_2
   SEC
   LDA   #$00
   SBC   __zpabi_f3__p1
   STA   __local_f3__compound_literal_1
   LDA   #$00
   SBC   __local_f3__compound_literal_2
   ORA   __local_f3__compound_literal_1
   BEQ   .and_false@1
   LDA   __local_f3__1
   ORA   #$01
   STA   __local_f3__2
   LDA   __local_f3__0
   STA   __local_f3__1
   LDA   #$00
   LDY   #$00
   BPL   .sx_done@10
   LDA   #$FF
.sx_done@10:
   STA   __local_f3__compound_literal_2
   LDA   __local_f3__2
   STA   HARGS+8
   LDA   __local_f3__1
   STA   HARGS+9
   STY   HARGS+10
   STY   HARGS+11
   LDA   __local_f3__compound_literal_2
   AND   #$07
   STA   HARGS+12
   LDA   __local_f3__7
   STA   HARGS
   LDA   __local_f3__6
   STA   HARGS+1
   LDA   __local_f3__5
   STA   HARGS+2
   LDA   __local_f3__4
   STA   HARGS+3
   LDA   __local_f3__3
   STA   HARGS+4
   TYA
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
   ORA   HARGS+20
   BEQ   .and_false@1
   LDA   #$01
   STA   __local_f3__compound_literal_1
   LDA   #$00
   BEQ   .and_end@2
.and_false@1:
   LDA   #$00
   STA   __local_f3__compound_literal_1
.and_end@2:
   STA   __local_f3__compound_literal_2
   LDA   __local_f3__compound_literal_0
   LDY   #$00
   STA   (__local_f3__8),Y
   LDA   __local_f3__compound_literal_1
   INY
   STA   (__local_f3__8),Y
   LDA   __local_f3__compound_literal_2
   INY
   STA   (__local_f3__8),Y
   JSR   inline_str_ret
   RTS

f2:
   SUBROUTINE

   LDA   #$02
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   __local_f2__3
   STX   __local_f2__2
   LDA   __zpabi_f2__p2_0
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   STA   __local_f2__1
   STX   __local_f2__0
   LDA   __local_f2__3
   EOR   __local_f2__1
   STA   __local_f2__7
   LDA   __local_f2__2
   EOR   __local_f2__0
   STA   __local_f2__6
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_f2__5
   STA   __local_f2__4
   STA   __local_f2__3
   STA   __local_f2__2
   STA   __local_f2__1
   AND   #$07
   STA   __local_f2__0
   LDA   #$01
   CLC
   ADC   __local_f2__7
   STA   __local_f2__7
   LDA   #$00
   ADC   __local_f2__6
   STA   __local_f2__6
   LDA   #$00
   ADC   __local_f2__5
   STA   __local_f2__5
   LDA   #$00
   ADC   __local_f2__4
   STA   __local_f2__4
   LDA   #$00
   ADC   __local_f2__3
   STA   __local_f2__3
   LDA   #$00
   ADC   __local_f2__2
   STA   __local_f2__2
   LDA   #$00
   ADC   __local_f2__1
   STA   __local_f2__1
   LDA   #$00
   ADC   __local_f2__0
   LDX   __local_f2__7
   STX   __local_f2__18
   LDX   __local_f2__6
   STX   __local_f2__17
   LDX   __local_f2__5
   STX   __local_f2__16
   LDX   __local_f2__4
   STX   __local_f2__15
   LDX   __local_f2__3
   STX   __local_f2__14
   LDX   __local_f2__2
   STX   __local_f2__13
   LDX   __local_f2__1
   STX   __local_f2__12
   AND   #$07
   STA   __local_f2__11
   LDA   __local_f2__1
   LSR
   LDA   __local_f2__2
   ROR
   STA   __local_f2__10
   LDA   __local_f2__3
   ROR
   STA   __local_f2__9
   LDA   __local_f2__4
   ROR
   STA   __local_f2__8
   LDA   __local_f2__5
   ROR
   STA   __local_f2__3
   LDA   __local_f2__6
   ROR
   STA   __local_f2__2
   LDA   __local_f2__7
   ROR
   STA   __local_f2__1
   LDA   #$00
   ROR
   STA   __local_f2__0
   LDA   #$00
   SEC
   SBC   __local_f2__18
   STA   __local_f2__7
   LDA   __local_f2__0
   SBC   __local_f2__17
   STA   __local_f2__6
   LDA   __local_f2__1
   SBC   __local_f2__16
   STA   __local_f2__5
   LDA   __local_f2__2
   SBC   __local_f2__15
   STA   __local_f2__4
   LDA   __local_f2__3
   SBC   __local_f2__14
   STA   __local_f2__3
   LDA   __local_f2__8
   SBC   __local_f2__13
   STA   __local_f2__2
   LDA   __local_f2__9
   SBC   __local_f2__12
   STA   __local_f2__1
   LDA   __local_f2__10
   SBC   __local_f2__11
   LDX   __local_f2__7
   STX   HARGS
   LDX   __local_f2__6
   STX   HARGS+1
   LDX   __local_f2__5
   STX   HARGS+2
   LDX   __local_f2__4
   STX   HARGS+3
   LDX   __local_f2__3
   STX   HARGS+4
   LDX   __local_f2__2
   STX   HARGS+5
   LDX   __local_f2__1
   STX   HARGS+6
   AND   #$07
   STA   HARGS+7
   LDA   __local_f2__18
   AND   #$07
   STA   HARGS+8
   JSR   lsr64
   LDA   HARGS+16
   ORA   HARGS+15
   ORA   HARGS+14
   ORA   HARGS+13
   ORA   HARGS+12
   ORA   HARGS+11
   ORA   HARGS+10
   ORA   HARGS+9
   JMP   f2@tail0

f2@tail0:
   SUBROUTINE

   BEQ   .cmp_end@13
   SEC
   RTS
.cmp_end@13:
   CMP   #$01
   RTS

f1:
   SUBROUTINE

   LDA   g0
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f1__1
   LDA   g1+1
   CMP   #$7F
   BNE   .thread@0
   LDA   g1
   CMP   #$FF
   BEQ   .cmp_true@16
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   ORA   g0
   STA   __local_f1__11
   LDA   __local_f1__1
   STA   __local_f1__10
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   __local_f1__9
   STA   __local_f1__8
   LDA   __local_f1__11
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   __local_f1__5
   STX   __local_f1__4
   LDA   g1+1
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __local_f1__11
   SEC
   SBC   g1
   LDA   __local_f1__10
   SBC   g1+1
   LDA   __local_f1__9
   SBC   __local_f1__1
   LDA   __local_f1__8
   SBC   __local_f1__0
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   JSR   sfwd
   DC.B  $48, $45, $4C, $4C, $4F, $00
   STA   __local_f1__1
   STX   __local_f1__0
   LDA   __local_f1__5
   EOR   __local_f1__1
   STA   __local_f1__7
   LDA   __local_f1__4
   EOR   __local_f1__0
   STA   __local_f1__6
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __local_f1__11
   CLC
   ADC   __local_f1__7
   STA   __local_f1__3
   LDA   __local_f1__10
   ADC   __local_f1__6
   STA   __local_f1__2
   LDA   __local_f1__9
   ADC   __local_f1__1
   STA   __local_f1__1
   LDA   __local_f1__8
   ADC   __local_f1__0
   STA   __local_f1__0
   LDA   __local_f1__3
   ORA   __local_f1__2
   ORA   __local_f1__1
   ORA   __local_f1__0
   BEQ   .lnot_true@26
   LDA   #$00
   BEQ   .lnot_end@27
.lnot_true@26:
   LDA   #$01
.lnot_end@27:
   STA   __local_f1__0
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
   LDA   __local_f1__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   STA   __local_f1__5
   STX   __local_f1__4
   LDA   g0
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_f1__2
   LDA   __local_f1__11
   CLC
   ADC   __local_f1__7
   STA   __local_f1__1
   LDA   __local_f1__10
   ADC   __local_f1__6
   STA   __local_f1__0
   LDA   __local_f1__1
   CLC
   ADC   __local_f1__5
   STA   __local_f1__1
   LDA   __local_f1__0
   ADC   __local_f1__4
   LSR
   ROR   __local_f1__1
   LDA   #$00
   ROR
   ORA   g0
   STA   __local_f1__0
   LDA   __local_f1__1
   ORA   __local_f1__2
   TAX
   LDA   __local_f1__0
   RTS

f0:
   SUBROUTINE

   LDA   __zpabi_f0__p1_0
   ORA   __zpabi_f0__p1_1
   ORA   __zpabi_f0__p1_2
   ORA   __zpabi_f0__p1_3
   BEQ   .lnot_true@30
   LDA   #$00
   BEQ   .lnot_end@31
.lnot_true@30:
   LDA   #$01
.lnot_end@31:
   STA   __local_f0__0
   LDA   g0
   STA   __local_f0__3
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_f0__2
   LDA   __local_f0__0
   CLC
   ADC   __zpabi_f0__py
   CLC
   ADC   #$64
   STA   HARGS+2
   LDA   __local_f0__3
   STA   HARGS
   LDA   __local_f0__2
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   __local_f0__1
   LDA   HARGS+5
   STA   __local_f0__0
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
   LDA   __local_f0__1
   INY
   STA   (SSP),Y
   LDA   __local_f0__0
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   __local_f0__3
   ASL
   LDA   __local_f0__2
   ROL
   STA   __local_f0__1
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   __local_f0__0
   LDA   g1
   SEC
   SBC   __local_f0__1
   STA   __local_f0__1
   LDA   g1+1
   SBC   __local_f0__0
   ORA   __local_f0__1
   JMP   f2@tail0

main:
   SUBROUTINE

   LDA   #$82
   STA   __zpabi_f0__p0
   LDA   #$03
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   STA   __zpabi_f0__p2_4
   STA   __zpabi_f0__p2_5
   STA   __zpabi_f0__p2_6
   STA   __zpabi_f0__p2_7
   LDA   #$8C
   STA   __zpabi_f0__p2_0
   LDA   #$CE
   STA   __zpabi_f0__py
   LDX   #$00
   LDA   #$8D
   JSR   f0
   LDA   #$00
   ROL
   STA   __local_main__8
   LDA   g0
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_main__6
   STA   __local_main__5
   STA   __local_main__4
   LDA   g1+1
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_main__1
   STA   __local_main__0
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   __local_main__6
   EOR   g1+1
   STA   __local_main__2
   LDA   __local_main__5
   EOR   __local_main__1
   STA   __local_main__5
   LDA   __local_main__4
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1+1
   STA   g2+1
   LDA   #$43
   STA   g0
   STA   g2
   LDA   #$C1
   STA   g1
   RTS
