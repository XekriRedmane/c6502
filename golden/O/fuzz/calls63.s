SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__zpabi_f0__p0_0	EQU	$80
__zpabi_f4__0_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f4__0_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_f4__pp_0	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_f4__pp_1	EQU	$83
__local_main__0	EQU	$84
__zpabi_f4__p2	EQU	$84
__local_main__1	EQU	$85
__zpabi_f4__p0_0	EQU	$85
__local_main__2	EQU	$86
__zpabi_f4__p0_1	EQU	$86
__local_main__3	EQU	$87
__zpabi_f5__p0_0	EQU	$87
__zpabi_f5__p0_1	EQU	$88
__local_main__mbox	EQU	$89
__zpabi_f5__p0_2	EQU	$89
__zpabi_f5__p0_3	EQU	$8A
__zpabi_f5__p1	EQU	$8B
__zpabi_f5__p3_0	EQU	$8C
__zpabi_f5__p3_1	EQU	$8D
__local_f0__1	EQU	$8E
__zpabi_f5__py	EQU	$8E
__local_f2__0	EQU	$8F
__local_f0__7	EQU	$94
__local_f2__it_1	EQU	$94
__local_f0__8	EQU	$95
__local_f2__it_0	EQU	$95
__local_f0__pp	EQU	$96
__local_f2__l2	EQU	$96
__local_f0__9	EQU	$97
__local_f2__6	EQU	$98
__local_f2__7	EQU	$99
__local_f2__8	EQU	$9A
__local_f2__9	EQU	$9B
__local_f2__10	EQU	$9C
__local_f2__11	EQU	$9D
__local_f2__12	EQU	$9E
__local_f2__13	EQU	$9F
__local_f2__14	EQU	$A0
__local_f2__15	EQU	$A1
__local_f2__box4	EQU	$A2
__local_f2__t0	EQU	$A4
__local_f4__compound_literal_1	EQU	$A8
__local_f4__compound_literal_0	EQU	$A9
__local_f4__l1	EQU	$AA
__local_f4__0	EQU	$AB
__local_f4__1	EQU	$AC
__local_f4__3	EQU	$AE
__local_f4__4	EQU	$AF
__local_f4__5	EQU	$B0
__local_f4__6	EQU	$B1
__local_f4__7	EQU	$B2
__local_f4__8	EQU	$B3
__local_f4__9	EQU	$B4
__local_f4__pc	EQU	$B5
__local_f4__p1	EQU	$B6
__local_sfwd__k	EQU	$BE
__local_f5__0	EQU	$0200
__local_f5__q	EQU	$0201
__local_f5__ps_1	EQU	$0202
__local_f5__1	EQU	$0203
__local_f5__l0_1	EQU	$0204
__local_f5__l0_0	EQU	$0205
__local_f5__2	EQU	$0206
__local_ssum__t_1	EQU	$020B
__local_ssum__t_0	EQU	$020C
__local_ssum__2	EQU	$020F
__local_ssum__s_0	EQU	$0210
__local_ssum__s_1	EQU	$0211

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__pp_0,__zpabi_f0__pp_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__ps_0,__zpabi_f0__ps_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8,__local_f0__pp,__local_f0__9,__local_f0__10 indirect=false in_cycle=false param_regs=A,X,,,,,S,S
; def f1 params= locals= indirect=false in_cycle=false
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__it_1,__local_f2__it_0,__local_f2__l2,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__14,__local_f2__15,__local_f2__box4,__local_f2__17,__local_f2__t0,__local_f2__19,__local_f2__20 indirect=false in_cycle=false nz=true
; def f4 params=__zpabi_f4__0_0,__zpabi_f4__0_1,__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1,__zpabi_f4__p2,__zpabi_f4__pc locals=__local_f4__compound_literal_2,__local_f4__compound_literal_1,__local_f4__compound_literal_0,__local_f4__l1,__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__8,__local_f4__9,__local_f4__pc,__local_f4__p1,__local_f4__10,__local_f4__11,__local_f4__12,__local_f4__13,__local_f4__14,__local_f4__15,__local_f4__16 indirect=false in_cycle=false param_regs=,,,,,,A,,C
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p0_2,__zpabi_f5__p0_3,__zpabi_f5__p1,__zpabi_f5__p2,__zpabi_f5__p3_0,__zpabi_f5__p3_1,__zpabi_f5__py,__zpabi_f5__ps_0,__zpabi_f5__ps_1 locals=__local_f5__0,__local_f5__q,__local_f5__ps_1,__local_f5__1,__local_f5__l0_1,__local_f5__l0_0,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5,__local_f5__6 indirect=false in_cycle=false param_regs=,,,,,A,,,,S,S carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__mbox,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s_0,__local_ssum__s_1,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call f1 -> f5
; call f1 -> rec
; call f2 -> f4
; call f2 -> f5
; call f4 -> f5
; call f4 -> sfwd
; call f4 -> ssum
; call f5 -> sfwd
; call f5 -> ssum
; call main -> f0
; call rec -> rec
; call sfwd -> ssum
; share member=f4:__zpabi_f4__p0_0,__zpabi_f4__p0_1 holder=f2 live=f2:f4 forward=f2>f4 writer=f2
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item rec section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f4@run0 section=.text local=true zero=false
; item f5@str0 section=.text local=true zero=false merge=true
; item f2 section=.text local=false zero=false
; item f2@run1 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$40,$00,$00,$00 weight=29
; runtime hargs_size=32 hargs_need=20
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
   BNE   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_sfwd__k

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
   LDA   __local_ssum__s_0
   STA   DPTR
   LDA   __local_ssum__s_1
   STA   DPTR+1
   LDA   (DPTR),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   JSR   inline_str_ret
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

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

   JSR   inline_str_arg
   STA   __local_f5__q
   STX   __local_f5__ps_1
   LDA   __zpabi_f5__p3_0
   CLC
   ADC   __zpabi_f5__p3_0
   STA   __local_f5__1
   LDA   __zpabi_f5__p3_1
   ADC   __zpabi_f5__p3_1
   STA   __local_f5__0
   LDA   __zpabi_f5__py
   CLC
   ADC   __local_f5__1
   STA   __local_f5__1
   LDA   #$00
   ADC   __local_f5__0
   STA   __local_f5__0
   LDA   __zpabi_f5__p3_0
   CLC
   ADC   __local_f5__1
   STA   __local_f5__l0_0
   LDA   __zpabi_f5__p3_1
   ADC   __local_f5__0
   STA   __local_f5__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f5@rot@1:
   LDA   __local_f5__l0_0
   CLC
   ADC   __local_f5__0
   STA   __local_f5__l0_0
   BCC   .carry_inc@2
   INC   __local_f5__l0_1
