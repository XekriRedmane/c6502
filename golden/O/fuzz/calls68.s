SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g1	EQU	$28
g0	EQU	$29
tcount	EQU	$2D
__zpabi_f0__p1_0	EQU	$80
__local_f1__0	EQU	$81
__zpabi_f0__p1_1	EQU	$81
__local_f1__1	EQU	$82
__zpabi_f0__p1_2	EQU	$82
__local_f1__2	EQU	$83
__zpabi_f0__p1_3	EQU	$83
__local_f1__pp	EQU	$84
__zpabi_f4__p0_0	EQU	$84
__local_f1__3	EQU	$85
__zpabi_f4__p0_1	EQU	$85
__zpabi_f4__p2_0	EQU	$86
__zpabi_f4__p2_1	EQU	$87
__zpabi_f4__p2_2	EQU	$88
__zpabi_f4__p2_3	EQU	$89
__zpabi_f4__p3_0	EQU	$8A
__zpabi_f4__p3_1	EQU	$8B
__local_f0__0	EQU	$8C
__local_f3__0	EQU	$8C
__local_f0__q	EQU	$8D
__local_f3__1	EQU	$8D
__local_f0__ps_1	EQU	$8E
__local_f3__2	EQU	$8E
__local_f0__1	EQU	$8F
__local_f3__py	EQU	$8F
__local_f0__2	EQU	$90
__local_f3__3	EQU	$90
__local_f0__3	EQU	$91
__local_f3__p0	EQU	$91
__local_f0__4	EQU	$92
__local_f0__l0_1	EQU	$93
__local_f0__l0_0	EQU	$94
__local_f0__p0_1	EQU	$95
__local_f0__p0_0	EQU	$96
__local_f4__0	EQU	$97
__local_f4__1	EQU	$98
__local_f4__2	EQU	$99
__local_f4__3	EQU	$9A

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3 locals=__local_f0__0,__local_f0__q,__local_f0__ps_1,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__l0_1,__local_f0__l0_0,__local_f0__p0_1,__local_f0__p0_0 indirect=false in_cycle=false param_regs=S,S,A,X,,,,
; def f1 params=__zpabi_f1__pp_0,__zpabi_f1__pp_1 locals=__local_f1__r,__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__pp,__local_f1__3 indirect=false in_cycle=false param_regs=A,X
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params=__zpabi_f3__p0,__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__py,__local_f3__3,__local_f3__p0,__local_f3__4,__local_f3__5 indirect=false in_cycle=false param_regs=A,X
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p1_0,__zpabi_f4__p1_1,__zpabi_f4__p2_0,__zpabi_f4__p2_1,__zpabi_f4__p2_2,__zpabi_f4__p2_3,__zpabi_f4__p3_0,__zpabi_f4__p3_1 locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5,__local_f4__6,__local_f4__7 indirect=false in_cycle=false param_regs=,,A,X,,,,,, carry=true
; def f5 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f4
; call f3 -> f4
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f5 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item g2 section=.data local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g1 size=1 at=auto def=true init=$9B weight=20
; zp g0 size=4 at=auto def=true init=$80,$00,$00,$00 weight=12
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; soft_stack
; @zp-link-meta-end

f5:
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

   LDY   #$04
   LDA   (FP),Y
   STA   HARGS+8
   INY
   LDA   (FP),Y
   STA   HARGS+9
   INY
   LDA   (FP),Y
   STA   HARGS+10
   INY
   LDA   (FP),Y
   STA   HARGS+11

   ; epilogue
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
   RTS

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$B0
   LDY   #$01
   STA   (SSP),Y
   LDA   #$11
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$3A
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$33
   INY
   STA   (SSP),Y
   LDA   #$1D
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
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$B0
   DEY
   STA   (SSP),Y
   LDA   #$11
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$3A
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$33
   INY
   STA   (SSP),Y
   LDA   #$1D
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

f4:
   SUBROUTINE

   LDA   g0
   AND   #$07
   STA   HARGS+4
   LDX   #$03
.f4@reroll@0:
   LDA   g2,X
   STA   HARGS,X
   DEX
   BPL   .f4@reroll@0
   JSR   asl32
   LDA   #$00
   CMP   g0+3
   BNE   .cmp_end@1
   CMP   g0+2
   BNE   .cmp_end@1
   CMP   g0+1
   BNE   .cmp_end@1
   CMP   g0
   BNE   .cmp_end@1
   LDA   #$01
