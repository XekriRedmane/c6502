SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g1	EQU	$28
tcount	EQU	$29
__local_f3__0	EQU	$80
__zpabi_f1__p0_0	EQU	$80
__zpabi_f1__p0_1	EQU	$81
__zpabi_f1__p1_0	EQU	$82
__zpabi_f1__p1_1	EQU	$83
__local_f1__0	EQU	$84
__local_f1__1	EQU	$85
__local_f1__3	EQU	$87
__local_rec__0	EQU	$89
__local_rec__1	EQU	$8A
__local_rec__2	EQU	$8B
__local_rec__3	EQU	$8C
__local_rec__4	EQU	$8D

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params= locals= indirect=true in_cycle=false carry=true preserves=Y
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__r indirect=false in_cycle=false param_regs=,,,,A,X
; def f3 params= locals=__local_f3__0 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call f1 -> rec
; call f3 -> rec
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g1 size=1 at=auto def=true init=$B4 weight=33
; zp tcount size=1 at=auto def=true init=$00 weight=3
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
   BCC   .carry_inc@0
   INC   __local_rec__3
.carry_inc@0:
   LDA   __local_rec__0
   AND   #$0F
   CLC
   ADC   __local_rec__2
   TAY
   LDA   __local_rec__3
   ADC   #$00
   AND   #$03
   TAX
   TYA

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

   LDA   g1
   STA   __local_f3__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   __local_f3__0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDY   #$03
   LDA   (FP),Y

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

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$47
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$2E
   INY
   STA   (SSP),Y
   LDA   #$00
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
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$47
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$2E
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall

   ; epilogue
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

f1:
   SUBROUTINE

   LDA   __zpabi_f1__p1_1
   CMP   #$7F
   BNE   .cmp_true@1
   LDA   __zpabi_f1__p1_0
   CMP   #$FF
   BNE   .cmp_true@1
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@1:
   LDA   #$01
.cmp_end@2:
   ORA   #$01
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   LDA   __zpabi_f1__p0_0
   STA   HARGS
   LDA   __zpabi_f1__p0_1
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+6
   ORA   __zpabi_f1__p0_0
   STA   __local_f1__1
   LDA   HARGS+7
   ORA   __zpabi_f1__p0_1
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
   LDA   __local_f1__1
   INY
   STA   (SSP),Y
   LDA   __local_f1__0
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   g0
   EOR   #$FF
   STA   __local_f1__3
   LDA   g0+1
   EOR   #$FF
   TAY
   LDA   __zpabi_f1__p1_1
   LSR
   LDA   __zpabi_f1__p1_0
   ROR
   STA   __local_f1__1
   LDA   #$00
   ROR
   STA   __local_f1__0
   TYA
   CMP   __local_f1__1
   BNE   .cmp_true@4
   LDA   __local_f1__3
   CMP   __local_f1__0
   BNE   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   TAX
   LDA   g0
   RTS

f0:
   SUBROUTINE

   TYA
   PHA
   ; prologue: 2 arg bytes, 8 local bytes, 8 callee-saved bytes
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
   LDA   $C6
   INY
   STA   (FP),Y
   LDA   $C7
   INY
   STA   (FP),Y

   LDA   g1
   ORA   g1
   STA   $C5
   LDY   #$0B
   LDA   (FP),Y
   AND   #$07
   TAX
   INY
   LDA   (FP),Y
   LDA   g1
   CPX   #$00
   BEQ   .shift_done@8
.shift_loop@7:
   LSR
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   STA   $84
   AND   #$07
   TAX
   BEQ   .shift_done@10
.shift_loop@9:
   LSR   $C5
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   LDA   #<f3
   STA   $C6
   LDA   #>f3
   STA   $C7
   LDA   #$00
   STA   $C4
   STA   $C3
   STA   $C2
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@0_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@11
   EOR   #$80
.jcmp_novf@11:
   BMI   .lb_skip@1
   JMP   .loop@0_break
.lb_skip@1:
   LDA   g1
   STA   $88
   LDA   #$00
   SEC
   SBC   $88
   STA   $87
   LDA   $88
   SBC   #$00
   STA   $88
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   $86
   STA   $85
   LDA   g1
   AND   #$07
   TAX
   LDA   g1
   STA   $84
   CPX   #$00
   BEQ   .shift_done@15
