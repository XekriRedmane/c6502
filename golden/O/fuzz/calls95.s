SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
g1	EQU	$29
tcount	EQU	$2A
__zpabi_f2__p0_0	EQU	$80
__zpabi_f2__p0_1	EQU	$81
__zpabi_f2__p1_0	EQU	$82
__zpabi_f2__p1_1	EQU	$83
__local_f1__0	EQU	$84
__local_f1__1	EQU	$85
__local_f1__4	EQU	$88
__local_f1__box2	EQU	$8C
__local_f2__0	EQU	$8E
__local_f2__l0_0	EQU	$8F
__local_f2__l0_1	EQU	$90
__local_f2__1	EQU	$91
__local_f2__2	EQU	$92
__local_f2__3	EQU	$93
__local_f2__5	EQU	$95
__local_f2__6	EQU	$96
__local_f2__ps	EQU	$97
__local_f2__7	EQU	$98
__local_f2__pp	EQU	$99
__local_f2__8	EQU	$9A

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params= locals= indirect=true in_cycle=false preserves=Y
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__box2,__local_f1__9 indirect=false in_cycle=false preserves=Y
; def f2 params=__zpabi_f2__ps_0,__zpabi_f2__ps_1,__zpabi_f2__pp_0,__zpabi_f2__pp_1,__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1 locals=__local_f2__0,__local_f2__l0_0,__local_f2__l0_1,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__ps,__local_f2__7,__local_f2__pp,__local_f2__8 indirect=false in_cycle=false param_regs=S,S,A,X,,,,
; def f3 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f2
; call f0 -> rec
; call f1 -> f2
; call f3 -> rec
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call rec -> rec
; item rec section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$23 weight=13
; zp g1 size=1 at=auto def=true init=$99 weight=7
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=22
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

f3:
   SUBROUTINE

   ; prologue: 13 arg bytes, 2 local bytes, 2 callee-saved bytes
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

   LDY   #$05
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@1
   LDY   #$0E
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@1
   LDA   #$01
   STA   $C1
   LDA   #$00
   BEQ   .and_end@2
.and_false@1:
   STA   $C1
.and_end@2:
   STA   $C0
   LDA   g1
   STA   $81
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   AND   #$01
   STA   $80
   LDA   $81
   STA   $83
   LDA   $80
   EOR   #$01
   SEC
   SBC   #$01
   STA   $82
   LDY   #$10
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$10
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
   LDY   #$07
   ADC   (FP),Y
   STA   $81
   LDA   $80
   INY
   ADC   (FP),Y
   STA   $80
   LDY   #$10
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$10
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$03
   CLC
   ADC   $83
   STA   $81
   LDA   #$00
   ADC   $82
   STA   $80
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   CLC
   ADC   $C1
   STA   $84
   TXA
   ADC   $C0
   STA   $83
   LDY   #$05
   LDA   (FP),Y
   CMP   #$03
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   STA   $82
   LDA   g0
   STA   $81
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   CMP   $83
   BNE   .cmp_true@6
   LDA   $81
   CMP   $84
   BNE   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   STA   $80
   LDA   $82
   SEC
   SBC   $80
   STA   $81
   LDA   #$00
   SBC   #$00
   STA   $80
   BMI   .sx_neg@9
   LDA   #$00
   BEQ   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   STA   HARGS+10
   STA   HARGS+11
   LDA   $81
   STA   HARGS+8
   LDA   $80
   STA   HARGS+9

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$11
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

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$B1
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$8A
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$C8
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$50
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #<tbox
   INY
   STA   (SSP),Y
   LDA   #>tbox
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
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$B1
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$8A
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$C8
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$50
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #<tbox
   INY
   STA   (SSP),Y
   LDA   #>tbox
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

f2:
   SUBROUTINE

   STA   __local_f2__pp
   STX   __local_f2__8
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__7
   INC   __local_f2__ps
   BNE   .pull@11
   INC   __local_f2__7
.pull@11:
   LDA   __zpabi_f2__p1_0
   STA   __local_f2__l0_0
   LDA   __zpabi_f2__p1_1
   AND   #$01
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f2__l0_1
   LDA   __zpabi_f2__p1_1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f2__6
   STA   __local_f2__5
   SEC
   LDA   #$00
   SBC   __zpabi_f2__p0_0
   STA   __local_f2__3
   LDA   #$00
   SBC   __zpabi_f2__p0_1
   STA   __local_f2__2
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f2__1
   STA   __local_f2__0
   LDA   __zpabi_f2__p1_1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_f2__3
   STA   HARGS
   LDA   __local_f2__2
   STA   HARGS+1
   LDA   __local_f2__1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_f2__p1_0
   STA   HARGS+4
   LDA   __zpabi_f2__p1_1
   STA   HARGS+5
   JSR   mul32
   LDX   #$03
