SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gu	EQU	$29
tt	EQU	$2D
zp	EQU	$3D
vb	EQU	$3F
gp	EQU	$42
g0	EQU	$44
g1	EQU	$45
__local_f0__0	EQU	$80
__local_f1__0	EQU	$80
__local_sum_rest__t_3	EQU	$80
__zpabi_f3__a0_0	EQU	$80
__zpabi_f4__a1_0	EQU	$80
__local_f0__n3	EQU	$81
__local_f1__n7	EQU	$81
__local_sum_rest__t_2	EQU	$81
__zpabi_f3__a0_1	EQU	$81
__zpabi_f4__a1_1	EQU	$81
__local_f0__q1	EQU	$82
__local_f1__q5	EQU	$82
__local_sum_rest__t_0	EQU	$82
__zpabi_f3__a0_2	EQU	$82
__zpabi_f4__a1_2	EQU	$82
__local_f0__1	EQU	$83
__local_f1__1	EQU	$83
__local_sum_rest__0	EQU	$83
__zpabi_f3__a0_3	EQU	$83
__local_sum_rest__k	EQU	$84
__zpabi_f3__a1_0	EQU	$84
__zpabi_f3__a1_1	EQU	$85
__zpabi_f3__a3_0	EQU	$86
__zpabi_f3__a3_1	EQU	$87
__local_main__0	EQU	$88
__local_main__1	EQU	$89
__local_main__2	EQU	$8A
__local_main__3	EQU	$8B
__local_main__4	EQU	$8C
__local_main__compound_literal_3	EQU	$8D
__local_main__compound_literal_2	EQU	$8E
__local_main__compound_literal_1	EQU	$8F
__local_f4__compound_literal_1	EQU	$96
__local_f3__1	EQU	$97
__local_f4__n15	EQU	$97
__local_f3__w11	EQU	$98
__local_f4__w14_0	EQU	$98
__local_f3__2	EQU	$99
__local_f4__w14_1	EQU	$99
__local_f3__q10	EQU	$9A
__local_f4__q13	EQU	$9A
__local_mix__4	EQU	$9A
__local_f3__3	EQU	$9B
__local_f4__0	EQU	$9B
__local_mix__5	EQU	$9B
__local_f4__1	EQU	$9C
__local_mix__v_1	EQU	$9C
__local_f4__a0	EQU	$9D
__local_mix__v_0	EQU	$9D

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__n3,__local_f0__q1,__local_f0__1 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__n7,__local_f1__q5,__local_f1__1 indirect=false in_cycle=false
; def f3 params=__zpabi_f3__a0_0,__zpabi_f3__a0_1,__zpabi_f3__a0_2,__zpabi_f3__a0_3,__zpabi_f3__a1_0,__zpabi_f3__a1_1,__zpabi_f3__a2,__zpabi_f3__a3_0,__zpabi_f3__a3_1 locals=__local_f3__0,__local_f3__1,__local_f3__w11,__local_f3__2,__local_f3__q10,__local_f3__3 indirect=false in_cycle=false param_regs=,,,,,,Y,, nz=true preserves=Y
; def f4 params=__zpabi_f4__a0,__zpabi_f4__a1_0,__zpabi_f4__a1_1,__zpabi_f4__a1_2 locals=__local_f4__compound_literal_1,__local_f4__n15,__local_f4__w14_0,__local_f4__w14_1,__local_f4__q13,__local_f4__0,__local_f4__1,__local_f4__a0 indirect=false in_cycle=false param_regs=A,,,
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__compound_literal_3,__local_main__compound_literal_2,__local_main__compound_literal_1,__local_main__compound_literal_0,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> f1
; call main -> f3
; call main -> f4
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item main@run6 section=.text local=true zero=false
; item main@run5 section=.text local=true zero=false
; item main@run4 section=.text local=true zero=false
; item main@run3 section=.text local=true zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item gl section=.data local=false zero=false
; item gf section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item wt section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item ft section=.rodata local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=2 weights=0:1
; branches f1 count=13 weights=0:1
; branches f3 count=6 weights=2:1,3:1,4:2
; branches f4 count=6 weights=1:2,3:1,4:1,5:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gu size=4 at=auto def=true init=$4D,$00,$00,$00
; zp tt size=16 at=auto def=true init=$01,$FF,$02,$03,$04,$05,$00,$00,$00,$80,$00,$00,$00,$00,$00,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vb size=3 at=auto def=true init=$01,$02,$03
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=66
; zp g0 size=1 at=auto def=true init=$03 weight=30
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=25
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   ; prologue: 8 arg bytes, 0 local bytes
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

   LDA   #<sb
   STA   __local_f0__q1
   LDA   #>sb
   STA   __local_f0__1
   LDA   #$00
   STA   __local_f0__n3
   LDY   #$00
