SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
zp	EQU	$29
vb	EQU	$2B
gp	EQU	$2E
g0	EQU	$30
g1	EQU	$31
gl	EQU	$33
__zpabi_f0__a2_0	EQU	$80
__zpabi_f1__a0_0	EQU	$80
__zpabi_f2__a1_0	EQU	$80
__zpabi_f0__a2_1	EQU	$81
__zpabi_f1__a0_1	EQU	$81
__zpabi_f2__a1_1	EQU	$81
__zpabi_f0__a3_0	EQU	$82
__zpabi_f1__a1_0	EQU	$82
__zpabi_f2__a1_2	EQU	$82
__zpabi_f0__a3_1	EQU	$83
__zpabi_f1__a1_1	EQU	$83
__zpabi_f2__a1_3	EQU	$83
__local_main__0	EQU	$84
__local_main__1	EQU	$85
__local_main__2	EQU	$86
__local_main__3	EQU	$87
__local_main__i	EQU	$8A
__local_main__addr_%709	EQU	$8B
__local_main__addr_%750	EQU	$8F
__local_f2__0	EQU	$93
__local_sum_rest__t_3	EQU	$93
__local_f0__1	EQU	$94
__local_f2__q23	EQU	$94
__local_sum_rest__t_2	EQU	$94
__local_f0__2	EQU	$95
__local_f2__compound_literal_0	EQU	$95
__local_sum_rest__t_0	EQU	$95
__local_f0__3	EQU	$96
__local_f1__3	EQU	$96
__local_f2__q8	EQU	$96
__local_sum_rest__0	EQU	$96
__local_f1__4	EQU	$97
__local_f2__1	EQU	$97
__local_sum_rest__k	EQU	$97
__local_f2__pp17	EQU	$98
__local_f2__2	EQU	$99
__local_mix__4	EQU	$9E
__local_f2__i19	EQU	$9F
__local_mix__5	EQU	$9F
__local_f2__a0	EQU	$A0
__local_mix__v_1	EQU	$A0
__local_mix__v_0	EQU	$A1

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a1,__zpabi_f0__a2_0,__zpabi_f0__a2_1,__zpabi_f0__a3_0,__zpabi_f0__a3_1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3 indirect=false in_cycle=false param_regs=A,X,Y,,,,
; def f1 params=__zpabi_f1__0_0,__zpabi_f1__0_1,__zpabi_f1__a0_0,__zpabi_f1__a0_1,__zpabi_f1__a1_0,__zpabi_f1__a1_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4 indirect=false in_cycle=false param_regs=A,X,,,,
; def f2 params=__zpabi_f2__a0_0,__zpabi_f2__a0_1,__zpabi_f2__a1_0,__zpabi_f2__a1_1,__zpabi_f2__a1_2,__zpabi_f2__a1_3 locals=__local_f2__0,__local_f2__q23,__local_f2__compound_literal_0,__local_f2__q8,__local_f2__1,__local_f2__pp17,__local_f2__2,__local_f2__3,__local_f2__i5,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__i19,__local_f2__a0,__local_f2__8,__local_f2__c3,__local_f2__10 indirect=false in_cycle=false param_regs=A,X,,,, changes=__zpabi_f2__a0_0,__zpabi_f2__a0_1
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__i,__local_main__addr_%709,__local_main__7,__local_main__8,__local_main__9,__local_main__addr_%750,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f0@run1 section=.text local=true zero=false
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
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=6 weights=0:2
; branches f1 count=1 weights=0:2
; branches f2 count=33 weights=4:1,5:2,8:2,9:1,10:2,11:2,12:1,13:1,14:1,15:1,16:8,17:8,18:8,19:16,20:2,21:8,22:8,23:16,24:1,26:8,27:8,28:16,29:2,30:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=2 weights=0:1,1:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp vb size=3 at=auto def=true init=$01,$02,$03
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=468
; zp g0 size=1 at=auto def=true init=$03 weight=116
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=117
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89 weight=42
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

f0:
   SUBROUTINE

   JSR   f0@run1
   AND   #$01
   ASL
   STA   __local_f0__1
   ASL
   ORA   __local_f0__1
   CLC
   ADC   #<mm
   STA   __local_f0__1
   LDA   #>mm
   ADC   #$00
   STA   __local_f0__2
   LDX   #$06
