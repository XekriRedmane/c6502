SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gl	EQU	$29
wt	EQU	$2D
zp	EQU	$35
gp	EQU	$37
g0	EQU	$39
g1	EQU	$3A
__local_sum_rest__t_3	EQU	$80
__zpabi_f2__a1_0	EQU	$80
__zpabi_f3__a1_0	EQU	$80
__local_sum_rest__t_2	EQU	$81
__zpabi_f2__a1_1	EQU	$81
__zpabi_f3__a1_1	EQU	$81
__local_sum_rest__t_0	EQU	$82
__zpabi_f2__a2_0	EQU	$82
__zpabi_f3__a2_0	EQU	$82
__local_sum_rest__0	EQU	$83
__zpabi_f2__a2_1	EQU	$83
__zpabi_f3__a2_1	EQU	$83
__local_sum_rest__k	EQU	$84
__zpabi_f0__a0_0	EQU	$84
__zpabi_f1__a2_0	EQU	$84
__zpabi_f0__a0_1	EQU	$85
__zpabi_f1__a2_1	EQU	$85
__zpabi_f0__a1_0	EQU	$86
__zpabi_f1__a3_0	EQU	$86
__zpabi_f0__a1_1	EQU	$87
__zpabi_f1__a3_1	EQU	$87
__zpabi_f0__a1_2	EQU	$88
__local_main__0	EQU	$89
__local_main__1	EQU	$8A
__local_main__2	EQU	$8B
__local_main__3	EQU	$8C
__local_main__4	EQU	$8D
__local_main__5	EQU	$8E
__local_main__i	EQU	$8F
__local_main__addr_%974	EQU	$90
__local_main__addr_%1062	EQU	$94
__local_f2__compound_literal_3	EQU	$98
__local_f3__0	EQU	$98
__local_f2__q24	EQU	$99
__local_f3__q30	EQU	$99
__local_f2__compound_literal_1	EQU	$9A
__local_f3__i27	EQU	$9A
__local_f2__q20	EQU	$9B
__local_f3__1	EQU	$9B
__local_f2__0	EQU	$9C
__local_f3__2	EQU	$9C
__local_mix__4	EQU	$9C
__local_f2__p11	EQU	$9D
__local_f3__pp29	EQU	$9D
__local_mix__5	EQU	$9D
__local_f2__i6	EQU	$9E
__local_f3__3	EQU	$9E
__local_mix__v_1	EQU	$9E
__local_f2__i23	EQU	$9F
__local_f3__addr_%695	EQU	$9F
__local_mix__v_0	EQU	$9F
__local_f2__p14	EQU	$A0
__local_f2__p4_0	EQU	$A1
__local_f2__1	EQU	$A2
__local_f2__2	EQU	$A3
__local_f2__3	EQU	$A4
__local_f2__4	EQU	$A5
__local_f2__5	EQU	$A6
__local_f2__6	EQU	$A7
__local_f2__a0	EQU	$A8
__local_f2__7	EQU	$A9
__local_f2__c8	EQU	$AA
__local_f2__addr_%319	EQU	$AC
__local_f0__compound_literal_3	EQU	$B2
__local_f1__0	EQU	$B2
__local_f1__1	EQU	$B3
__local_f1__compound_literal	EQU	$B4
__local_f1__2	EQU	$B5
__local_f0__0	EQU	$B6
__local_f0__1	EQU	$B7

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a1_0,__zpabi_f0__a1_1,__zpabi_f0__a1_2 locals=__local_f0__compound_literal_3,__local_f0__compound_literal_2,__local_f0__i2,__local_f0__compound_literal_0,__local_f0__0,__local_f0__1 indirect=false in_cycle=false param_regs=A,X,,,,, changes=__zpabi_f0__a1_0,__zpabi_f0__a1_1,__zpabi_f0__a1_2
; def f1 params=__zpabi_f1__a0,__zpabi_f1__a1,__zpabi_f1__a2_0,__zpabi_f1__a2_1,__zpabi_f1__a3_0,__zpabi_f1__a3_1 locals=__local_f1__0,__local_f1__1,__local_f1__compound_literal,__local_f1__2 indirect=false in_cycle=false param_regs=A,X,,,,
; def f2 params=__zpabi_f2__a0_0,__zpabi_f2__a0_1,__zpabi_f2__a1_0,__zpabi_f2__a1_1,__zpabi_f2__a2_0,__zpabi_f2__a2_1 locals=__local_f2__compound_literal_3,__local_f2__q24,__local_f2__compound_literal_1,__local_f2__q20,__local_f2__0,__local_f2__p11,__local_f2__i6,__local_f2__i23,__local_f2__p14,__local_f2__p4_0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__a0,__local_f2__7,__local_f2__c8,__local_f2__9,__local_f2__addr_%319,__local_f2__11,__local_f2__12,__local_f2__13,__local_f2__14,__local_f2__15 indirect=false in_cycle=false param_regs=A,X,,,,
; def f3 params=__zpabi_f3__a0_0,__zpabi_f3__a0_1,__zpabi_f3__a1_0,__zpabi_f3__a1_1,__zpabi_f3__a2_0,__zpabi_f3__a2_1 locals=__local_f3__0,__local_f3__q30,__local_f3__i27,__local_f3__1,__local_f3__2,__local_f3__pp29,__local_f3__3,__local_f3__addr_%695,__local_f3__5,__local_f3__6,__local_f3__7,__local_f3__8,__local_f3__9 indirect=false in_cycle=false param_regs=A,X,,,, nz=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__i,__local_main__addr_%974,__local_main__7,__local_main__8,__local_main__9,__local_main__addr_%1062,__local_main__11,__local_main__12,__local_main__13 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f2 -> f0
; call f2 -> f1
; call f3 -> f0
; call f3 -> f1
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f2@run4 section=.text local=true zero=false
; item f2@run3 section=.text local=true zero=false
; item f2@run2 section=.text local=true zero=false
; item f2@run0 section=.text local=true zero=false
; item f3 section=.text local=true zero=false
; item f3@run5 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gu section=.data local=false zero=false
; item gf section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item tt section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vb section=.data local=false zero=false
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=1 weights=0:2
; branches f1 count=3 weights=0:16,1:1,2:2
; branches f2 count=42 weights=3:1,4:2,5:1,6:1,7:2,8:2,12:8,13:8,14:8,15:8,16:16,17:2,18:2,19:8,20:8,21:1,22:1,23:1,24:2,25:2,28:64,29:64,30:64,31:8,32:8,33:8,34:64,35:64,36:64,37:64,38:64,39:64,40:64,41:64
; branches f3 count=14 weights=0:1,1:1,2:2,3:1,4:1,5:1,6:1,7:8,8:8,9:16,10:1,11:1,12:1
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=6 weights=0:1,1:1,2:1,3:1,4:1,5:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp wt size=8 at=auto def=true init=$01,$00,$00,$01,$FF,$FF,$80,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=10918
; zp g0 size=1 at=auto def=true init=$03 weight=2072
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=191
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f0:
   SUBROUTINE

   STA   __local_f0__0
   STX   __local_f0__1
   LDX   #$06
