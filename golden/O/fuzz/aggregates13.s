SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
z0	EQU	$29
z1	EQU	$2A
zp	EQU	$2C
vl	EQU	$2E
gp	EQU	$32
gl	EQU	$34
__local_f3__q36_0	EQU	$80
__local_sum_rest__t_3	EQU	$80
__zpabi_f5__a1_0	EQU	$80
__local_f3__q43	EQU	$81
__local_sum_rest__t_2	EQU	$81
__zpabi_f5__a1_1	EQU	$81
__local_f3__0	EQU	$82
__local_f5__0	EQU	$82
__local_sum_rest__t_0	EQU	$82
__local_f0__0	EQU	$83
__local_f3__n38_1	EQU	$83
__local_f5__q60	EQU	$83
__local_sum_rest__0	EQU	$83
__local_f0__n13	EQU	$84
__local_f3__n38_0	EQU	$84
__local_f5__1	EQU	$84
__local_sum_rest__k	EQU	$84
__local_f0__w12_0	EQU	$85
__local_f3__i35	EQU	$85
__local_f5__p55_1	EQU	$85
__local_f0__i6	EQU	$86
__local_f3__i34	EQU	$86
__local_f5__p55_0	EQU	$86
__local_f0__q11	EQU	$87
__local_f3__1	EQU	$87
__local_f5__2	EQU	$87
__local_f0__1	EQU	$88
__local_f3__a0	EQU	$88
__local_f5__3	EQU	$88
__local_f0__p2_1	EQU	$89
__local_f5__i57	EQU	$89
__local_f0__p2_0	EQU	$8A
__local_f5__4	EQU	$8A
__local_f0__p8_1	EQU	$8B
__local_f5__5	EQU	$8B
__local_mix__4	EQU	$8B
__local_f0__p8_0	EQU	$8C
__local_f5__6	EQU	$8C
__local_mix__5	EQU	$8C
__local_f0__i7	EQU	$8D
__local_f5__p53_1	EQU	$8D
__local_mix__v_1	EQU	$8D
__local_f0__2	EQU	$8E
__local_f5__p53_0	EQU	$8E
__local_mix__v_0	EQU	$8E
__local_f0__3	EQU	$8F
__local_f5__i52_1	EQU	$8F
__local_f0__4	EQU	$90
__local_f5__i52_0	EQU	$90
__local_f0__5	EQU	$91
__local_f0__6	EQU	$92
__local_f5__8	EQU	$92
__local_f0__c4	EQU	$93
__local_f5__a0	EQU	$93
__local_f5__c48	EQU	$94

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__n13,__local_f0__w12_0,__local_f0__i6,__local_f0__q11,__local_f0__1,__local_f0__p2_1,__local_f0__p2_0,__local_f0__p8_1,__local_f0__p8_0,__local_f0__i7,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__c4,__local_f0__8 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__compound_literal_2,__local_f1__compound_literal_1,__local_f1__compound_literal_0 indirect=false in_cycle=false
; def f2 params= locals= indirect=false in_cycle=true
; def f3 params=__zpabi_f3__a0 locals=__local_f3__q36_0,__local_f3__q43,__local_f3__0,__local_f3__n38_1,__local_f3__n38_0,__local_f3__i35,__local_f3__i34,__local_f3__1,__local_f3__a0 indirect=false in_cycle=false param_regs=A nz=true preserves=Y
; def f4 params= locals= indirect=false in_cycle=true
; def f5 params=__zpabi_f5__a0,__zpabi_f5__a1_0,__zpabi_f5__a1_1 locals=__local_f5__0,__local_f5__q60,__local_f5__1,__local_f5__p55_1,__local_f5__p55_0,__local_f5__2,__local_f5__3,__local_f5__i57,__local_f5__4,__local_f5__5,__local_f5__6,__local_f5__p53_1,__local_f5__p53_0,__local_f5__i52_1,__local_f5__i52_0,__local_f5__7,__local_f5__8,__local_f5__a0,__local_f5__c48,__local_f5__10 indirect=false in_cycle=false param_regs=A,,
; def main params= locals= indirect=true in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f1 -> f0
; call f2 -> f2
; call f4 -> f4
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> f4
; call main -> f5
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f5 section=.text local=false zero=false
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
; item ft@split section=.rodata local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; split ft@split table=ft width=2 count=4
; branches f0 count=27 weights=0:8,1:16,2:1,4:1,5:1,6:2,7:2,8:1,9:1,10:1,11:2,12:1,13:1,15:1,16:8,17:8,18:8,19:8,20:8,21:8,22:128,23:8,24:64,25:64,26:128
; branches f1 count=2 weights=1:2
; branches f2 count=23 weights=1:1,2:8,3:128,4:64,5:64,6:128,7:8,8:16,9:8,10:8,11:1,12:64,13:16,14:16,15:128,16:128,17:1,18:8,19:8,20:16,21:1,22:2
; branches f3 count=12 weights=0:1,1:64,2:128,3:8,4:64,5:8,6:8,7:1,8:1,9:1,10:1,11:2
; branches f5 count=20 weights=0:1,1:2,2:8,3:8,4:8,5:64,6:128,7:128,8:64,9:64,10:8,11:1,16:1,17:1,18:1,19:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp g0 size=1 at=auto def=true init=$03
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp vl size=4 at=auto def=true init=$00,$00,$01,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=2404
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89 weight=13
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

   LDY   #$06
   LDA   (FP),Y
   LSR
   AND   #$03
   STA   __local_f0__6
   ASL
   ASL
   STA   __local_f0__p8_1
   INY
   LDA   (FP),Y
   CLC
   ADC   #$07
   STA   __local_f0__4
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   __local_f0__5
   LDA   #<nod
   STA   __local_f0__p2_0
   LDA   #>nod
   STA   __local_f0__p2_1
