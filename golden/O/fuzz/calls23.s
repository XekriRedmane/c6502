SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params= locals= indirect=false in_cycle=false
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params= locals= indirect=true in_cycle=false
; def f4 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call f0 -> f2
; call f1 -> f3
; call f2 -> f3
; call f3 -> rec
; call f4 -> rec
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call rec -> rec
; item rec section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$97 weight=42
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; soft_stack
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

f4:
   SUBROUTINE

   ; prologue: 3 arg bytes, 2 local bytes, 2 callee-saved bytes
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

   LDA   g0
   SEC
   LDY   #$05
   SBC   (FP),Y
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $C1
   LDA   #$00
   BPL   .sx_done@3
   LDA   #$FF
.sx_done@3:
   STA   $83
   STA   $82
   LDA   (FP),Y
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   $86
   STA   $85
   STA   $84
   LDA   g0
   STA   $81
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   $80
   LDA   $81
   ORA   #$01
   STA   $81
   LDA   $80
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   HARGS+6
   STA   HARGS+7
   LDA   $C1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   $83
   STA   HARGS+2
   STA   HARGS+3
   LDA   $81
   STA   HARGS+4
   LDA   $80
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+12
   STA   $83
   LDA   HARGS+13
   STA   $82
   LDA   HARGS+14
   STA   $81
   LDA   HARGS+15
   STA   $80
   LDA   $83
   ORA   #$01
   STA   HARGS+4
   LDA   $82
   STA   HARGS+5
   LDA   $81
   STA   HARGS+6
   LDA   $80
   STA   HARGS+7
   LDY   #$05
   LDA   (FP),Y
   STA   HARGS
   LDA   $86
   STA   HARGS+1
   LDA   $85
   STA   HARGS+2
   LDA   $84
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+8
   STA   $C0
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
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
   LDA   $C0
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   $C0
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   $83
   LDA   $C0
   AND   $C1
   STA   $81
   LDA   #$00
   STA   $82
   LDA   $C1
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   $80
   LDA   $81
   AND   $C1
   STA   $81
   LDA   #$00
   AND   $80
   STA   $80
   LDA   $C0
   CLC
   ADC   $81
   STA   $81
   LDA   $83
   ADC   $80
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $81
   LDA   #$00
   ADC   $80
   STA   $80
   LDA   $C1
   CLC
   ADC   $81
   STA   HARGS+2
   LDA   #$00
   ADC   $80
   STA   HARGS+3
   LDA   $C0
   STA   HARGS
   LDA   $83
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   STA   $80
   LDA   HARGS+5
   STA   $81
   LDA   #$01
   EOR   $80
   STA   $80
   LDA   #$00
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
   TAX
   PLA
   RTS

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$09
   LDY   #$01
   STA   (SSP),Y
   LDA   #$FE
   INY
   STA   (SSP),Y
   LDA   #$36
   INY
   STA   (SSP),Y
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   JMP   (DPTR)

tail_p:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$09
   DEY
   STA   (SSP),Y
   LDA   #$FE
   INY
   STA   (SSP),Y
   LDA   #$36
   INY
   STA   (SSP),Y
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$04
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

bump_v:
   SUBROUTINE

   LDA   tcount
   CLC
   ADC   #$07
   STA   tcount
   RTS

tail_v:
   SUBROUTINE

   JMP   (gv)

f3:
   SUBROUTINE

   ; prologue: 7 arg bytes, 1 local bytes, 1 callee-saved bytes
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

   LDY   #$06
   LDA   (FP),Y
   BMI   .or_true@1
   CMP   #$02
   BCS   .or_true@1
   ORA   #$00
   BMI   .or_true@1
   BEQ   .or_true@1
   LDA   #$00
   BEQ   .or_end@2
.or_true@1:
   LDA   #$01
.or_end@2:
   STA   $84
   ORA   #$00
   BNE   .or_true@3
   LDA   #$00
   BEQ   .or_end@4
.or_true@3:
   LDA   #$01