.shift_loop@0:
   ASL   gu+2
   ROL   gu+3
   DEX
   BNE   .shift_loop@0
   LDA   gu+1
   TAX
   LDA   gu+2
   PHA
   LDA   gu+3
   STA   __local_f0__compound_literal_3
   LDA   gu
   LDY   #$00
   STA   (__local_f0__0),Y
   TXA
   INY
   STA   (__local_f0__0),Y
   PLA
   INY
   STA   (__local_f0__0),Y
   LDA   __local_f0__compound_literal_3
   INY
   STA   (__local_f0__0),Y
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS

f1:
   SUBROUTINE

   LDA   #<m2
   STA   __local_f1__compound_literal
   LDA   #>m2
   STA   __local_f1__2
   JMP   .loop@1_start
.f1@rot@2:
   LDY   #$00
.f1@rot@1:
   LDA   z0
   EOR   #$FF
   STA   __local_f1__0
   TYA
   ADC   __local_f1__0
   EOR   (__local_f1__compound_literal),Y
   STA   (__local_f1__compound_literal),Y
   INY
   CPY   #$04
   BCC   .f1@rot@1
   LDA   __local_f1__compound_literal
   CLC
   ADC   #$04
   STA   __local_f1__compound_literal
   BCC   .loop@1_start
   INC   __local_f1__2
.loop@1_start:
   LDA   __local_f1__compound_literal
   CMP   #<(m2+16)
   LDA   __local_f1__2
   SBC   #>(m2+16)
   BCC   .f1@rot@2
   LDY   #$01
   LDA   (gp),Y
   STA   __local_f1__1
   INY
   LDA   (gp),Y
   STA   __local_f1__0
   LDA   g1
   CLC
   ADC   __local_f1__1
   TAX
   LDA   g1+1
   ADC   __local_f1__0
   TAY
   LDA   #$01
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__a0
   STX   __local_f2__7
   LDA   __zpabi_f2__a1_0
   CLC
   ADC   #$03
   STA   __local_f2__p4_0
   LDA   __zpabi_f2__a1_1
   ADC   #$00
   STA   __local_f2__1
   LDY   #$03
   LDA   (__local_f2__p4_0),Y
   AND   #$0F
   BNE   .lb_skip@5
   JMP   .case@4
.lb_skip@5:
   CMP   #$01
   BEQ   .lb_skip@4
   JMP   .f2@reach@0
.lb_skip@4:
.case@14:
   LDA   __zpabi_f2__a2_0
   ORA   __zpabi_f2__a2_1
   BEQ   .lb_skip@3
   JMP   .if_end@5