.shift_loop@14:
   LSR   $84
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $88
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
   LDA   $C6
   STA   DPTR
   LDA   $C7
   STA   DPTR+1
   JSR   icall
   STA   $85
   ORA   #$00
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   $84
   LDA   $85
   CLC
   ADC   $C1
   STA   $87
   LDA   $84
   ADC   $C0
   STA   $86
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   $85
   STA   $84
   LDA   $C5
   CLC
   ADC   $87
   STA   $C5
   LDA   $C4
   ADC   $86
   STA   $C4
   LDA   $C3
   ADC   $85
   STA   $C3
   LDA   $C2
   ADC   $84
   STA   $C2
   INC   $C1
   BNE   .lb_skip@0
   INC   $C0
.lb_skip@0:
   JMP   .loop@0_start
.sx_neg@21:
   LDA   #$FF
.sx_done@22:
   STA   $86
   STA   $85
   STA   $84
   LDA   $88
   CLC
   ADC   $87
   STA   $87
   LDA   #$00
   ADC   $86
   STA   $86
   LDA   #$00
   ADC   $85
   STA   $89
   LDA   #$00
   ADC   $84
   STA   $88
   LDA   $C0
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.loop@0_break:
   LDA   g1
   CLC
   ADC   $C5
   STA   g1
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@1_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@20
   EOR   #$80
.jcmp_novf@20:
   BPL   .loop@1_break
   LDA   $C5
   STA   __zpabi_f1__p0_0
   LDA   $C4
   STA   __zpabi_f1__p0_1
   LDA   #$01
   STA   __zpabi_f1__p1_0
   LDA   #$00
   STA   __zpabi_f1__p1_1
   LDX   #$7F
   LDA   #$FF
   JSR   f1
   STA   $88
   STX   $87
   TXA
   BMI   .sx_neg@21
   LDA   #$00
   BEQ   .sx_done@22
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   $85
   STA   $84
   LDA   $87
   CLC
   ADC   $C1
   STA   $87
   LDA   $86
   ADC   $C0
   STA   $86
   LDA   $89
   ADC   $85
   STA   $85
   LDA   $88
   ADC   $84
   STA   $84
   LDA   $C5
   CLC
   ADC   $87
   STA   $C5
   LDA   $C4
   ADC   $86
   STA   $C4
   LDA   $C3
   ADC   $85
   STA   $C3
   LDA   $C2
   ADC   $84
   STA   $C2
   INC   $C1
   BNE   .loop@1_start
   INC   $C0
   JMP   .loop@1_start
.loop@1_break:
   LDA   g1
   CLC
   ADC   $C5
   STA   g1
   SEC
   LDA   #$00
   ROL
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
   CLC
   LDA   FP
   ADC   #$0C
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
   LSR
   PLA
   TAY
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes, 8 callee-saved bytes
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
   LDA   $C6
   INY
   STA   (FP),Y
   LDA   $C7
   INY
   STA   (FP),Y

   LDA   #<f3
   STA   gp
   LDA   #>f3
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$B9
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f0
   LDA   #$00
   ROL
   STA   $84
   LDA   g0
   STA   $82
   LDA   g0+1
   STA   $81
   LDA   $82
   EOR   g1
   STA   $83
   LDA   $81
   STA   $82
   LDA   #$00
   STA   $81
   STA   $80
   LDA   $84
   EOR   $83
   STA   $C7
   LDA   #$00
   EOR   $82
   STA   $C6
   LDA   #$00
   STA   $C5
   STA   $C4
   JSR   tail_g
   STA   $C3
   ORA   #$00
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   $C2
   STA   $C1
   STA   $C0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<f3
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f3
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $83
   ORA   #$00
   BMI   .sx_neg@27
   LDA   #$00
   BEQ   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   STA   $82
   STA   $81
   STA   $80
   LDA   $C3
   EOR   $83
   STA   $83
   LDA   $C2
   EOR   $82
   STA   $82
   LDA   $C1
   EOR   $81
   STA   $81
   LDA   $C0
   EOR   $80
   STA   $84
   LDA   $83
   EOR   tcount
   STA   $83
   LDA   $84
   STA   $80
   LDA   $C7
   EOR   $83
   STA   $83
   LDA   $C6
   EOR   $82
   STA   $82
   LDA   $C5
   EOR   $81
   STA   HARGS+2
   LDA   $C4
   EOR   $80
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
   INY
   LDA   (FP),Y
   STA   $C6
   INY
   LDA   (FP),Y
   STA   $C7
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
   PLA
   TAX
   PLA
   RTS

g0:
   DC.W  $0020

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
   LDA   #$B4
   STA   g1
   RTS
