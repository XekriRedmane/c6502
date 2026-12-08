SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29
__zpabi_f1__p1_0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__zpabi_f1__p1_1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__zpabi_f1__p1_2	EQU	$82
__zpabi_f2__p2_0	EQU	$82
__zpabi_f1__p1_3	EQU	$83
__zpabi_f2__p2_1	EQU	$83
__zpabi_f1__p2_0	EQU	$84
__zpabi_f3__pp_0	EQU	$84
__zpabi_f1__p2_1	EQU	$85
__zpabi_f3__pp_1	EQU	$85
__zpabi_f3__py	EQU	$86
__local_f0__0	EQU	$87
__local_f0__1	EQU	$88
__local_f0__2	EQU	$89
__local_f0__it_1	EQU	$8A
__local_f0__it_0	EQU	$8B
__local_f0__l1_1	EQU	$8C
__local_f0__l1_0	EQU	$8D
__local_f0__3	EQU	$8E
__local_f0__4	EQU	$8F
__local_f0__5	EQU	$90
__local_f0__p0	EQU	$91
__local_f1__0	EQU	$94
__local_f2__0	EQU	$94
__local_f1__1	EQU	$95
__local_f2__1	EQU	$95
__local_f1__2	EQU	$96
__local_f2__2	EQU	$96
__local_f1__3	EQU	$97
__local_f2__3	EQU	$97
__local_f1__p0_1	EQU	$98
__local_f2__p1_1	EQU	$98
__local_f1__p0_0	EQU	$99
__local_f2__p1_0	EQU	$99
__local_f2__box3	EQU	$9A
__local_f3__0	EQU	$9F
__local_ssum__t_1	EQU	$9F
__local_f3__1	EQU	$A0
__local_ssum__t_0	EQU	$A0
__local_f3__2	EQU	$A1
__local_f3__p0_1	EQU	$A2
__local_f3__3	EQU	$A3
__local_ssum__2	EQU	$A3
__local_f3__p0_0	EQU	$A4
__local_ssum__s	EQU	$A4
__local_ssum__3	EQU	$A5

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__it_1,__local_f0__it_0,__local_f0__l1_1,__local_f0__l1_0,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__p0,__local_f0__6,__local_f0__7 indirect=false in_cycle=false param_regs=A
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__p0_1,__local_f1__p0_0,__local_f1__4 indirect=false in_cycle=false param_regs=A,X,,,,,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2_0,__zpabi_f2__p2_1 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__p1_1,__local_f2__p1_0,__local_f2__box3,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__8 indirect=false in_cycle=false param_regs=,,A,X,,
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__pp_0,__zpabi_f3__pp_1,__zpabi_f3__py locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__p0_1,__local_f3__3,__local_f3__p0_0 indirect=false in_cycle=false param_regs=A,X,,, carry=true
; def f4 params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call f0 -> f1
; call f0 -> f2
; call f1 -> sfwd
; call f1 -> ssum
; call f2 -> f3
; call f2 -> sfwd
; call f2 -> ssum
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; call sfwd -> ssum
; item sfwd section=.text local=false zero=false into=ssum
; item ssum section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f3@run0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$48 weight=28
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=22
; soft_stack
; @zp-link-meta-end

sfwd:
   SUBROUTINE

   TAY
   CLC
   ADC   g0
   STA   g0
   TYA

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   PLA
   STA   __local_ssum__s
   PLA
   STA   __local_ssum__3
   INC   __local_ssum__s
   BNE   .pull@0
   INC   __local_ssum__3
.pull@0:
   LDA   #$00
   STA   __local_ssum__t_1
   LDY   #$00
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
   INC   __local_ssum__s
   BNE   .inc_done@0
   INC   __local_ssum__3
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDA   (__local_ssum__s),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   LDA   __local_ssum__3
   PHA
   LDA   __local_ssum__s
   PHA
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