.lb_skip@3:
   LDY   #$0E
   LDA   (__local_f2__a0),Y
   STA   __local_f2__compound_literal_1
   INY
   LDA   (__local_f2__a0),Y
   STA   __local_f2__q20
   LDY   #$00
   LDA   (__local_f2__a0),Y
   EOR   (__local_f2__compound_literal_1),Y
   STA   (__local_f2__compound_literal_1),Y
   LDA   #<(by+1)
   STA   __local_f2__c8
   LDA   #>(by+1)
   STA   __local_f2__c8+1
   LDX   #$07
.loop@15_start:
   LDA   __local_f2__c8
   STA   __local_f2__q24
   LDA   __local_f2__c8+1
   STA   __local_f2__compound_literal_1
   LDY   #$00
   LDA   (__local_f2__q24),Y
   INY
   STA   (__local_f2__q24),Y
   LDA   __local_f2__c8
   STA   __local_f2__compound_literal_3
   LDA   __local_f2__c8+1
   STA   __local_f2__q24
   INC   __local_f2__compound_literal_3
   BNE   .inc_done@0
   INC   __local_f2__q24
.inc_done@0:
   LDA   __local_f2__compound_literal_3
   STA   __local_f2__c8
   LDA   __local_f2__q24
   STA   __local_f2__c8+1
   LDA   #$00
   STA   gu
   STA   gu+1
   LDA   #$C0
   STA   gu+2
   LDA   #$3F
   STA   gu+3
   DEX
   BNE   .loop@15_start
   LDA   __local_f2__compound_literal_3
   SEC
   SBC   #<by
   STA   __local_f2__q24
   LDA   __local_f2__c8+1
   SBC   #>by
   STA   __local_f2__compound_literal_3
   LDA   g1
   CLC
   ADC   __local_f2__q24
   STA   g1
   LDA   g1+1
   ADC   __local_f2__compound_literal_3
   STA   g1+1
   LDA   #<nod
   STA   __local_f2__p11
   LDA   #>nod
   STA   __local_f2__i6
.loop@16_start:
   LDY   #$0E
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__q24
   LDY   #$00
   LDA   (__local_f2__compound_literal_3),Y
   LDY   #$07
   SEC
   ADC   (gp),Y
   CMP   #$01
   BEQ   .if_end@6
   LDY   #$0E
   LDA   (__local_f2__p11),Y
   STA   __local_f2__q20
   INY
   LDA   (__local_f2__p11),Y
   STA   __local_f2__0
   LDY   #$01
   LDA   (__local_f2__q20),Y
   TAX
   JSR   f2@run3
   TAY
   TXA
   EOR   (__local_f2__p4_0),Y
   LDY   #$01
   STA   (__local_f2__q20),Y
   LDA   g0
   AND   #$03
   ASL
   TAX
   LDA   wt+1,X
   PHA
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDA   wt,X
   LDY   #$0A
   STA   (gp),Y
   PLA
   INY
   STA   (DPTR),Y
.if_end@6:
   LDA   __local_f2__p11
   CLC
   ADC   #$10
   STA   __local_f2__p11
   BCC   .carry_inc@7
   INC   __local_f2__i6
.carry_inc@7:
   LDA   __local_f2__i6
   CMP   #>(nod+64)
   BNE   .loop@16_start
   LDA   __local_f2__p11
   CMP   #<(nod+64)
   BNE   .loop@16_start
.if_end@5:
.case@17:
   LDY   #$08
   LDA   (__local_f2__a0),Y
   PHA
   INY
   LDA   (__local_f2__a0),Y
   STA   __local_f2__0
   JSR   f2@run0
   LDX   #$04
   LDA   #$00
   JSR   f1
   STA   __zpabi_f0__a1_0
   PLA
   STA   __zpabi_f0__a0_0
   LDA   __local_f2__0
   JSR   f2@run2
   LDX   #>__local_f2__addr_%319
   LDA   #<__local_f2__addr_%319
   JSR   f0
   LDA   g1
   CLC
   ADC   __local_f2__addr_%319
   STA   g1
   LDA   g1+1
   ADC   __local_f2__addr_%319+1
   STA   g1+1
   JMP   .switch@3_break
.case@18:
   LDY   #$02
   LDA   (__local_f2__a0),Y
   TAX
   LDY   #$0E
   LDA   (__local_f2__a0),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__local_f2__a0),Y
   STA   __local_f2__q24
   LDY   #$01
   LDA   (__local_f2__a0),Y
   STA   (__local_f2__compound_literal_3),Y
   TXA
   INY
   STA   (__local_f2__compound_literal_3),Y
   JMP   .switch@3_break
.f2@reach@0:
   CMP   #$02
   BEQ   .case@17
   CMP   #$03
   BEQ   .case@18
.default@19:
   LDY   #$01
   LDA   (__local_f2__a0),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__local_f2__a0),Y
   LSR
   ROR   __local_f2__compound_literal_3
   STA   (__local_f2__a0),Y
   LDA   __local_f2__compound_literal_3
   DEY
   STA   (__local_f2__a0),Y
.switch@3_break:
   LDA   #<tt
   STA   __local_f2__p14
   LDX   #>tt
   LDA   #$04
   STA   __local_f2__i23