.loop@0_start:
   LDA   #<(by+5)
   STA   __local_f0__c4
   LDA   #>(by+5)
   STA   __local_f0__c4+1
   LDA   #$07
   STA   __local_f0__i6
.loop@1_start:
   LDA   __local_f0__c4
   STA   __local_f0__n13
   LDA   __local_f0__c4+1
   STA   __local_f0__w12_0
   LDY   #$00
   LDA   (__local_f0__n13),Y
   INY
   STA   (__local_f0__n13),Y
   LDA   __local_f0__c4
   STA   __local_f0__0
   LDA   __local_f0__c4+1
   STA   __local_f0__n13
   INC   __local_f0__0
   BNE   .inc_done@0
   INC   __local_f0__n13
.inc_done@0:
   LDA   __local_f0__0
   STA   __local_f0__c4
   LDA   __local_f0__n13
   STA   __local_f0__c4+1
   LDA   __local_f0__6
   CLC
   ADC   __local_f0__p8_1
   TAX
   LDA   m2,X
   CLC
   ADC   g0
   STA   m2,X
   DEC   __local_f0__i6
   BNE   .loop@1_start
   LDA   __local_f0__0
   SEC
   SBC   #<by
   STA   __local_f0__n13
   LDA   __local_f0__c4+1
   SBC   #>by
   STA   __local_f0__0
   LDA   g1
   CLC
   ADC   __local_f0__n13
   STA   g1
   LDA   g1+1
   ADC   __local_f0__0
   STA   g1+1
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0E
   LDA   (DPTR),Y
   STA   __local_f0__w12_0
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   STA   __local_f0__i6
   LDY   #$01
   LDA   (__local_f0__w12_0),Y
   STA   __local_f0__0
   INY
   LDA   (__local_f0__w12_0),Y
   STA   __local_f0__n13
   INC   __local_f0__0
   BNE   .inc_done@1
   INC   __local_f0__n13
.inc_done@1:
   LDA   __local_f0__0
   DEY
   STA   (__local_f0__w12_0),Y
   LDA   __local_f0__n13
   INY
   STA   (__local_f0__w12_0),Y
   DEY
   LDA   (__local_f0__4),Y
   CMP   #$FF
   INY
   LDA   (__local_f0__4),Y
   SBC   #$7F
   BCC   .loop@0_break
   LDA   __local_f0__p2_0
   CLC
   ADC   #$10
   STA   __local_f0__p2_0
   BCC   .carry_inc@0
   INC   __local_f0__p2_1
.carry_inc@0:
   LDA   __local_f0__p2_1
   CMP   #>(nod+64)
   BEQ   .lb_skip@3
.lb_skip@4:
   JMP   .loop@0_start
.lb_skip@3:
   LDA   __local_f0__p2_0
   CMP   #<(nod+64)
   BNE   .lb_skip@4
.loop@0_break:
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   __local_f0__i6
   LDA   #>tt
   ADC   #$00
   STA   __local_f0__q11
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   __local_f0__n13
   LDA   #>tt
   ADC   #$00
   STA   __local_f0__w12_0
   LDY   #$04
.copy@1:
   DEY
   LDA   (__local_f0__i6),Y
   STA   (__local_f0__n13),Y
   TYA
   BNE   .copy@1
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   #$03
   STA   __local_f0__2
   INY
   LDA   (FP),Y
   ADC   #$00
   STA   __local_f0__3
   LDA   #$02
   STA   __local_f0__i7
.loop@2_start:
   DEC   __local_f0__i7
   LDA   __local_f0__i7
   CMP   #$FF
   BNE   .f0@reach@0
.loop@2_break:
   LDY   __local_f0__6
   LDA   (__local_f0__2),Y
   STA   __local_f0__w12_0
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f0__0
   INY
   LDA   (gp),Y
   STA   __local_f0__n13
   LDY   #$00
   LDA   (__local_f0__0),Y
   SEC
   ADC   __local_f0__w12_0

   ; epilogue
   PHA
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
   RTS
.f0@reach@0:
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   CMP   #$02
   BCC   .if_end@2
   LDY   #$06
   LDA   (FP),Y
   LDY   #$00
   STA   (__local_f0__4),Y
.if_end@2:
   LDA   z1
   STA   __local_f0__n13
   LDA   gl+3
   BEQ   .lb_skip@2
.lb_skip@5:
   JMP   .if_else@4
