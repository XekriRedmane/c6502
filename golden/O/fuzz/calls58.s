SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$2C
__zpabi_f0__p0_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_f0__p1_0	EQU	$82
__zpabi_f0__p1_1	EQU	$83
__zpabi_f0__py	EQU	$84
__local_f2__0	EQU	$85
__zpabi_f1__p0_0	EQU	$85
__zpabi_f1__p0_1	EQU	$86
__local_f2__2	EQU	$87
__zpabi_f1__p0_2	EQU	$87
__local_f2__3	EQU	$88
__zpabi_f1__p0_3	EQU	$88
__local_f2__4	EQU	$89
__zpabi_f1__p2_0	EQU	$89
__local_f2__5	EQU	$8A
__zpabi_f1__p2_1	EQU	$8A
__zpabi_f1__py	EQU	$8B
__local_f0__0	EQU	$8C
__local_f0__1	EQU	$8D
__local_f0__it_1	EQU	$8E
__local_f0__it_0	EQU	$8F
__local_f0__l1_0	EQU	$90
__local_f0__l1_1	EQU	$91
__local_f0__2	EQU	$92
__local_f0__p2_1	EQU	$93
__local_f0__p2_0	EQU	$94
__local_f1__0	EQU	$97

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__py locals=__local_f0__0,__local_f0__1,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_0,__local_f0__l1_1,__local_f0__2,__local_f0__p2_1,__local_f0__p2_0,__local_f0__3,__local_f0__4 indirect=false in_cycle=false param_regs=S,S,,,,,A,X, carry=true
; def f1 params=__zpabi_f1__ps_0,__zpabi_f1__ps_1,__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p0_2,__zpabi_f1__p0_3,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1,__zpabi_f1__py locals=__local_f1__0 indirect=false in_cycle=false param_regs=S,S,,,,,A,X,,, carry=true
; def f2 params=__zpabi_f2__py locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5 indirect=false in_cycle=false param_regs=A nz=true
; def f3 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call f0 -> f2
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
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
; zp g0 size=4 at=auto def=true init=$A4,$00,$00,$00 weight=15
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=20
; soft_stack
; @zp-link-meta-end

f3:
   SUBROUTINE

   LDX   #$FF
   LDA   #$9D
   RTS

tail_g:
   SUBROUTINE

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

   INY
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

f2:
   SUBROUTINE

   LDA   g0
   ORA   #$01
   STA   HARGS+4
   LDA   g0+1
   STA   HARGS+5
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+6
   STA   HARGS+2
   LDA   g0
   STA   HARGS
   LDA   g0+3
   STA   HARGS+7
   STA   HARGS+3
   JSR   udivmod32
   LDA   HARGS+12
   STA   __local_f2__5
   LDA   g0
   AND   #$07
   STA   HARGS+4
   LDX   #$03
.f2@reroll@0:
   LDA   g0,X
   STA   HARGS,X
   DEX
   BPL   .f2@reroll@0
   JSR   lsr32
   LDA   HARGS+5
   STA   __local_f2__4
   LDA   g0
   STA   __local_f2__3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f2__2
   STA   HARGS+1
   LDA   __local_f2__3
   STA   HARGS
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   CMP   __local_f2__3
   LDA   HARGS+7
   SBC   __local_f2__2
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f2__3
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   TAY
   TAX
   LDA   __local_f2__5
   SEC
   SBC   __local_f2__4
   PHA
   LDA   __local_f2__3
   CLC
   SBC   #$00
   LDA   #$00
   SBC   #$00
   TYA
   SBC   #$00
   TXA
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f2__0
   PLA
   CMP   __local_f2__0
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

f1:
   SUBROUTINE

   LDA   g0+3
   ORA   g0+2
   ORA   g0+1
   ORA   g0
   BEQ   .cmp_end@6
   LDA   #$01
.cmp_end@6:
   STA   __local_f1__0
   JSR   inline_str_ret
   LDA   __local_f1__0
   CMP   #$01
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p2_0
   STX   __local_f0__p2_1
   LDA   __zpabi_f0__p0_0
   CMP   #$FF
   LDA   __zpabi_f0__p0_1
   SBC   #$7F
   LDA   #$00
   ROL
   EOR   #$01
   STA   __local_f0__2
   LDA   #$00
   STA   __local_f0__l1_1
   LDA   __zpabi_f0__p0_0
   CLC
   SBC   __local_f0__p2_0
   LDA   __zpabi_f0__p0_1
   SBC   __local_f0__p2_1
   LDA   #$00
   ROL
   STA   __local_f0__l1_0
   LDA   #$00
   BPL   .sx_done@8
   LDA   #$FF
.sx_done@8:
   STA   __local_f0__it_0
   LDA   __zpabi_f0__p1_0
   EOR   #$64
   STA   __local_f0__1
   LDY   __zpabi_f0__p1_1
   LDA   g0
   STA   __local_f0__0
   LDA   __zpabi_f0__p0_0
   AND   #$07
   TAX
   BEQ   .shift_done@10