f4:
   SUBROUTINE

   ; prologue: 9 arg bytes, 0 local bytes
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

   LDY   #$07
   LDA   (FP),Y
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0B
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
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$CF
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$29
   INY
   STA   (SSP),Y
   LDA   #$46
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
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
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$CF
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$29
   INY
   STA   (SSP),Y
   LDA   #$46
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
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

   STA   __local_f3__p0_0
   STX   __local_f3__p0_1
   LDA   g0
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAY
   LDA   g0
   AND   __local_f3__p0_0
   STA   __local_f3__2
   TYA
   AND   __local_f3__p0_1
   STA   __local_f3__1
   LDA   g0
   BEQ   .lnot_true@3
   LDA   #$00
   BEQ   .lnot_end@4
.lnot_true@3:
   LDA   #$01
.lnot_end@4:
   STA   __local_f3__0
   LDA   __local_f3__1
   BNE   .thread@0
   LDA   __local_f3__2
   CMP   __local_f3__0
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   __local_f3__3
   LDY   #$00
   LDA   (__zpabi_f3__pp_0),Y
   CLC
   ADC   __local_f3__p0_0
   STA   __local_f3__1
   INY
   LDA   (__zpabi_f3__pp_0),Y
   ADC   __local_f3__p0_1
   STA   (__zpabi_f3__pp_0),Y
   LDA   __local_f3__1
   DEY
   STA   (__zpabi_f3__pp_0),Y
   LDA   (__zpabi_f3__pp_0),Y
   STA   __local_f3__p0_1
   INY
   LDA   (__zpabi_f3__pp_0),Y
   STA   __local_f3__2
   LDA   __local_f3__3
   CLC
   ADC   __zpabi_f3__py
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   TYA
   CMP   __local_f3__3
   TXA
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   JSR   f3@run0
   STA   __local_f3__1
   LDA   __local_f3__p0_1
   CMP   #$02
   LDA   __local_f3__2
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   AND   __local_f3__1
   CMP   #$01
   RTS

f3@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__p1_0
   STX   __local_f2__p1_1
   LDA   g0
   BMI   .sx_neg@10
   LDA   #$00
   BEQ   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   TAY
   LDA   g0
   CLC
   ADC   __zpabi_f2__p0_0
   STA   __local_f2__3
   TYA
   ADC   __zpabi_f2__p0_1
   STA   __local_f2__2
   LDA   g0
   BMI   .sx_neg@12
   LDA   #$00
   BEQ   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   STA   __local_f2__0
   LDA   __local_f2__p1_0
   EOR   g0
   STA   __local_f2__1
   TXA
   EOR   __local_f2__0
   STA   __local_f2__0
   LDA   __local_f2__3
   CMP   __local_f2__1
   LDA   __local_f2__2
   SBC   __local_f2__0
   LDA   #$00
   ROL
   STA   __local_f2__3
   LDA   __local_f2__p1_0
   CMP   #$FF
   TXA
   SBC   #$7F
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   BCC   .and_false@4
   LDA   #$00
   AND   __local_f2__3
   BEQ   .and_false@4
   LDA   #$01
   BNE   .and_end@5
.and_false@4:
   LDA   #$00
.and_end@5:
   STA   __local_f2__2
   LDA   #$E8
   ORA   __local_f2__3
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   PHA
   LDA   g0
   STA   HARGS+1
   LDA   __local_f2__p1_0
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   JSR   sfwd
   DC.B  $00
   STA   __local_f2__0
   PLA
   EOR   __local_f2__0
   CLC
   ADC   __local_f2__3
   STA   __local_f2__box3
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_f2__box3+1
   LDA   __local_f2__2
   ORA   __local_f2__p1_0
   TAY
   LDA   __zpabi_f2__p0_0
   CMP   #$01
   LDA   __zpabi_f2__p0_1
   SBC   #$00
   LDA   #$00
   ROL
   STA   __zpabi_f3__py
   LDA   #<__local_f2__box3
   STA   __zpabi_f3__pp_0
   LDA   #>__local_f2__box3
   STA   __zpabi_f3__pp_1
   LDX   __local_f2__p1_1
   TYA
   JSR   f3
   LDA   __local_f2__p1_0
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0_0
   STX   __local_f1__p0_1
   LDA   g0
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_f1__2
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_f1__1
   STA   __local_f1__0
   LDA   __zpabi_f1__p1_0
   CMP   g0
   LDA   __zpabi_f1__p1_1
   SBC   __local_f1__2
   LDA   __zpabi_f1__p1_2
   SBC   __local_f1__1
   LDA   __zpabi_f1__p1_3
   SBC   __local_f1__0
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   JSR   f3@run0
   CMP   __local_f1__p0_0
   LDA   #$00
   SBC   __local_f1__p0_1
   BVC   .cmp_novf@23
   EOR   #$80