.lb_skip@2:
   LDA   gl+2
   BNE   .lb_skip@5
   LDA   gl+1
   CMP   z1+1
   BNE   .if_else@4
   LDA   gl
   CMP   __local_f0__n13
   BNE   .if_else@4
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0A
   LDA   (DPTR),Y
   TAX
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0B
   LDA   (DPTR),Y
   STA   __local_f0__w12_0
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0C
   LDA   (DPTR),Y
   STA   __local_f0__n13
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0D
   LDA   (DPTR),Y
   STA   __local_f0__0
   TXA
   ORA   __local_f0__w12_0
   ORA   __local_f0__n13
   ORA   __local_f0__0
   BNE   .lb_skip@1
   JMP   .loop@2_start
.lb_skip@1:
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$00
   LDA   (DPTR),Y

   ; epilogue
   PHA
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
   RTS
.if_else@4:
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__0+1
   LDY   #$00
   LDA   (__local_f0__0),Y
   STA   __local_f0__i6
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f0__0
   INY
   LDA   (gp),Y
   STA   __local_f0__n13
   DEY
   LDA   (__local_f0__0),Y
   TAX
   INY
   LDA   (__local_f0__0),Y
   STA   __local_f0__n13
   TXA
   CLC
   ADC   #$03
   STA   __local_f0__0
   BCC   .carry_inc@1
   INC   __local_f0__n13
.carry_inc@1:
   LDY   #$06
   LDA   (FP),Y
   AND   #$03
   TAY
   LDA   (__local_f0__0),Y
   SEC
   SBC   __local_f0__i7
   STA   __local_f0__0
   LDY   #$06
   LDA   (FP),Y
   AND   __local_f0__0
   EOR   __local_f0__i6
   LDY   __local_f0__6
   STA   (__local_f0__2),Y
   LDA   #$04
   LDY   #$00
   STA   (zp),Y
   LDA   #<(tt+16)
   STA   __local_f0__p8_0
   LDA   #>(tt+16)
   STA   __local_f0__p8_1
.loop@3_continue:
   LDA   __local_f0__p8_1
   CMP   #>tt
   BNE   .jcmp_skip@0
   LDA   __local_f0__p8_0
   CMP   #<tt
   BNE   .lb_skip@0
   JMP   .loop@2_start
.lb_skip@0:
.jcmp_skip@0:
   LDA   __local_f0__p8_0
   SEC
   SBC   #$04
   STA   __local_f0__p8_0
   BCS   .carry_inc@2
   DEC   __local_f0__p8_1
.carry_inc@2:
   LDA   vl
   TAX
   LDA   vl+1
   PHA
   LDA   vl+2
   STA   __local_f0__1
   LDA   vl+3
   STA   __local_f0__q11
   LDY   #$0A
   LDA   (gp),Y
   STA   __local_f0__i6
   INY
   LDA   (gp),Y
   STA   __local_f0__w12_0
   INY
   LDA   (gp),Y
   STA   __local_f0__n13
   INY
   LDA   (gp),Y
   STA   __local_f0__0
   TXA
   EOR   __local_f0__i6
   STA   __local_f0__i6
   PLA
   EOR   __local_f0__w12_0
   STA   __local_f0__w12_0
   LDA   __local_f0__1
   EOR   __local_f0__n13
   STA   __local_f0__n13
   LDA   __local_f0__q11
   EOR   __local_f0__0
   LDX   __local_f0__i6
   STX   vl
   LDX   __local_f0__w12_0
   STX   vl+1
   LDX   __local_f0__n13
   STX   vl+2
   STA   vl+3
   LDA   vl
   LDX   vl+1
   LDX   vl+2
   LDX   vl+3
   LSR
   BCC   .if_end@6
   INC   g1
   BNE   .inc_done@2
   INC   g1+1
.inc_done@2:
.if_end@6:
   LDA   vl
   LDX   vl+1
   STX   __local_f0__w12_0
   LDX   vl+2
   STX   __local_f0__n13
   LDX   vl+3
   STX   __local_f0__0
   CLC
   ADC   #$5C
   STA   __local_f0__i6
   LDA   __local_f0__w12_0
   ADC   #$F9
   STA   __local_f0__w12_0
   LDA   __local_f0__n13
   ADC   #$4B
   STA   __local_f0__n13
   LDA   __local_f0__0
   ADC   #$83
   LDX   __local_f0__i6
   STX   vl
   LDX   __local_f0__w12_0
   STX   vl+1
   LDX   __local_f0__n13
   STX   vl+2
   STA   vl+3
   LDA   #$00
   STA   __local_f0__n13
   BEQ   .loop@4_continue
.f0@rot@0:
   INC   __local_f0__n13
.loop@4_continue:
   LDX   __local_f0__n13
   LDA   sb,X
   BNE   .f0@rot@0
   LDA   #<sb
   CLC
   ADC   __local_f0__n13
   STA   __local_f0__w12_0
   LDA   #>sb
   ADC   #$00
   STA   __local_f0__i6
   LDA   #<sb
   STA   __local_f0__q11
   LDA   #>sb
   STA   __local_f0__1
   LDY   #$00
   BEQ   .loop@5_continue
.f0@rot@1:
   LDA   __local_f0__w12_0
   SEC
   SBC   #$01
   STA   __local_f0__w12_0
   BCS   .carry_inc@3
   DEC   __local_f0__i6