.f2@reroll@0:
   LDA   HARGS+8,X
   STA   HARGS,X
   DEX
   BPL   .f2@reroll@0
   LDA   __local_f2__3
   ORA   #$01
   STA   HARGS+4
   LDA   __local_f2__2
   STA   HARGS+5
   LDA   __local_f2__1
   STA   HARGS+6
   LDA   __local_f2__0
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+14
   AND   #$01
   STA   __local_f2__0
   LDY   #$00
   LDA   (__local_f2__pp),Y
   STA   __local_f2__3
   INY
   LDA   (__local_f2__pp),Y
   STA   __local_f2__2
   LDA   __zpabi_f2__p1_0
   ORA   __zpabi_f2__p1_1
   BNE   .or_true@3
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   __local_f2__0
   BNE   .or_true@3
   BEQ   .or_end@4
.or_true@3:
   LDA   #$01
.or_end@4:
   CLC
   ADC   __local_f2__3
   STA   __local_f2__1
   LDA   __local_f2__2
   ADC   #$00
   STA   (__local_f2__pp),Y
   LDA   __local_f2__1
   DEY
   STA   (__local_f2__pp),Y
   JMP   .loop@0_start
.f2@rot@0:
   CLC
   ADC   __local_f2__l0_0
   BCC   .carry_inc@0
   INC   __local_f2__l0_1
.carry_inc@0:
   STA   __local_f2__l0_0
   LDA   __local_f2__l0_1
   AND   #$01
   EOR   #$01
   SEC
   SBC   #$01
   STA   __local_f2__l0_1
   INC   __local_f2__ps
   BNE   .loop@0_start
   INC   __local_f2__7
.loop@0_start:
   LDA   (__local_f2__ps),Y
   BNE   .f2@rot@0
   LDA   (__local_f2__pp),Y
   STA   __local_f2__1
   LDY   #$01
   LDA   (__local_f2__pp),Y
   STA   __local_f2__l0_1
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   CMP   __local_f2__5
   BNE   .cmp_true@20
   CMP   __local_f2__6
   BNE   .cmp_true@20
   LDA   __local_f2__l0_1
   CMP   __zpabi_f2__p1_1
   BNE   .cmp_true@20
   LDA   __local_f2__1
   CMP   __zpabi_f2__p1_0
   BNE   .cmp_true@20
   LDA   #$00
   BEQ   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   CLC
   ADC   __zpabi_f2__p1_0
   STA   __local_f2__l0_1
   LDA   #$00
   ADC   __zpabi_f2__p1_1
   STA   __local_f2__l0_0
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   LDX   __local_f2__l0_1
   STX   HARGS+8
   LDX   __local_f2__l0_0
   STX   HARGS+9
   AND   #$01
   STA   HARGS+10
   LDA   __local_f2__7
   PHA
   LDA   __local_f2__ps
   PHA
   RTS

f1:
   SUBROUTINE

   TYA
   PHA
   LDA   g1
   BMI   .sx_neg@25
   LDA   #$00
   BEQ   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   STA   HARGS+1
   LDA   g1
   STA   HARGS
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   ORA   HARGS+7
   BNE   .or_true@5
   LDA   g0
   BNE   .or_true@5
   BEQ   .or_end@6
.or_true@5:
   LDA   #$01
.or_end@6:
   STA   __local_f1__4
   LDA   g0
   AND   #$07
   TAX
   LDA   __local_f1__4
   STA   __local_f1__0
   CPX   #$00
   BEQ   .shift_done@28
.shift_loop@27:
   LSR   __local_f1__0
   DEX
   BNE   .shift_loop@27
.shift_done@28:
   ORA   __local_f1__0
   LDY   #$00
   STA   __zpabi_f2__p1_0
   STY   __local_f1__box2+1
   LDA   __local_f1__4
   STA   __local_f1__box2
   LDA   g0
   BMI   .sx_neg@29
   TYA
   JMP   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   STA   __local_f1__1
   LDA   __zpabi_f2__p1_0
   ORA   g0
   STA   __zpabi_f2__p0_0
   TYA
   ORA   __local_f1__1
   STA   __zpabi_f2__p0_1
   STY   __zpabi_f2__p1_1
   LDX   #>__local_f1__box2
   LDA   #<__local_f1__box2
   JSR   f2
   DC.B  $41, $00
   LDA   g1
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   __local_f1__0
   LDA   #$03
   EOR   g1
   STA   __local_f1__1
   LDA   #$00
   EOR   __local_f1__0
   ORA   __local_f1__1
   BEQ   .and_false@7
   LDA   g1
   BEQ   .and_false@7
   LDA   #$01
   LDX   #$00
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
   RTS
.and_false@7:
   TAX
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
   RTS