.cmp_end@1:
   STA   __local_f4__3
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   __local_f4__1
   STA   __local_f4__0
   LDA   #$07
   CMP   g0
   LDA   #$00
   SBC   g0+1
   LDA   #$00
   SBC   g0+2
   LDA   #$00
   SBC   g0+3
   LDA   #$00
   ROL
   STA   __local_f4__2
   LDA   HARGS+5
   CMP   __local_f4__3
   LDA   HARGS+6
   SBC   #$00
   LDA   HARGS+7
   SBC   __local_f4__1
   LDA   HARGS+8
   SBC   __local_f4__0
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f4__1
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   TAY
   LDA   __local_f4__1
   CMP   __local_f4__2
   TYA
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__p0
   STX   __local_f3__py
   LDA   g1
   CMP   g1
   BEQ   .cmp_true@9
   LDA   #$00
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __local_f3__1
   LDA   g1
   CMP   g1
   BNE   .cmp_true@11
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   CMP   __local_f3__1
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__2
   CLC
   ADC   __local_f3__py
   CLC
   ADC   #$01
   PHA
   LDA   __local_f3__p0
   AND   #$64
   STA   __zpabi_f4__p0_0
   LDX   g0+1
   LDA   __local_f3__p0
   ORA   __local_f3__p0
   STA   __zpabi_f4__p3_0
   LDA   #$03
   STA   __zpabi_f4__p2_0
   LDA   #$00
   STA   __zpabi_f4__p0_1
   STA   __zpabi_f4__p2_1
   STA   __zpabi_f4__p2_2
   STA   __zpabi_f4__p2_3
   STA   __zpabi_f4__p3_1
   LDA   g0
   JSR   f4
   LDA   #$00
   ROL
   STA   __local_f3__0
   PLA
   EOR   __local_f3__0
   CLC
   ADC   g1
   STA   g1
   LDA   g0
   SEC
   SBC   __local_f3__2
   STA   __local_f3__3
   LDA   g0+1
   SBC   #$00
   STA   __local_f3__py
   LDA   g0+2
   SBC   #$00
   STA   __local_f3__2
   LDA   g0+3
   SBC   #$00
   STA   __local_f3__1
   LDA   #$07
   CMP   __local_f3__p0
   BNE   .cmp_true@14
   LDA   #$00
   BEQ   .cmp_end@15
.cmp_true@14:
   LDA   #$01
.cmp_end@15:
   STA   __local_f3__0
   LDA   #$00
   BPL   .sx_done@17
   LDA   #$FF
.sx_done@17:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_f3__3
   STA   HARGS
   LDA   __local_f3__py
   STA   HARGS+1
   LDA   __local_f3__2
   STA   HARGS+2
   LDA   __local_f3__1
   STA   HARGS+3
   LDA   __local_f3__0
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   JMP   mul32

f2:
   SUBROUTINE

   ; prologue: 6 arg bytes, 7 local bytes, 7 callee-saved bytes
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

   LDY   #$0D
   LDA   (FP),Y
   EOR   #$FF
   STA   $85
   INY
   LDA   (FP),Y
   EOR   #$FF
   STA   $84
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   $83
   STA   $82
   LDA   (FP),Y
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   $81
   STA   $80
   DEY
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   LDA   $81
   STA   HARGS+6
   STA   HARGS+7
   LDA   $85
   STA   HARGS
   LDA   $84
   STA   HARGS+1
   LDA   $83
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+8
   STA   $C6
   LDX   #$02
.f2@reroll@0:
   LDA   HARGS+9,X
   STA   HARGS+1,X
   DEX
   BPL   .f2@reroll@0
   LDY   #$0F
   LDA   (FP),Y
   AND   #$07
   STA   HARGS+4
   LDA   $C6
   STA   HARGS
   JSR   asl32
   LDA   HARGS+5
   STA   $86
   LDA   HARGS+6
   STA   $85
   LDA   HARGS+7
   STA   $84
   LDA   HARGS+8
   STA   $83
   LDY   #$0C
   LDA   (FP),Y
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   $82
   STA   $81
   STA   $80
   LDA   (FP),Y
   CLC
   SBC   g0
   LDA   $82
   SBC   g0+1
   LDA   $81
   SBC   g0+2
   LDA   $80
   SBC   g0+3
   LDA   #$00
   ROL
   STA   $82
   LDA   #$00
   BPL   .sx_done@25
   LDA   #$FF