.carry_inc@3:
   LDA   (__local_f0__w12_0),Y
   TAX
   LDA   (__local_f0__q11),Y
   STA   (__local_f0__w12_0),Y
   TXA
   STA   (__local_f0__q11),Y
   INC   __local_f0__q11
   BNE   .loop@5_continue
   INC   __local_f0__1
.loop@5_continue:
   LDA   __local_f0__q11
   CMP   __local_f0__w12_0
   LDA   __local_f0__1
   SBC   __local_f0__i6
   BCC   .f0@rot@1
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0A
   LDA   (DPTR),Y
   TAX
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0B
   LDA   (DPTR),Y
   TAY
   TXA
   CLC
   ADC   z1
   TAX
   TYA
   ADC   z1+1
   PHA
   LDY   #$07
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   TXA
   LDY   #$0A
   STA   (DPTR),Y
   PLA
   INY
   STA   (DPTR),Y
   JMP   .loop@3_continue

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

   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   DEY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$04
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f0
   ORA   #$00
   BNE   .if_end@7
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   TAX
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   tt+1,X
   DEY
   STA   (DPTR),Y
.if_end@7:
   LDY   #$06
   LDA   (FP),Y
   LDX   #$FF
   SEC
.div_loop@1:
   INX
   SBC   #$7F
   BCS   .div_loop@1
   TXA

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

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 1 local bytes, 1 callee-saved bytes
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

   LDY   #$04
   LDA   (FP),Y
   AND   #$03
   STA   $C0
   BEQ   .if_end@8
   SEC
   SBC   #$01
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   JSR   f2
   TXA
   CLC
   ADC   g1
   STA   g1
   TYA
   ADC   g1+1
   STA   g1+1
.if_end@8:
   LDA   #<tt
   STA   $8B
   LDA   #>tt
   STA   $8A
   LDA   #$04
   STA   $89
.loop@6_start:
   LDA   $89
   BNE   .f2@reach@0
.loop@6_break:
   LDA   #<ps
   STA   $86
   LDX   #>ps
   LDY   #$00
   JMP   .loop@17_start
.f2@reach@0:
   LDA   #<mm
   STA   $88
   LDA   #>mm
   STA   $87
   LDA   #$02
   STA   $86
   LDY   #$00
.f2@rot@4:
   LDA   #$00
   STA   $81
   BEQ   .loop@8_continue
.f2@rot@2:
   INC   $81
.loop@8_continue:
   LDX   $81
   LDA   buf,X
   BNE   .f2@rot@2
   LDA   #<buf
   CLC
   ADC   $81
   STA   $82
   LDA   #>buf
   ADC   #$00
   STA   $83
   LDA   #<buf
   STA   $84
   LDA   #>buf
   STA   $85
   JMP   .loop@9_continue
.f2@rot@3:
   LDA   $82
   SEC
   SBC   #$01
   STA   $82
   BCS   .carry_inc@4
   DEC   $83
.carry_inc@4:
   LDA   ($82),Y
   STA   $81
   LDA   ($84),Y
   STA   ($82),Y
   LDA   $81
   STA   ($84),Y
   INC   $84
   BNE   .loop@9_continue
   INC   $85
.loop@9_continue:
   LDA   $84
   CMP   $82
   LDA   $85
   SBC   $83
   BCC   .f2@rot@3
   LDA   $88
   CLC
   ADC   #$06
   STA   $88
   BCC   .loop@7_start
   INC   $87
.loop@7_start:
   DEC   $86
   BNE   .f2@rot@4
   LDA   #$05
   STA   $84
   LDX   #$00
.loop@10_start:
   LDA   $84
   SEC
   SBC   #$01
   STA   $84
   BCS   .carry_inc@6
   DEX
.carry_inc@6:
   CPX   #$FF
   BNE   .jcmp_skip@2
   CMP   #$FF
   BEQ   .loop@10_break
.jcmp_skip@2:
   LDA   #<tt
   STA   $82
   LDA   #>tt
   STA   $83
.loop@11_start:
   LDA   $83
   CMP   #>(tt+16)
   BNE   .jcmp_skip@3
   LDA   $82
   CMP   #<(tt+16)
   BEQ   .loop@10_start
.jcmp_skip@3:
   LDA   gp
   CLC
   ADC   #$03
   STA   $80
   LDA   gp+1
   ADC   #$00
   STA   $81
   LDA   z0
   AND   #$03
   TAY
   LDA   ($80),Y
   ORA   $C0
   LDY   #$01
   CMP   ($82),Y
   BNE   .loop@10_start
   LDA   $82
   CLC
   ADC   #$04
   STA   $82
   BCC   .loop@11_start
   INC   $83
   BCS   .loop@11_start
.loop@10_break:
   DEC   $89
   LDA   $8B
   CLC
   ADC   #$04
   STA   $8B
   BCC   .lb_skip@6
   INC   $8A
.lb_skip@6:
   JMP   .loop@6_start
.f2@rot@6:
   LDA   #<(by+16)
   STA   $84
   LDA   #>(by+16)
   STA   $85
   LDA   #<by
   STA   $82
   LDA   #>by
   STA   $83
   LDA   #$10
   STA   $81