.or_end@4:
   STA   $80
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   $C0
   LDA   #<f4
   STA   $82
   LDA   #>f4
   STA   $83
   LDA   g0
   STA   $81
   LDY   #$04
   LDA   (FP),Y
   AND   $84
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g0
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $C0
   EOR   $80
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
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   #$00
   LDY   #$05
   CMP   (FP),Y
   BNE   .cmp_end@20
   LDA   #$02
   DEY
   CMP   (FP),Y
   BEQ   .cmp_true@19
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   STA   $82
   LDY   #$04
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+4
   STA   $81
   LDA   HARGS+5
   STA   $80
   LDA   $82
   EOR   $81
   STA   HARGS+8
   LDA   #$00
   EOR   $80
   STA   HARGS+9
   LDA   #$00
   STA   HARGS+10
   STA   HARGS+11

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0A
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

f2:
   SUBROUTINE

   ; prologue: 2 arg bytes, 12 local bytes, 12 callee-saved bytes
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
   LDA   $CA
   INY
   STA   (FP),Y
   LDA   $CB
   INY
   STA   (FP),Y

   LDA   g0
   STA   $CB
   STA   $83
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $82
   LDA   g0
   STA   $81
   BMI   .sx_neg@24
   LDA   #$00
   BEQ   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   STA   $80
   LDA   $83
   AND   $81
   STA   $C9
   LDA   $82
   AND   $80
   STA   $CA
   LDA   $CB
   EOR   #$FF
   AND   #$07
   TAX
   BEQ   .shift_done@29
.shift_loop@28:
   LDA   $CA
   ASL
   ROR   $CA
   ROR   $C9
   DEX
   BNE   .shift_loop@28
.shift_done@29:
   LDA   $CA
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   $C3
   STA   $C2
   LDA   g0
   STA   $C8
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   $C7
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   STA   $C6
   STA   $C5
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0F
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
   ADC   $C9
   STA   $81
   LDA   $80
   ADC   $CA
   STA   $80
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   $CB
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   $C4
   LDA   #$00
   STA   $C1
   DEY
   STY   $C0
.loop@0_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@38
   EOR   #$80
.jcmp_novf@38:
   BMI   .lb_skip@1
   JMP   .loop@0_break
.lb_skip@1:
   LDA   $C8
   EOR   $CB
   STA   $83
   LDA   $C7
   EOR   $C4
   STA   $82
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   #$02
   CMP   $81
   LDA   #$00
   SBC   $80
   BVC   .cmp_novf@39
   EOR   #$80
.cmp_novf@39:
   ASL
   LDA   #$00
   ROL
   STA   $80
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $C9
   INY
   STA   (SSP),Y
   LDA   $CA
   INY
   STA   (SSP),Y
   LDA   $C3
   INY
   STA   (SSP),Y
   LDA   $C2
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   $C0
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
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
   LDA   $C9
   CLC
   ADC   $83
   STA   $C9
   LDA   $CA
   ADC   $82
   STA   $CA
   LDA   $C3
   ADC   $81
   STA   $C3
   LDA   $C2
   ADC   $80
   STA   $C2
   INC   $C1
   BNE   .lb_skip@0
   INC   $C0
.lb_skip@0:
   JMP   .loop@0_start
.loop@0_break:
   LDA   g0
   CLC
   ADC   $C9
   STA   g0
   LDA   #<f4
   STA   $80
   LDA   #>f4
   STA   $81
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C8
   LDY   #$01
   STA   (SSP),Y
   LDA   $CB
   INY
   STA   (SSP),Y
   LDA   $C8
   INY
   STA   (SSP),Y
   LDA   $80
   STA   DPTR
   LDA   $81
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $CB
   EOR   $80
   STA   $80
   CLC
   ADC   g0
   STA   g0
   STA   $82
   BMI   .sx_neg@42
   LDA   #$00
   BEQ   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   STA   $83
   LDA   $C8
   AND   #$07
   TAX
   BEQ   .shift_done@45
.shift_loop@44:
   ASL   $82
   ROL   $83
   DEX
   BNE   .shift_loop@44