.sx_done@25:
   STA   $81
   STA   $80
   LDA   $83
   CMP   $80
   BNE   .thread@0
   LDA   $84
   CMP   $81
   BNE   .thread@0
   LDA   $85
   BNE   .thread@0
   LDA   $86
   CMP   $82
   BEQ   .cmp_true@26
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   STA   $C5
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $83
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $82
   LDY   #$0D
   LDA   (FP),Y
   ORA   $C5
   CLC
   ADC   $83
   STA   $81
   LDA   $82
   ADC   #$00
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
   LDA   #<f5
   STA   $C3
   LDA   #>f5
   STA   $C4
   LDY   #$0D
   LDA   (FP),Y
   STA   $C2
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@0_start:
   LDA   $C1
   CMP   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@29
   EOR   #$80
.jcmp_novf@29:
   BPL   .loop@0_break
   LDA   g1
   STA   $81
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.loop@0_break:
   LDA   g1
   CLC
   ADC   $C2
   STA   g1
   LDY   #$0D
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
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
   TAX
   PLA
   RTS
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   $80
   LDA   $81
   LDY   #$0D
   CMP   (FP),Y
   LDA   $80
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@32
   EOR   #$80
.cmp_novf@32:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $83
   LDA   #$00
   BPL   .sx_done@34
   LDA   #$FF
.sx_done@34:
   STA   $82
   STA   $81
   LDA   $C6
   DEY
   AND   (FP),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$0F
   LDA   (FP),Y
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
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   #$00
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
   LDA   $C5
   INY
   STA   (SSP),Y
   LDA   $C3
   STA   DPTR
   LDA   $C4
   STA   DPTR+1
   JSR   icall
   LDA   HARGS+8
   CLC
   ADC   $C1
   CLC
   ADC   $C2
   STA   $C2
   INC   $C1
   BNE   .lb_skip@0
   INC   $C0
.lb_skip@0:
   JMP   .loop@0_start

f1:
   SUBROUTINE

   STA   __local_f1__pp
   STX   __local_f1__3
   LDA   g0
   AND   #$07
   TAX
   LDA   g1
   CPX   #$00
   BEQ   .shift_done@36
.shift_loop@35:
   ASL
   DEX
   BNE   .shift_loop@35
.shift_done@36:
   STA   __local_f1__2
   ORA   #$00
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   __local_f1__1
   LDY   #$00
   LDA   (__local_f1__pp),Y
   CLC
   ADC   __local_f1__2
   STA   __local_f1__0
   INY
   LDA   (__local_f1__pp),Y
   ADC   __local_f1__1
   STA   (__local_f1__pp),Y
   LDA   __local_f1__0
   DEY
   STA   (__local_f1__pp),Y
   LDA   #$00
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   JSR   inline_str_arg
   STA   __local_f0__q
   STX   __local_f0__ps_1
   LDA   __local_f0__p0_0
   STA   __local_f0__l0_0
   LDA   __local_f0__p0_1
   STA   __local_f0__l0_1
   LDY   #$00
   BEQ   .loop@1_start
.f0@rot@0:
   LDA   __local_f0__l0_0
   CLC
   ADC   __local_f0__0
   STA   __local_f0__l0_0
   BCC   .carry_inc@0
   INC   __local_f0__l0_1
.carry_inc@0:
   INY
   BNE   .loop@1_start
   INC   __local_f0__ps_1
.loop@1_start:
   LDA   (__local_f0__q),Y
   STA   __local_f0__0
   BNE   .f0@rot@0
   LDA   g0
   AND   #$07
   TAX
   LDA   __zpabi_f0__p1_0
   STA   __local_f0__3
   LDA   __zpabi_f0__p1_1
   STA   __local_f0__4
   CPX   #$00
   BEQ   .shift_done@40
.shift_loop@39:
   ASL   __local_f0__3
   ROL   __local_f0__4
   DEX
   BNE   .shift_loop@39
.shift_done@40:
   LDA   __zpabi_f0__p1_0
   ORA   __zpabi_f0__p1_1
   ORA   __zpabi_f0__p1_2
   ORA   __zpabi_f0__p1_3
   BNE   .or_true@2
   LDA   #$00
   STA   __local_f0__2
   BEQ   .or_end@3
.or_true@2:
   LDA   #$01
   STA   __local_f0__2
   LDA   #$00
.or_end@3:
   STA   __local_f0__1
   LDA   __local_f0__p0_0
   CMP   #$E8
   LDA   __local_f0__p0_1
   SBC   #$03
   LDA   #$00
   ROL
   STA   __local_f0__ps_1
   LDA   #$00
   BPL   .sx_done@42
   LDA   #$FF