.copy@0:
   DEX
   TXA
   TAY
   LDA   (__local_f0__1),Y
   STA   mm+6,X
   TXA
   BNE   .copy@0
   JSR   f0@run1
   AND   #$03
   TAX
   LDA   z0
   ASL
   ASL
   ASL
   ASL
   ASL
   AND   gu,X
   STA   gu,X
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
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f0__1
   LDA   gp+1
   ADC   #$00
   STA   __local_f0__3
   LDA   g0
   AND   #$01
   ASL
   CLC
   ADC   __local_f0__1
   STA   __local_f0__2
   BCC   .carry_inc@0
   INC   __local_f0__3
.carry_inc@0:
   LDY   #$01
   LDA   (__local_f0__2),Y
   EOR   #$80
   TAX
   DEY
   LDA   (__local_f0__2),Y
   EOR   #$FF
   STA   __local_f0__1
   TXA
   EOR   #$FF
   CMP   #$E1
   BNE   .jcmp_skip@0
   LDA   __local_f0__1
   CMP   #$1A
   BEQ   .if_end@2
.jcmp_skip@0:
   JSR   f0@run1
   AND   #$03
   TAX
   LDA   gu,X
   STA   g0
.if_end@2:
   LDA   g0
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   RTS

f0@run1:
   SUBROUTINE

   LDA   z0
   CLC
   ADC   #$01
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__3
   STX   __local_f1__4
   LDY   #$07
   LDA   gu
   LSR
   LSR
   LSR
   LSR
   LSR
   AND   #$7F
   CLC
   ADC   (__zpabi_f1__a0_0),Y
   CLC
   LDY   #$00
   ADC   (zp),Y
   STA   (zp),Y
   LDX   #$04
.copy@3:
   DEX
   TXA
   TAY
   LDA   gu,X
   STA   (__local_f1__3),Y
   TXA
   BNE   .copy@3
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__a0
   STX   __local_f2__a0+1
   LDY   #$08
   LDA   (gp),Y
   CLC
   ADC   z1
   STA   __local_f2__pp17
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   STA   __local_f2__q23
   ASL
   ORA   __local_f2__q23
   TAX
   LDA   mm+4,X
   STA   HARGS
   LDA   mm+5,X
   STA   HARGS+1
   LDA   #$FF
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul16
   LDA   z1
   SEC
   SBC   #$FF
   CLC
   ADC   HARGS+4
   CLC
   ADC   __local_f2__pp17
   AND   #$03
   BNE   .lb_skip@2
   JMP   .case@1
.lb_skip@2:
   CMP   #$01
   BEQ   .case@5
   CMP   #$02
   BEQ   .lb_skip@0
   CMP   #$03
   BEQ   .case@8
   JMP   .default@12
.case@5:
   LDX   #$00
.loop@6_start:
   LDY   #$00
   LDA   (zp),Y
   STA   vb+1
   LDA   vb+1
   STA   __local_f2__compound_literal_0
   LDA   (gp),Y
   INY
   CLC
   ADC   __local_f2__a0,Y
   EOR   #$80
   EOR   __local_f2__compound_literal_0
   STA   vb+1
   JSR   f0@run1
   AND   #$03
   ASL
   ASL
   STA   __local_f2__q8
   LDA   #>(tt+2)
   STA   __local_f2__compound_literal_0
   LDA   #<(tt+2)
   CLC
   ADC   __local_f2__q8
   STA   __local_f2__q23
   BCC   .carry_inc@2
   INC   __local_f2__compound_literal_0
.carry_inc@2:
   LDA   g0
   LSR
   AND   #$01
   TAY
   LDA   (__local_f2__q23),Y
   CLC
   ADC   #$07
   PHA
   LDA   nod+62
   STA   __local_f2__compound_literal_0
   LDA   nod+63
   STA   __local_f2__q8
   LDY   #$0E
   LDA   (__local_f2__compound_literal_0),Y
   STA   __local_f2__0
   INY
   LDA   (__local_f2__compound_literal_0),Y
   STA   __local_f2__q23
   LDY   #$03
   PLA
   ORA   (__local_f2__0),Y
   STA   vb+1
   INX
   CPX   #$08
   BNE   .loop@6_start
.lb_skip@0:
   BEQ   .switch@0_break
