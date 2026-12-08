SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_f2__p0_0	EQU	$80
__zpabi_f2__p0_1	EQU	$81
__zpabi_f2__p0_2	EQU	$82
__zpabi_f2__p0_3	EQU	$83
__zpabi_f2__p0_4	EQU	$84
__zpabi_f2__p0_5	EQU	$85
__local_f2__r	EQU	$86
__local_f2__0	EQU	$87
__local_f2__l0	EQU	$88
__local_f2__1	EQU	$89
__local_f2__2	EQU	$8A
__local_f2__3	EQU	$8B
__local_f2__ps	EQU	$8C
__local_f2__4	EQU	$8D
__local_f2__pc	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=false
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p0_4,__zpabi_f2__p0_5,__zpabi_f2__pc,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__r,__local_f2__0,__local_f2__l0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__ps,__local_f2__4,__local_f2__pc indirect=false in_cycle=false param_regs=,,,,,,C,S,S
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; call f0 -> rec
; call main -> f0
; call rec -> rec
; item rec section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=9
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

f2:
   SUBROUTINE

   LDA   #$00
   ROL
   STA   __local_f2__pc
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__4
   INC   __local_f2__ps
   BNE   .pull@1
   INC   __local_f2__4
.pull@1:
   LDA   g0+3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   TAY
   AND   #$07
   TAX
   LDA   g0
   SEC
   SBC   __zpabi_f2__p0_0
   STA   __local_f2__3
   LDA   g0+1
   SBC   __zpabi_f2__p0_1
   STA   __local_f2__2
   LDA   g0+2
   SBC   __zpabi_f2__p0_2
   STA   __local_f2__1
   LDA   g0+3
   SBC   __zpabi_f2__p0_3
   STA   __local_f2__l0
   TYA
   SBC   __zpabi_f2__p0_4
   STA   __local_f2__0
   TXA
   SBC   __zpabi_f2__p0_5
   AND   #$07
   BNE   .thread@0
   LDA   __local_f2__0
   BNE   .thread@0
   LDA   __local_f2__l0
   BNE   .thread@0
   LDA   __local_f2__1
   BNE   .thread@0
   LDA   __local_f2__2
   CMP   #$01
   BNE   .thread@0
   LDA   __local_f2__3
   CMP   #$80
   BEQ   .cmp_true@4
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   STA   __local_f2__0
   LDA   __local_f2__pc
   BEQ   .cond_else@1
   LDA   #$03
   SEC
   SBC   __local_f2__0
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   JMP   .cond_end@2
.cond_else@1:
   LDA   #$02
.cond_end@2:
   STA   __local_f2__r
   LDA   __local_f2__0
   CLC
   ADC   __local_f2__r
   STA   __local_f2__l0
   LDY   #$00
   BEQ   .loop@0_start
.f2@rot@0:
   LDA   __local_f2__l0
   CLC
   ADC   __local_f2__r
   STA   __local_f2__l0
   INC   __local_f2__ps
   BNE   .loop@0_start
   INC   __local_f2__4
.loop@0_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__r
   BNE   .f2@rot@0
   LDA   __local_f2__l0
   BMI   .sx_neg@8
   TYA
   JMP   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_f2__0
   LDA   __local_f2__l0
   ORA   #$64
   STA   __local_f2__r
   LDX   __local_f2__0
   LDA   __local_f2__4
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   __local_f2__r
   RTS

f0:
   SUBROUTINE

   ; prologue: 12 arg bytes, 1 local bytes, 1 callee-saved bytes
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

   LDA   g0
   CMP   g0
   LDA   g0+1
   SBC   g0+1
   LDA   g0+2
   SBC   g0+2
   LDA   g0+3
   SBC   g0+3
   BVC   .jcmp_novf@10
   EOR   #$80
.jcmp_novf@10:
   BMI   .and_false@5
   LDY   #$0C
   LDA   (FP),Y
   BEQ   .and_false@5
   LDA   #$01
   BNE   .and_end@6
.and_false@5:
   LDA   #$00
.and_end@6:
   STA   $8B
   LDA   #$00
   STA   $8A
   LDY   #$00
   STY   $89
   STY   $88
   STY   $87
   STA   $86
   LDY   #$0A
   LDA   (FP),Y
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   $C0
   STA   $84
   LDA   (FP),Y
   STA   $85
   LDY   #$04
   LDA   (FP),Y
   EOR   $85
   STA   $85
   INY
   LDA   (FP),Y
   EOR   $84
   STA   $84
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDA   $8B
   CLC
   ADC   $85
   STA   $85
   LDA   #$00
   ADC   $84
   STA   $84
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $83
   LDY   #$0D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDY   #$0C
   LDA   (FP),Y
   ORA   $85
   STA   $81
   LDA   $84
   STA   $80
   LDA   $83
   CLC
   ADC   $81
   STA   $81
   LDA   $82
   ADC   $80
   STA   $80
   INY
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
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   rec
   LDY   #$0A
   LDA   (FP),Y
   EOR   (FP),Y
   STA   $81
   LDA   $C0
   EOR   $C0
   ORA   $81
   BEQ   .cmp_end@15
   LDA   #$01
.cmp_end@15:

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0F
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

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 4 local bytes, 2 callee-saved bytes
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

   LDA   #$05
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$03
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$62
   LDY   #$01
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
   INY
   STA   (SSP),Y
   LDA   #$61
   INY
   STA   (SSP),Y
   LDA   #$12
   INY
   STA   (SSP),Y
   LDA   #$E5
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   #$35
   INY
   STA   (SSP),Y
   JSR   f0
   STA   $80
   EOR   g0
   STA   $C1
   LDA   #$00
   EOR   g0+1
   STA   $C0
   LDA   #$00
   EOR   g0+2
   STA   HARGS+2
   LDA   #$00
   EOR   g0+3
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
   ADC   #$06
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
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

g0:
   DC.L  $0000003E
