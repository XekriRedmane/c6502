SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29
__local_f2__0	EQU	$80
__local_f5__0	EQU	$80
__zpabi_f0__pp_0	EQU	$80
__zpabi_f3__p0_0	EQU	$80
__local_f2__l0_3	EQU	$81
__local_f5__1	EQU	$81
__zpabi_f0__pp_1	EQU	$81
__zpabi_f3__p0_1	EQU	$81
__local_f0__0	EQU	$82
__local_f2__l0_2	EQU	$82
__local_f5__2	EQU	$82
__zpabi_f3__p0_2	EQU	$82
__local_f0__1	EQU	$83
__local_f2__l0_0	EQU	$83
__local_f5__3	EQU	$83
__zpabi_f3__p0_3	EQU	$83
__local_f0__2	EQU	$84
__local_f2__ps	EQU	$84
__local_f5__4	EQU	$84
__zpabi_f3__p1_0	EQU	$84
__local_f2__1	EQU	$85
__local_f5__5	EQU	$85
__zpabi_f3__p1_1	EQU	$85
__local_f0__4	EQU	$86
__local_f2__pp	EQU	$86
__zpabi_f3__p2_0	EQU	$86
__local_f0__5	EQU	$87
__local_f2__2	EQU	$87
__zpabi_f3__p2_1	EQU	$87
__local_f0__6	EQU	$88
__local_f0__p0_1	EQU	$89
__local_f0__p0_0	EQU	$8A

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__pp_0,__zpabi_f0__pp_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__p0_1,__local_f0__p0_0 indirect=false in_cycle=false param_regs=A,X,, carry=true
; def f2 params=__zpabi_f2__pp_0,__zpabi_f2__pp_1,__zpabi_f2__ps_0,__zpabi_f2__ps_1 locals=__local_f2__0,__local_f2__l0_3,__local_f2__l0_2,__local_f2__l0_0,__local_f2__ps,__local_f2__1,__local_f2__pp,__local_f2__2 indirect=false in_cycle=false param_regs=A,X,S,S nz=true
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p3 locals=__local_f3__0,__local_f3__1 indirect=false in_cycle=false param_regs=,,,,,,,,Y nz=true
; def f5 params= locals=__local_f5__0,__local_f5__1,__local_f5__2,__local_f5__3,__local_f5__4,__local_f5__5 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f5 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$09 weight=8
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=12
; soft_stack
; @zp-link-meta-end

f5:
   SUBROUTINE

   ; prologue: 16 arg bytes, 0 local bytes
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

   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f5__1
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f5__0
   LDA   __local_f5__1
   CLC
   LDY   #$0D
   ADC   (FP),Y
   STA   __local_f5__1
   LDA   __local_f5__0
   INY
   ADC   (FP),Y
   STA   __local_f5__0
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__1
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f5__0
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   __local_f5__3
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f5__2
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f5__1
   STA   __local_f5__0
   LDA   __local_f5__3
   SEC
   LDY   #$05
   SBC   (FP),Y
   STA   __local_f5__5
   LDA   __local_f5__2
   INY
   SBC   (FP),Y
   STA   __local_f5__4
   LDA   __local_f5__1
   INY
   SBC   (FP),Y
   STA   __local_f5__3
   LDA   __local_f5__0
   INY
   SBC   (FP),Y
   STA   __local_f5__2
   LDY   #$0D
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@0
   LDA   #$01
   BNE   .and_end@1
.and_false@0:
   LDA   #$00
.and_end@1:
   STA   __local_f5__1
   LDA   __local_f5__5
   CMP   __local_f5__1
   LDA   __local_f5__4
   SBC   #$00
   LDA   __local_f5__3
   SBC   #$00
   LDA   __local_f5__2
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   STA   __local_f5__0
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f5__0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9

   ; epilogue
   CLC
   LDA   FP
   ADC   #$12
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
   SBC   #$10
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<tbox
   LDY   #$01
   STA   (SSP),Y
   LDA   #>tbox
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$54
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$08
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$AC
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$B4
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
   SBC   #$10
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<tbox
   DEY
   STA   (SSP),Y
   LDA   #>tbox
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$54
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$08
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$AC
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$B4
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

f3:
   SUBROUTINE

   LDA   __zpabi_f3__p1_0
   STA   HARGS
   LDA   __zpabi_f3__p1_1
   STA   HARGS+1
   LDA   #$65
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   udivmod16
   SEC
   LDA   #$00
   SBC   HARGS+4
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__pp
   STX   __local_f2__2
   PLA
   STA   __local_f2__ps
   PLA
   STA   __local_f2__1
   INC   __local_f2__ps
   BNE   .pull@5
   INC   __local_f2__1