.sx_done@42:
   PHA
   STA   __local_f0__0
   LDA   __local_f0__p0_0
   STA   HARGS
   LDA   __local_f0__p0_1
   STA   HARGS+1
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   STA   __zpabi_f4__p3_0
   LDA   HARGS+7
   STA   __zpabi_f4__p3_1
   LDA   __local_f0__3
   STA   __zpabi_f4__p0_0
   LDA   __local_f0__4
   STA   __zpabi_f4__p0_1
   LDA   __local_f0__ps_1
   STA   __zpabi_f4__p2_0
   LDA   #$00
   STA   __zpabi_f4__p2_1
   PLA
   STA   __zpabi_f4__p2_2
   LDA   __local_f0__0
   STA   __zpabi_f4__p2_3
   LDX   __local_f0__1
   LDA   __local_f0__2
   JSR   f4
   LDA   #$00
   ROL
   STA   __local_f0__0
   LDA   __local_f0__l0_0
   EOR   __local_f0__0
   STA   __local_f0__1
   LDA   __local_f0__l0_1
   STA   __local_f0__ps_1
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   __local_f0__q
   STA   __local_f0__0
   LDA   g0
   CLC
   ADC   __local_f0__1
   STA   g0
   LDA   g0+1
   ADC   __local_f0__ps_1
   STA   g0+1
   LDA   g0+2
   ADC   __local_f0__q
   STA   g0+2
   LDA   g0+3
   ADC   __local_f0__0
   STA   g0+3
   JSR   inline_str_ret
   LDA   __zpabi_f0__p1_0
   STA   HARGS+8
   LDA   __zpabi_f0__p1_1
   STA   HARGS+9
   LDA   __zpabi_f0__p1_2
   STA   HARGS+10
   LDA   __zpabi_f0__p1_3
   STA   HARGS+11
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

   LDA   #<f5
   STA   gp
   LDA   #>f5
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   LDA   #$1D
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDX   #$00
   LDA   #$5B
   JSR   f0
   DC.B  $C1, $FF, $00
   LDA   HARGS+8
   STA   $8F
   LDA   HARGS+9
   STA   $8E
   LDA   HARGS+10
   STA   $8D
   LDA   HARGS+11
   STA   $8C
   LDA   g0
   STA   $8B
   LDA   g0+1
   STA   $8A
   LDA   g0+2
   STA   $89
   LDA   g0+3
   STA   $88
   LDA   g1
   STA   $87
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   $86
   STA   $85
   STA   $84
   LDA   $8B
   EOR   $87
   STA   $87
   LDA   $8A
   EOR   $86
   STA   $86
   LDA   $89
   EOR   $85
   STA   $85
   LDA   $88
   EOR   $84
   STA   $84
   LDA   $87
   EOR   g2
   STA   $87
   LDA   $86
   EOR   g2+1
   STA   $86
   LDA   $85
   EOR   g2+2
   STA   $85
   LDA   $84
   EOR   g2+3
   STA   $84
   LDA   $8F
   EOR   $87
   STA   $C7
   LDA   $8E
   EOR   $86
   STA   $C6
   LDA   $8D
   EOR   $85
   STA   $C5
   LDA   $8C
   EOR   $84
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
   LDA   #<f5
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f5
   INY
   STA   (SSP),Y
   JSR   tail_p
   LDA   HARGS+8
   STA   $87
   LDA   HARGS+9
   STA   $86
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   $C3
   EOR   $87
   STA   $87
   LDA   $C2
   EOR   $86
   STA   $86
   LDA   $C1
   EOR   $85
   STA   $85
   LDA   $C0
   EOR   $84
   STA   $88
   LDA   $87
   EOR   tcount
   STA   $87
   LDA   $88
   STA   $84
   LDA   $C7
   EOR   $87
   STA   $87
   LDA   $C6
   EOR   $86
   STA   $86
   LDA   $C5
   EOR   $85
   STA   HARGS+2
   LDA   $C4
   EOR   $84
   STA   HARGS+3
   LDA   $87
   STA   HARGS
   LDA   $86
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $84
   LDA   HARGS+6
   STA   $85
   LDA   $87
   EOR   $84
   STA   $84
   LDA   $86
   EOR   $85
   TAX
   LDA   $84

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

g2:
   DC.L  $0000003E

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g0+2
   STA   g0+3
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$80
   STA   g0
   LDA   #$9B
   STA   g1
   RTS