.carry_inc@2:
   INC   __local_f5__q
   BNE   .loop@1_start
   INC   __local_f5__ps_1
.loop@1_start:
   LDA   __local_f5__q
   STA   DPTR
   LDA   __local_f5__ps_1
   STA   DPTR+1
   LDA   (DPTR),Y
   STA   __local_f5__0
   BNE   .f5@rot@1
   LDA   g0
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   STA   __local_f5__1
   STX   __local_f5__ps_1
   LDA   __zpabi_f5__p3_0
   ORA   __zpabi_f5__p3_1
   BEQ   .lnot_true@1
   LDA   #$00
   BEQ   .lnot_end@2
.lnot_true@1:
   LDA   #$01
.lnot_end@2:
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   STA   __local_f5__q
   STX   __local_f5__0
   LDA   __local_f5__1
   EOR   __local_f5__q
   STA   __local_f5__q
   LDA   __local_f5__ps_1
   EOR   __local_f5__0
   STA   __local_f5__0
   LDA   __local_f5__l0_0
   CLC
   ADC   __local_f5__q
   STA   __local_f5__2
   LDA   __local_f5__l0_1
   ADC   __local_f5__0
   STA   __local_f5__l0_0
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   TAX
   PHA
   STA   __local_f5__q
   AND   #$7F
   STA   __local_f5__0
   LDA   __local_f5__2
   CLC
   SBC   __zpabi_f5__p3_0
   LDA   __local_f5__l0_0
   SBC   #$00
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_f5__q
   SBC   #$00
   LDA   __local_f5__0
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f5__0
   JSR   inline_str_ret
   LDA   __local_f5__0
   CMP   #$01
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__p1
   LDA   #$00
   ROL
   STA   __local_f4__pc
   LDA   g0+3
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_f4__compound_literal_0
   STA   __local_f4__compound_literal_1
   AND   #$7F
   STA   __zpabi_f5__p0_0
   LDA   g1
   SEC
   SBC   g0
   TAY
   LDA   g1+1
   SBC   g0+1
   TAX
   LDA   g1+2
   SBC   g0+2
   PHA
   LDA   g1+3
   SBC   g0+3
   STA   __local_f4__l1
   LDA   g1+4
   SBC   __local_f4__compound_literal_0
   STA   __local_f4__compound_literal_0
   LDA   g1+5
   SBC   __local_f4__compound_literal_1
   STA   __local_f4__compound_literal_1
   LDA   g1+6
   SBC   __zpabi_f5__p0_0
   STA   __zpabi_f5__p0_0
   TYA
   STA   __local_f4__9
   TXA
   STA   __local_f4__8
   PLA
   STA   __local_f4__7
   LDA   __local_f4__l1
   STA   __local_f4__6
   LDA   __local_f4__compound_literal_0
   STA   __local_f4__5
   LDA   __local_f4__compound_literal_1
   STA   __local_f4__4
   LDA   __zpabi_f5__p0_0
   AND   #$7F
   STA   __local_f4__3
   LDA   g0+3
   BNE   .thread@0
   LDA   g0+2
   BNE   .thread@0
   LDA   g0+1
   CMP   #$7F
   BNE   .thread@0
   LDA   g0
   CMP   #$FF
   BEQ   .cmp_true@7
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
   STA   __local_f4__1
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
   TAY
   TAX
   PHA
   STA   __local_f4__compound_literal_1
   AND   #$7F
   STA   __zpabi_f5__p0_0
   LDA   __local_f4__1
   CMP   __local_f4__9
   LDA   #$00
   SBC   __local_f4__8
   TYA
   SBC   __local_f4__7
   TXA
   SBC   __local_f4__6
   PLA
   SBC   __local_f4__5
   LDA   __local_f4__compound_literal_1
   SBC   __local_f4__4
   LDA   __zpabi_f5__p0_0
   SBC   __local_f4__3
   LDA   #$00
   ROL
   STA   __local_f4__4
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   CLC
   ADC   g0
   STA   __local_f4__compound_literal_1
   INY
   LDA   (__zpabi_f4__pp_0),Y
   ADC   g0+1
   STA   (__zpabi_f4__pp_0),Y
   LDA   __local_f4__compound_literal_1
   DEY
   STA   (__zpabi_f4__pp_0),Y
   LDA   __local_f4__pc
   BEQ   .cond_else@1
   LDA   g1
   JMP   .cond_end@2