.pull@5:
   LDA   g0
   STA   __local_f2__l0_0
   LDY   #$01
   LDA   (__local_f2__pp),Y
   STA   __local_f2__l0_3
   DEY
   LDA   (__local_f2__pp),Y
   CLC
   ADC   g0
   BCC   .carry_inc@0
   INC   __local_f2__l0_3
.carry_inc@0:
   STA   (__local_f2__pp),Y
   LDA   __local_f2__l0_3
   INY
   STA   (__local_f2__pp),Y
   LDX   #$00
   LDA   #$00
   STA   __local_f2__l0_2
   STA   __local_f2__l0_3
   DEY
   BEQ   .loop@0_start
.f2@rot@0:
   LDA   __local_f2__l0_0
   CLC
   ADC   __local_f2__0
   STA   __local_f2__l0_0
   BCC   .carry_inc@1
   INX
   BNE   .carry_inc@1
   INC   __local_f2__l0_2
   BNE   .carry_inc@1
   INC   __local_f2__l0_3
.carry_inc@1:
   INC   __local_f2__ps
   BNE   .loop@0_start
   INC   __local_f2__1
.loop@0_start:
   LDA   (__local_f2__ps),Y
   STA   __local_f2__0
   BNE   .f2@rot@0
   LDA   __local_f2__1
   PHA
   LDA   __local_f2__ps
   PHA
   LDA   __local_f2__l0_0
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0_0
   STX   __local_f0__p0_1
   STA   HARGS
   STX   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   LDA   #$7F
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   STA   __local_f0__5
   LDA   HARGS+7
   STA   __local_f0__6
   LDA   __local_f0__p0_0
   EOR   g0
   AND   #$07
   TAX
   BEQ   .shift_done@7
.shift_loop@6:
   ASL   __local_f0__5
   ROL   __local_f0__6
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDA   #$00
   CMP   __local_f0__p0_1
   BNE   .cmp_true@8
   LDA   g0
   CMP   __local_f0__p0_0
   BNE   .cmp_true@8
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   STA   __local_f0__2
   LDA   g0
   BNE   .or_true@6
   LDA   __local_f0__5
   ORA   __local_f0__6
   BNE   .or_true@6
   LDA   #$00
   STA   __local_f0__1
   BEQ   .vthread@0
.or_true@6:
   LDA   #$01
   STA   __local_f0__1
   LDA   #$00
   BNE   .thread@0
.vthread@0:
   LDA   __local_f0__2
   CMP   __local_f0__1
   BEQ   .cmp_true@11
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   STA   __local_f0__4
   LDA   __local_f0__5
   CLC
   ADC   __local_f0__p0_0
   STA   __local_f0__1
   LDA   __local_f0__6
   ADC   __local_f0__p0_1
   STA   __local_f0__0
   LDY   #$00
   LDA   (__zpabi_f0__pp_0),Y
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   INY
   LDA   (__zpabi_f0__pp_0),Y
   ADC   __local_f0__0
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__1
   DEY
   STA   (__zpabi_f0__pp_0),Y
   LDA   __local_f0__4
   BEQ   .cmp_end@14
   SEC
   RTS
.cmp_end@14:
   CMP   #$01
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 7 local bytes, 5 callee-saved bytes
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
   LDA   #$05
   LDY   #$06
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$06
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   LDA   $82
   STA   __zpabi_f0__pp_0
   LDA   $83
   STA   __zpabi_f0__pp_1
   LDX   #$01
   LDA   #$09
   JSR   f0
   LDA   #$00
   ROL
   STA   $82
   EOR   g0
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
   STA   $85
   LDA   HARGS+9
   STA   $84
   LDA   HARGS+10
   STA   $83
   LDA   HARGS+11
   STA   $82
   LDA   $C3
   EOR   $85
   STA   $85
   LDA   $C2
   EOR   $84
   STA   $84
   LDA   $C1
   EOR   $83
   STA   $83
   LDA   $C0
   EOR   $82
   STA   $86
   LDA   $85
   EOR   tcount
   STA   $85
   LDA   $86
   STA   $82
   LDA   $C4
   EOR   $85
   STA   $85
   LDA   #$00
   EOR   $84
   STA   $84
   LDA   #$00
   EOR   $83
   STA   HARGS+2
   LDA   #$00
   EOR   $82
   STA   HARGS+3
   LDA   $85
   STA   HARGS
   LDA   $84
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $82
   LDA   HARGS+6
   STA   $83
   LDA   $85
   EOR   $82
   STA   $82
   LDA   $84
   EOR   $83
   TAX
   LDA   $82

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
   CLC
   LDA   FP
   ADC   #$09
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
   LDA   #$09
   STA   g0
   RTS
