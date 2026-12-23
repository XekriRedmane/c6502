SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
zp	EQU	$29
vw	EQU	$2B
gp	EQU	$2D
g0	EQU	$2F
g1	EQU	$30
__local_f2__n4_1	EQU	$80
__local_sum_rest__t_3	EQU	$80
__local_f2__n16	EQU	$81
__local_sum_rest__t_2	EQU	$81
__local_f2__compound_literal_5	EQU	$82
__local_sum_rest__t_0	EQU	$82
__local_f2__compound_literal_4	EQU	$83
__local_sum_rest__0	EQU	$83
__local_f2__q14	EQU	$84
__local_sum_rest__k	EQU	$84
__local_f2__compound_literal_2	EQU	$85
__local_f2__compound_literal_1	EQU	$86
__local_f2__compound_literal_0	EQU	$87
__local_f2__0	EQU	$88
__local_f2__1	EQU	$89
__local_f2__a0	EQU	$8A
__local_f1__0	EQU	$8B
__local_mix__4	EQU	$8B
__local_f1__1	EQU	$8C
__local_mix__5	EQU	$8C
__local_f1__2	EQU	$8D
__local_mix__v_1	EQU	$8D
__local_f1__3	EQU	$8E
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3 indirect=false in_cycle=false
; def f2 params=__zpabi_f2__a0 locals=__local_f2__n4_1,__local_f2__n16,__local_f2__compound_literal_5,__local_f2__compound_literal_4,__local_f2__q14,__local_f2__compound_literal_2,__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__0,__local_f2__1,__local_f2__a0 indirect=false in_cycle=false param_regs=A
; def main params= locals= indirect=true in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f2 -> f1
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f2@run4 section=.text local=true zero=false
; item f2@run3 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item main@run5 section=.text local=true zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item gl section=.data local=false zero=false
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
; item vl section=.data local=false zero=false
; item ft@split section=.rodata local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; split ft@split table=ft width=2 count=4
; branches f0 count=1 weights=0:2
; branches f2 count=28 weights=5:1,6:2,14:1,15:1,16:1,17:2,18:1,20:16,21:1,22:1,23:2,25:1,26:1,27:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp vw size=2 at=auto def=true init=$09,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=289
; zp g0 size=1 at=auto def=true init=$03 weight=22
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=12
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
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

   LDY   #$10
.copy@0:
   DEY
   BNE   .copy@0

   ; epilogue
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
   RTS

f1:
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

   LDA   vl
   STA   __local_f1__0
   LDA   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   g0
   CLC
   ADC   __local_f1__0
   STA   g0
   LDA   vl
   LDX   vl+1
   STX   __local_f1__3
   LDX   vl+2
   STX   __local_f1__2
   LDX   vl+3
   STX   __local_f1__1
   SEC
   SBC   #$01
   STA   __local_f1__0
   LDA   __local_f1__3
   SBC   #$00
   STA   __local_f1__3
   LDA   __local_f1__2
   SBC   #$00
   STA   __local_f1__2
   BCS   .carry_inc@0
   DEC   __local_f1__1
.carry_inc@0:
   LDA   __local_f1__0
   STA   vl
   LDA   __local_f1__3
   STA   vl+1
   LDA   __local_f1__2
   STA   vl+2
   LDA   __local_f1__1
   STA   vl+3
   LDA   vl
   LDX   vl+1
   LDX   vl+2
   LDX   vl+3
   LSR
   BCC   .if_end@1
   INC   g1
   BNE   .inc_done@0
   INC   g1+1
.inc_done@0:
.if_end@1:

   ; epilogue
   CLC
   LDA   FP
   ADC   #$08
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__a0
   LDA   #$04
   SEC
   SBC   g0
   EOR   #$FF
   SEC
   ADC   #$FF
   AND   #$03
   BEQ   .case@1
   CMP   #$01
   BEQ   .case@3
   CMP   #$02
   BNE   .lb_skip@2
   JMP   .case@4