.cond_else@1:
   LDA   #$01
.cond_end@2:
   STA   __local_f4__0
   LDA   #$FF
   CLC
   ADC   __local_f4__0
   STA   __local_f4__0
   JSR   f4@run0
   BEQ   .and_false@3
   LDA   __local_f4__p1
   BEQ   .and_false@3
   LDA   #$01
   BNE   .and_end@4
.and_false@3:
   LDA   #$00
.and_end@4:
   JSR   ssum
   DC.B  $00
   PHA
   LDA   g0
   EOR   #$FF
   JSR   sfwd
   DC.B  $7F, $05, $78, $00
   STA   __local_f4__compound_literal_1
   PLA
   EOR   __local_f4__compound_literal_1
   CLC
   ADC   __local_f4__0
   STA   __local_f4__0
   PHP
   SEI
   LDA   __local_f4__p1
   CMP   __zpabi_f4__p0_0
   LDA   #$00
   SBC   __zpabi_f4__p0_1
   LDA   #$00
   ROL
   STA   __zpabi_f5__p0_0
   LDA   #$00
   BPL   .sx_done@15
   LDA   #$FF
.sx_done@15:
   STA   __zpabi_f5__p0_2
   STA   __zpabi_f5__p0_3
   SEC
   LDA   #$00
   SBC   __local_f4__0
   STA   __zpabi_f5__p1
   LDA   #$00
   STA   __zpabi_f5__p0_1
   LDA   __local_f4__4
   STA   __zpabi_f5__p3_0
   LDA   #$00
   STA   __zpabi_f5__p3_1
   LDA   __zpabi_f4__p0_0
   STA   __zpabi_f5__py
   LDA   #$00
   JSR   f5@str0
   BCC   .if_else@6
   LDA   __local_f4__4
   CLC
   ADC   #$03
   JMP   .if_end@5
.if_else@6:
   LDA   __local_f4__4
   EOR   #$05
.if_end@5:
   STA   __local_f4__l1
   PLP
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__compound_literal_1
   INY
   LDA   (__zpabi_f4__pp_0),Y
   STA   __zpabi_f5__p0_0
   CMP   __zpabi_f5__p0_0
   BNE   .and_false@7
   LDA   __local_f4__compound_literal_1
   CMP   __local_f4__compound_literal_1
   BNE   .and_false@7
   LDA   __zpabi_f4__p0_0
   ORA   __zpabi_f4__p0_1
   BEQ   .and_false@7
   LDA   #$01
   BNE   .and_end@8