.loop@18_start:
   LDA   ($82),Y
   INC   $82
   BNE   .inc_done@5
   INC   $83
.inc_done@5:
   EOR   #$80
   STA   ($84),Y
   INC   $84
   BNE   .inc_done@6
   INC   $85
.inc_done@6:
   DEC   $81
   BNE   .loop@18_start
   LDA   $86
   ADC   #$02
   STA   $86
   BCC   .loop@17_start
   INX
.loop@17_start:
   CMP   #<(ps+6)
   TXA
   SBC   #>(ps+6)
   BCC   .f2@rot@6
   LDA   (zp),Y
   STA   $86
   LDY   #$08
   LDA   (gp),Y
   STA   $85
   INY
   LDA   (gp),Y
   STA   $84
   LDY   #$0E
   LDA   (gp),Y
   STA   $82
   INY
   LDA   (gp),Y
   STA   $83
   LDY   #$01
   LDA   ($82),Y
   STA   $81
   INY
   LDA   ($82),Y
   STA   $80
   LDA   $85
   SBC   $81
   TAX
   LDA   $84
   SBC   $80
   TAY
   LDA   $86

   ; epilogue
   PHA
   TXA
   PHA
   TYA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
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
   TAY
   PLA
   TAX
   PLA
   RTS

f3:
   SUBROUTINE

   TAX
   TYA
   PHA
   TXA
   STA   __local_f3__a0
   CLC
   ADC   #$01
   AND   #$03
   STA   __local_f3__1
   LDA   #$01
   STA   __local_f3__i34
.loop@19_start:
   BNE   .f3@reach@0
.loop@19_break:
   LDA   #<sb
   STA   __local_f3__q43
   LDA   #>sb
   STA   __local_f3__0
   LDY   #$00
   JMP   .loop@23_start
.f3@reach@0:
   LDA   #$00
   STA   __local_f3__i35
.loop@20_continue:
   LDX   __local_f3__1
   LDA   #$07
   STA   m2+12,X
   LDA   #<(sb+11)
   STA   __local_f3__q36_0
   LDA   #>(sb+11)
   STA   __local_f3__q43
   LDA   #$01
   STA   __local_f3__n38_0
   LDA   #$00
   STA   sb+11
   STA   __local_f3__n38_1
.loop@21_start:
   LDA   __local_f3__n38_0
   STA   HARGS
   LDA   __local_f3__n38_1
   STA   HARGS+1
   LDX   #$01
   LDA   #$0A
   JSR   udivmod_by8
   STA   __local_f3__0
   LDA   HARGS
   STA   __local_f3__n38_0
   LDA   HARGS+1
   STA   __local_f3__n38_1
   LDA   #$30
   CLC
   ADC   __local_f3__0
   STA   __local_f3__0
   LDA   __local_f3__q36_0
   SEC
   SBC   #$01
   STA   __local_f3__q36_0
   BCS   .carry_inc@10
   DEC   __local_f3__q43
.carry_inc@10:
   LDA   __local_f3__0
   LDY   #$00
   STA   (__local_f3__q36_0),Y
   LDA   __local_f3__n38_0
   ORA   __local_f3__n38_1
   BNE   .loop@21_start
   LDA   (__local_f3__q36_0),Y
   CLC
   ADC   g0
   STA   g0
   CLC
   ADC   __local_f3__a0
   AND   g0
   BNE   .if_end@12
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f3__q36_0
   INY
   LDA   (gp),Y
   STA   __local_f3__q43
   LDA   z0
   LDY   #$00
   STA   (__local_f3__q36_0),Y
   LDA   #<sb
   STA   __local_f3__q43
   LDA   #>sb
   STA   __local_f3__0
   LDX   #$00
.loop@22_continue:
   LDA   (__local_f3__q43),Y
   INC   __local_f3__q43
   BNE   .inc_done@7
   INC   __local_f3__0
.inc_done@7:
   ORA   #$00
   BEQ   .loop@22_break
   INX
   JMP   .loop@22_continue
.loop@22_break:
   TXA
   BEQ   .if_end@13
   INC   g0
.if_end@13:
.if_end@12:
   INC   __local_f3__i35
   LDA   __local_f3__i35
   CMP   #$08
   BEQ   .lb_skip@7
   JMP   .loop@20_continue
.lb_skip@7:
   DEC   __local_f3__i34
   JMP   .loop@19_start
.f3@rot@9:
   CMP   #$61
   BCC   .if_end@16
   CMP   #$7B
   BCS   .if_end@16
   SEC
   SBC   #$20
   STA   (__local_f3__q43),Y
.if_end@16:
   INY
   BNE   .loop@23_start
   INC   __local_f3__0
.loop@23_start:
   LDA   (__local_f3__q43),Y
   BNE   .f3@rot@9
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f3__q43
   LDA   gp+1
   ADC   #$00
   STA   __local_f3__0
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   (__local_f3__q43),Y
   TAX
   PLA
   TAY
   TXA
   RTS