.case@8:
   JSR   f0@run1
   PHA
   AND   #$0F
   TAX
   LDA   by,X
   EOR   #$FF
   LDY   #$01
   SEC
   SBC   __local_f2__a0,Y
   STA   __local_f2__q23
   PLA
   AND   #$03
   ASL
   ASL
   TAX
   LDA   __local_f2__q23
   STA   tt+1,X
   LDA   vw
   STA   __local_f2__1
   LDA   vw+1
   TAX
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_f2__q23
   LDA   gp+1
   ADC   #$00
   STA   __local_f2__compound_literal_0
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   (__local_f2__q23),Y
   ORA   z0
   EOR   __local_f2__1
   STA   vw
   TXA
   STA   vw+1
   LDA   #$07
   STA   __local_f2__compound_literal_0
   BNE   .loop@11_start
.f2@rot@1:
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   TAY
   LDA   g0
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   STA   tt+1,X
.loop@11_start:
   DEC   __local_f2__compound_literal_0
   LDA   __local_f2__compound_literal_0
   CMP   #$FF
   BNE   .f2@rot@1
.default@12:
.switch@0_break:
   LDA   #<ps
   STA   __local_f2__pp17
   LDA   #>ps
   STA   __local_f2__2
   JMP   .loop@13_start
.f2@rot@3:
   LDY   #$00
   LDA   (zp),Y
   ADC   tt+13
   STA   tt+13
   LDA   g0
   AND   #$03
   ASL
   ASL
   TAX
   LDA   (__local_f2__pp17),Y
   STA   __local_f2__0
   INY
   LDA   (__local_f2__pp17),Y
   STA   __local_f2__q23
   LDY   #$0B
   LDA   (__local_f2__0),Y
   TAX
   LDY   #$0E
   LDA   (__local_f2__0),Y
   STA   __local_f2__compound_literal_0
   INY
   LDA   (__local_f2__0),Y
   STA   __local_f2__q8
   DEY
   LDA   (__local_f2__compound_literal_0),Y
   STA   __local_f2__0
   INY
   LDA   (__local_f2__compound_literal_0),Y
   STA   __local_f2__q23
   TXA
   LDY   #$05
   STA   (__local_f2__0),Y
   LDA   __local_f2__pp17
   CLC
   ADC   #$02
   STA   __local_f2__pp17
   BCC   .loop@13_start
   INC   __local_f2__2
.loop@13_start:
   LDA   __local_f2__pp17
   CMP   #<(ps+6)
   LDA   __local_f2__2
   SBC   #>(ps+6)
   BCC   .f2@rot@3
   LDX   #$10
.copy@11:
   DEX
   TXA
   TAY
   LDA   nod,X
   STA   (gp),Y
   TXA
   BNE   .copy@11
   LDA   #$02
   STA   __local_f2__i19
.loop@14_start:
   DEC   __local_f2__i19
   LDA   __local_f2__i19
   CMP   #$FF
   BNE   .f2@reach@0
.loop@14_break:
   LDA   #<(nod+32)
   LDX   #>(nod+32)
   RTS
.f2@reach@0:
   LDY   #$0A
   LDA   (gp),Y
   STA   __local_f2__q8
   INY
   LDA   (gp),Y
   STA   __local_f2__compound_literal_0
   INY
   LDA   (gp),Y
   STA   __local_f2__q23
   INY
   LDA   (gp),Y
   STA   __local_f2__0
   LDY   #$0A
   LDA   (gp),Y
   CLC
   ADC   __local_f2__q8
   TAX
   INY
   LDA   (gp),Y
   ADC   __local_f2__compound_literal_0
   PHA
   INY
   LDA   (gp),Y
   ADC   __local_f2__q23
   STA   __local_f2__q23
   INY
   LDA   (gp),Y
   ADC   __local_f2__0
   STA   __local_f2__0
   TXA
   CMP   gl
   PLA
   SBC   gl+1
   LDA   __local_f2__q23
   SBC   gl+2
   LDA   __local_f2__0
   SBC   gl+3
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BMI   .f2@reach@1
.if_else@13:
   LDA   #<sb
   STA   __local_f2__q23
   LDA   #>sb
   STA   __local_f2__compound_literal_0
   LDY   #$00
   JMP   .loop@15_start
.f2@reach@1:
   LDY   #$0B
   LDA   (gp),Y
   EOR   #$FF
   STA   tt+10
   LDA   #$FF
   STA   tt+8
   LDA   #$00
   STA   tt+11
   STA   tt+9
   LDA   __local_f2__i19
   AND   #$03
   ASL
   ASL
   TAX
   LDA   z0
   CMP   tt+3,X
   BEQ   .cond_else@16
   LDA   gl
   EOR   gl
   STA   __local_f2__q8
   LDA   gl+1
   EOR   gl+1
   STA   __local_f2__compound_literal_0
   LDA   gl+2
   EOR   gl+2
   STA   __local_f2__q23
   LDA   gl+3
   EOR   gl+3
   JMP   .cond_end@17
