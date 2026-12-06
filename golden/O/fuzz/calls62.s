SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=false
; def f1 params= locals= indirect=false in_cycle=false
; def f3 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; call f0 -> f1
; call f0 -> f3
; call f0 -> rec
; call f1 -> f3
; call f1 -> rec
; call f3 -> rec
; call main -> f0
; call rec -> rec
; item rec section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$76 weight=45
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

f3:
   SUBROUTINE

   ; prologue: 0 arg bytes, 5 local bytes, 5 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$06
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
   CLC
   SBC   g0
   LDA   #$00
   ROL
   STA   $C4
   LDA   g0
   BNE   .or_true@1
   LDA   $C4
   BEQ   .vthread@0
.or_true@1:
   LDA   $C4
.vthread@0:
   SEC
   SBC   g0
   LDA   #$00
   ROL
   STA   $80
   SEC
   LDA   #$00
   SBC   $80
   STA   $C3
   LDA   #$00
   SBC   #$00
   STA   $C2
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   $C1
   STA   $C0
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
   LDA   #$9C
   INY
   STA   (SSP),Y
   LDA   #$63
   INY
   STA   (SSP),Y
   JSR   rec
   STA   $81
   STX   $80
   LDA   $C3
   ORA   $C2
   ORA   $C1
   ORA   $C0
   BNE   .or_true@3
   LDA   $C4
   BNE   .or_true@3
   LDA   #$00
   STA   $83
   JMP   .or_end@4
.or_true@3:
   LDA   #$01
   STA   $83
.or_end@4:
   LDA   $C3
   CLC
   ADC   $81
   STA   $81
   LDA   $C2
   ADC   $80
   STA   $80
   LDA   $83
   CLC
   SBC   $81
   LDA   #$00
   SBC   $80
   LDA   #$00
   ROL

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
   CLC
   LDA   FP
   ADC   #$07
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

   ; prologue: 2 arg bytes, 19 local bytes, 17 callee-saved bytes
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

   LDA   g0
   CLC
   SBC   g0
   LDA   #$00
   ROL
   STA   $C2
   LDA   #$00
   STA   $80
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   HARGS+2
   STA   HARGS+3
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $C1
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $C0
   LDA   $C2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$FF
   STY   HARGS+4
   STA   HARGS+5
   INY
   STY   HARGS+6
   STA   HARGS+7
   JSR   udivmod32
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
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$00
   LDY   #$12
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   $C2
   ORA   #$03
   STA   $D0
   BMI   .sx_neg@5
   LDA   #$00
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   $80
   LDA   $D0
   ORA   #$01
   STA   HARGS+2
   LDA   $80
   STA   HARGS+3
   LDA   #$02
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   STA   $CF
   LDA   HARGS+5
   STA   $CE
   LDA   #$00
   STA   $CD
   STA   $CC
   STA   $CB
   STA   $CA
   STA   $C9
   LDY   #$00
   STY   $C8
.loop@1_start:
   LDA   $C9
   SEC
   SBC   #$03
   LDA   $C8
   SBC   #$00
   BVC   .jcmp_novf@7
   EOR   #$80
.jcmp_novf@7:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   g0
   STA   $87
   STA   $82
   LDA   #$00
   BPL   .sx_done@9
   LDA   #$FF
.sx_done@9:
   STA   $81
   STA   $80
   LDA   $CA
   CMP   $80
   BNE   .cmp_true@10
   LDA   $CB
   CMP   $81
   BNE   .cmp_true@10
   LDA   $CC
   BNE   .cmp_true@10
   LDA   $CD
   CMP   $82
   BNE   .cmp_true@10
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   $86
   LDA   #$00
   BPL   .sx_done@14
   LDA   #$FF
.sx_done@14:
   STA   $81
   STA   $80
   LDA   $CD
   SEC
   SBC   $CD
   STA   $C7
   LDA   $CC
   SBC   $CC
   STA   $C6
   LDA   $CB
   SBC   $CB
   STA   $C5
   LDA   $CA
   SBC   $CA
   STA   $C4
   CLC
   LDA   FP
   ADC   #$12
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   $C7
   ORA   $C6
   ORA   $C5
   ORA   $C4
   BEQ   .i0_and_false@5
   LDA   #$01
   STA   $83
   JMP   .i0_and_end@6
.i0_and_false@5:
   LDA   #$00
   STA   $83
.i0_and_end@6:
   LDA   $86
   ORA   $81
   ORA   $80
   BEQ   .i0_and_false@7
   LDA   $87
   BEQ   .i0_and_false@7
   LDA   #$01
   STA   $81
   JMP   .i0_and_end@8
.i0_and_false@7:
   LDA   #$00
   STA   $81