.shift_done@45:
   LDA   $80
   BMI   .sx_neg@46
   LDA   #$00
   BEQ   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   STA   $81
   LDA   $80
   ORA   $C8
   STA   $80
   LDA   $81
   ORA   $C7
   STA   $81
   LDA   $80
   SEC
   SBC   $82
   STA   $80
   LDA   $81
   SBC   $83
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
   CLC
   LDA   FP
   ADC   #$10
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

   ; prologue: 3 arg bytes, 4 local bytes, 4 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$05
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

   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $83
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDA   g0
   BNE   .or_true@7
   LDA   #$00
   BEQ   .or_end@8
.or_true@7:
   LDA   #$01
.or_end@8:
   STA   $81
   LDA   $83
   CLC
   ADC   $81
   STA   $81
   LDA   $82
   ADC   #$00
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<f4
   STA   $82
   LDA   #>f4
   STA   $83
   LDY   #$09
   LDA   (FP),Y
   CMP   (FP),Y
   LDA   #$00
   ROL
   STA   $81
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$09
   LDA   (FP),Y
   CLC
   ADC   $80
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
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
   LDA   #$E8
   INY
   STA   (SSP),Y
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   STA   $81
   STX   $80
   LDY   #$09
   LDA   (FP),Y
   EOR   $81
   STA   $C3
   LDA   #$00
   EOR   $80
   STA   $C2
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@1_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@48
   EOR   #$80
.jcmp_novf@48:
   BMI   .lb_skip@3
   JMP   .loop@1_break
.lb_skip@3:
   LDA   g0
   BEQ   .lnot_true@49
   LDA   #$00
   BEQ   .lnot_end@50
.lnot_true@49:
   LDA   #$01
.lnot_end@50:
   STA   $81
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   HARGS+1
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   $C3
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   STA   $80
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $80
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
   JSR   f3
   LDA   HARGS+8
   STA   $81
   LDA   HARGS+9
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
   BNE   .lb_skip@2
   INC   $C0
.lb_skip@2:
   JMP   .loop@1_start
.loop@1_break:
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDA   $81
   ORA   #$01
   STA   HARGS+2
   LDA   $80
   STA   HARGS+3
   STA   HARGS+1
   LDA   $81
   STA   HARGS
   JSR   sdivmod16
   LDA   HARGS+6
   STA   $83
   LDA   HARGS+7
   STA   $82
   LDA   g0
   STA   $81
   BMI   .sx_neg@51
   LDA   #$00
   BEQ   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   STA   $80
   LDA   $81
   ORA   #$01
   STA   HARGS+2
   LDA   $80
   STA   HARGS+3
   LDA   $83
   STA   HARGS
   LDA   $82
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+6
   LDX   HARGS+7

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
   PLA
   TAX
   PLA
   RTS

f0:
   SUBROUTINE

   ; prologue: 6 arg bytes, 7 local bytes, 3 callee-saved bytes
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

   LDA   g0
   STA   $87
   BMI   .sx_neg@53
   LDA   #$00
   BEQ   .sx_done@54
.sx_neg@53:
   LDA   #$FF
.sx_done@54:
   STA   $86
   BMI   .sx_neg@55
   LDA   #$00
   BEQ   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
   STA   $85
   STA   $84
   LDY   #$0C
   LDA   (FP),Y
   CLC
   ADC   $87
   STA   $83
   INY
   LDA   (FP),Y
   ADC   $86
   STA   $82
   INY
   LDA   (FP),Y
   ADC   $85
   STA   $81
   INY
   LDA   (FP),Y
   ADC   $84
   STA   $80
   LDA   $84
   CMP   $80
   BNE   .cmp_true@57
   CMP   $81
   BNE   .cmp_true@57
   LDA   $86
   CMP   $82
   BNE   .cmp_true@57
   LDA   $87
   CMP   $83
   BNE   .cmp_true@57
   LDA   #$00
   BEQ   .cmp_end@58
.cmp_true@57:
   LDA   #$01
.cmp_end@58:
   STA   $C0
   LDA   g0
   STA   $81
   BMI   .sx_neg@60
   LDA   #$00
   BEQ   .sx_done@61
.sx_neg@60:
   LDA   #$FF