.and_false@7:
   LDA   #$00
.and_end@8:
   STA   __local_f4__compound_literal_0
   LDA   __local_f4__l1
   CMP   #$01
   LDA   #$00
   ROL
   STA   __zpabi_f5__p0_0
   LDA   #$00
   BNE   .cmp_true@16
   LDA   __zpabi_f5__p0_0
   CMP   __local_f4__l1
   BNE   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   STA   (__zpabi_f4__0_0),Y
   LDA   __local_f4__compound_literal_0
   DEY
   STA   (__zpabi_f4__0_0),Y
   LDA   #$00
   LDY   #$02
   STA   (__zpabi_f4__0_0),Y
   RTS

f4@run0:
   SUBROUTINE

   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   ORA   g1+4
   ORA   g1+5
   ORA   g1+6
   RTS

f5@str0:
   SUBROUTINE

   JSR   f5
   DC.B  $48, $45, $4C, $4C, $4F, $00
   RTS

f2:
   SUBROUTINE

   JSR   f2@run1
   BEQ   .and_false@9
   JSR   f4@run0
   BEQ   .and_false@9
   LDA   #$01
   BNE   .and_end@10
.and_false@9:
   LDA   #$00
.and_end@10:
   LDY   #$00
   CMP   g1
   TYA
   SBC   g1+1
   TYA
   SBC   g1+2
   TYA
   SBC   g1+3
   TYA
   SBC   g1+4
   TYA
   SBC   g1+5
   TYA
   SBC   g1+6
   TYA
   ROL
   STA   __local_f2__15
   TYA
   BPL   .sx_done@20
   LDA   #$FF
.sx_done@20:
   STA   __local_f2__14
   STA   __local_f2__13
   JSR   f4@run0
   BNE   .or_true@11
   JSR   f2@run1
   BNE   .or_true@11
   TYA
   JMP   .or_end@12
.or_true@11:
   LDA   #$01
.or_end@12:
   STA   __local_f2__12
   TYA
   STA   __local_f2__11
   STY   __local_f2__10
   STY   __local_f2__9
   STY   __local_f2__8
   STY   __local_f2__7
   STA   __local_f2__6
   LDA   g0
   STA   __local_f2__l2
   LDA   __local_f2__15
   ORA   #$01
   STA   HARGS+4
   LDA   __local_f2__15
   STA   HARGS
   LDA   __local_f2__14
   STA   HARGS+2
   STA   HARGS+3
   TYA
   STA   HARGS+1
   STA   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
   LDA   g0+3
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   __zpabi_f4__p2
   TAY
   AND   #$7F
   TAX
   LDA   g0
   CMP   g1
   LDA   g0+1
   SBC   g1+1
   LDA   g0+2
   SBC   g1+2
   LDA   g0+3
   SBC   g1+3
   LDA   __zpabi_f4__p2
   SBC   g1+4
   TYA
   SBC   g1+5
   TXA
   SBC   g1+6
   LDA   #$00
   ROL
   TAY
   LDA   #$00
   CMP   __local_f2__15
   ROL
   STA   __zpabi_f5__p3_0
   LDA   __local_f2__15
   STA   __zpabi_f5__p0_0
   LDA   #$00
   STA   __zpabi_f5__p0_1
   LDA   __local_f2__14
   STA   __zpabi_f5__p0_2
   LDA   __local_f2__13
   STA   __zpabi_f5__p0_3
   LDA   HARGS+8
   STA   __zpabi_f5__p1
   LDA   #$00
   STA   __zpabi_f5__p3_1
   LDA   g0
   STA   __zpabi_f5__py
   TYA
   JSR   f5
   DC.B  $00
   LDA   #$00
   ROL
   STA   __local_f2__0
   LDA   __local_f2__15
   EOR   __local_f2__0
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__box4+1
   LDA   __local_f2__12
   STA   __zpabi_f4__p0_0
   LDA   __local_f2__11
   STA   __zpabi_f4__p0_1
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@2_start:
   LDA   __local_f2__it_0
   CMP   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@23
   EOR   #$80
.jcmp_novf@23:
   BPL   .loop@2_break
   LDA   __local_f2__12
   ORA   __local_f2__11
   ORA   __local_f2__10
   ORA   __local_f2__9
   ORA   __local_f2__8
   ORA   __local_f2__7
   ORA   __local_f2__6
   BEQ   .and_false@13
   JSR   f2@run1
   BEQ   .and_false@13
   LDA   #$01
   BNE   .and_end@14
