SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gl	EQU	$29
zp	EQU	$2D
gp	EQU	$2F
g0	EQU	$31
g1	EQU	$32
__local_f0__0	EQU	$80
__local_sum_rest__t_3	EQU	$80
__local_f0__1	EQU	$81
__local_f1__1	EQU	$81
__local_sum_rest__t_2	EQU	$81
__local_f0__2	EQU	$82
__local_sum_rest__t_0	EQU	$82
__local_f0__3	EQU	$83
__local_sum_rest__0	EQU	$83
__local_f0__4	EQU	$84
__local_sum_rest__k	EQU	$84
__local_f0__5	EQU	$85
__local_f1__i27	EQU	$87
__local_f1__p23_1	EQU	$88
__local_f1__p23_0	EQU	$89
__local_f1__4	EQU	$8A
__local_mix__4	EQU	$8B
__local_mix__5	EQU	$8C
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__a0_2,__local_f1__a0_1,__local_f1__a0_0,__local_f1__i27,__local_f1__p23_1,__local_f1__p23_0,__local_f1__4 indirect=false in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gu section=.data local=false zero=false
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
; item vl section=.data local=false zero=false
; item ft@split section=.rodata local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; split ft@split table=ft width=2 count=4
; branches f1 count=2 weights=0:1,1:2
; branches f2 count=8 weights=2:1,3:1,4:1,5:1,6:1,7:1
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=4 weights=0:1,1:1,2:1,3:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp zp size=2 at=auto def=true init=<by,>by
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=6560
; zp g0 size=1 at=auto def=true init=$03 weight=204
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=263
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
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

   LDA   vl
   TAY
   LDA   vl+1
   PHA
   LDA   vl+2
   STA   __local_f0__5
   LDA   vl+3
   STA   __local_f0__4
   LDA   z0
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   TYA
   EOR   nod+10,X
   STA   __local_f0__3
   PLA
   EOR   nod+11,X
   STA   __local_f0__2
   LDA   __local_f0__5
   EOR   nod+12,X
   STA   __local_f0__1
   LDA   __local_f0__4
   EOR   nod+13,X
   LDX   __local_f0__3
   STX   vl
   LDX   __local_f0__2
   STX   vl+1
   LDX   __local_f0__1
   STX   vl+2
   STA   vl+3
   LDA   vl
   LDX   vl+1
   LDX   vl+2
   LDX   vl+3
   LSR
   BCC   .if_end@10
   INC   g1
   BNE   .inc_done@0
   INC   g1+1
.inc_done@0:
.if_end@10:
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__0+1
   LDY   #$00
   LDA   (__local_f0__0),Y
   STA   __local_f0__0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAX
   LDA   __local_f0__0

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

   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   #$01
   AND   #$01
   ASL
   STA   __local_f1__4
   LDA   #<tt
   STA   __local_f1__p23_0
   LDA   #>tt
   STA   __local_f1__p23_1
   LDA   #$04
   STA   __local_f1__i27
   LDY   #$03
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
.f1@rot@0:
   LDX   __local_f1__4
   LDA   ps,X
   TAY
   LDA   ps+1,X
   PHA
   LDA   ps+1
   PHA
   LDA   ps
   STA   ps,X
   PLA
   STA   ps+1,X
   TYA
   STA   ps
   PLA
   STA   ps+1
   LDY   #$06
   LDA   (FP),Y
   LSR
   AND   #$01
   ASL
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   LDA   __local_f1__p23_0
   CLC
   ADC   #$04
   STA   __local_f1__p23_0
   BCC   .loop@17_start
   INC   __local_f1__p23_1
.loop@17_start:
   DEC   __local_f1__i27
   BNE   .f1@rot@0
   LDA   z0
   AND   #$03
   ASL
   TAY
   LDA   wt,Y
   LDX   wt+1,Y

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

   ; prologue: 4 arg bytes, 5 local bytes, 5 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$06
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

   LDA   ft@split+2
   STA   $C3
   LDA   ft@split+6
   STA   $C4
   LDY   #$0E
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   DEY
   LDA   ($80),Y
   STA   $82
   INY
   LDA   ($80),Y
   STA   $81
   LDA   $82
   CLC
   ADC   #$03
   STA   $80
   BCC   .carry_inc@1
   INC   $81
.carry_inc@1:
   LDA   z0
   AND   #$03
   TAY
   LDA   ($80),Y
   STA   $C2
   LDY   #$08
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $C1
   LDY   #$08
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   STA   $C0
   LDA   g0
   LSR
   AND   #$03
   TAX
   LDA   ft@split,X
   STA   $84
   LDA   ft@split+4,X
   STA   $85
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0E
   LDA   (DPTR),Y
   STA   $80
   LDY   #$0A
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   STA   $81
   LDY   #$00
   LDA   ($80),Y
   STA   $83
   LDY   #$0E
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   LDY   #$01
   LDA   ($80),Y
   STA   $82
   INY
   LDA   ($80),Y
   STA   $81
   LDY   #$0A
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$07
   LDA   (DPTR),Y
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
   LDA   $84
   STA   DPTR
   LDA   $85
   STA   DPTR+1
   JSR   icall
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $C2
   LDY   #$01
   STA   (SSP),Y
   LDA   $C1
   INY
   STA   (SSP),Y
   LDA   $C0
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $C3
   STA   DPTR
   LDA   $C4
   STA   DPTR+1
   JSR   icall
   ORA   #$00
   BEQ   .if_end@14
   INC   g0
.if_end@14:
   LDA   #<mm
   STA   $85
   LDX   #>mm
.loop@19_start:
   CPX   #>(mm+12)
   BNE   .jcmp_skip@2
   CMP   #<(mm+12)
   BNE   .lb_skip@1
   JMP   .loop@19_break