.loop@20_start:
   LDA   __local_f2__i23
   BEQ   .loop@20_break
   LDA   #<(nod+64)
   STA   __local_f2__p11
   LDA   #>(nod+64)
   STA   __local_f2__i6
.loop@21_continue:
   LDA   __local_f2__i6
   CMP   #>nod
   BNE   .jcmp_skip@4
   LDA   __local_f2__p11
   CMP   #<nod
   BNE   .jcmp_skip@4
.loop@21_break:
   LDA   #<buf
   STA   __local_f2__q20
   LDA   #>buf
   STA   __local_f2__0
   LDA   #<msg
   STA   __local_f2__q24
   LDA   #>msg
   STA   __local_f2__compound_literal_1
   LDY   #$00
.loop@23_continue:
   LDA   (__local_f2__q24),Y
   INC   __local_f2__q24
   BNE   .inc_done@1
   INC   __local_f2__compound_literal_1
.inc_done@1:
   STA   (__local_f2__q20),Y
   INC   __local_f2__q20
   BNE   .inc_done@2
   INC   __local_f2__0
.inc_done@2:
   ORA   #$00
   BNE   .loop@23_continue
   DEC   __local_f2__i23
   LDA   __local_f2__p14
   CLC
   ADC   #$04
   STA   __local_f2__p14
   BCC   .loop@20_start
   INX
   BCS   .loop@20_start
.loop@20_break:
   LDA   #<buf
   STA   __local_f2__q24
   LDA   #>buf
   STA   __local_f2__compound_literal_1
   LDY   #$00
   JMP   .loop@24_start
.jcmp_skip@4:
   LDA   __local_f2__p11
   SEC
   SBC   #$10
   STA   __local_f2__p11
   BCS   .carry_inc@8
   DEC   __local_f2__i6
.carry_inc@8:
   LDA   ps
   STA   __local_f2__q20
   LDA   ps+1
   STA   __local_f2__0
   LDA   ps
   CLC
   ADC   #$03
   STA   __local_f2__q24
   LDA   ps+1
   ADC   #$00
   STA   __local_f2__compound_literal_1
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   (__local_f2__q24),Y
   EOR   #$FF
   BEQ   .if_else@8
   LDA   __local_f2__p11
   CLC
   ADC   #$0A
   STA   __local_f2__compound_literal_1
   LDA   __local_f2__i6
   ADC   #$00
   STA   __local_f2__q20
   LDA   g0
   LSR
   PHA
   AND   #$03
   TAY
   LDA   (__local_f2__compound_literal_1),Y
   ASL
   ASL
   ASL
   CLC
   ADC   z0
   STA   __local_f2__q20
   PLA
   AND   #$01
   ASL
   STA   __local_f2__q24
   ASL
   CLC
   ADC   __local_f2__q24
   CLC
   ADC   #<mm
   STA   __local_f2__q24
   LDA   #>mm
   ADC   #$00
   STA   __local_f2__compound_literal_1
   JSR   f2@run4
   AND   #$03
   TAY
   LDA   __local_f2__q20
   STA   (__local_f2__q24),Y
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f2__q20
   INY
   LDA   (gp),Y
   STA   __local_f2__0
   DEY
   LDA   (__local_f2__p11),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__local_f2__p11),Y
   STA   __local_f2__q24
   LDY   #$00
   LDA   (__local_f2__compound_literal_3),Y
   LSR
   ROR
   ROR
   AND   #$C0
   CLC
   ADC   (__local_f2__q20),Y
   STA   (__local_f2__q20),Y
   JMP   .loop@21_continue
.if_else@8:
   LDY   #$07
   LDA   (__local_f2__q20),Y
   CLC
   ADC   (__local_f2__p11),Y
   CLC
   LDY   #$00
   ADC   (gp),Y
   PHA
   LDA   __local_f2__p11
   CLC
   ADC   #$0A
   STA   __local_f2__q24
   LDA   __local_f2__i6
   ADC   #$00
   STA   __local_f2__compound_literal_1
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   PLA
   STA   (__local_f2__q24),Y
   DEC   z0
   JMP   .loop@21_continue
.f2@rot@3:
   CMP   #$61
   BCC   .if_end@14
   CMP   #$7B
   BCS   .if_end@14
   SEC
   SBC   #$20
   STA   (__local_f2__q24),Y
.if_end@14:
   INY
   BNE   .loop@24_start
   INC   __local_f2__compound_literal_1
.loop@24_start:
   LDA   (__local_f2__q24),Y
   BNE   .f2@rot@3
   LDY   #$00
   LDA   (__local_f2__a0),Y
   LDX   #$FF
   SEC
.div_loop@5:
   INX
   SBC   #$FF
   BCS   .div_loop@5
   TXA
   BNE   .cond_end@16
   LDA   __zpabi_f2__a1_0
   STA   __local_f2__a0
   LDA   __zpabi_f2__a1_1
   STA   __local_f2__7
.cond_end@16:
   LDA   __local_f2__a0
   ADC   #$0A
   STA   __local_f2__a0
   BCC   .carry_inc@10
   INC   __local_f2__7