.cmp_novf@23:
   ASL
   LDA   #$00
   ROL
   STA   __local_f1__p0_0
   LDA   __zpabi_f1__p1_0
   ORA   __zpabi_f1__p1_1
   ORA   __zpabi_f1__p1_2
   ORA   __zpabi_f1__p1_3
   BEQ   .lnot_true@24
   LDA   #$00
   BEQ   .lnot_end@25
.lnot_true@24:
   LDA   #$01
.lnot_end@25:
   STA   __local_f1__2
   LDA   __zpabi_f1__p1_0
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   TAY
   LDA   __zpabi_f1__p1_0
   ORA   #$01
   STA   HARGS+2
   TYA
   STA   HARGS+3
   LDA   __zpabi_f1__p2_0
   STA   HARGS
   LDA   __zpabi_f1__p2_1
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   CMP   __local_f1__2
   LDA   HARGS+5
   SBC   #$00
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   JSR   f3@run0
   STA   __local_f1__p0_1
   LDA   #$00
   BPL   .sx_done@30
   LDA   #$FF
.sx_done@30:
   STA   __local_f1__3
   LDA   __zpabi_f1__p2_0
   ORA   #$01
   STA   __local_f1__1
   LDA   __zpabi_f1__p2_1
   STA   __local_f1__0
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   HARGS+6
   STA   HARGS+7
   LDA   __local_f1__p0_1
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   __local_f1__3
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_f1__1
   STA   HARGS+4
   LDA   __local_f1__0
   STA   HARGS+5
   JSR   udivmod32
   LDA   HARGS+12
   JSR   ssum
   DC.B  $7F, $05, $78, $00
   LDA   __zpabi_f1__p1_0
   ORA   #$01
   STA   HARGS+4
   LDA   __zpabi_f1__p1_1
   STA   HARGS+5
   STA   HARGS+1
   LDA   __zpabi_f1__p1_2
   STA   HARGS+6
   STA   HARGS+2
   LDA   __zpabi_f1__p1_0
   STA   HARGS
   LDA   __zpabi_f1__p1_3
   STA   HARGS+7
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   JSR   sfwd
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00
   LDA   #$00
   BPL   .sx_done@34
   LDA   #$FF
.sx_done@34:
   STA   HARGS+10
   STA   HARGS+11
   LDA   __local_f1__p0_0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   RTS

f0:
   SUBROUTINE

   STA   __local_f0__p0
   SEC
   LDA   #$00
   SBC   __local_f0__p0
   STA   __local_f0__it_1
   LDA   #$00
   SBC   #$00
   STA   __local_f0__2
   LDA   g0
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   __local_f0__0
   LDA   __local_f0__2
   CMP   __local_f0__0
   BNE   .cmp_true@37
   LDA   __local_f0__it_1
   CMP   g0
   BNE   .cmp_true@37
   LDA   #$00
   BEQ   .cmp_end@38
.cmp_true@37:
   LDA   #$01
.cmp_end@38:
   STA   __local_f0__5
   EOR   #$FF
   STA   __local_f0__l1_0
   LDA   #$00
   EOR   #$FF
   STA   __local_f0__l1_1
   LDA   g0
   BMI   .sx_neg@40
   LDA   #$00
   BEQ   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   TAY
   LDA   __local_f0__l1_0
   SEC
   SBC   __local_f0__5
   STA   __local_f0__1
   LDA   __local_f0__l1_1
   SBC   #$00
   STA   __local_f0__0
   LDA   g0
   EOR   __local_f0__1
   STA   __local_f0__4
   TYA
   EOR   __local_f0__0
   STA   __local_f0__3
   LDA   #$00
   STA   __local_f0__it_0
   LDY   #$00
   STY   __local_f0__it_1