.cond_else@16:
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+10,X
   STA   __local_f2__q8
   LDA   nod+11,X
   STA   __local_f2__compound_literal_0
   LDA   nod+12,X
   STA   __local_f2__q23
   LDA   nod+13,X
.cond_end@17:
   STA   __local_f2__0
   LDA   __local_f2__q8
   STA   gu
   LDA   __local_f2__compound_literal_0
   STA   gu+1
   LDA   __local_f2__q23
   STA   gu+2
   LDA   __local_f2__0
   STA   gu+3
.lb_skip@1:
   JMP   .loop@14_start
.f2@rot@5:
   CMP   #$61
   BCC   .if_end@20
   CMP   #$7B
   BCS   .if_end@20
   SEC
   SBC   #$20
   STA   (__local_f2__q23),Y
.if_end@20:
   INY
   BNE   .loop@15_start
   INC   __local_f2__compound_literal_0
.loop@15_start:
   LDA   (__local_f2__q23),Y
   BNE   .f2@rot@5
   LDA   z0
   AND   #$03
   TAX
   INC   gu,X
   LDA   #<buf
   STA   __local_f2__q23
   LDA   #>buf
   STA   __local_f2__compound_literal_0
   LDY   #$00
.loop@16_start:
   LDA   (__local_f2__q23),Y
   BEQ   .lb_skip@1
   CMP   #$61
   BCC   .if_end@23
   CMP   #$7B
   BCS   .if_end@23
   SEC
   SBC   #$20
   STA   (__local_f2__q23),Y
.if_end@23:
   INC   __local_f2__q23
   BNE   .loop@16_start
   INC   __local_f2__compound_literal_0
   JMP   .loop@16_start
.case@1:
   LDA   by+7
   EOR   g0
   STA   g0
   LDA   #<nod
   STA   __local_f2__pp17
   LDX   #>nod
   LDY   #$00
.loop@3_start:
   CPX   #>(nod+64)
   BNE   .jcmp_skip@1
   CMP   #<(nod+64)
   BEQ   .loop@3_break
.jcmp_skip@1:
   LDA   #<buf
   STA   __local_f2__q8
   LDA   #>buf
   STA   __local_f2__1
   LDA   #<sb
   STA   __local_f2__q23
   LDA   #>sb
   STA   __local_f2__compound_literal_0
.loop@4_continue:
   LDA   (__local_f2__q23),Y
   INC   __local_f2__q23
   BNE   .inc_done@1
   INC   __local_f2__compound_literal_0
.inc_done@1:
   STA   (__local_f2__q8),Y
   INC   __local_f2__q8
   BNE   .inc_done@2
   INC   __local_f2__1
.inc_done@2:
   ORA   #$00
   BNE   .loop@4_continue
   LDA   __local_f2__pp17
   CLC
   ADC   #$10
   STA   __local_f2__pp17
   BCC   .loop@3_start
   INX
   BCS   .loop@3_start
.loop@3_break:
   LDA   gu
   CMP   gl
   LDA   gu+1
   SBC   gl+1
   LDA   gu+2
   SBC   gl+2
   LDA   gu+3
   SBC   gl+3
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BPL   .loop@2_break
   LDA   __local_f2__a0
   LDY   #$08
   CMP   (gp),Y
.loop@2_break:
   LDA   #<(by+8)
   SEC
   SBC   #<by
   STA   __local_f2__q23
   LDA   #>(by+8)
   SBC   #>by
   STA   __local_f2__0
   LDA   g1
   CLC
   ADC   __local_f2__q23
   STA   g1
   LDA   g1+1
   ADC   __local_f2__0
   STA   g1+1
   JMP   .switch@0_break

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@17_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@3
   JMP   .loop@17_break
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
   BCC   .carry_inc@4
   INC   __local_sum_rest__t_2
.carry_inc@4:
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
   ORA   __local_sum_rest__t_2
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
   ORA   __local_sum_rest__t_2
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
   JMP   .loop@17_start
.loop@17_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@8:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@8
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@9:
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
   BCC   .sum_rest@rot@9
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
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
.shift_loop@4:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@4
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

   LDA   #$00
   STA   __local_main__i
.loop@20_start:
   LDA   __local_main__i
   CMP   #$03
   BCC   .main@reach@0