f4:
   SUBROUTINE

   ; prologue: 8 arg bytes, 2 local bytes, 2 callee-saved bytes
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
   AND   #$03
   STA   $C1
   BEQ   .if_end@17
   LDA   g0
   STA   $82
   ASL
   STA   $81
   CLC
   ADC   $82
   STA   $C0
   LDA   $C1
   SEC
   SBC   #$01
   STA   $80
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDA   #$7F
   INY
   STA   (SSP),Y
   JSR   f4
   CLC
   ADC   $C0
   STA   g0
.if_end@17:
   CLC
   LDA   FP
   ADC   #$06
   STA   zp
   LDA   FP+1
   ADC   #$00
   STA   zp+1
   LDA   $C1
   AND   #$01
   ASL
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   mm+4,X
   STA   $80
   LDA   mm+5,X
   LSR
   ROR   $80
   LSR
   ROR   $80
   LSR
   ROR   $80
   STA   mm+5,X
   LDA   $80
   STA   mm+4,X
   LDA   gp
   CLC
   ADC   #$0A
   STA   $83
   LDA   gp+1
   ADC   #$00
   STA   $82
   LDY   #$0C
   LDA   (FP),Y
   CLC
   ADC   #$01
   AND   #$01
   ASL
   CLC
   ADC   $83
   STA   $81
   BCC   .carry_inc@11
   INC   $82
.carry_inc@11:
   LDY   #$00
   LDA   ($81),Y
   STA   $80
   INY
   LDA   ($81),Y
   TAX
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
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
   TAX
   PLA
   RTS

f5:
   SUBROUTINE

   STA   __local_f5__a0
   CLC
   ADC   #$01
   STA   __local_f5__8
   AND   #$01
   ASL
   TAX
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
   LDA   #<(by+5)
   STA   __local_f5__c48
   LDA   #>(by+5)
   STA   __local_f5__c48+1
   LDA   #$06
   STA   __local_f5__p55_1
   LDY   #$00
.loop@25_start:
   LDA   __local_f5__c48+1
   STA   __local_f5__q60
   LDA   __local_f5__c48
   CLC
   ADC   #$01
   STA   __local_f5__0
   BCC   .carry_inc@12
   INC   __local_f5__q60
.carry_inc@12:
   STA   __local_f5__c48
   LDA   __local_f5__q60
   STA   __local_f5__c48+1
   LDA   #$03
   STA   (__local_f5__0),Y
   DEC   __local_f5__p55_1
   BNE   .loop@25_start
   LDA   __local_f5__c48
   SEC
   SBC   #<by
   STA   __local_f5__q60
   LDA   __local_f5__c48+1
   SBC   #>by
   STA   __local_f5__0
   LDA   g1
   CLC
   ADC   __local_f5__q60
   STA   g1
   LDA   g1+1
   ADC   __local_f5__0
   STA   g1+1
   LDA   #$05
   STA   __local_f5__i52_0
   LDA   #$00
   STA   __local_f5__i52_1
.loop@26_start:
   LDA   ps,X
   STA   __local_f5__1
   LDA   ps+1,X
   STA   __local_f5__p55_1
   LDY   #$0B
   LDA   (__local_f5__1),Y
   PHA
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   DEY
   LDA   (__local_f5__1),Y
   STA   (gp),Y
   PLA
   INY
   STA   (DPTR),Y
   LDA   #<(tt+16)
   STA   __local_f5__p53_0
   LDA   #>(tt+16)
   STA   __local_f5__p53_1
.loop@27_continue:
   LDA   __local_f5__p53_1
   CMP   #>tt
   BNE   .jcmp_skip@4
   LDA   __local_f5__p53_0
   CMP   #<tt
   BNE   .lb_skip@10
   JMP   .loop@27_break
.lb_skip@10:
.jcmp_skip@4:
   LDA   __local_f5__p53_0
   SEC
   SBC   #$04
   STA   __local_f5__p53_0
   BCS   .carry_inc@13
   DEC   __local_f5__p53_1
.carry_inc@13:
   LDA   #<tt
   STA   __local_f5__p55_0
   LDA   #>tt
   STA   __local_f5__p55_1
   LDY   #$00
.loop@28_start:
   LDA   ps,X
   STA   __local_f5__q60
   LDA   ps+1,X
   STA   __local_f5__1
   LDA   (__local_f5__q60),Y
   CLC
   ADC   #$01
   STA   (__local_f5__q60),Y
   LDA   __local_f5__p55_0
   CLC
   ADC   #$04
   STA   __local_f5__p55_0
   BCC   .carry_inc@14
   INC   __local_f5__p55_1
.carry_inc@14:
   LDA   __local_f5__p55_1
   CMP   #>(tt+16)
   BNE   .loop@28_start
   LDA   __local_f5__p55_0
   CMP   #<(tt+16)
   BNE   .loop@28_start
   LDA   __local_f5__p53_0
   CLC
   ADC   #$02
   STA   __local_f5__5
   LDA   __local_f5__p53_1
   ADC   #$00
   STA   __local_f5__6
   LDA   __local_f5__a0
   AND   #$01
   STA   __local_f5__4
   LDA   #$08
   STA   __local_f5__i57
