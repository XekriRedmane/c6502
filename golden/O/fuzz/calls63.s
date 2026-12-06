SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_main__0	EQU	$80
__zpabi_f4__0_0	EQU	$80
__local_main__1	EQU	$81
__zpabi_f4__0_1	EQU	$81
__local_main__2	EQU	$82
__zpabi_f4__pp_0	EQU	$82
__local_main__3	EQU	$83
__zpabi_f4__pp_1	EQU	$83
__local_main__4	EQU	$84
__zpabi_f4__p2	EQU	$84
__local_main__5	EQU	$85
__zpabi_f4__p0_0	EQU	$85
__local_main__6	EQU	$86
__zpabi_f4__p0_1	EQU	$86
__zpabi_f5__p0_0	EQU	$87
__zpabi_f5__p0_1	EQU	$88
__zpabi_f5__p0_2	EQU	$89
__zpabi_f5__p0_3	EQU	$8A
__zpabi_f5__p1	EQU	$8B
__zpabi_f5__p3_0	EQU	$8C
__zpabi_f5__p3_1	EQU	$8D
__zpabi_f5__py	EQU	$8E
__local_f2__t0_1	EQU	$8F
__local_f2__t0_0	EQU	$90
__local_f2__1	EQU	$92
__local_f2__2	EQU	$93
__local_f2__it_1	EQU	$94
__local_f2__it_0	EQU	$95
__local_f2__l2	EQU	$96
__local_f2__4	EQU	$98
__local_f2__5	EQU	$99
__local_f2__6	EQU	$9A
__local_f2__7	EQU	$9B
__local_f2__8	EQU	$9C
__local_f2__9	EQU	$9D
__local_f2__10	EQU	$9E
__local_f2__11	EQU	$9F
__local_f2__12	EQU	$A0
__local_f2__13	EQU	$A1
__local_f2__box4	EQU	$A2
__local_f2__addr_%124	EQU	$A4
__local_f4__compound_literal_1	EQU	$A8
__local_f4__compound_literal_0	EQU	$A9
__local_f4__l1	EQU	$AA
__local_f4__0	EQU	$AB
__local_f4__1	EQU	$AC
__local_f4__2	EQU	$AD
__local_f4__3	EQU	$AE
__local_f4__4	EQU	$AF
__local_f4__5	EQU	$B0
__local_f4__6	EQU	$B1
__local_f4__7	EQU	$B2
__local_f4__8	EQU	$B3
__local_f4__9	EQU	$B4
__local_f4__p1	EQU	$B5
__local_f5__0	EQU	$B7
__local_f5__1	EQU	$B8
__local_f5__2	EQU	$B9
__local_f5__3	EQU	$BA
__local_f5__4	EQU	$BB
__local_f5__5	EQU	$BC
__local_f5__6	EQU	$BD

; @zp-link-meta-begin
; def f1 params= locals= indirect=false in_cycle=false
; def f2 params= locals=__local_f2__t0_1,__local_f2__t0_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__it_1,__local_f2__it_0,__local_f2__l2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8,__local_f2__9,__local_f2__10,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__box4,__local_f2__15,__local_f2__addr_%124,__local_f2__17,__local_f2__18 indirect=false in_cycle=false nz=true
; def f4 params=__zpabi_f4__0_0,__zpabi_f4__0_1,__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1,__zpabi_f4__p2 locals=__local_f4__compound_literal_2,__local_f4__compound_literal_1,__local_f4__compound_literal_0,__local_f4__l1,__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7,__local_f4__8,__local_f4__9,__local_f4__p1,__local_f4__10 indirect=false in_cycle=false param_regs=,,,,,,A,
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p0_2,__zpabi_f5__p0_3,__zpabi_f5__p1,__zpabi_f5__p2,__zpabi_f5__p3_0,__zpabi_f5__p3_1,__zpabi_f5__py locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5,__local_f5__6 indirect=false in_cycle=false param_regs=,,,,,A,,, carry=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__mbox,__local_main__12,__local_main__13,__local_main__14 indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; call f1 -> f5
; call f1 -> rec
; call f2 -> f4
; call f2 -> f5
; call f4 -> f5
; call rec -> rec
; share member=f4:__zpabi_f4__p0_0,__zpabi_f4__p0_1 holder=f2 live=f2:f4 forward=f2>f4 writer=f2
; item rec section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f2@run4 section=.text local=true zero=false
; item f2@run3 section=.text local=true zero=false
; item f2@run2 section=.text local=true zero=false
; item f2@run1 section=.text local=true zero=false
; item f2@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=4 at=auto def=true init=$40,$00,$00,$00 weight=25
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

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
   BNE   .inc_done@0
   INX