.carry_inc@10:
   LDA   g0
   AND   #$03
   TAY
   LDA   (__local_f2__a0),Y
   EOR   z0
   STA   (__local_f2__a0),Y
   LDX   __zpabi_f2__a2_1
   LDA   __zpabi_f2__a2_0
   RTS
.case@11:
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f2__q24
   LDA   gp+1
   ADC   #$00
   STA   __local_f2__q20
   LDA   z0
   LSR
   AND   #$01
   ASL
   CLC
   ADC   __local_f2__q24
   STA   __local_f2__compound_literal_1
   BCC   .carry_inc@4
   INC   __local_f2__q20
.carry_inc@4:
   LDY   #$00
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__local_f2__compound_literal_1),Y
   LSR
   ROR   __local_f2__compound_literal_3
   LSR
   ROR   __local_f2__compound_literal_3
   LSR
   ROR   __local_f2__compound_literal_3
   STA   (__local_f2__compound_literal_1),Y
   LDA   __local_f2__compound_literal_3
   DEY
   STA   (__local_f2__compound_literal_1),Y
   JMP   .switch@7_break
.case@12:
   JSR   f2@run4
   AND   #$03
   ASL
   ASL
   STA   __local_f2__q24
   LDA   #>(tt+2)
   STA   __local_f2__q20
   LDA   #<(tt+2)
   CLC
   ADC   __local_f2__q24
   STA   __local_f2__compound_literal_1
   BCC   .carry_inc@5
   INC   __local_f2__q20
.carry_inc@5:
   LDA   g0
   AND   #$01
   TAX
   TAY
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__q24
   LDY   __local_f2__0
   LDA   (__local_f2__3),Y
   EOR   #$03
   AND   __local_f2__q24
   STX   DPTR
   LDY   DPTR
   STA   (__local_f2__compound_literal_1),Y
   JMP   .switch@7_break
.default@13:
   LDY   #$0E
   LDA   (__local_f2__a0),Y
   STA   __local_f2__compound_literal_1
   INY
   LDA   (__local_f2__a0),Y
   STA   __local_f2__q20
   LDY   #$01
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__q24
   INY
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__compound_literal_3
   LDA   wt+4
   AND   __local_f2__q24
   STA   wt+4
   LDA   wt+5
   AND   __local_f2__compound_literal_3
   STA   wt+5
.switch@7_break:
   INC   __local_f2__i6
   LDA   __local_f2__i6
   CMP   #$05
   BNE   .loop@6_continue
   JSR   f2@run3
   TAY
   LDA   (__local_f2__1),Y
   ASL
   ASL
   AND   #$0E
   STA   tt+9
   DEC   __local_f2__i23
   LDA   __local_f2__p4_0
   CLC
   ADC   #$06
   STA   __local_f2__p4_0
   BCC   .loop@5_start
   INC   __local_f2__p14
   BCS   .loop@5_start
.case@4:
   LDA   __local_f2__a0
   CLC
   ADC   #$07
   STA   __local_f2__5
   TXA
   ADC   #$00
   STA   __local_f2__6
   LDA   __local_f2__a0
   CLC
   ADC   #$0A
   STA   __local_f2__3
   TXA
   ADC   #$00
   STA   __local_f2__4
   LDA   __zpabi_f2__a1_0
   CLC
   ADC   #$0A
   STA   __local_f2__1
   LDA   __zpabi_f2__a1_1
   ADC   #$00
   STA   __local_f2__2
   LDA   #<mm
   STA   __local_f2__p4_0
   LDA   #>mm
   STA   __local_f2__p14
   LDA   #$02
   STA   __local_f2__i23
.loop@5_start:
   LDA   __local_f2__i23
   BNE   .lb_skip@2
   JMP   .switch@3_break
.lb_skip@2:
   LDA   #$00
   STA   __local_f2__i6
.loop@6_continue:
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f2__q24
   LDA   gp+1
   ADC   #$00
   STA   __local_f2__q20
   JSR   f2@run4
   AND   #$01
   ASL
   CLC
   ADC   __local_f2__q24
   STA   __local_f2__compound_literal_1
   BCC   .carry_inc@1
   INC   __local_f2__q20
.carry_inc@1:
   LDY   #$00
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__local_f2__compound_literal_1),Y
   STA   __local_f2__q24
   LDA   __local_f2__compound_literal_3
   BNE   .carry_inc@2
   DEC   __local_f2__q24
.carry_inc@2:
   DEC   __local_f2__compound_literal_3
   LDA   __local_f2__compound_literal_3
   DEY
   STA   (__local_f2__compound_literal_1),Y
   LDA   __local_f2__q24
   INY
   STA   (__local_f2__compound_literal_1),Y
   LDA   (__local_f2__5),Y
   CLC
   ADC   #$FF
   TAY
   JSR   f2@run3
   STA   __local_f2__0
   ASL
   ASL
   TAX
   TYA
   CLC
   ADC   tt+1,X
   ASL
   ASL
   ASL
   ASL
   AND   #$07
   BEQ   .case@8
   CMP   #$01
   BEQ   .case@9
   CMP   #$02
   BEQ   .case@10
   CMP   #$03
   BNE   .lb_skip@1
   JMP   .case@11