.loop@29_start:
   LDY   __local_f5__4
   LDA   (__local_f5__5),Y
   STA   __local_f5__p55_0
   LDA   ps,X
   STA   __local_f5__1
   LDA   ps+1,X
   STA   __local_f5__p55_1
   LDY   #$0E
   LDA   (__local_f5__1),Y
   STA   __local_f5__0
   INY
   LDA   (__local_f5__1),Y
   STA   __local_f5__q60
   LDY   #$00
   LDA   (__local_f5__0),Y
   EOR   #$FF
   SEC
   ADC   __local_f5__i57
   ORA   __local_f5__p55_0
   LDY   __local_f5__4
   STA   (__local_f5__5),Y
   LDA   ps,X
   STA   __local_f5__2
   LDA   ps+1,X
   STA   __local_f5__3
   LDY   #$0E
   LDA   (__local_f5__2),Y
   STA   __local_f5__p55_1
   INY
   LDA   (__local_f5__2),Y
   STA   __local_f5__p55_0
   DEY
   LDA   (__local_f5__p55_1),Y
   STA   __local_f5__q60
   INY
   LDA   (__local_f5__p55_1),Y
   STA   __local_f5__1
   LDY   #$05
   LDA   (__local_f5__q60),Y
   BEQ   .cond_else@18
   LDY   #$07
   LDA   (__local_f5__2),Y
   JMP   .cond_end@19
.cond_else@18:
   LDA   __local_f5__q60
   CLC
   ADC   #$03
   STA   __local_f5__q60
   BCC   .carry_inc@15
   INC   __local_f5__1
.carry_inc@15:
   LDA   g0
   LSR
   AND   #$03
   TAY
   LDA   (__local_f5__q60),Y
   STA   __local_f5__1
   LDY   #$00
   LDA   (__local_f5__p55_1),Y
   LDY   #$07
   EOR   (__local_f5__2),Y
   EOR   __local_f5__1
.cond_end@19:
   STA   __local_f5__1
   LDA   ps,X
   STA   __local_f5__0
   LDA   ps+1,X
   STA   __local_f5__q60
   LDA   __local_f5__1
   LDY   #$00
   STA   (__local_f5__0),Y
   DEC   __local_f5__i57
   BEQ   .lb_skip@9
   JMP   .loop@29_start
.lb_skip@9:
   JMP   .loop@27_continue
.loop@27_break:
   LDA   __local_f5__i52_0
   SEC
   SBC   #$01
   STA   __local_f5__i52_0
   BCS   .carry_inc@16
   DEC   __local_f5__i52_1
.carry_inc@16:
   ORA   __local_f5__i52_1
   BEQ   .lb_skip@8
   JMP   .loop@26_start
.lb_skip@8:
   LDA   __local_f5__8
   AND   #$01
   CLC
   ADC   #<vb
   STA   __local_f5__1
   LDA   #>vb
   ADC   #$00
   STA   __local_f5__p55_1
   LDY   #$00
   LDA   (__local_f5__1),Y
   CLC
   ADC   g0
   STA   (__local_f5__1),Y
   LDA   vb
   STA   __local_f5__q60
   LDA   (__local_f5__1),Y
   EOR   #$FF
   SEC
   ADC   __local_f5__q60
   STA   (__local_f5__1),Y
   LDA   by+13
   STA   vb
   LDA   (__local_f5__1),Y
   LSR
   BCC   .if_end@20
   INC   g1
   BNE   .inc_done@9
   INC   g1+1
.inc_done@9:
.if_end@20:
   LDA   __local_f5__a0
   LSR
   AND   #$01
   ASL
   STA   __local_f5__2
   TAX
   LDA   gu,X
   PHA
   LDA   gu+1,X
   STA   __local_f5__p55_1
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f5__0
   INY
   LDA   (gp),Y
   STA   __local_f5__q60
   LDY   #$01
   LDA   (__local_f5__0),Y
   STA   HARGS
   INY
   LDA   (__local_f5__0),Y
   STA   HARGS+1
   LDA   #$27
   STA   HARGS+2
   LDA   #$19
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   CLC
   ADC   HARGS+7
   STA   __local_f5__0
   PLA
   CLC
   ADC   HARGS+6
   TAY
   LDA   __local_f5__p55_1
   ADC   __local_f5__0
   LDX   __local_f5__2
   STA   gu+1,X
   TYA
   STA   gu,X
   LDA   #<sb
   STA   __local_f5__q60
   LDA   #>sb
   STA   __local_f5__1
   LDY   #$00
   BEQ   .loop@30_start
.f5@rot@11:
   CMP   #$61
   BCC   .if_end@23
   CMP   #$7B
   BCS   .if_end@23
   SEC
   SBC   #$20
   STA   (__local_f5__q60),Y
.if_end@23:
   INY
   BNE   .loop@30_start
   INC   __local_f5__1
.loop@30_start:
   LDA   (__local_f5__q60),Y
   BNE   .f5@rot@11
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   TAY
   LDA   #>nod
   ADC   #$00
   TAX
   TYA
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@31_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@11
   JMP   .loop@31_break
.lb_skip@11:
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
   BCC   .carry_inc@17
   INC   __local_sum_rest__t_2
.carry_inc@17:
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
   JMP   .loop@31_start