.inc_done@0:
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
   STA   __local_f5__6
   LDA   __zpabi_f5__p3_1
   ADC   __local_f5__0
   STA   __local_f5__5
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f5__4
   STA   __local_f5__3
   STA   __local_f5__2
   STA   __local_f5__1
   AND   #$7F
   STA   __local_f5__0
   LDA   __local_f5__6
   CLC
   SBC   __zpabi_f5__p3_0
   LDA   __local_f5__5
   SBC   #$00
   LDA   __local_f5__4
   SBC   #$00
   LDA   __local_f5__3
   SBC   #$00
   LDA   __local_f5__2
   SBC   #$00
   LDA   __local_f5__1
   SBC   #$00
   LDA   __local_f5__0
   SBC   #$00
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__p1
   LDA   g0+3
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_f4__compound_literal_0
   STA   __local_f4__compound_literal_1
   AND   #$7F
   STA   __zpabi_f5__p0_0
   LDA   g1
   SEC
   SBC   g0
   STA   __local_f4__2
   LDA   g1+1
   SBC   g0+1
   STA   __local_f4__1
   LDA   g1+2
   SBC   g0+2
   STA   __local_f4__0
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
   LDA   __local_f4__2
   STA   __local_f4__9
   LDA   __local_f4__1
   STA   __local_f4__8
   LDA   __local_f4__0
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
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   __local_f4__1
   LDA   #$00
   BPL   .sx_done@9
   LDA   #$FF
.sx_done@9:
   STA   __local_f4__0
   STA   __local_f4__l1
   STA   __local_f4__compound_literal_0
   STA   __local_f4__compound_literal_1
   LDA   __local_f4__1
   STA   __local_f4__2
   LDA   __local_f4__0
   AND   #$7F
   STA   __zpabi_f5__p0_0
   LDA   __local_f4__2
   SEC
   SBC   __local_f4__9
   LDA   #$00
   SBC   __local_f4__8
   LDA   __local_f4__0
   SBC   __local_f4__7
   LDA   __local_f4__l1
   SBC   __local_f4__6
   LDA   __local_f4__compound_literal_0
   SBC   __local_f4__5
   LDA   __local_f4__compound_literal_1
   SBC   __local_f4__4
   LDA   __zpabi_f5__p0_0
   SBC   __local_f4__3
   LDA   #$00
   ROL
   STA   __local_f4__0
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
   LDA   __local_f4__p1
   SEC
   SBC   __zpabi_f4__p0_0
   LDA   #$00
   SBC   __zpabi_f4__p0_1
   LDA   #$00
   ROL
   STA   __zpabi_f5__p0_0
   LDA   #$00
   BPL   .sx_done@11
   LDA   #$FF
.sx_done@11:
   STA   __zpabi_f5__p0_2
   STA   __zpabi_f5__p0_3
   LDA   #$00
   STA   __zpabi_f5__p0_1
   LDA   #$01
   STA   __zpabi_f5__p1
   LDA   __local_f4__0
   STA   __zpabi_f5__p3_0
   LDA   #$00
   STA   __zpabi_f5__p3_1
   LDA   __zpabi_f4__p0_0
   STA   __zpabi_f5__py
   LDA   #$00
   JSR   f5
   BCC   .if_else@2
   LDA   __local_f4__0
   CLC
   ADC   #$03
   STA   __local_f4__l1
   JMP   .if_end@1
.if_else@2:
   LDA   __local_f4__0
   EOR   #$05
   STA   __local_f4__l1