.loop@0_continue:
   LDA   (__local_f0__q1),Y
   INC   __local_f0__q1
   BNE   .inc_done@0
   INC   __local_f0__1
.inc_done@0:
   ORA   #$00
   BEQ   .loop@0_break
   INC   __local_f0__n3
   JMP   .loop@0_continue
.loop@0_break:
   LDA   g1
   EOR   __local_f0__n3
   STA   g1
   LDA   vb
   STA   __local_f0__1
   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   __local_f0__0
   LDA   #>vb
   ADC   #$00
   STA   __local_f0__n3
   LDY   #$00
   LDA   (__local_f0__0),Y
   EOR   #$FF
   SEC
   ADC   __local_f0__1
   STA   vb
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   TAY
   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   __local_f0__0
   LDA   #>vb
   ADC   #$00
   STA   __local_f0__n3
   TYA
   LDY   #$00
   STA   (__local_f0__0),Y
   LDA   vb
   CLC
   ADC   #$01
   STA   vb
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   __local_f0__0
   LDY   #$03
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$08
   LDA   (gp),Y
   AND   __local_f0__0
   DEY
   STA   (gp),Y
   LDA   tt+8

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$0A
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

f1:
   SUBROUTINE

   ; prologue: 8 arg bytes, 0 local bytes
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

   LDA   #<msg
   STA   __local_f1__q5
   LDA   #>msg
   STA   __local_f1__1
   LDA   #$00
   STA   __local_f1__n7
   LDY   #$00
.loop@1_continue:
   LDA   (__local_f1__q5),Y
   INC   __local_f1__q5
   BNE   .inc_done@1
   INC   __local_f1__1
.inc_done@1:
   ORA   #$00
   BEQ   .loop@1_break
   INC   __local_f1__n7
   JMP   .loop@1_continue
.loop@1_break:
   LDA   g0
   ASL
   CLC
   ADC   g0
   CLC
   ADC   __local_f1__n7
   STA   g0
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0E
   LDA   (DPTR),Y
   STA   __local_f1__q5
   LDY   #$03
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   STA   __local_f1__1
   LDA   g0
   LSR
   LSR
   LSR
   LSR
   LSR
   CLC
   LDY   #$00
   ADC   (__local_f1__q5),Y
   CLC
   ADC   #$36
   STA   (__local_f1__q5),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$07
   LDA   (DPTR),Y
   AND   #$0F
   BEQ   .case@3
   CMP   #$01
   BEQ   .case@4
   CMP   #$02
   BNE   .f1@reach@0
.if_end@4:
.case@5:
   LDA   vw
   LDX   vw+1
   STX   __local_f1__n7
   CLC
   ADC   #$02
   BCC   .carry_inc@0
   INC   __local_f1__n7
.carry_inc@0:
   JMP   .switch@2_break
.f1@reach@0:
   JMP   .default@6
.case@3:
   LDY   #$04
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .jcmp_skip@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BEQ   .cond_else@2
.jcmp_skip@0:
   LDA   gp
   STA   __local_f1__n7
   LDA   gp+1
   JMP   .cond_end@3
.cond_else@2:
   STA   __local_f1__n7
   INY
   LDA   (FP),Y
.cond_end@3:
   STA   __local_f1__q5
   LDY   #$00
   LDA   (__local_f1__n7),Y
   CLC
   ADC   #$A5
   STA   (__local_f1__n7),Y