.i0_and_end@8:
   LDA   $83
   SEC
   SBC   $81
   LDA   #$00
   SBC   #$00
   LDA   #$00
   ROL
   STA   $C3
   LDA   $84
   STA   DPTR
   LDA   $85
   STA   DPTR+1
   LDY   #$00
   LDA   ($84),Y
   STA   $83
   INY
   LDA   ($84),Y
   STA   $82
   LDA   $C7
   STA   $81
   LDA   $C6
   STA   $80
   LDA   $83
   CLC
   ADC   $81
   STA   $81
   LDA   $82
   ADC   $80
   STA   $80
   STA   ($84),Y
   LDA   $81
   DEY
   STA   ($84),Y
   LDA   #$00
   STA   $C2
   STA   $C1
   STY   $C0
.i0_loop@0_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@15
   EOR   #$80
.jcmp_novf@15:
   BPL   .i0_loop@0_break
   JSR   f3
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
   BNE   .i0_loop@0_start
   INC   $C0
   JMP   .i0_loop@0_start
.i0_loop@0_break:
   LDA   g0
   CLC
   ADC   $C3
   STA   g0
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
   LDA   $CF
   INY
   STA   (SSP),Y
   LDA   $CE
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   $D0
   AND   #$07
   STA   HARGS+4
   LDA   $C7
   STA   HARGS
   LDA   $C6
   STA   HARGS+1
   LDA   $C5
   STA   HARGS+2
   LDA   $C4
   STA   HARGS+3
   JSR   asl32
   LDA   HARGS+5
   STA   HARGS
   LDA   HARGS+6
   STA   HARGS+1
   LDA   HARGS+7
   STA   HARGS+2
   LDA   HARGS+8
   STA   HARGS+3
   LDA   $C3
   AND   #$07
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   STA   $81
   LDA   HARGS+6
   STA   $80
   LDA   $81
   CLC
   ADC   $C9
   STA   $81
   LDA   $80
   ADC   $C8
   STA   $80
   LDA   $CD
   CLC
   ADC   $81
   STA   $CD
   LDA   $CC
   ADC   $80
   STA   $CC
   BCC   .carry_inc@0
   INC   $CB
   BNE   .carry_inc@0
   INC   $CA
.carry_inc@0:
   INC   $C9
   BEQ   .lb_skip@0
   JMP   .loop@1_start
.lb_skip@0:
   INC   $C8
   JMP   .loop@1_start
.loop@1_break:
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$16
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   $80

   ; epilogue
   PHA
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
   CLC
   LDA   FP
   ADC   #$17
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$14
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

   ; prologue: 6 arg bytes, 6 local bytes, 4 callee-saved bytes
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

   LDY   #$09
   LDA   (FP),Y
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   $80
   LDY   #$0D
   LDA   (FP),Y
   CMP   $80
   BNE   .cmp_true@18
   DEY
   LDA   (FP),Y
   LDY   #$09
   CMP   (FP),Y
   BNE   .cmp_true@18
   LDA   #$00
   BEQ   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   STA   $86
   LDA   #$00
   BPL   .sx_done@22
   LDA   #$FF
.sx_done@22:
   STA   $85
   STA   $84
   LDY   #$0E
   LDA   (FP),Y
   CLC
   LDY   #$0C
   ADC   (FP),Y
   STA   $83
   LDA   #$00
   INY
   ADC   (FP),Y
   STA   $82
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   $81
   STA   $80
   LDA   $86
   CLC
   ADC   $83
   STA   $C0
   LDA   #$00
   ADC   $82
   STA   $C3
   LDA   $85
   ADC   $81
   STA   $C2
   LDA   $84
   ADC   $80
   STA   $C1
   JSR   f3
   STA   $80
   LDA   $C0
   EOR   $80
   STA   $C0
   LDA   $C3
   STA   $80
   LDA   g0
   CLC
   ADC   $C0
   STA   g0
   LDA   $C0
   LDY   #$05
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$05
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
   JSR   f1
   STA   $80
   LDY   #$05
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   LDA   $C0
   EOR   $80
   CLC
   ADC   $81
   STA   $80
   CLC
   ADC   g0
   STA   g0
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
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   rec
   LDY   #$0B
   LDA   (FP),Y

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
   CLC
   LDA   FP
   ADC   #$0E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$07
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

   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$FE
   LDY   #$01
   STA   (SSP),Y
   LDA   #$96
   INY
   STA   (SSP),Y
   LDA   #$2B
   INY
   STA   (SSP),Y
   LDA   #$08
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$D5
   INY
   STA   (SSP),Y
   JSR   f0
   EOR   g0
   LDX   #$00
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$76
   STA   g0
   RTS