.lb_skip@1:
   CMP   #$04
   BNE   .lb_skip@0
   JMP   .case@12
.lb_skip@0:
   JMP   .default@13
.case@8:
   LDY   #$05
   LDA   (__local_f2__a0),Y
   LDY   #$00
   STA   (__local_f2__5),Y
   JMP   .switch@7_break
.case@9:
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f2__0
   INY
   LDA   (gp),Y
   STA   __local_f2__p11
   LDY   #$08
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__q24
   INY
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__compound_literal_3
   LDY   #$01
   LDA   (__local_f2__0),Y
   EOR   __local_f2__q24
   TAX
   INY
   LDA   (__local_f2__0),Y
   EOR   __local_f2__compound_literal_3
   STA   (__local_f2__0),Y
   TXA
   DEY
   STA   (__local_f2__0),Y
   JMP   .switch@7_break
.case@10:
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f2__q24
   INY
   LDA   (gp),Y
   STA   __local_f2__compound_literal_1
   DEY
   LDA   (__local_f2__q24),Y
   TAX
   INY
   LDA   (__local_f2__q24),Y
   STA   __local_f2__compound_literal_1
   TXA
   CLC
   ADC   #$03
   STA   __local_f2__q24
   BCC   .carry_inc@3
   INC   __local_f2__compound_literal_1
.carry_inc@3:
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   (__local_f2__q24),Y
   TAX
   LDY   #$0E
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__compound_literal_3
   INY
   LDA   (__zpabi_f2__a1_0),Y
   STA   __local_f2__q24
   TXA
   LDY   #$00
   STA   (__local_f2__compound_literal_3),Y
   JMP   .switch@7_break

f2@run4:
   SUBROUTINE

   LDA   g0
   CLC
   ADC   #$01
   RTS

f2@run3:
   SUBROUTINE

   LDA   g0
   LSR
   AND   #$03
   RTS

f2@run2:
   SUBROUTINE

   STA   __zpabi_f0__a0_1
   STX   __zpabi_f0__a1_1
   STY   __zpabi_f0__a1_2
   RTS

f2@run0:
   SUBROUTINE

   LDA   #<gu
   STA   __zpabi_f1__a2_0
   STA   __zpabi_f1__a3_0
   LDA   #>gu
   STA   __zpabi_f1__a2_1
   STA   __zpabi_f1__a3_1
   RTS

f3:
   SUBROUTINE

   LDA   #$08
   STA   __local_f3__i27
.f3@rot@4:
   LDA   z0
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   BMI   .sx_neg@6
   LDA   #$00
   BEQ   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   HARGS+1
   LDA   tt+1,X
   STA   HARGS
   LDA   #$43
   STA   HARGS+2
   LDA   #$DA
   STA   HARGS+3
   JSR   mul16
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDA   HARGS+4
   LDY   #$0A
   STA   (gp),Y
   LDA   HARGS+5
   INY
   STA   (DPTR),Y
   DEC   __local_f3__i27
   BNE   .f3@rot@4
   LDA   #<ps
   STA   __local_f3__pp29
   LDA   #>ps
   STA   __local_f3__3
.loop@26_start:
   LDA   __local_f3__pp29
   CMP   #<(ps+6)
   LDA   __local_f3__3
   SBC   #>(ps+6)
   BCC   .lb_skip@9
   JMP   .loop@26_break
.lb_skip@9:
   LDA   #$99
   CMP   gl
   LDA   #$8D
   SBC   gl+1
   LDA   #$A6
   SBC   gl+2
   LDA   #$90
   SBC   gl+3
   BVC   .jcmp_novf@8
   EOR   #$80
.jcmp_novf@8:
   BPL   .lb_skip@8
   JMP   .if_else@18
.lb_skip@8:
   LDA   z0
   AND   #$01
   ASL
   STA   __local_f3__q30
   ASL
   CLC
   ADC   __local_f3__q30
   CLC
   ADC   #<mm
   STA   __local_f3__1
   LDA   #>mm
   ADC   #$00
   STA   __local_f3__2
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   TAX
   TAY
   LDA   (__local_f3__1),Y
   STA   __local_f3__i27
   LDY   #$00
   LDA   (__local_f3__pp29),Y
   STA   __local_f3__0
   INY
   LDA   (__local_f3__pp29),Y
   STA   __local_f3__q30
   DEY
   LDA   (__local_f3__0),Y
   ASL
   ASL
   ORA   __local_f3__i27
   STX   DPTR
   LDY   DPTR
   STA   (__local_f3__1),Y
   TXA
   ASL
   ASL
   STA   __local_f3__q30
   LDA   z0
   AND   #$03
   CLC
   ADC   __local_f3__q30
   TAX
   LDA   m2,X
   CLC
   ADC   mm+10
   STA   m2,X
   LDA   #<buf
   STA   __local_f3__q30
   LDA   #>buf
   STA   __local_f3__i27
   LDY   #$00