.case@4:
   LDY   #$04
   LDA   (FP),Y
   CMP   gp+1
   BNE   .jcmp_skip@1
   DEY
   LDA   (FP),Y
   CMP   gp
   BEQ   .if_end@4
.jcmp_skip@1:
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f1__n7
   LDA   gp+1
   ADC   #$00
   STA   __local_f1__q5
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   LDA   (__local_f1__n7),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$0A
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
.default@6:
   LDA   vw
   LDX   vw+1
   LSR
   BCC   .if_end@5
   INC   g1
   BNE   .inc_done@2
   INC   g1+1
.inc_done@2:
.if_end@5:
   LDA   vw
   STA   __local_f1__0
   LDA   vw+1
   LSR
   ROR   __local_f1__0
   LSR
   TAY
   ROR   __local_f1__0
   LDA   __local_f1__0
   STA   vw
   TYA
   STA   vw+1
   LDA   vw
   STA   __local_f1__0
   LDA   vw+1
   STA   __local_f1__n7
   INC   __local_f1__0
   BNE   .inc_done@3
   INC   __local_f1__n7
.inc_done@3:
   LDA   __local_f1__0
.switch@2_break:
   STA   vw
   LDA   __local_f1__n7
   STA   vw+1
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+7,X

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$0A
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

f3:
   SUBROUTINE

   TYA
   PHA
   LDA   #<sb
   STA   __local_f3__q10
   STA   __local_f3__w11
   LDA   #>sb
   STA   __local_f3__3
   STA   __local_f3__2
   LDY   #$00
   BEQ   .loop@7_continue
.f3@rot@2:
   CMP   (__local_f3__w11),Y
   BNE   .loop@7_break
   INC   __local_f3__q10
   BNE   .inc_done@4
   INC   __local_f3__3
.inc_done@4:
   INC   __local_f3__w11
   BNE   .loop@7_continue
   INC   __local_f3__2
.loop@7_continue:
   LDA   (__local_f3__q10),Y
   STA   __local_f3__1
   BNE   .f3@rot@2
.loop@7_break:
   LDY   #$00
   LDA   (__local_f3__w11),Y
   EOR   #$FF
   SEC
   ADC   __local_f3__1
   BEQ   .if_end@8
   INC   g0
.if_end@8:
   LDA   #$80
   TAX
   PLA
   TAY
   TXA
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__a0
   LSR
   AND   #$03
   STA   __local_f4__1
   ASL
   ASL
   STA   __local_f4__q13
   LDA   __local_f4__a0
   AND   #$03
   PHA
   CLC
   ADC   __local_f4__q13
   TAX
   LDY   #$08
   LDA   (gp),Y
   EOR   #$FF
   SEC
   ADC   gu+2
   CLC
   ADC   m2,X
   STA   __local_f4__compound_literal_1
   PLA
   CLC
   ADC   __local_f4__q13
   TAX
   LDA   __local_f4__compound_literal_1
   STA   m2,X
   LDA   #$00
   STA   __local_f4__n15
   BEQ   .loop@8_continue
.f4@rot@3:
   INC   __local_f4__n15
.loop@8_continue:
   LDX   __local_f4__n15
   LDA   sb,X
   BNE   .f4@rot@3
   LDA   #<sb
   CLC
   ADC   __local_f4__n15
   STA   __local_f4__w14_0
   LDA   #>sb
   ADC   #$00
   STA   __local_f4__w14_1
   LDA   #<sb
   STA   __local_f4__q13
   LDA   #>sb
   STA   __local_f4__0
   LDY   #$00
   BEQ   .loop@9_continue
.f4@rot@4:
   LDA   __local_f4__w14_0
   SEC
   SBC   #$01
   STA   __local_f4__w14_0
   BCS   .carry_inc@1
   DEC   __local_f4__w14_1
.carry_inc@1:
   LDA   (__local_f4__w14_0),Y
   TAX
   LDA   (__local_f4__q13),Y
   STA   (__local_f4__w14_0),Y
   TXA
   STA   (__local_f4__q13),Y
   INC   __local_f4__q13
   BNE   .loop@9_continue
   INC   __local_f4__0