.if_end@1:
   LDY   #$00
   LDA   (__zpabi_f4__pp_0),Y
   STA   __local_f4__compound_literal_1
   INY
   LDA   (__zpabi_f4__pp_0),Y
   STA   __zpabi_f5__p0_0
   CMP   __zpabi_f5__p0_0
   BNE   .and_false@3
   LDA   __local_f4__compound_literal_1
   CMP   __local_f4__compound_literal_1
   BNE   .and_false@3
   LDA   __zpabi_f4__p0_0
   ORA   __zpabi_f4__p0_1
   BEQ   .and_false@3
   LDA   #$01
   STA   __local_f4__compound_literal_0
   JMP   .and_end@4
.and_false@3:
   LDA   #$00
   STA   __local_f4__compound_literal_0
.and_end@4:
   LDA   __local_f4__l1
   SEC
   SBC   #$01
   LDA   #$00
   ROL
   STA   __zpabi_f5__p0_0
   LDA   #$00
   BNE   .cmp_true@12
   LDA   __zpabi_f5__p0_0
   CMP   __local_f4__l1
   BNE   .cmp_true@12
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   LDY   #$01
   STA   (__zpabi_f4__0_0),Y
   LDA   __local_f4__compound_literal_0
   DEY
   STA   (__zpabi_f4__0_0),Y
   LDA   #$00
   LDY   #$02
   STA   (__zpabi_f4__0_0),Y
   RTS

f2:
   SUBROUTINE

   JSR   f2@run1
   BEQ   .and_false@5
   JSR   f2@run0
   BEQ   .and_false@5
   LDA   #$01
   STA   __local_f2__it_0
   LDA   #$00
   BEQ   .and_end@6
.and_false@5:
   LDA   #$00
   STA   __local_f2__it_0
.and_end@6:
   ORA   #$00
   BPL   .sx_done@16
   LDA   #$FF
.sx_done@16:
   STA   __local_f2__2
   STA   __local_f2__1
   STA   __zpabi_f4__p2
   STA   __local_f2__t0_0
   AND   #$7F
   STA   __local_f2__t0_1
   LDA   __local_f2__it_0
   SEC
   JSR   f2@run3
   LDA   __local_f2__2
   SBC   g1+2
   LDA   __local_f2__1
   JSR   f2@run4
   LDA   __local_f2__t0_0
   SBC   g1+5
   LDA   __local_f2__t0_1
   JSR   f2@run2
   STA   __local_f2__13
   LDA   #$00
   BPL   .sx_done@18
   LDA   #$FF
.sx_done@18:
   STA   __local_f2__12
   STA   __local_f2__11
   JSR   f2@run0
   BNE   .or_true@7
   JSR   f2@run1
   BNE   .or_true@7
   LDA   #$00
   STA   __local_f2__it_0
   JMP   .or_end@8
.or_true@7:
   LDA   #$01
   STA   __local_f2__it_0
   LDA   #$00
.or_end@8:
   ORA   #$00
   BPL   .sx_done@20
   LDA   #$FF
.sx_done@20:
   LDX   __local_f2__it_0
   STX   __local_f2__10
   LDX   #$00
   STX   __local_f2__9
   STA   __local_f2__8
   STA   __local_f2__7
   STA   __local_f2__6
   STA   __local_f2__5
   AND   #$07
   STA   __local_f2__4
   LDA   g0
   STA   __local_f2__l2
   LDA   __local_f2__13
   ORA   #$01
   STA   HARGS+4
   LDA   __local_f2__13
   STA   HARGS
   LDA   __local_f2__12
   STA   HARGS+2
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+5
   LDY   #$00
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
   STA   __local_f2__t0_0
   AND   #$7F
   STA   __local_f2__t0_1
   LDA   g0
   SEC
   SBC   g1
   LDA   g0+1
   SBC   g1+1
   LDA   g0+2
   SBC   g1+2
   LDA   g0+3
   JSR   f2@run4
   LDA   __local_f2__t0_0
   SBC   g1+5
   LDA   __local_f2__t0_1
   JSR   f2@run2
   STA   __local_f2__t0_0
   LDA   #$00
   SEC
   SBC   __local_f2__13
   LDA   #$00
   ROL
   STA   __zpabi_f5__p3_0
   LDA   __local_f2__13
   STA   __zpabi_f5__p0_0
   LDA   #$00
   STA   __zpabi_f5__p0_1
   LDA   __local_f2__12
   STA   __zpabi_f5__p0_2
   LDA   __local_f2__11
   STA   __zpabi_f5__p0_3
   LDA   HARGS+8
   STA   __zpabi_f5__p1
   LDA   #$00
   STA   __zpabi_f5__p3_1
   LDA   g0
   STA   __zpabi_f5__py
   LDA   __local_f2__t0_0
   JSR   f5
   LDA   #$00
   ROL
   STA   __local_f2__t0_1
   LDA   __local_f2__13
   EOR   __local_f2__t0_1
   STA   __local_f2__box4
   LDA   #$00
   STA   __local_f2__box4+1
   LDA   __local_f2__10
   STA   __zpabi_f4__p0_0
   LDA   __local_f2__9
   STA   __zpabi_f4__p0_1
   LDA   #$00
   STA   __local_f2__it_0
   LDY   #$00
   STY   __local_f2__it_1