.lb_skip@2:
   CMP   #$03
   BNE   .lb_skip@1
   JMP   .case@5
.lb_skip@1:
   JMP   .default@6
.case@1:
   LDA   #<msg
   STA   __local_f2__compound_literal_4
   LDA   #>msg
   STA   __local_f2__q14
   LDA   #$05
   STA   __local_f2__n16
   LDA   #$15
   BNE   .loop@2_start
.f2@rot@0:
   LDA   __local_f2__n16
   STA   HARGS
   LDA   __local_f2__n4_1
   STA   HARGS+1
   LDA   #$21
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   INC   __local_f2__compound_literal_4
   BNE   .inc_done@1
   INC   __local_f2__q14
.inc_done@1:
   LDA   HARGS+4
   EOR   __local_f2__compound_literal_5
   STA   __local_f2__n16
   LDA   HARGS+5
.loop@2_start:
   STA   __local_f2__n4_1
   LDY   #$00
   LDA   (__local_f2__compound_literal_4),Y
   STA   __local_f2__compound_literal_5
   BNE   .f2@rot@0
   LDA   g1
   CLC
   ADC   __local_f2__n16
   STA   g1
   LDA   g1+1
   ADC   __local_f2__n4_1
   STA   g1+1
   JMP   .switch@0_break
.case@3:
   LDA   vl
   STA   __local_f2__1
   LDA   vl+1
   STA   __local_f2__0
   LDA   vl+2
   STA   __local_f2__compound_literal_0
   LDA   vl+3
   STA   __local_f2__compound_literal_1
   LDA   gl
   AND   #$01
   TAX
   LDA   #$00
   STA   __local_f2__compound_literal_2
   LDY   #$01
   LDA   (gp),Y
   STA   __local_f2__n16
   INY
   LDA   (gp),Y
   STA   __local_f2__n4_1
   TXA
   CLC
   ADC   __local_f2__n16
   STA   __local_f2__n16
   LDA   #$00
   ADC   __local_f2__n4_1
   STA   __local_f2__n4_1
   BCC   .carry_inc@1
   INC   __local_f2__compound_literal_2
.carry_inc@1:
   LDA   __local_f2__n16
   EOR   #$FF
   STA   __local_f2__compound_literal_4
   LDA   __local_f2__n4_1
   EOR   #$FF
   STA   __local_f2__compound_literal_5
   LDA   __local_f2__compound_literal_2
   EOR   #$FF
   STA   __local_f2__n16
   LDA   __local_f2__1
   CLC
   ADC   __local_f2__compound_literal_4
   STA   __local_f2__compound_literal_4
   LDA   __local_f2__0
   ADC   __local_f2__compound_literal_5
   STA   __local_f2__compound_literal_5
   LDA   __local_f2__compound_literal_0
   ADC   __local_f2__n16
   STA   __local_f2__n16
   LDA   __local_f2__compound_literal_1
   ADC   #$FF
   LDX   __local_f2__compound_literal_4
   STX   vl
   LDX   __local_f2__compound_literal_5
   STX   vl+1
   LDX   __local_f2__n16
   JSR   f2@run3
   STA   __local_f2__0
   LDA   vl+1
   STA   __local_f2__compound_literal_0
   LDA   vl+2
   STA   __local_f2__compound_literal_1
   LDA   vl+3
   STA   __local_f2__compound_literal_2
   LDA   __local_f2__a0
   JSR   f2@run4
   TAX
   LDA   nod+11,X
   STA   __local_f2__compound_literal_5
   LDA   nod+12,X
   STA   __local_f2__n16
   LDA   nod+13,X
   STA   __local_f2__q14
   LDY   #$05
   LDA   nod+10,X
   CLC
   ADC   (gp),Y
   STA   __local_f2__n4_1
   BCC   .carry_inc@2
   INC   __local_f2__compound_literal_5
   BNE   .carry_inc@2
   INC   __local_f2__n16
   BNE   .carry_inc@2
   INC   __local_f2__q14