.loop@9_continue:
   LDA   __local_f4__q13
   CMP   __local_f4__w14_0
   LDA   __local_f4__0
   SBC   __local_f4__w14_1
   BCC   .f4@rot@4
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_f4__n15
   LDA   gp+1
   ADC   #$00
   STA   __local_f4__w14_0
   LDA   __local_f4__a0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   LDA   (__local_f4__n15),Y
   PHA
   LDA   __local_f4__1
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+14,X
   STA   __local_f4__w14_0
   LDA   nod+15,X
   STA   __local_f4__w14_1
   LDY   #$01
   LDA   (__local_f4__w14_0),Y
   STA   __local_f4__compound_literal_1
   INY
   LDA   (__local_f4__w14_0),Y
   ASL   __local_f4__compound_literal_1
   ROL
   ASL   __local_f4__compound_literal_1
   ROL
   STA   __local_f4__n15
   PLA
   LDX   __local_f4__compound_literal_1
   LDY   __local_f4__n15
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@10_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@10_break
.lb_skip@0:
   ASL
   ASL
   ASL
   ASL
   STA   __local_sum_rest__0
   TAX
   LDA   nod,X
   LDX   #$00
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+1,Y
   LDX   nod+2,Y
   JSR   mix
   LDA   #>(nod+3)
   STA   __local_sum_rest__t_2
   LDA   #<(nod+3)
   CLC
   ADC   __local_sum_rest__0
   STA   __local_sum_rest__t_3
   BCC   .carry_inc@2
   INC   __local_sum_rest__t_2
.carry_inc@2:
   LDY   __local_sum_rest__k
   LDA   (__local_sum_rest__t_3),Y
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+3,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+7,X
   LDX   #$00
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+8,Y
   LDX   nod+9,Y
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+10,Y
   LDX   nod+11,Y
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+12,Y
   LDX   nod+13,Y
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+14,X
   SEC
   SBC   #<nod
   STA   HARGS
   LDA   nod+15,X
   JSR   sum_rest@run0
   JSR   mix
   LDA   __local_sum_rest__k
   ASL
   ASL
   STA   __local_sum_rest__t_2
   TAX
   LDA   tt,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   tt+1,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   tt+3,X
   LDX   #$00
   JSR   mix
   LDA   __local_sum_rest__k
   ASL
   TAY
   LDA   wt,Y
   LDX   wt+1,Y
   JSR   mix
   LDA   __local_sum_rest__k
   CLC
   ADC   __local_sum_rest__t_2
   TAX
   LDA   m2,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   m2+1,X
   LDX   #$00
   JSR   mix
   LDA   __local_sum_rest__k
   AND   #$01
   STA   __local_sum_rest__0
   ASL
   STA   __local_sum_rest__t_2
   ASL
   CLC
   ADC   __local_sum_rest__t_2
   STA   __local_sum_rest__t_3
   CLC
   ADC   #<mm
   STA   __local_sum_rest__t_2
   LDA   #>mm
   ADC   #$00
   STA   __local_sum_rest__t_0
   LDY   __local_sum_rest__t_3
   LDA   mm+4,Y
   LDX   mm+5,Y
   JSR   mix
   LDY   __local_sum_rest__k
   LDA   (__local_sum_rest__t_2),Y
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   vb,X
   STA   __local_sum_rest__t_3
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__k
   JMP   .loop@10_start
.loop@10_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@5:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@5
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@6:
   LDX   __local_sum_rest__t_2
   LDA   buf,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   sb,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$10
   BCC   .sum_rest@rot@6
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@4
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   LDX   #$00
   JSR   mix
   LDA   gp
   SEC
   SBC   #<nod
   STA   HARGS
   LDA   gp+1
   JSR   sum_rest@run0
   JSR   mix
   LDX   gf+1
   LDA   gf
   JSR   mix
   LDX   gf+3
   LDA   gf+2

mix:
   SUBROUTINE

   STA   __local_mix__v_0
   STX   __local_mix__v_1
   LDA   h
   STA   __local_mix__4
   LDA   h+1
   STA   __local_mix__5
   LDX   #$05