.loop@0_start:
   LDA   __local_f2__it_0
   SEC
   SBC   #$03
   LDA   __local_f2__it_1
   SBC   #$00
   BVC   .jcmp_novf@23
   EOR   #$80
.jcmp_novf@23:
   BPL   .loop@0_break
   LDA   __local_f2__10
   ORA   __local_f2__9
   ORA   __local_f2__8
   ORA   __local_f2__7
   ORA   __local_f2__6
   ORA   __local_f2__5
   ORA   __local_f2__4
   BEQ   .and_false@9
   JSR   f2@run1
   BEQ   .and_false@9
   LDA   #$01
   STA   __zpabi_f4__p2
   JMP   .and_end@10
.and_false@9:
   LDA   #$00
   STA   __zpabi_f4__p2
.and_end@10:
   LDA   #<__local_f2__addr_%124
   STA   __zpabi_f4__0_0
   LDA   #>__local_f2__addr_%124
   STA   __zpabi_f4__0_1
   LDA   #<__local_f2__box4
   STA   __zpabi_f4__pp_0
   LDA   #>__local_f2__box4
   STA   __zpabi_f4__pp_1
   LDA   #$FD
   JSR   f4
   LDA   __local_f2__addr_%124
   CLC
   ADC   __local_f2__addr_%124+1
   CLC
   ADC   __local_f2__it_0
   CLC
   ADC   __local_f2__l2
   STA   __local_f2__l2
   INC   __local_f2__it_0
   BNE   .loop@0_start
   INC   __local_f2__it_1
   JMP   .loop@0_start
.loop@0_break:
   LDA   __local_f2__10
   RTS

f2@run4:
   SUBROUTINE

   SBC   g1+3
   LDA   __zpabi_f4__p2
   SBC   g1+4
   RTS

f2@run3:
   SUBROUTINE

   SBC   g1
   LDA   #$00
   SBC   g1+1
   RTS

f2@run2:
   SUBROUTINE

   SBC   g1+6
   LDA   #$00
   ROL
   RTS

f2@run1:
   SUBROUTINE

   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   RTS

f2@run0:
   SUBROUTINE

   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   ORA   g1+4
   ORA   g1+5
   ORA   g1+6
   RTS

f1:
   SUBROUTINE

   ; prologue: 11 arg bytes, 0 local bytes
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

   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $82
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $81
   LDY   #$06
   LDA   (FP),Y
   SEC
   SBC   #$07
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@24
   EOR   #$80
.cmp_novf@24:
   ASL
   LDA   #$00
   ROL
   CLC
   ADC   $82
   STA   $80
   BCC   .carry_inc@0
   INC   $81
.carry_inc@0:
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$01
   STA   (DPTR),Y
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
   LDY   #$07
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
   LDY   #$07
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
   LDY   #$08
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@11
   LDA   #$00
   STA   $82
   JMP   .or_end@12
.or_true@11:
   LDA   #$01
   STA   $82
.or_end@12:
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   #$00
   LDY   #$0B
   CMP   (FP),Y
   BNE   .cmp_end@35
   DEY
   CMP   (FP),Y
   BNE   .cmp_end@35
   LDY   #$05
   LDA   (FP),Y
   LDY   #$09
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$04
   LDA   (FP),Y
   LDY   #$08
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
   JSR   f5
   BCC   .if_else@14
   LDY   #$04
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
   AND   #$07
   STA   $80
   JMP   .if_end@13