.carry_inc@2:
   LDA   __local_f2__0
   CLC
   ADC   __local_f2__n4_1
   STA   __local_f2__compound_literal_4
   LDA   __local_f2__compound_literal_0
   ADC   __local_f2__compound_literal_5
   STA   __local_f2__compound_literal_5
   LDA   __local_f2__compound_literal_1
   ADC   __local_f2__n16
   STA   __local_f2__n16
   LDA   __local_f2__compound_literal_2
   ADC   __local_f2__q14
   LDX   __local_f2__compound_literal_4
   STX   vl
   LDX   __local_f2__compound_literal_5
   STX   vl+1
   LDX   __local_f2__n16
   JSR   f2@run3
   STA   __local_f2__n4_1
   LDA   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   g0
   CLC
   ADC   __local_f2__n4_1
   STA   g0
.case@4:
   LDA   z0
   CLC
   ADC   __local_f2__a0
   CLC
   ADC   __local_f2__a0
   LDY   #$00
   STA   (zp),Y
.case@5:
   LDA   __local_f2__a0
   CLC
   ADC   #$01
   JSR   f2@run4
   STA   __local_f2__n16
   LDA   #>(nod+10)
   STA   __local_f2__compound_literal_4
   LDA   #<(nod+10)
   CLC
   ADC   __local_f2__n16
   STA   __local_f2__n16
   BCC   .carry_inc@3
   INC   __local_f2__compound_literal_4
.carry_inc@3:
   LDA   g0
   AND   #$01
   ASL
   CLC
   ADC   __local_f2__n16
   STA   __local_f2__compound_literal_5
   BCC   .carry_inc@4
   INC   __local_f2__compound_literal_4
.carry_inc@4:
   LDY   #$00
   LDA   (__local_f2__compound_literal_5),Y
   STA   __local_f2__n16
   INY
   LDA   (__local_f2__compound_literal_5),Y
   EOR   #$80
   STA   __local_f2__n4_1
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   __local_f2__a0
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   __local_f2__n16
   INY
   STA   (SSP),Y
   LDA   __local_f2__n4_1
   INY
   STA   (SSP),Y
   LDA   #<z0
   INY
   STA   (SSP),Y
   LDA   #>z0
   INY
   STA   (SSP),Y
   JSR   f1
.default@6:
.switch@0_break:
   LDA   #<sb
   STA   __local_f2__n16
   LDA   #>sb
   STA   __local_f2__compound_literal_5
   LDY   #$00
   BEQ   .loop@7_start
.f2@rot@1:
   CMP   #$61
   BCC   .if_end@9
   CMP   #$7B
   BCS   .if_end@9
   SEC
   SBC   #$20
   STA   (__local_f2__n16),Y
.if_end@9:
   INY
   BNE   .loop@7_start
   INC   __local_f2__compound_literal_5
.loop@7_start:
   LDA   (__local_f2__n16),Y
   BNE   .f2@rot@1
   LDA   __local_f2__a0
   LSR
   STA   __local_f2__1
   AND   #$03
   ASL
   ASL
   STA   __local_f2__0
   LDA   __local_f2__a0
   JSR   f2@run4
   STA   __local_f2__compound_literal_0
   LDA   #<nod
   STA   __local_f2__compound_literal_2
   LDA   #>nod
   STA   __local_f2__compound_literal_1
.loop@10_start:
   LDA   __local_f2__compound_literal_2
   CMP   #<(nod+64)
   LDA   __local_f2__compound_literal_1
   SBC   #>(nod+64)
   BCC   .f2@reach@0