.shift_loop@2:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@2
   LSR
   LSR
   LSR
   ORA   __local_mix__4
   EOR   __local_mix__v_0
   TAY
   LDA   __local_mix__5
   EOR   __local_mix__v_1
   TAX
   TYA
   CLC
   ADC   #$01
   STA   h
   TXA
   ADC   #$00
   STA   h+1
   RTS

sum_rest@run0:
   SUBROUTINE

   SBC   #>nod
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDX   HARGS+5
   RTS

main:
   SUBROUTINE

   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__2
   INY
   LDA   (gp),Y
   STA   __local_main__3
   DEY
   LDA   (__local_main__2),Y
   STA   __local_main__0
   INY
   LDA   (__local_main__2),Y
   STA   __local_main__1
   LDY   #$06
   LDA   (__local_main__0),Y
   LDX   #$FE
   STX   __zpabi_f4__a1_0
   LDX   #$C7
   STX   __zpabi_f4__a1_1
   LDX   #$E2
   STX   __zpabi_f4__a1_2
   JSR   f4
   STY   __local_main__compound_literal_3
   STX   __local_main__4
   STA   __local_main__3
   LDA   #$FE
   STA   __zpabi_f4__a1_0
   LDA   #$01
   JSR   main@run5
   LDA   #$01
   JSR   f4
   STY   __local_main__2
   STA   __local_main__0
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   gp
   LDY   #$01
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   LDA   __local_main__3
   INY
   STA   (SSP),Y
   LDA   __local_main__4
   INY
   STA   (SSP),Y
   LDA   __local_main__compound_literal_3
   INY
   STA   (SSP),Y
   LDA   __local_main__0
   INY
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   __local_main__2
   INY
   STA   (SSP),Y
   JSR   f0
   JSR   main@run3
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   z0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   #$00
   STA   __zpabi_f4__a1_0
   STA   __zpabi_f4__a1_1
   LDA   #$01
   STA   __zpabi_f4__a1_2
   LDA   by,X
   JSR   f4
   STY   __local_main__compound_literal_3
   STX   __local_main__4
   STA   __local_main__3
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__0
   INY
   LDA   (gp),Y
   STA   __local_main__1
   LDY   #$00
   LDA   (__local_main__0),Y
   LDX   #$80
   STX   __zpabi_f4__a1_0
   LDX   #$01
   STX   __zpabi_f4__a1_1
   LDX   #$00
   STX   __zpabi_f4__a1_2
   JSR   f4
   STY   __local_main__2
   STA   __local_main__0
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<nod
   LDY   #$01
   STA   (SSP),Y
   LDA   #>nod
   INY
   STA   (SSP),Y
   LDA   __local_main__3
   INY
   STA   (SSP),Y
   LDA   __local_main__4
   INY
   STA   (SSP),Y
   LDA   __local_main__compound_literal_3
   INY
   STA   (SSP),Y
   LDA   __local_main__0
   INY
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   __local_main__2
   INY
   STA   (SSP),Y
   JSR   f1
   JSR   main@run3
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDY   #$07
   LDA   (gp),Y
   JSR   main@run1
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   g0
   ASL
   CLC
   ADC   g0
   STA   __local_main__4
   LDA   g0
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt,X
   STA   __zpabi_f3__a0_0
   LDA   tt+1,X
   STA   __zpabi_f3__a0_1
   LDA   tt+2,X
   STA   __zpabi_f3__a0_2
   LDA   tt+3,X
   STA   __zpabi_f3__a0_3
   LDA   #<nod
   STA   __zpabi_f3__a1_0
   LDA   #>nod
   STA   __zpabi_f3__a1_1
   LDA   #$01
   STA   __zpabi_f3__a3_0
   LDA   #$00
   STA   __zpabi_f3__a3_1
   LDY   #$01
   JSR   f3
   CLC
   ADC   __local_main__4
   STA   g0
   LDX   #$00
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   #$04
   STA   __zpabi_f4__a1_0
   LDA   #$FF
   JSR   main@run5
   LDY   #$00
   LDA   (gp),Y
   JSR   f4
   STA   __zpabi_f4__a1_0
   STX   __zpabi_f4__a1_1
   STY   __zpabi_f4__a1_2
   LDA   #$82
   JSR   f4
   JSR   main@run2
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   z0
   JSR   main@run6
   STA   __local_main__compound_literal_1
   LDA   #>nod
   ADC   #$00
   STA   __local_main__compound_literal_2
   LDA   #$FF
   STA   __zpabi_f4__a1_0
   JSR   main@run5
   LDA   #$01
   JSR   f4
   STY   __local_main__compound_literal_3
   STX   __local_main__4
   STA   __local_main__3
   LDY   #$0A
   LDA   (gp),Y
   LDX   #$7F
   STX   __zpabi_f4__a1_0
   LDX   #$FF
   STX   __zpabi_f4__a1_1
   LDX   #$00
   STX   __zpabi_f4__a1_2
   JSR   f4
   STY   __local_main__2
   STA   __local_main__0
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   __local_main__compound_literal_1
   LDY   #$01
   STA   (SSP),Y
   LDA   __local_main__compound_literal_2
   INY
   STA   (SSP),Y
   LDA   __local_main__3
   INY
   STA   (SSP),Y
   LDA   __local_main__4
   INY
   STA   (SSP),Y
   LDA   __local_main__compound_literal_3
   INY
   STA   (SSP),Y
   LDA   __local_main__0
   INY
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   __local_main__2
   INY
   STA   (SSP),Y
   JSR   f0
   JSR   main@run3
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   g0
   AND   #$01
   TAX
   LDA   #$04
   STA   __zpabi_f4__a1_0
   LDA   #$FF
   STA   __zpabi_f4__a1_1
   LDA   #$7F
   STA   __zpabi_f4__a1_2
   LDA   tt+10,X
   JSR   f4
   STY   __local_main__compound_literal_3
   STX   __local_main__4
   STA   __local_main__3
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__0
   INY
   LDA   (gp),Y
   STA   __local_main__1
   LDY   #$00
   LDA   (__local_main__0),Y
   LDX   #$03
   STX   __zpabi_f4__a1_0
   LDX   #$FF
   STX   __zpabi_f4__a1_1
   LDX   #$7F
   STX   __zpabi_f4__a1_2
   JSR   f4
   STY   __local_main__2
   STA   __local_main__0
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   gp
   LDY   #$01
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   LDA   __local_main__3
   INY
   STA   (SSP),Y
   LDA   __local_main__4
   INY
   STA   (SSP),Y
   LDA   __local_main__compound_literal_3
   INY
   STA   (SSP),Y
   LDA   __local_main__0
   INY
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   __local_main__2
   INY
   STA   (SSP),Y
   JSR   f1
   ORA   #$00
   BEQ   .if_end@11
   INC   g0