.loop@20_break:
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
.main@reach@0:
   LDA   g0
   ASL
   CLC
   ADC   g0
   PHA
   LDA   __local_main__i
   AND   #$01
   ASL
   STA   __local_main__1
   ASL
   ORA   __local_main__1
   TAX
   LDA   z1
   AND   mm+4,X
   PHA
   LDA   z1+1
   AND   mm+5,X
   STA   __local_main__3
   LDA   tt+5
   STA   __local_main__2
   LDA   z1
   STA   HARGS
   LDA   z1+1
   STA   HARGS+1
   LDA   #$01
   STA   HARGS+2
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   STA   __zpabi_f0__a2_0
   LDA   HARGS+7
   STA   __zpabi_f0__a2_1
   LDA   z1
   ASL
   STA   __local_main__0
   LDA   z1+1
   ROL
   ASL   __local_main__0
   ROL
   ASL   __local_main__0
   ROL
   ASL   __local_main__0
   ROL
   STA   __zpabi_f0__a3_1
   LDA   __local_main__0
   STA   __zpabi_f0__a3_0
   PLA
   LDX   __local_main__3
   LDY   __local_main__2
   JSR   f0
   PLA
   CLC
   ADC   HARGS+8
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   gp
   STA   __zpabi_f1__a0_0
   LDA   gp+1
   STA   __zpabi_f1__a0_1
   LDA   #<z1
   STA   __zpabi_f1__a1_0
   LDA   #>z1
   STA   __zpabi_f1__a1_1
   LDX   #>__local_main__addr_%709
   LDA   #<__local_main__addr_%709
   JSR   f1
   LDA   g1
   CLC
   ADC   __local_main__addr_%709
   STA   g1
   LDA   g1+1
   ADC   __local_main__addr_%709+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   AND   #$03
   ASL
   TAY
   LDX   wt+1,Y
   LDA   gf
   STA   __zpabi_f2__a1_0
   LDA   gf+1
   STA   __zpabi_f2__a1_1
   LDA   gf+2
   STA   __zpabi_f2__a1_2
   LDA   gf+3
   STA   __zpabi_f2__a1_3
   LDA   wt,Y
   JSR   f2
   STA   __local_main__1
   STX   __local_main__2
   LDY   #$00
   LDA   (__local_main__1),Y
   CLC
   ADC   #$03
   STA   (__local_main__1),Y
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__1
   INY
   LDA   (gp),Y
   STA   __local_main__2
   LDY   #$01
   LDA   (__local_main__1),Y
   STA   __local_main__0
   INY
   LDA   (__local_main__1),Y
   STA   __local_main__1
   LDA   z1
   SEC
   SBC   __local_main__0
   PHA
   LDA   z1+1
   SBC   __local_main__1
   TAX
   LDY   tt+5
   LDA   g1
   EOR   #$FF
   STA   __zpabi_f0__a2_0
   LDA   g1+1
   EOR   #$FF
   STA   __zpabi_f0__a2_1
   LDA   g1
   STA   __zpabi_f0__a3_0
   LDA   g1+1
   STA   __zpabi_f0__a3_1
   PLA
   JSR   f0
   LDA   g1
   EOR   HARGS+8
   STA   g1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #<(nod+48)
   STA   __zpabi_f1__a0_0
   LDA   #>(nod+48)
   STA   __zpabi_f1__a0_1
   LDA   #<(wt+4)
   STA   __zpabi_f1__a1_0
   LDA   #>(wt+4)
   STA   __zpabi_f1__a1_1
   LDX   #>__local_main__addr_%750
   LDA   #<__local_main__addr_%750
   JSR   f1
   LDA   g1
   CLC
   ADC   __local_main__addr_%750+1
   STA   g1
   BCC   .carry_inc@5
   INC   g1+1
.carry_inc@5:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$09
   LDA   (gp),Y
   TAX
   LDA   #$00
   STA   __zpabi_f2__a1_0
   STA   __zpabi_f2__a1_1
   LDA   #$80
   STA   __zpabi_f2__a1_2
   LDA   #$BE
   STA   __zpabi_f2__a1_3
   DEY
   LDA   (gp),Y
   JSR   f2
   STA   __local_main__1
   STX   __local_main__2
   LDY   #$00
   LDA   (__local_main__1),Y
   CLC
   ADC   #$03
   STA   (__local_main__1),Y
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   INC   __local_main__i
   JMP   .loop@20_start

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

vw:
   DC.W  $0009

vl:
   DC.L  $00010000

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$03
   STA   g0
   STA   vb+2
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   STA   vb+1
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
   STA   vb
   RTS