.loop@1_start:
   LDA   __local_f0__it_0
   CMP   #$03
   LDA   __local_f0__it_1
   SBC   #$00
   BVC   .jcmp_novf@42
   EOR   #$80
.jcmp_novf@42:
   BMI   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDA   g0
   BMI   .sx_neg@43
   LDA   #$00
   BEQ   .sx_done@44
.sx_neg@43:
   LDA   #$FF
.sx_done@44:
   STA   HARGS+1
   LDA   __local_f0__4
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__3
   STA   HARGS+3
   LDA   g0
   STA   HARGS
   JSR   sdivmod16
   LDX   HARGS+5
   LDA   g0
   BMI   .sx_neg@45
   LDA   #$00
   BEQ   .sx_done@46
.sx_neg@45:
   LDA   #$FF
.sx_done@46:
   STA   __local_f0__0
   LDA   __local_f0__p0
   CLC
   ADC   g0
   STA   __zpabi_f1__p2_0
   LDA   #$00
   ADC   __local_f0__0
   STA   __zpabi_f1__p2_1
   LDA   #$FF
   STA   __zpabi_f1__p1_0
   LDA   #$00
   STA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p1_2
   STA   __zpabi_f1__p1_3
   LDA   HARGS+4
   JSR   f1
   LDA   HARGS+8
   CLC
   ADC   __local_f0__it_0
   STA   __local_f0__1
   LDA   HARGS+9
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
   BNE   .lb_skip@0
   INC   __local_f0__it_1
.lb_skip@0:
   JMP   .loop@1_start
.loop@1_break:
   LDA   __local_f0__p0
   ORA   __local_f0__p0
   STA   __local_f0__0
   LDA   __local_f0__5
   CMP   #$64
   BEQ   .cmp_true@47
   LDA   #$00
   BEQ   .cmp_end@48
.cmp_true@47:
   LDA   #$01
.cmp_end@48:
   STA   __zpabi_f2__p2_0
   LDA   __local_f0__l1_0
   STA   __zpabi_f2__p0_0
   LDA   #$00
   STA   __zpabi_f2__p0_1
   STA   __zpabi_f2__p2_1
   LDX   #$00
   LDA   __local_f0__0
   JSR   f2
   STA   __local_f0__0
   LDA   __local_f0__4
   EOR   __local_f0__0
   STA   __local_f0__it_0
   LDA   __local_f0__3
   STA   __local_f0__it_1
   LDA   __local_f0__5
   ASL
   TAY
   LDA   #$00
   STA   __local_f0__2
   ROL   __local_f0__2
   TYA
   CLC
   ADC   __local_f0__5
   BCC   .carry_inc@1
   INC   __local_f0__2
.carry_inc@1:
   ORA   __local_f0__2
   BNE   .or_true@8
   LDA   __local_f0__it_0
   ORA   #$01
   STA   HARGS+2
   LDA   __local_f0__it_1
   STA   HARGS+3
   LDA   __local_f0__5
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   sdivmod16
   LDA   HARGS+4
   ORA   HARGS+5
   BNE   .or_true@8
   LDA   #$00
   BEQ   .or_end@9
.or_true@8:
   LDA   #$01
.or_end@9:
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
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
   LDA   #$75
   JSR   f0
   LDA   HARGS+8
   STA   $87
   LDA   HARGS+9
   STA   $86
   LDA   HARGS+10
   STA   $85
   LDA   HARGS+11
   STA   $84
   LDA   g0
   STA   $83
   BMI   .sx_neg@49
   LDA   #$00
   BEQ   .sx_done@50
.sx_neg@49:
   LDA   #$FF
.sx_done@50:
   STA   $82
   STA   $81
   STA   $80
   LDA   $87
   EOR   $83
   STA   $C7
   LDA   $86
   EOR   $82
   STA   $C6
   LDA   $85
   EOR   $81
   STA   $C5
   LDA   $84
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
   LDA   #<f4
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f4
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
   LDA   #$48
   STA   g0
   RTS