.loop@27_start:
   LDA   (__local_f3__q30),Y
   BEQ   .if_end@17
   CMP   #$61
   BCC   .if_end@21
   CMP   #$7B
   BCS   .if_end@21
   SEC
   SBC   #$20
   STA   (__local_f3__q30),Y
.if_end@21:
   INC   __local_f3__q30
   BNE   .loop@27_start
   INC   __local_f3__i27
   JMP   .loop@27_start
.if_else@18:
   LDY   #$00
   LDA   (__local_f3__pp29),Y
   STA   __local_f3__0
   INY
   LDA   (__local_f3__pp29),Y
   STA   __local_f3__q30
   DEY
   LDA   (__local_f3__0),Y
   TAY
   JSR   f3@run5
   CLC
   ADC   #<vb
   STA   __local_f3__0
   LDA   #>vb
   ADC   #$00
   STA   __local_f3__q30
   TYA
   LDY   #$00
   STA   (__local_f3__0),Y
   JSR   f3@run5
   CLC
   ADC   #<vb
   STA   __local_f3__0
   LDA   #>vb
   ADC   #$00
   STA   __local_f3__q30
   LDY   #$00
   LDA   (__local_f3__0),Y
   LSR
   BCC   .if_end@22
   INC   g1
   BNE   .inc_done@5
   INC   g1+1
.inc_done@5:
.if_end@22:
.if_end@17:
   LDA   __local_f3__pp29
   CLC
   ADC   #$02
   STA   __local_f3__pp29
   BCC   .lb_skip@6
   INC   __local_f3__3
.lb_skip@6:
   JMP   .loop@26_start
.loop@26_break:
   JSR   f2@run3
   ASL
   ASL
   TAX
   LDY   #$04
   LDA   tt+2,X
   SEC
   SBC   (gp),Y
   STA   __local_f3__0
   LDA   tt+1,X
   CMP   __local_f3__0
   BNE   .lb_skip@7
   JMP   .if_end@23
.lb_skip@7:
   LDA   g0
   AND   #$03
   ASL
   TAX
   LDA   __zpabi_f3__a1_0
   CLC
   ADC   wt,X
   PHA
   LDA   __zpabi_f3__a1_1
   ADC   wt+1,X
   STA   __local_f3__i27
   JSR   f2@run4
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAY
   LDA   nod+8,Y
   ORA   z1
   STA   __local_f3__q30
   LDA   nod+9,Y
   ORA   z1+1
   STA   __local_f3__0
   PLA
   SEC
   SBC   __local_f3__q30
   PHA
   LDA   __local_f3__i27
   SBC   __local_f3__0
   STA   __local_f3__2
   LDA   z0
   ORA   z0
   PHA
   LDX   nod+10,Y
   JSR   f2@run0
   PLA
   JSR   f1
   STA   __zpabi_f0__a1_0
   PLA
   STA   __zpabi_f0__a0_0
   LDA   __local_f3__2
   JSR   f2@run2
   LDX   #>__local_f3__addr_%695
   LDA   #<__local_f3__addr_%695
   JSR   f0
   LDA   g1
   CLC
   ADC   __local_f3__addr_%695
   STA   g1
   LDA   g1+1
   ADC   __local_f3__addr_%695+1
   STA   g1+1
.if_end@23:
   LDA   g0
   AND   #$01
   ASL
   STA   __local_f3__q30
   ASL
   CLC
   ADC   __local_f3__q30
   TAX
   LDA   mm+1,X
   RTS

f3@run5:
   SUBROUTINE

   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@28_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@10
   JMP   .loop@28_break
.lb_skip@10:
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
   BCC   .carry_inc@12
   INC   __local_sum_rest__t_2
.carry_inc@12:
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
   JSR   sum_rest@run1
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
   TAX
   LDA   wt,X
   PHA
   LDY   wt+1,X
   TYA
   TAX
   PLA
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
   JMP   .loop@28_start
.loop@28_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@6:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@6
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@7:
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
   BCC   .sum_rest@rot@7
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@11
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   LDX   #$00
   JSR   mix
   LDA   gp
   SEC
   SBC   #<nod
   STA   HARGS
   LDA   gp+1
   JSR   sum_rest@run1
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
.shift_loop@9:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@9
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

sum_rest@run1:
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
.loop@31_start:
   LDA   __local_main__i
   CMP   #$03
   BCC   .main@reach@0
.loop@31_break:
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
   LDY   #$0C
   LDA   (gp),Y
   STA   __local_main__5
   INY
   LDA   (gp),Y
   STA   __local_main__4
   LDA   g0
   AND   #$03
   ASL
   ASL
   STA   __local_main__3
   LDA   #>(tt+2)
   STA   __local_main__2
   LDA   #<(tt+2)
   CLC
   ADC   __local_main__3
   STA   __local_main__1
   BCC   .carry_inc@13
   INC   __local_main__2