.loop@31_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@12:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@12
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@13:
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
   BCC   .sum_rest@rot@13
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@7
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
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
.shift_loop@5:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@5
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

   ; prologue: 0 arg bytes, 3 local bytes, 3 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$04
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

   LDA   g0
   STA   $84
   ASL
   CLC
   ADC   $84
   STA   $C0
   LDA   z0
   LSR
   AND   #$03
   ASL
   CLC
   ADC   #<wt
   STA   $83
   LDA   #>wt
   ADC   #$00
   STA   $82
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f2
   STY   $84
   STX   $83
   STA   $82
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   LDY   #$01
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   z0
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f0
   CLC
   ADC   $C0
   STA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   by+6
   STA   $82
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
   LDA   #<wt
   INY
   STA   (SSP),Y
   LDA   #>wt
   INY
   STA   (SSP),Y
   JSR   f2
   STY   $86
   STX   $85
   STA   $84
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   STA   $83
   LDA   #>nod
   ADC   #$00
   STA   $82
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   z0
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f1
   ORA   #$00
   BEQ   .if_end@24
   INC   g0
.if_end@24:
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   z0
   LDY   #$01
   STA   (SSP),Y
   LDA   #<g1
   INY
   STA   (SSP),Y
   LDA   #>g1
   INY
   STA   (SSP),Y
   JSR   f2
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@18
   INC   g1+1
.carry_inc@18:
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $84
   ASL
   STA   $83
   CLC
   ADC   $84
   STA   $C0
   LDY   #$0C
   LDA   (gp),Y
   SEC
   SBC   g0
   STA   $82
   JSR   f3
   CLC
   ADC   $C0
   STA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$00
   STA   $88
   LDY   #$05
   STA   $86
   STA   $85
   LDA   (gp),Y
   STA   $87
   LDA   z1
   STA   $84
   LDA   z1+1
   STA   $83
   LDY   #$0D
   LDA   (gp),Y
   STA   $82
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDY   #$04
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $87
   LDY   #$03
   STA   (SSP),Y
   LDA   $84
   LDY   #$06
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f4
   EOR   g1
   STA   g1
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   $82
   INY
   LDA   (gp),Y
   STA   $83
   LDY   #$00
   LDA   ($82),Y
   STA   $82
   LDA   #<z1
   STA   __zpabi_f5__a1_0
   LDA   #>z1
   STA   __zpabi_f5__a1_1
   LDA   $82
   JSR   f5
   STA   $83
   STX   $84
   LDY   #$00
   LDA   ($83),Y
   CLC
   ADC   #$03
   STA   ($83),Y
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $84
   ASL
   STA   $83
   CLC
   ADC   $84
   STA   $C0
   LDY   #$0C
   LDA   (gp),Y
   STA   $82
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
   LDA   #<z1
   INY
   STA   (SSP),Y
   LDA   #>z1
   INY
   STA   (SSP),Y
   JSR   f2
   STY   $86
   STX   $85
   STA   $84
   LDA   by+1
   STA   $83
   LDY   #$00
   EOR   (zp),Y
   STA   $82
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   INY
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f0
   CLC
   ADC   $C0
   STA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $84
   ASL
   STA   $83
   CLC
   ADC   $84
   STA   $C2
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   TAX
   LDA   ft@split,X
   STA   $C0
   LDA   ft@split+4,X
   STA   $C1
   LDY   #$00
   LDA   (zp),Y
   STA   $82
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   #<g1
   INY
   STA   (SSP),Y
   LDA   #>g1
   INY
   STA   (SSP),Y
   JSR   f2
   STY   $85
   STX   $84
   STA   $83
   LDA   z0
   CLC
   ADC   g0
   STA   $82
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
   TXA
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   LDA   $C0
   STA   DPTR
   LDA   $C1
   STA   DPTR+1
   JSR   icall
   CLC
   ADC   $C2
   STA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   $82
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   #<z1
   INY
   STA   (SSP),Y
   LDA   #>z1
   INY
   STA   (SSP),Y
   JSR   f2
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@19
   INC   g1+1
.carry_inc@19:
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   LSR
   AND   #$03
   TAX
   LDA   gu,X
   STA   $82
   JSR   f3
   BEQ   .if_end@25
   INC   g0
.if_end@25:
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   mm
   STA   $88
   LDA   mm+1
   STA   $87
   LDA   mm+2
   STA   $86
   LDA   mm+3
   STA   $85
   LDA   mm+4
   STA   $84
   LDA   mm+5
   STA   $83
   LDY   #$00
   LDA   (gp),Y
   EOR   #$FF
   SEC
   ADC   g0
   STA   $82
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$07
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
   JSR   f4
   CLC
   ADC   g0
   STA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (gp),Y
   STA   $82
   LDA   #<(wt+4)
   STA   __zpabi_f5__a1_0
   LDA   #>(wt+4)
   STA   __zpabi_f5__a1_1
   LDA   $82
   JSR   f5
   STA   $83
   STX   $84
   LDY   #$00
   LDA   ($83),Y
   CLC
   ADC   #$03
   STA   ($83),Y
   LDA   g0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   STA   $82
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $82
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $82
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $82
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $82
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $82
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $82
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $82
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $82
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $82
   LDA   h+1
   AND   #$7F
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
   CLC
   LDA   FP
   ADC   #$05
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
   LDA   #$01
   STA   vl+2
   RTS