.if_else@14:
   LDY   #$04
   LDA   (FP),Y
   EOR   #$05
   STA   $86
   INY
   LDA   (FP),Y
   STA   $85
   LDA   #$00
   STA   $84
   LDY   #$00
   STY   $83
   STY   $82
   STY   $81
   STA   $80
.if_end@13:
   LDA   g1
   ORA   #$01
   STA   HARGS+8
   LDA   g1+1
   STA   HARGS+9
   LDA   g1+2
   STA   HARGS+10
   LDA   g1+3
   STA   HARGS+11
   LDA   g1+4
   STA   HARGS+12
   LDA   g1+5
   STA   HARGS+13
   LDA   g1+6
   STA   HARGS+14
   LDA   $86
   STA   HARGS
   LDA   $85
   STA   HARGS+1
   LDA   $84
   STA   HARGS+2
   LDA   $83
   STA   HARGS+3
   LDA   $82
   STA   HARGS+4
   LDA   $81
   STA   HARGS+5
   LDA   $80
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
   LDY   #$07
   LDA   (FP),Y
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   $81
   STA   $80
   LDY   #$08
   LDA   (FP),Y
   LDY   #$06
   ORA   (FP),Y
   STA   $83
   LDY   #$09
   LDA   (FP),Y
   LDY   #$07
   ORA   (FP),Y
   STA   $82
   LDY   #$0A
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
   CLC
   LDA   FP
   ADC   #$0D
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

main:
   SUBROUTINE

   LDA   #$AA
   SEC
   SBC   g1
   STA   __local_main__6
   LDA   #$00
   SBC   g1+1
   STA   __local_main__5
   LDA   #$00
   SBC   g1+2
   STA   __local_main__4
   LDA   #$00
   SBC   g1+3
   STA   __local_main__3
   LDA   #$00
   SBC   g1+4
   STA   __local_main__2
   LDA   #$00
   SBC   g1+5
   STA   __local_main__1
   LDA   #$00
   SBC   g1+6
   AND   #$7F
   STA   __local_main__0
   LDA   __local_main__6
   ORA   __local_main__5
   ORA   __local_main__4
   ORA   __local_main__3
   ORA   __local_main__2
   ORA   __local_main__1
   ORA   __local_main__0
   BNE   .i0_or_true@15
   LDA   g1
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   STA   __local_main__2
   STA   __local_main__1
   STA   __local_main__0
   LDA   g1
   EOR   #$AA
   ORA   __local_main__2
   ORA   __local_main__1
   ORA   __local_main__0
   BEQ   .i0_or_end@16
.i0_or_true@15:
.i0_or_end@16:
   LDA   g0+3
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   __local_main__1
   AND   #$7F
   CMP   g1+6
   BNE   .cmp_true@44
   LDA   __local_main__1
   CMP   g1+5
   BNE   .cmp_true@44
   CMP   g1+4
   BNE   .cmp_true@44
   LDA   g0+3
   CMP   g1+3
   BNE   .cmp_true@44
   LDA   g0+2
   CMP   g1+2
   BNE   .cmp_true@44
   LDA   g0+1
   CMP   g1+1
   BNE   .cmp_true@44
   LDA   g0
   CMP   g1
   BEQ   .vthread@0
.cmp_true@44:
   LDA   g0
.vthread@0:
   SEC
   SBC   g0
   LDA   g0+1
   SBC   g0+1
   LDA   g0+2
   SBC   g0+2
   LDA   g0+3
   SBC   g0+3
   BVC   .cmp_novf@47
   EOR   #$80
.cmp_novf@47:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_main__4
   LDA   #$00
   CLC
   JSR   f2@run3
   LDA   #$00
   SBC   g1+2
   LDA   #$00
   SBC   g1+3
   LDA   #$00
   SBC   g1+4
   LDA   #$00
   SBC   g1+5
   LDA   #$00
   JSR   f2@run2
   AND   #$07
   TAX
   BEQ   .shift_done@49
.shift_loop@48:
   ASL   __local_main__4
   DEX
   BNE   .shift_loop@48
.shift_done@49:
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
   LDA   __local_main__4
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