.if_end@11:
   LDA   g0
   LDX   #$00
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   nod+56
   JSR   main@run1
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   by+4
   PHA
   LDA   g0
   JSR   main@run6
   STA   __local_main__4
   LDA   #>nod
   ADC   #$00
   STA   __local_main__3
   LDA   by+1
   SEC
   SBC   #$01
   STA   __local_main__2
   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   TAX
   LDA   gu,X
   STA   HARGS
   LDA   gu+1,X
   STA   HARGS+1
   LDA   #$01
   STA   HARGS+2
   LDA   #$80
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   STA   __zpabi_f3__a3_0
   LDA   HARGS+7
   STA   __zpabi_f3__a3_1
   LDA   #$07
   STA   __zpabi_f3__a0_0
   LDA   #$00
   STA   __zpabi_f3__a0_1
   STA   __zpabi_f3__a0_3
   PLA
   STA   __zpabi_f3__a0_2
   LDA   __local_main__4
   STA   __zpabi_f3__a1_0
   LDA   __local_main__3
   STA   __zpabi_f3__a1_1
   LDY   __local_main__2
   JSR   f3
   BEQ   .if_end@12
   INC   g0
.if_end@12:
   LDA   g0
   LDX   #$00
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   z0
   EOR   #$FF
   PHA
   LDA   #$7F
   STA   __zpabi_f4__a1_0
   LDA   #$00
   STA   __zpabi_f4__a1_1
   LDA   #$80
   STA   __zpabi_f4__a1_2
   LDA   #$01
   JSR   f4
   STA   __zpabi_f4__a1_0
   STX   __zpabi_f4__a1_1
   STY   __zpabi_f4__a1_2
   PLA
   JSR   f4
   JSR   main@run2
   JSR   mix
   JSR   main@run4
   JSR   mix
   LDA   z0
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   LDX   gl+3
   JSR   mix
   LDA   gu
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   LDX   gu+3
   JSR   mix
   LDA   vw
   LDX   vw+1
   JSR   mix
   LDA   vl
   TAY
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   TYA
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h+1
   AND   #$7F
   TAX
   LDA   h
   RTS