.loop@10_break:
   LDY   #$07
   LDA   (gp),Y
   TAY
   LDA   __local_f2__1
   AND   #$01
   ASL
   STA   __local_f2__n16
   ASL
   CLC
   ADC   __local_f2__n16
   TAX
   LDA   #$00
   STA   mm,X
   STA   mm+2,X
   STA   mm+3,X
   TYA
   STA   mm+1,X
   LDA   #$01
   STA   mm+4,X
   STA   mm+5,X
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f2__n16
   LDA   gp+1
   ADC   #$00
   STA   __local_f2__compound_literal_4
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   CLC
   ADC   __local_f2__n16
   STA   __local_f2__compound_literal_5
   BCC   .carry_inc@6
   INC   __local_f2__compound_literal_4
.carry_inc@6:
   LDY   #$00
   LDA   (__local_f2__compound_literal_5),Y
   STA   __local_f2__n4_1
   INY
   LDA   (__local_f2__compound_literal_5),Y
   ASL   __local_f2__n4_1
   ROL
   STA   (__local_f2__compound_literal_5),Y
   LDA   __local_f2__n4_1
   DEY
   STA   (__local_f2__compound_literal_5),Y
   LDA   #$00
   STA   __local_f2__n16
   JMP   .loop@11_continue
.f2@reach@0:
   LDY   #$08
   LDA   (__local_f2__compound_literal_2),Y
   STA   __local_f2__q14
   INY
   LDA   (__local_f2__compound_literal_2),Y
   STA   __local_f2__n4_1
   DEY
   LDA   (gp),Y
   STA   __local_f2__compound_literal_5
   INY
   LDA   (gp),Y
   STA   __local_f2__compound_literal_4
   LDX   #$06
.shift_loop@0:
   LSR   __local_f2__compound_literal_4
   ROR   __local_f2__compound_literal_5
   DEX
   BNE   .shift_loop@0
   LDA   __local_f2__q14
   CLC
   ADC   __local_f2__compound_literal_5
   TAY
   LDA   __local_f2__n4_1
   ADC   __local_f2__compound_literal_4
   PHA
   TYA
   CMP   #$01
   PLA
   SBC   #$01
   BCC   .if_end@19
   LDY   #$00
   LDA   (__local_f2__compound_literal_2),Y
   AND   __local_f2__q14
   STA   __local_f2__n16
   INY
   LDA   (__local_f2__compound_literal_2),Y
   EOR   z1
   AND   __local_f2__n16
   LDY   #$08
   STA   (__local_f2__compound_literal_2),Y
   TXA
   INY
   STA   (__local_f2__compound_literal_2),Y
   LDX   __local_f2__0
   LDA   tt+1,X
   STA   tt+1
.if_end@19:
   LDX   __local_f2__compound_literal_0
   LDA   nod+11,X
   PHA
   LDA   nod+10,X
   LDY   #$0A
   STA   (__local_f2__compound_literal_2),Y
   PLA
   INY
   STA   (__local_f2__compound_literal_2),Y
   LDA   nod+27
   TAX
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDA   nod+26
   DEY
   STA   (gp),Y
   TXA
   INY
   STA   (DPTR),Y
   LDA   __local_f2__compound_literal_2
   CLC
   ADC   #$10
   STA   __local_f2__compound_literal_2
   BCC   .lb_skip@0
   INC   __local_f2__compound_literal_1
.lb_skip@0:
   JMP   .loop@10_start
.f2@rot@2:
   INC   __local_f2__n16
.loop@11_continue:
   LDX   __local_f2__n16
   LDA   sb,X
   BNE   .f2@rot@2
   LDA   #<sb
   CLC
   ADC   __local_f2__n16
   STA   __local_f2__compound_literal_5
   LDA   #>sb
   ADC   #$00
   STA   __local_f2__compound_literal_4
   LDA   #<sb
   STA   __local_f2__q14
   LDA   #>sb
   STA   __local_f2__compound_literal_2
   LDY   #$00
   BEQ   .loop@12_continue
.f2@rot@3:
   LDA   __local_f2__compound_literal_5
   SEC
   SBC   #$01
   STA   __local_f2__compound_literal_5
   BCS   .carry_inc@7
   DEC   __local_f2__compound_literal_4
