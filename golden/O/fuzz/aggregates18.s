SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gu	EQU	$29
zp	EQU	$2D
vl	EQU	$2F
gp	EQU	$33
g0	EQU	$35
g1	EQU	$36
__local_f1__0	EQU	$80
__local_sum_rest__t_3	EQU	$80
__zpabi_f0__a0_0	EQU	$80
__local_f1__w3	EQU	$81
__local_sum_rest__t_2	EQU	$81
__zpabi_f0__a0_1	EQU	$81
__local_f1__a0	EQU	$82
__local_sum_rest__t_0	EQU	$82
__zpabi_f0__a0_2	EQU	$82
__local_f1__q2	EQU	$83
__local_sum_rest__0	EQU	$83
__zpabi_f0__a0_3	EQU	$83
__local_f1__1	EQU	$84
__local_sum_rest__k	EQU	$84
__zpabi_f0__a0_4	EQU	$84
__zpabi_f0__a0_5	EQU	$85
__zpabi_f0__a2_0	EQU	$86
__zpabi_f0__a2_1	EQU	$87
__zpabi_f0__a2_2	EQU	$88
__zpabi_f0__a2_3	EQU	$89
__local_f0__0	EQU	$8A
__local_f0__1	EQU	$8B
__local_mix__4	EQU	$8B
__local_f0__2	EQU	$8C
__local_mix__5	EQU	$8C
__local_f0__3	EQU	$8D
__local_mix__v_1	EQU	$8D
__local_f0__a1	EQU	$8E
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a0_2,__zpabi_f0__a0_3,__zpabi_f0__a0_4,__zpabi_f0__a0_5,__zpabi_f0__a1,__zpabi_f0__a2_0,__zpabi_f0__a2_1,__zpabi_f0__a2_2,__zpabi_f0__a2_3 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__a1 indirect=false in_cycle=false param_regs=,,,,,,Y,,,, changes=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a0_2,__zpabi_f0__a0_3,__zpabi_f0__a0_4,__zpabi_f0__a0_5
; def f1 params=__zpabi_f1__a0 locals=__local_f1__0,__local_f1__w3,__local_f1__a0,__local_f1__q2,__local_f1__1 indirect=false in_cycle=false param_regs=A preserves=X
; def f2 params= locals= indirect=false in_cycle=true
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f2 -> f2
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gl section=.data local=false zero=false
; item gf section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item tt section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item wt section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vb section=.data local=false zero=false
; item vw section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f1 count=5 weights=2:1,3:1,4:2
; branches f2 count=4 weights=2:1,3:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gu size=4 at=auto def=true init=$4D,$00,$00,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vl size=4 at=auto def=true init=$00,$00,$01,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=60
; zp g0 size=1 at=auto def=true init=$03 weight=16
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=8
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   STY   __local_f0__a1
   LDA   #<__zpabi_f0__a0_0
   STA   zp
   LDA   #>__zpabi_f0__a0_0
   STA   zp+1
   LDA   #$00
   STA   mm+6
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_f0__1
   LDA   gp+1
   ADC   #$00
   STA   __local_f0__2
   TYA
   LSR
   AND   #$03
   TAY
   LDA   g0
   ORA   (__local_f0__1),Y
   STA   mm+7
   LDA   #$00
   STA   mm+8
   STA   mm+9
   TYA
   ASL
   ASL
   ASL
   ASL
   STA   __local_f0__3
   LDA   #>(nod+10)
   STA   __local_f0__1
   LDA   #<(nod+10)
   CLC
   ADC   __local_f0__3
   STA   __local_f0__3
   BCC   .carry_inc@0
   INC   __local_f0__1
.carry_inc@0:
   LDA   __local_f0__a1
   CLC
   ADC   #$01
   AND   #$01
   ASL
   CLC
   ADC   __local_f0__3
   STA   __local_f0__0
   BCC   .carry_inc@1
   INC   __local_f0__1
.carry_inc@1:
   LDY   #$00
   LDA   (__local_f0__0),Y
   STA   mm+10
   INY
   LDA   (__local_f0__0),Y
   STA   mm+11
   LDA   __zpabi_f0__a0_0
   CLC
   ADC   __local_f0__a1
   CLC
   ADC   z0
   TAY
   LDA   __local_f0__a1
   AND   #$03
   TAX
   TYA
   SEC
   SBC   gu,X
   LDY   #$00
   AND   (gp),Y
   STA   (gp),Y
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDX   #$01
   TXA
   RTS

f1:
   SUBROUTINE

   TAY
   TXA
   PHA
   TYA
   STA   __local_f1__a0
   LDA   z0
   BEQ   .f1@ssa_block@3
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_f1__0
   LDA   gp+1
   ADC   #$00
   STA   __local_f1__w3
   LDA   __local_f1__a0
   AND   #$03
   TAY
   LDA   (__local_f1__0),Y
   BNE   .if_end@2
.f1@ssa_block@3:
   LDA   #<(by+16)
   STA   __local_f1__q2
   LDA   #>(by+16)
   STA   __local_f1__1
   LDA   #<by
   STA   __local_f1__w3
   LDA   #>by
   STA   __local_f1__a0
   LDX   #$05
   LDY   #$00
.loop@0_start:
   LDA   (__local_f1__w3),Y
   INC   __local_f1__w3
   BNE   .inc_done@0
   INC   __local_f1__a0