.lb_skip@1:
.jcmp_skip@2:
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $80
   LDA   #>vb
   ADC   #$00
   STA   $81
   LDY   #$00
   LDA   ($80),Y
   LSR
   BCC   .if_end@15
   INC   g1
   BNE   .inc_done@1
   INC   g1+1
.inc_done@1:
.if_end@15:
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $82
   LDA   #>vb
   ADC   #$00
   STA   $83
   LDA   ($82),Y
   LDY   #$07
   EOR   (gp),Y
   LDY   #$00
   STA   ($82),Y
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $81
   LDA   #>vb
   ADC   #$00
   STA   $82
   LDA   ($81),Y
   SEC
   SBC   #$01
   STA   ($81),Y
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $83
   LDA   #>vb
   ADC   #$00
   STA   $84
   LDA   ($83),Y
   STA   $82
   LDA   z0
   CMP   g0
   BNE   .cond_else@16
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   INY
   LDA   (DPTR),Y
   LDY   #$00
   ORA   (gp),Y
   JMP   .cond_end@17
.cond_else@16:
   LDA   (gp),Y
.cond_end@17:
   STA   $81
   LDY   #$03
   LDA   (gp),Y
   STA   $80
   TYA
   SEC
   SBC   $80
   ORA   $81
   EOR   $82
   LDY   #$00
   STA   ($83),Y
   LDA   $85
   CLC
   ADC   #$06
   STA   $85
   BCC   .lb_skip@0
   INX
.lb_skip@0:
   JMP   .loop@19_start
.loop@19_break:
   LDA   tt+9
   STA   $82
   LDY   #$0A
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   AND   #$02
   CLC
   ADC   nod+42
   CLC
   ADC   $82
   STA   tt+9
   LDA   (gp),Y
   STA   $C0
   LDA   ft@split+1
   STA   $84
   LDA   ft@split+5
   STA   $85
   LDA   #$01
   STA   $83
   LDA   #$FF
   STA   $82
   LDA   #$7F
   STA   $81
   LDA   mm+3
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDA   #$7F
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $84
   STA   DPTR
   LDA   $85
   STA   DPTR+1
   JSR   icall
   AND   $C0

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
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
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
   PLA
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@20_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@2
   JMP   .loop@20_break
.lb_skip@2:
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
   JMP   .loop@20_start
.loop@20_break:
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
   BEQ   .cmp_true@5
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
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
.shift_loop@3:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@3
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

   ; prologue: 0 arg bytes, 2 local bytes, 2 callee-saved bytes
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

   LDA   #$00
   STA   $C1
.loop@23_start:
   LDA   $C1
   CMP   #$03
   BCC   .lb_skip@3
   JMP   .loop@23_break
.lb_skip@3:
   LDA   gu+2
   STA   $82
   LDA   g1
   STA   $81
   LDA   g1+1
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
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
   LDA   z0
   INY
   STA   (SSP),Y
   JSR   f0
   CLC
   ADC   g0
   STA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $82
   ASL
   CLC
   ADC   $82
   STA   $C0
   LDA   g0
   STA   $85
   LDA   z0
   LSR
   STA   $84
   AND   #$01
   ASL
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   mm+4,X
   STA   $83
   LDA   mm+5,X
   STA   $82
   LDA   gp
   CLC
   ADC   #$03
   STA   $80
   LDA   gp+1
   ADC   #$00
   STA   $81
   LDA   $84
   AND   #$03
   TAY
   LDA   $C1
   EOR   ($80),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $85
   LDY   #$01
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f1
   CLC
   ADC   $C0
   STA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<z1
   LDY   #$01
   STA   (SSP),Y
   LDA   #>z1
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
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   STA   $84
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   STA   $83
   LDA   #>(nod+10)
   STA   $81
   LDA   #<(nod+10)
   CLC
   ADC   $83
   STA   $83
   BCC   .carry_inc@4
   INC   $81
.carry_inc@4:
   LDA   $C1
   LSR
   AND   #$01
   ASL
   CLC
   ADC   $83
   STA   $80
   BCC   .carry_inc@5
   INC   $81
.carry_inc@5:
   LDY   #$00
   LDA   ($80),Y
   STA   $82
   INY
   LDA   ($80),Y
   STA   $81
   LDA   g0
   LSR
   AND   #$03
   TAX
   LDA   gu,X
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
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
   JSR   f0
   CLC
   ADC   g0
   STA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   $C1
   STA   $83
   LDA   #$FF
   STA   $82
   LDA   #$00
   STA   $81
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   TAX
   LDA   tt+14,X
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
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f1
   EOR   g1
   STA   g1
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<g1
   LDY   #$01
   STA   (SSP),Y
   LDA   #>g1
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f2
   ORA   #$00
   BEQ   .if_end@18
   INC   g0
.if_end@18:
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   INC   $C1
   JMP   .loop@23_start
.loop@23_break:
   LDA   z0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $80
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $80
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $80
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $80
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $80
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $80
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $80
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $80
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $80
   LDA   h+1
   AND   #$7F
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
   ADC   #$04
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

gu:
   DC.L  $0000004D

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

vl:
   DC.L  $00010000

ft@split:
   DC.B  <f0
   DC.B  <f1
   DC.B  <f1
   DC.B  <f0
   DC.B  >f0
   DC.B  >f1
   DC.B  >f1
   DC.B  >f0

h:
   DS.B  2

__zp_init:
   SUBROUTINE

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
   LDA   #$EF
   STA   gl
   LDA   #$CD
   STA   gl+1
   LDA   #$AB
   STA   gl+2
   LDA   #$89
   STA   gl+3
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