.and_false@13:
   LDA   #$00
.and_end@14:
   STA   __zpabi_f4__p2
   LDA   #<__local_f2__t0
   STA   __zpabi_f4__0_0
   LDA   #>__local_f2__t0
   STA   __zpabi_f4__0_1
   LDA   #<__local_f2__box4
   STA   __zpabi_f4__pp_0
   LDA   #>__local_f2__box4
   STA   __zpabi_f4__pp_1
   LDA   #$FD
   CLC
   JSR   f4
   LDA   __local_f2__t0
   CLC
   ADC   __local_f2__t0+1
   CLC
   ADC   __local_f2__it_0
   CLC
   ADC   __local_f2__l2
   STA   __local_f2__l2
   INC   __local_f2__it_0
   BNE   .loop@2_start
   INC   __local_f2__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   __local_f2__12
   RTS

f2@run1:
   SUBROUTINE

   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   RTS

f1:
   SUBROUTINE

   ; prologue: 11 arg bytes, 7 local bytes, 7 callee-saved bytes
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

   LDY   #$13
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $82
   LDY   #$13
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0D
   LDA   (FP),Y
   CMP   #$07
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@24
   EOR   #$80
.cmp_novf@24:
   ASL
   LDA   $82
   ADC   #$00
   STA   $80
   BCC   .carry_inc@3
   INC   $81
.carry_inc@3:
   LDY   #$13
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$13
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$01
   STA   (DPTR),Y
   PHP
   SEI
   LDA   g0
   AND   #$07
   TAX
   LDA   #$03
   STA   $8F
   LDA   #$00
   STA   $90
   CPX   #$00
   BEQ   .shift_done@26
.shift_loop@25:
   ASL   $8F
   ROL   $90
   DEX
   BNE   .shift_loop@25
.shift_done@26:
   LDA   $90
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   $85
   STA   $84
   LDY   #$0E
   LDA   (FP),Y
   BMI   .sx_neg@29
   LDA   #$00
   BEQ   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   $81
   STA   $80
   LDA   g0+3
   CMP   $80
   BNE   .thread@1
   LDA   g0+2
   CMP   $81
   BNE   .thread@1
   LDA   g0+1
   CMP   (FP),Y
   BNE   .thread@1
   LDA   g0
   DEY
   CMP   (FP),Y
   BEQ   .cmp_true@31
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   STA   $83
   LDY   #$0F
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@15
   LDA   #$00
   BEQ   .or_end@16
.or_true@15:
   LDA   #$01
.or_end@16:
   STA   $82
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$13
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   #$00
   LDY   #$12
   CMP   (FP),Y
   BNE   .cmp_end@35
   DEY
   CMP   (FP),Y
   BNE   .cmp_end@35
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$10
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0F
   CMP   (FP),Y
   BEQ   .cmp_true@34
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@35
.cmp_true@34:
   LDA   #$01
.cmp_end@35:
   STA   __zpabi_f5__py
   LDA   $8F
   STA   __zpabi_f5__p0_0
   LDA   $90
   STA   __zpabi_f5__p0_1
   LDA   $85
   STA   __zpabi_f5__p0_2
   LDA   $84
   STA   __zpabi_f5__p0_3
   LDA   $83
   STA   __zpabi_f5__p1
   LDA   $81
   STA   __zpabi_f5__p3_0
   LDA   $80
   STA   __zpabi_f5__p3_1
   LDA   $82
   JSR   f5@str0
   LDA   #$00
   ROL
   STA   $80
   BEQ   .if_else@18
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   #$03
   STA   $86
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   $85
   LDA   #$00
   ADC   #$00
   STA   $84
   LDA   #$00
   ADC   #$00
   STA   $83
   LDA   #$00
   ADC   #$00
   STA   $82
   LDA   #$00
   ADC   #$00
   STA   $81
   LDA   #$00
   ADC   #$00
   STA   $80
   LDA   $86
   STA   $C6
   LDA   $85
   STA   $C5
   LDA   $84
   STA   $C4
   LDA   $83
   STA   $C3
   LDA   $82
   STA   $C2
   LDA   $81
   STA   $C1
   LDA   $80
   AND   #$07
   JMP   .if_end@17