.inc_done@0:
   EOR   #$0F
   STA   (__local_f1__q2),Y
   INC   __local_f1__q2
   BNE   .inc_done@1
   INC   __local_f1__1
.inc_done@1:
   DEX
   BNE   .loop@0_start
.if_end@2:
   LDA   #$02
   LDY   #$07
   STA   (gp),Y
   PLA
   TAX
   RTS

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 0 local bytes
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
   AND   #$03
   STA   $81
   BEQ   .if_end@4
   AND   #$03
   STA   $80
   LDA   $81
   SEC
   SBC   #$01
   STA   $82
   LDA   $80
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   STA   $81
   LDA   #>nod
   ADC   #$00
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f2
   ORA   #$00
   BEQ   .if_end@5
   INC   g0
.if_end@5:
.if_end@4:
   LDA   #<by
   STA   $82
   LDA   #>by
   STA   $83
   JMP   .loop@1_start
.f2@rot@0:
   LDY   #$00
   LDA   ($82),Y
   EOR   #$7F
   INY
   STA   ($82),Y
   LDA   $82
   ADC   #$02
   STA   $82
   BCC   .loop@1_start
   INC   $83
.loop@1_start:
   LDA   $82
   CMP   #<(by+32)
   LDA   $83
   SBC   #>(by+32)
   BCC   .f2@rot@0
   LDA   z0

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$05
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

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@2_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@2_break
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
   BCC   .carry_inc@3
   INC   __local_sum_rest__t_2
.carry_inc@3:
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
   JMP   .loop@2_start
.loop@2_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@1:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@1
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@2:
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
   BCC   .sum_rest@rot@2
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@2
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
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
.shift_loop@0:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@0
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

   ; prologue: 0 arg bytes, 1 local bytes, 1 callee-saved bytes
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

   LDA   mm+6
   STA   $93
   LDA   mm+7
   STA   $92
   LDA   mm+8
   STA   $91
   LDA   mm+9
   STA   $90
   LDA   mm+10
   STA   $8F
   LDA   mm+11
   STA   $8E
   LDA   z0
   ASL
   LDA   #$00
   ROL
   TAY
   LDA   gu
   STA   $8D
   LDA   gu+1
   STA   $8C
   LDA   gu+2
   STA   $8B
   LDA   gu+3
   STA   $8A
   LDA   $93
   STA   __zpabi_f0__a0_0
   LDA   $92
   STA   __zpabi_f0__a0_1
   LDA   $91
   STA   __zpabi_f0__a0_2
   LDA   $90
   STA   __zpabi_f0__a0_3
   LDA   $8F
   STA   __zpabi_f0__a0_4
   LDA   $8E
   STA   __zpabi_f0__a0_5
   LDA   $8D
   STA   __zpabi_f0__a2_0
   LDA   $8C
   STA   __zpabi_f0__a2_1
   LDA   $8B
   STA   __zpabi_f0__a2_2
   LDA   $8A
   STA   __zpabi_f0__a2_3
   JSR   f0
   CLC
   ADC   g0
   STA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$80
   JSR   f1
   LDA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   tt+9
   STA   $8A
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8A
   LDY   #$01
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f2
   EOR   g1
   STA   g1
   LDA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $8C
   ASL
   CLC
   ADC   $8C
   STA   $C0
   LDA   #$00
   STA   __zpabi_f0__a0_0
   LDY   #$00
   LDA   (zp),Y
   STA   __zpabi_f0__a0_1
   LDA   #$00
   STA   __zpabi_f0__a0_2
   STA   __zpabi_f0__a0_3
   LDY   #$0E
   LDA   (gp),Y
   STA   $8A
   INY
   LDA   (gp),Y
   STA   $8B
   LDY   #$01
   LDA   ($8A),Y
   STA   __zpabi_f0__a0_4
   INY
   LDA   ($8A),Y
   STA   __zpabi_f0__a0_5
   LDA   tt
   STA   $8A
   EOR   z0
   TAX
   LDY   #$0A
   LDA   (gp),Y
   STA   __zpabi_f0__a2_0
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_1
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_2
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_3
   TXA
   TAY
   JSR   f0
   CLC
   ADC   $C0
   STA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   gp
   CLC
   ADC   #$0A
   STA   $8B
   LDA   gp+1
   ADC   #$00
   STA   $8C
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   ($8B),Y
   CLC
   ADC   #$01
   STA   $8A
   JSR   f1
   LDA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   $8B
   EOR   (gp),Y
   STA   $8A
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8A
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f2
   CLC
   ADC   g0
   STA   g0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   STA   $8A
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $8A
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $8A
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $8A
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $8A
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $8A
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $8A
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $8A
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $8A
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $8A
   LDA   h+1
   AND   #$7F
   TAX
   LDA   $8A

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$03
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

tt:
   DC.B  $01
   DC.B  $FF
   DC.B  $02, $03
   DC.B  $04
   DC.B  $05
   DS.B  3
   DC.B  $80
   DS.B  6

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

vb:
   DC.B  $01, $02, $03

vw:
   DC.W  $0009

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   gu+1
   STA   gu+2
   STA   gu+3
   STA   vl
   STA   vl+1
   STA   vl+3
   LDA   #$03
   STA   g0
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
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
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   #$01
   STA   vl+2
   RTS