main@run6:
   SUBROUTINE

   AND   #$03
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   RTS

main@run5:
   SUBROUTINE

   STA   __zpabi_f4__a1_1
   LDA   #$00
   STA   __zpabi_f4__a1_2
   RTS

main@run4:
   SUBROUTINE

   LDX   g1+1
   LDA   g1
   RTS

main@run3:
   SUBROUTINE

   EOR   g1
   STA   g1
   LDA   g0
   LDX   #$00
   RTS

main@run2:
   SUBROUTINE

   TXA
   CLC
   ADC   g1
   STA   g1
   TYA
   ADC   g1+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   RTS

main@run1:
   SUBROUTINE

   LDY   #$00
   STA   (zp),Y
   LDA   by+15
   CLC
   ADC   #$03
   STA   by+15
   LDA   g0
   LDX   #$00
   RTS

gl:
   DC.L  $89ABCDEF

gf:
   DC.L  $40200000

gd:
   DC.L  $00000000
   DC.L  $C01F0000

nod:
   DC.B  $01
   DC.W  $0002
   DC.B  $03, $04, $05, $06
   DC.B  $07
   DC.W  $0008
   DC.L  $00000009
   DC.W  nod+16
   DC.B  $0B
   DC.W  $012C
   DC.B  $01, $00, $00, $00
   DC.B  $02
   DC.W  $0258
   DC.B  $01, $02, $03, $04
   DC.W  nod+32
   DS.B  14
   DC.W  nod+48
   DC.B  $FF
   DS.B  13
   DC.W  nod

ps:
   DC.W  nod+32
   DC.W  nod
   DC.W  nod+16

mm:
   DC.B  $01, $02, $03, $04
   DC.W  $0005
   DC.B  $09, $00, $00, $00
   DC.W  $03E8

by:
   DC.B  $01, $02, $03, $FA, $80, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00

wt:
   DC.W  $0001
   DC.W  $0100
   DC.W  $FFFF
   DC.W  $0080

m2:
   DS.B  16

buf:
   DC.B  $48, $65, $6C, $6C, $6F, $2C, $20, $77, $6F, $72, $00, $00, $00, $00, $00, $00

sb:
   DC.B  $68, $65, $6C, $70, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00

msg:
   DC.B  $73, $6F, $6D, $65, $20, $74, $65, $78, $74, $20, $7A, $00

vw:
   DC.W  $0009

vl:
   DC.L  $00010000

ft:
   DC.W  f0
   DC.W  f1
   DC.W  f1
   DC.W  f0

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   gu+1
   STA   gu+2
   STA   gu+3
   STA   tt+6
   STA   tt+7
   STA   tt+8
   STA   tt+10
   STA   tt+11
   STA   tt+12
   STA   tt+13
   STA   tt+14
   STA   tt+15
   LDA   #$03
   STA   g0
   STA   tt+3
   STA   vb+2
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   STA   tt+2
   STA   vb+1
   LDA   #$09
   STA   z0
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #$4D
   STA   gu
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #$01
   STA   tt
   STA   vb
   LDA   #$FF
   STA   tt+1
   LDA   #$04
   STA   tt+4
   LDA   #$05
   STA   tt+5
   LDA   #$80
   STA   tt+9
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