f0:
   SUBROUTINE

   TYA
   PHA
   ; prologue: 0 arg bytes, 17 local bytes, 13 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$13
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$12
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

   LDA   g0
   STA   $CC
   STA   $C0
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   $C1
   LDA   $CC
   SEC
   SBC   $CC
   STA   $87
   LDA   #$00
   SBC   #$00
   STA   $86
   LDA   g0
   STA   $85
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   $84
   LDA   $85
   ORA   $CC
   STA   $85
   ORA   $87
   STA   $CB
   LDA   $86
   ORA   $84
   STA   $CA
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   $C9
   STA   $C8
   LDA   g1
   STA   $C7
   BMI   .sx_neg@41
   LDA   #$00
   BEQ   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   STA   $C6
   STA   $C5
   STA   $C4
   LDA   $CC
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<f3
   STA   $C2
   LDA   #>f3
   STA   $C3
   PHP
   SEI
   LDA   g0
   STA   $8A
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   $89
   LDA   g0
   STA   $87
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   $86
   BMI   .sx_neg@47
   LDA   #$00
   BEQ   .sx_done@48
.sx_neg@47:
   LDA   #$FF
.sx_done@48:
   STA   $85
   STA   $84
   LDA   $CB
   CMP   $87
   LDA   $CA
   SBC   $86
   LDA   $C9
   SBC   $85
   LDA   $C8
   SBC   $84
   BVC   .cmp_novf@49
   EOR   #$80
.cmp_novf@49:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $88
   LDA   #$00
   STA   $87
   STA   $86
   CLC
   LDA   FP
   ADC   #$0E
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8A
   LDY   #$01
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $CC
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $C2
   STA   DPTR
   LDA   $C3
   STA   DPTR+1
   JSR   icall
   LDA   $CC
   EOR   HARGS+8
   STA   $85
   LDY   #$0E
   LDA   (FP),Y
   STA   $84
   CLC
   ADC   $85
   STA   $C2
   PLP
   LDA   $C2
   LDY   #$10
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$10
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   g1
   AND   #$07
   TAX
   BEQ   .shift_done@51
.shift_loop@50:
   LSR   $C1
   ROR   $C0
   DEX
   BNE   .shift_loop@50
.shift_done@51:
   LDA   $C0
   STA   __zpabi_f2__p0_0
   LDA   $C1
   STA   __zpabi_f2__p0_1
   LDA   $C7
   STA   __zpabi_f2__p1_0
   LDA   $C6
   STA   __zpabi_f2__p1_1
   LDX   $85
   LDA   $84
   JSR   f2
   DC.B  $00
   LDA   HARGS+8
   STA   $86
   LDA   HARGS+9
   STA   $85
   LDA   HARGS+10
   STA   $84
   LDA   $C7
   EOR   $86
   STA   $8B
   LDA   $C6
   EOR   $85
   STA   $8A
   LDA   $C5
   EOR   $84
   STA   $89
   LDA   $C4
   STA   $88
   LDY   #$10
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   STA   $85
   STA   $84
   LDA   $8B
   CLC
   ADC   $87
   STA   $C3
   LDA   $8A
   ADC   $86
   STA   $C2
   LDA   $89
   ADC   $85
   STA   $C1
   LDA   $88
   ADC   $84
   STA   $C0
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
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   $CB
   ORA   #$01
   STA   HARGS+4
   LDA   $CA
   STA   HARGS+5
   LDA   $C9
   STA   HARGS+6
   LDA   $C8
   STA   HARGS+7
   LDA   #$03
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $87
   LDA   HARGS+9
   STA   $86
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   $C3
   CMP   $87
   LDA   $C2
   SBC   $86
   LDA   $C1
   SBC   $85
   LDA   $C0
   SBC   $84
   BVC   .cmp_novf@54
   EOR   #$80
.cmp_novf@54:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDX   #$00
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
   INY
   LDA   (FP),Y
   STA   $CC
   CLC
   LDA   FP
   ADC   #$13
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$12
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
   STA   DPTR
   PLA
   TAY
   LDA   DPTR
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
   JSR   f0
   STA   $89
   STX   $88
   LDA   g0
   STA   $87
   BMI   .sx_neg@55
   LDA   #$00
   BEQ   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
   STA   $86
   STA   $85
   STA   $84
   LDA   g1
   STA   $83
   BMI   .sx_neg@57
   LDA   #$00
   BEQ   .sx_done@58
.sx_neg@57:
   LDA   #$FF
.sx_done@58:
   STA   $82
   STA   $81
   STA   $80
   LDA   $87
   EOR   $83
   STA   $83
   LDA   $86
   EOR   $82
   STA   $82
   LDA   $85
   EOR   $81
   STA   $81
   LDA   $84
   EOR   $80
   STA   $80
   LDA   $89
   EOR   $83
   STA   $C7
   TXA
   EOR   $82
   STA   $C6
   LDA   #$00
   EOR   $81
   STA   $C5
   LDA   #$00
   EOR   $80
   STA   $C4
   JSR   tail_g
   LDA   HARGS+8
   STA   $C3
   LDA   HARGS+9
   STA   $C2
   LDA   HARGS+10
   STA   $C1
   LDA   HARGS+11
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
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $81
   LDA   HARGS+11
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
   LDA   #$23
   STA   g0
   LDA   #$99
   STA   g1
   RTS