.carry_inc@7:
   LDA   (__local_f2__compound_literal_5),Y
   TAX
   LDA   (__local_f2__q14),Y
   STA   (__local_f2__compound_literal_5),Y
   TXA
   STA   (__local_f2__q14),Y
   INC   __local_f2__q14
   BNE   .loop@12_continue
   INC   __local_f2__compound_literal_2
.loop@12_continue:
   LDA   __local_f2__q14
   CMP   __local_f2__compound_literal_5
   LDA   __local_f2__compound_literal_2
   SBC   __local_f2__compound_literal_4
   BCC   .f2@rot@3
   RTS

f2@run4:
   SUBROUTINE

   AND   #$03
   ASL
   ASL
   ASL
   ASL
   RTS

f2@run3:
   SUBROUTINE

   STX   vl+2
   STA   vl+3
   LDA   vl
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@13_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@3
   JMP   .loop@13_break
.lb_skip@3:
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
   BCC   .carry_inc@8
   INC   __local_sum_rest__t_2
.carry_inc@8:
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
   JMP   .loop@13_start
.loop@13_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@4:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@4
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@5:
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
   BCC   .sum_rest@rot@5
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

   LDA   g0
   STA   $85
   LDA   z0
   STA   $84
   LDY   #$08
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
   STA   $82
   LDA   #$06
   JSR   main@run2
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $85
   LDY   #$01
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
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
   JSR   f0
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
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
   CMP   #$FD
   BCC   .carry_inc@9
   INC   $81
.carry_inc@9:
   LDA   z0
   AND   #$03
   TAY
   LDA   #$00
   STA   $85
   LDA   g0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   by,X
   STA   $84
   LDA   g1
   STA   $83
   LDA   g1+1
   STA   $82
   LDA   #$05
   JSR   main@run2
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$00
   LDY   #$01
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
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
   JSR   f1
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
   LDA   g0
   AND   #$03
   TAX
   LDA   gu,X
   STA   $80
   JSR   f2
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
   LDA   gp
   CLC
   ADC   #$0A
   STA   $80
   LDA   gp+1
   ADC   #$00
   STA   $81
   LDA   g0
   AND   #$03
   TAY
   LDA   ($80),Y
   STA   $81
   LDA   z0
   AND   #$0F
   TAX
   LDA   $81
   SEC
   SBC   by,X
   STA   $83
   LDA   #$00
   STA   $82
   LDA   z1
   STA   $81
   LDA   z1+1
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   LDY   #$01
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
   LDA   #<g0
   INY
   STA   (SSP),Y
   LDA   #>g0
   INY
   STA   (SSP),Y
   JSR   f0
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
   LDA   ft@split+2
   STA   $86
   LDA   ft@split+6
   STA   $87
   LDY   #$00
   LDA   (zp),Y
   STA   $85
   LDA   by+13
   STA   $84
   LDA   z1
   STA   $83
   LDA   z1+1
   STA   $82
   LDA   z0
   CLC
   ADC   #$01
   AND   #$0F
   CLC
   ADC   #<by
   STA   $81
   LDA   #>by
   ADC   #$00
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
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
   LDA   $86
   STA   DPTR
   LDA   $87
   STA   DPTR+1
   JSR   icall
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
   LDA   #$FE
   JSR   f2
   JSR   main@run1
   JSR   mix
   JSR   main@run5
   JSR   mix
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
   RTS

main@run5:
   SUBROUTINE

   LDX   g1+1
   LDA   g1
   RTS

main@run2:
   SUBROUTINE

   CLC
   ADC   gp
   STA   $81
   LDA   #$00
   ADC   gp+1
   STA   $80
   RTS

main@run1:
   SUBROUTINE

   LDA   g0
   STA   $80
   LDX   #$00
   RTS

gl:
   DC.L  $89ABCDEF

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

   LDA   #$00
   STA   vw+1
   LDA   #$03
   STA   g0
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   LDA   #$09
   STA   z0
   STA   vw
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