.sx_done@61:
   STA   $80
   LDA   $C0
   BMI   .sx_neg@62
   LDA   #$00
   BEQ   .sx_done@63
.sx_neg@62:
   LDA   #$FF
.sx_done@63:
   STA   $82
   LDA   $C0
   ORA   #$01
   STA   HARGS+2
   LDA   $82
   STA   HARGS+3
   LDA   $81
   STA   HARGS
   LDA   $80
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   STA   $C2
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0A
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
   ADC   $C0
   STA   $81
   LDA   $80
   ADC   $82
   STA   $80
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   $C0
   LDY   #$04
   STA   (FP),Y
   LDA   $82
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$04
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
   STA   $80
   LDA   $C0
   EOR   $80
   STA   $81
   LDY   #$04
   LDA   (FP),Y
   CLC
   ADC   $81
   STA   $81
   BMI   .sx_neg@64
   LDA   #$00
   BEQ   .sx_done@65
.sx_neg@64:
   LDA   #$FF
.sx_done@65:
   STA   $80
   LDA   g0
   CLC
   ADC   $81
   STA   g0
   LDA   $81
   LDY   #$06
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@2_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@66
   EOR   #$80
.jcmp_novf@66:
   BPL   .loop@2_break
   CLC
   LDA   FP
   ADC   #$06
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $80
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   LDA   $80
   ORA   $80
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f1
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
   STA   $80
   LDA   g0
   STA   $84
   BMI   .sx_neg@67
   LDA   #$00
   BEQ   .sx_done@68
.sx_neg@67:
   LDA   #$FF
.sx_done@68:
   STA   $83
   LDA   g0
   STA   $82
   BMI   .sx_neg@69
   LDA   #$00
   BEQ   .sx_done@70
.sx_neg@69:
   LDA   #$FF
.sx_done@70:
   STA   HARGS+3
   LDA   $84
   STA   HARGS
   STA   HARGS+2
   LDA   $83
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+4
   STA   $83
   LDA   HARGS+5
   STA   $82
   LDA   $80
   BMI   .sx_neg@71
   LDA   #$00
   BEQ   .sx_done@72
.sx_neg@71:
   LDA   #$FF
.sx_done@72:
   ASL   $80
   ROL
   ASL   $80
   ROL
   STA   $81
   LDA   $80
   CMP   $83
   LDA   $81
   SBC   $82
   BVC   .cmp_novf@73
   EOR   #$80
.cmp_novf@73:
   ASL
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
   CLC
   LDA   FP
   ADC   #$0F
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
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes, 6 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$09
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

   LDA   #<f4
   STA   gp
   LDA   #>f4
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   LDA   #$05
   LDY   #$07
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$07
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$06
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
   LDA   #$69
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   JSR   f0
   STA   $84
   LDA   g0
   STA   $83
   BMI   .sx_neg@74
   LDA   #$00
   BEQ   .sx_done@75
.sx_neg@74:
   LDA   #$FF
.sx_done@75:
   STA   $82
   STA   $81
   STA   $80
   LDA   $84
   EOR   $83
   STA   $C5
   LDA   #$00
   EOR   $82
   STA   $C4
   LDA   #$00
   EOR   $81
   STA   $C3
   LDA   #$00
   EOR   $80
   STA   $C2
   JSR   tail_g
   STA   $C1
   STX   $C0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<f4
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f4
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $81
   STX   $80
   LDA   $C1
   EOR   $81
   STA   $83
   LDA   $C0
   EOR   $80
   STA   $82
   LDA   #$00
   STA   $84
   LDA   $83
   EOR   tcount
   STA   $83
   LDA   #$00
   STA   $81
   STA   $80
   LDA   $C5
   EOR   $83
   STA   $83
   LDA   $C4
   EOR   $82
   STA   $82
   LDA   $C3
   STA   HARGS+2
   LDA   $C2
   STA   HARGS+3
   LDA   $83
   STA   HARGS
   LDA   $82
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $80
   LDA   HARGS+6
   STA   $81
   LDA   $83
   EOR   $80
   STA   $80
   LDA   $82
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
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$09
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

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$97
   STA   g0
   RTS