.carry_inc@13:
   JSR   f2@run4
   AND   #$01
   TAY
   LDA   (__local_main__1),Y
   TAX
   JSR   f2@run0
   LDA   g0
   JSR   f1
   STA   __zpabi_f0__a1_0
   LDA   __local_main__5
   STA   __zpabi_f0__a0_0
   LDA   __local_main__4
   JSR   f2@run2
   LDX   #>__local_main__addr_%974
   LDA   #<__local_main__addr_%974
   JSR   f0
   LDA   g1
   CLC
   ADC   __local_main__addr_%974
   STA   g1
   LDA   g1+1
   ADC   __local_main__addr_%974+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   LSR
   AND   #$0F
   TAX
   LDA   by,X
   CLC
   ADC   g0
   TAY
   JSR   f2@run0
   LDX   #$0F
   TYA
   JSR   f1
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@14
   INC   g1+1
.carry_inc@14:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   JSR   f2@run3
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+12,X
   STA   __zpabi_f2__a2_0
   LDA   #$00
   AND   nod+13,X
   STA   __zpabi_f2__a2_1
   LDA   gp
   STA   __zpabi_f2__a1_0
   LDA   gp+1
   STA   __zpabi_f2__a1_1
   TAX
   LDA   gp
   JSR   f2
   CLC
   ADC   g0
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g1
   ORA   g1
   PHA
   LDA   g1+1
   ORA   g1+1
   TAY
   JSR   f3@run5
   ASL
   TAX
   LDA   z1
   STA   __zpabi_f3__a1_0
   LDA   z1+1
   STA   __zpabi_f3__a1_1
   LDA   gu,X
   STA   __zpabi_f3__a2_0
   LDA   gu+1,X
   STA   __zpabi_f3__a2_1
   TYA
   TAX
   PLA
   JSR   f3
   BEQ   .if_end@24
   INC   g0
.if_end@24:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   nod+14
   STA   __local_main__0
   LDA   nod+15
   STA   __local_main__1
   LDY   #$0E
   LDA   (__local_main__0),Y
   TAX
   INY
   LDA   (__local_main__0),Y
   STA   __local_main__1
   TXA
   CLC
   ADC   #$03
   STA   __local_main__0
   BCC   .carry_inc@15
   INC   __local_main__1
.carry_inc@15:
   LDA   z0
   AND   #$03
   TAY
   LDA   (__local_main__0),Y
   PHA
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_main__0
   LDA   gp+1
   ADC   #$00
   STA   __local_main__1
   LDA   (__local_main__0),Y
   TAX
   JSR   f2@run0
   PLA
   JSR   f1
   STA   __zpabi_f0__a1_0
   LDA   #$FF
   STA   __zpabi_f0__a0_0
   JSR   f2@run2
   LDX   #>__local_main__addr_%1062
   LDA   #<__local_main__addr_%1062
   JSR   f0
   LDA   g1
   CLC
   ADC   __local_main__addr_%1062
   STA   g1
   LDA   g1+1
   ADC   __local_main__addr_%1062+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__0
   INY
   LDA   (gp),Y
   STA   __local_main__1
   DEY
   LDA   (__local_main__0),Y
   TAX
   INY
   LDA   (__local_main__0),Y
   STA   __local_main__1
   TXA
   CLC
   ADC   #$03
   STA   __local_main__0
   BCC   .carry_inc@16
   INC   __local_main__1
.carry_inc@16:
   LDA   g0
   AND   #$03
   TAY
   LDA   #$FE
   SEC
   SBC   (__local_main__0),Y
   TAX
   JSR   f2@run0
   LDA   g0
   JSR   f1
   TXA
   CLC
   ADC   g1
   STA   g1
   TYA
   ADC   g1+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   __local_main__i
   LSR
   PHA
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
   LDA   gp
   STA   __zpabi_f2__a1_0
   LDA   gp+1
   STA   __zpabi_f2__a1_1
   LDA   #$FF
   STA   __zpabi_f2__a2_0
   LDA   #$7F
   STA   __zpabi_f2__a2_1
   TYA
   JSR   f2
   EOR   g1
   STA   g1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   PLA
   AND   #$01
   ASL
   STA   __local_main__1
   ASL
   CLC
   ADC   __local_main__1
   TAX
   LDY   #$01
   LDA   (gp),Y
   STA   __zpabi_f3__a2_0
   INY
   LDA   (gp),Y
   ORA   #$01
   STA   __zpabi_f3__a2_1
   LDA   mm+4,X
   STA   __zpabi_f3__a1_0
   LDA   mm+5,X
   STA   __zpabi_f3__a1_1
   LDX   z1+1
   LDA   z1
   JSR   f3
   CLC
   ADC   g0
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   INC   __local_main__i
   JMP   .loop@31_start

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

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   wt+1
   STA   wt+2
   STA   wt+7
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
   LDA   #$01
   STA   wt
   STA   wt+3
   LDA   #$FF
   STA   wt+4
   STA   wt+5
   LDA   #$80
   STA   wt+6
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