.shift_loop@9:
   ASL   __local_f0__0
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   LDA   __local_f0__l1_0
   STA   __zpabi_f1__p0_0
   LDA   #$00
   STA   __zpabi_f1__p0_1
   LDA   __local_f0__it_0
   STA   __zpabi_f1__p0_2
   STA   __zpabi_f1__p0_3
   LDA   #$FF
   STA   __zpabi_f1__p2_0
   LDA   #$7F
   STA   __zpabi_f1__p2_1
   LDA   __local_f0__0
   STA   __zpabi_f1__py
   TYA
   TAX
   LDA   __local_f0__1
   JSR   f1
   DC.B  $C1, $FF, $00
   BCC   .if_else@1
   LDA   __local_f0__2
   CLC
   ADC   #$03
   STA   __local_f0__l1_0
   BCC   .if_end@0
   INC   __local_f0__l1_1
   BCS   .if_end@0
.if_else@1:
   LDA   __local_f0__2
   EOR   #$05
   STA   __local_f0__l1_0
.if_end@0:
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@2_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@11
   EOR   #$80
.jcmp_novf@11:
   BPL   .loop@2_break
   LDA   __zpabi_f0__p1_0
   JSR   f2
   STA   __local_f0__1
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   TAY
   LDA   __local_f0__1
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__1
   TYA
   ADC   __local_f0__it_1
   STA   __local_f0__0
   LDA   __local_f0__l1_0
   CLC
   ADC   __local_f0__1
   STA   __local_f0__l1_0
   LDA   __local_f0__l1_1
   ADC   __local_f0__0
   STA   __local_f0__l1_1
   INC   __local_f0__it_0
   BNE   .loop@2_start
   INC   __local_f0__it_1
   JMP   .loop@2_start
.loop@2_break:
   LDA   g0
   CLC
   ADC   __local_f0__l1_0
   STA   g0
   LDA   g0+1
   ADC   __local_f0__l1_1
   STA   g0+1
   BCC   .carry_inc@1
   INC   g0+2
   BNE   .carry_inc@1
   INC   g0+3
.carry_inc@1:
   LDA   __local_f0__p2_1
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_f0__1
   STA   __local_f0__0
   LDA   g0
   CMP   __local_f0__p2_0
   LDA   g0+1
   SBC   __local_f0__p2_1
   LDA   g0+2
   SBC   __local_f0__1
   LDA   g0+3
   SBC   __local_f0__0
   LDA   #$00
   ROL
   STA   __local_f0__0
   LDA   __zpabi_f0__p1_0
   CMP   __local_f0__0
   LDA   __zpabi_f0__p1_1
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_f0__0
   JSR   inline_str_ret
   LDA   __local_f0__0
   CMP   #$01
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 6 local bytes, 6 callee-saved bytes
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
   LDA   $C4
   INY
   STA   (FP),Y
   LDA   $C5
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
   LDA   #$38
   STA   __zpabi_f0__p0_0
   LDA   #$00
   STA   __zpabi_f0__p0_1
   STA   __zpabi_f0__p1_1
   LDA   #$8F
   STA   __zpabi_f0__p1_0
   LDA   #$12
   STA   __zpabi_f0__py
   LDX   #$00
   LDA   #$05
   JSR   f0
   DC.B  $48, $45, $4C, $4C, $4F, $00
   LDA   #$00
   ROL
   STA   $89
   LDA   g0
   STA   $88
   LDA   g0+1
   STA   $87
   LDA   g0+2
   STA   $86
   LDA   g0+3
   STA   $85
   LDA   $89
   EOR   $88
   STA   $C5
   LDA   #$00
   EOR   $87
   STA   $C4
   LDA   #$00
   EOR   $86
   STA   $C3
   LDA   #$00
   EOR   $85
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
   LDA   #<f3
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f3
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $86
   STX   $85
   LDA   $C1
   EOR   $86
   STA   $88
   LDA   $C0
   EOR   $85
   STA   $87
   LDA   #$00
   STA   $89
   LDA   $88
   EOR   tcount
   STA   $88
   LDA   #$00
   STA   $86
   STA   $85
   LDA   $C5
   EOR   $88
   STA   $88
   LDA   $C4
   EOR   $87
   STA   $87
   LDA   $C3
   STA   HARGS+2
   LDA   $C2
   STA   HARGS+3
   LDA   $88
   STA   HARGS
   LDA   $87
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $85
   LDA   HARGS+6
   STA   $86
   LDA   $88
   EOR   $85
   STA   $85
   LDA   $87
   EOR   $86
   TAX
   LDA   $85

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
   ADC   #$08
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
   STA   g0+1
   STA   g0+2
   STA   g0+3
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$A4
   STA   g0
   RTS