.if_else@18:
   LDY   #$0B
   LDA   (FP),Y
   EOR   #$05
   STA   $C6
   INY
   LDA   (FP),Y
   STA   $C5
   LDA   #$00
   STA   $C4
   LDY   #$00
   STY   $C3
   STY   $C2
   STY   $C1
.if_end@17:
   STA   $C0
   PLP
   LDA   g1
   ORA   #$01
   STA   HARGS+8
   LDX   #$05
.f1@reroll@0:
   LDA   g1+1,X
   STA   HARGS+9,X
   DEX
   BPL   .f1@reroll@0
   LDA   $C6
   STA   HARGS
   LDA   $C5
   STA   HARGS+1
   LDA   $C4
   STA   HARGS+2
   LDA   $C3
   STA   HARGS+3
   LDA   $C2
   STA   HARGS+4
   LDA   $C1
   STA   HARGS+5
   LDA   $C0
   STA   HARGS+6
   LDA   #$00
   STA   HARGS+7
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   STA   $81
   LDA   HARGS+17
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
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   $81
   STA   $80
   INY
   LDA   (FP),Y
   LDY   #$0D
   ORA   (FP),Y
   STA   $83
   LDY   #$10
   LDA   (FP),Y
   LDY   #$0E
   ORA   (FP),Y
   STA   $82
   LDY   #$11
   LDA   (FP),Y
   ORA   $81
   STA   $81
   INY
   LDA   (FP),Y
   ORA   $80
   ORA   $81
   ORA   $82
   ORA   $83
   BEQ   .cmp_end@39
   LDA   #$01
.cmp_end@39:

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
   CLC
   LDA   FP
   ADC   #$14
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

f0:
   SUBROUTINE

   STA   __local_f0__pp
   STX   __local_f0__9
   LDY   #$00
   LDA   (__local_f0__pp),Y
   STA   __local_f0__8
   INY
   LDA   (__local_f0__pp),Y
   STA   __local_f0__7
   LDA   g0+3
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __local_f0__1
   AND   #$7F
   CMP   g1+6
   BNE   .cmp_true@42
   LDA   __local_f0__1
   CMP   g1+5
   BNE   .cmp_true@42
   CMP   g1+4
   BNE   .cmp_true@42
   LDA   g0+3
   CMP   g1+3
   BNE   .cmp_true@42
   LDA   g0+2
   CMP   g1+2
   BNE   .cmp_true@42
   LDA   g0+1
   CMP   g1+1
   BNE   .cmp_true@42
   LDA   g0
   CMP   g1
   BNE   .cmp_true@42
   LDA   #$00
   BEQ   .cmp_end@43
.cmp_true@42:
   LDA   #$01
.cmp_end@43:
   CLC
   ADC   __local_f0__8
   BCC   .carry_inc@4
   INC   __local_f0__7
.carry_inc@4:
   DEY
   STA   (__local_f0__pp),Y
   LDA   __local_f0__7
   INY
   STA   (__local_f0__pp),Y
   LDA   g0
   CMP   g0
   LDA   g0+1
   SBC   g0+1
   LDA   g0+2
   SBC   g0+2
   LDA   g0+3
   SBC   g0+3
   BVC   .cmp_novf@45
   EOR   #$80
.cmp_novf@45:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f0__1
   LDA   #$00
   CLC
   SBC   g1
   LDA   #$00
   SBC   g1+1
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   LDA   #$00
   SBC   g1+4
   LDA   #$00
   SBC   g1+5
   LDA   #$00
   SBC   g1+6
   LDA   #$00
   ROL
   AND   #$07
   TAX
   BEQ   .shift_done@47
.shift_loop@46:
   ASL   __local_f0__1
   DEX
   BNE   .shift_loop@46
.shift_done@47:
   JSR   inline_str_ret
   LDA   __local_f0__1
   RTS

main:
   SUBROUTINE

   LDA   #$05
   STA   __local_main__mbox
   LDA   #$00
   STA   __local_main__mbox+1
   LDA   #$AA
   STA   __zpabi_f0__p0_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   LDX   #>__local_main__mbox
   LDA   #<__local_main__mbox
   JSR   f0
   DC.B  $00
   TAY
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   g0+1
   EOR   g1+1
   STA   __local_main__2
   LDA   g0+2
   EOR   g1+2
   STA   __local_main__1
   LDA   g0+3
   EOR   g1+3
   STA   __local_main__0
   TYA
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
   TAY
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   TYA
   RTS

g1:
   DC.B  $A8
   DS.B  6

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   LDA   #$40
   STA   g0
   RTS
