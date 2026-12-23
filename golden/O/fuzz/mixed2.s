SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
w1	EQU	$27
l0	EQU	$29
b0	EQU	$2D
q0	EQU	$30
g1	EQU	$38
g0	EQU	$39
s1	EQU	$3A
vg	EQU	$3C
s0	EQU	$3D
__zpabi_f2__p0_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f2__p0_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f2__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_f2__p0_3	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__zpabi_f2__p0_4	EQU	$84
__local_dumpg__i	EQU	$85
__zpabi_f1__p0	EQU	$85
__local_dumpg__1	EQU	$86
__zpabi_f0__p0_0	EQU	$86
__zpabi_f0__p0_1	EQU	$87
__local_dumpg__3	EQU	$88
__zpabi_f0__p0_2	EQU	$88
__local_dumpg__4	EQU	$89
__zpabi_f0__p0_3	EQU	$89
__local_mixw__v_1	EQU	$8A
__zpabi_f0__p1_0	EQU	$8A
__zpabi_f0__p1_1	EQU	$8B
__zpabi_f0__p1_2	EQU	$8C
__zpabi_f0__p1_3	EQU	$8D
__local_main__r4_1	EQU	$8F
__local_f2__0	EQU	$96
__local_f2__1	EQU	$97
__local_mix__1	EQU	$97
__local_mix__2	EQU	$98
__local_mix__3	EQU	$99
__local_f1__0	EQU	$9A
__local_mix__v	EQU	$9A
__local_f1__1	EQU	$9B
__local_f1__v1_1	EQU	$9E
__local_f1__v1_0	EQU	$9F
__local_f1__i7_1	EQU	$A2
__local_f1__i7_0	EQU	$A3
__local_f1__i6	EQU	$A4
__local_f1__vv	EQU	$A5
__local_f0__t2	EQU	$A6
__local_f0__p1_2	EQU	$A7
__local_f0__p1_1	EQU	$A8
__local_f0__0	EQU	$A9
__local_f0__5	EQU	$AE
__local_f0__6	EQU	$AF
__local_f0__7	EQU	$B0

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3 locals=__local_f0__t2,__local_f0__p1_2,__local_f0__p1_1,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__8 indirect=false in_cycle=false
; def f1 params=__zpabi_f1__p0 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__v1_1,__local_f1__v1_0,__local_f1__4,__local_f1__5,__local_f1__i7_1,__local_f1__i7_0,__local_f1__i6,__local_f1__vv indirect=false in_cycle=false changes=__zpabi_f1__p0
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p0_4 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3 indirect=false in_cycle=false
; def main params= locals=__local_main__r4_0,__local_main__r4_1,__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f1 -> f0
; call f2 -> f1
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> mixl
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f0@run6 section=.text local=true zero=false
; item f0@run5 section=.text local=true zero=false
; item f0@run0 section=.text local=true zero=false
; item f1@run3 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item f2@run7 section=.text local=true zero=false into=f1
; item f1 section=.text local=true zero=false
; item dumpg@run4 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false into=dumpg
; item dumpg section=.text local=false zero=false
; item w0 section=.data local=true zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=false zero=false
; item e2 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=1 weights=0:2
; branches f2 count=7 weights=4:2,6:2
; branches f1 count=14 weights=7:2,8:2,10:8,11:1,12:8,13:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$04
; zp w1 size=2 at=auto def=true init=$6E,$00 local=true
; zp l0 size=4 at=auto def=true init=$77,$00,$00,$00 local=true
; zp b0 size=3 at=auto def=true init=$22,$00,$00
; zp q0 size=8 at=auto def=true init=$56,$00,$00,$00,$00,$00,$00,$00
; zp g1 size=1 at=auto def=true init=$4D weight=81
; zp g0 size=1 at=auto def=true init=$5E weight=26 local=true
; zp s1 size=2 at=auto def=true init=$74,$00 weight=16 local=true
; zp vg size=1 at=auto def=true init=$65 weight=6 local=true
; zp s0 size=1 at=auto def=true init=$2E weight=4 local=true
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   g0
   AND   #$07
   TAX
   LDA   a1,X
   STA   e2+1
   LDY   #$00
.loop@7_start:
   DEC   g0
   INY
   CPY   #$06
   BCC   .loop@7_start
   LDA   g1
   LDX   e2
   STX   g1
   STA   e2
   LDA   g0
   AND   #$01
   JSR   f0@run6
   TAX
   LDA   e0+1
   CLC
   ADC   ae+1,X
   PHA
   LDA   e0+2
   ADC   ae+2,X
   STA   __local_f0__7
   LDA   e0+3
   ADC   ae+3,X
   STA   __local_f0__6
   LDA   e0+4
   ADC   ae+4,X
   STA   __local_f0__5
   TYA
   JSR   f0@run5
   SEC
   SBC   ae+10
   STA   __local_f0__0
   LDA   ae+2,X
   SBC   ae+11
   STA   __local_f0__p1_1
   LDA   ae+3,X
   SBC   ae+12
   STA   __local_f0__p1_2
   LDA   ae+4,X
   SBC   ae+13
   STA   __local_f0__t2
   PLA
   ORA   __local_f0__0
   STA   HARGS+8
   LDA   __local_f0__7
   ORA   __local_f0__p1_1
   STA   HARGS+9
   LDA   __local_f0__6
   ORA   __local_f0__p1_2
   STA   HARGS+10
   LDA   __local_f0__5
   ORA   __local_f0__t2
   STA   HARGS+11
   RTS

f0@run6:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f0@run5:
   SUBROUTINE

   JSR   f0@run0
   LDA   ae+1,X
   RTS

f0@run0:
   SUBROUTINE

   AND   #$01
   SEC
   JSR   f0@run6
   TAX
   RTS

f1@run3:
   SUBROUTINE

   LDA   al,X
   STA   __zpabi_f0__p1_0
   LDA   al+1,X
   STA   __zpabi_f0__p1_1
   LDA   al+2,X
   STA   __zpabi_f0__p1_2
   LDA   al+3,X
   RTS

f2:
   SUBROUTINE

   LDA   g0
   ORA   #$10
   EOR   #$FF
   SEC
   ADC   e1+1
   TAY
   LDA   #$FF
   SEC
   SBC   aw+8
   STA   __local_f2__1
   LDA   #$00
   SBC   aw+9
   STA   __local_f2__0
   LDA   w1
   EOR   __local_f2__1
   STA   s1
   LDA   w1+1
   EOR   __local_f2__0
   STA   s1+1
   TYA
   JSR   f0@run5
   CMP   #$01
   LDA   ae+2,X
   SBC   #$00
   LDA   ae+3,X
   SBC   #$00
   LDA   ae+4,X
   SBC   #$00
   BCS   .vthread@0
   LDA   g0
   SEC
   SBC   e0+8
   BPL   .if_else@25
.vthread@0:
   LDA   e0+8
   SEC
   SBC   e1
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BPL   .if_end@24
   LDA   w1
   JSR   f0@run0
   LDA   ae,X
   STA   s0
   LDX   #$09
.copy@30:
   DEX
   BNE   .copy@30
   BEQ   .if_end@24
.if_else@25:
   LDA   vg
   CLC
   ADC   ae+10
   STA   ae+9
.if_end@24:
   LDX   #$03
   LDA   s1
.f2@rot@0:
   DEX
   STA   e2+1
   BNE   .f2@rot@0
   LDA   e1
   JSR   f2@run7
   LDA   #$FF
   STA   HARGS+16
   STA   HARGS+17
   STA   HARGS+18
   STA   HARGS+19
   LDA   #$00
   STA   HARGS+20
   STA   HARGS+21
   STA   HARGS+22
   STA   HARGS+23
   RTS

f2@run7:
   SUBROUTINE

   STA   __zpabi_f1__p0

f1:
   SUBROUTINE

   LDA   #$FF
   SEC
   SBC   as+10
   TAY
   LDA   #$FF
   SBC   as+11
   PHA
   LDA   g0
   AND   #$03
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   TYA
   SEC
   SBC   as+1,X
   STA   __local_f1__v1_0
   PLA
   SBC   as+2,X
   STA   __local_f1__v1_1
   LDA   g2
   JSR   f0@run0
   LDA   ae+7,X
   CMP   #$01
   BNE   .jcmp_skip@0
   LDA   ae+6,X
   BEQ   .cond_else@5
.jcmp_skip@0:
   LDA   s0
   JMP   .cond_end@6
.cond_else@5:
   LDA   a0+6
   ASL
   ROL
   ROL
   AND   #$03
.cond_end@6:
   EOR   e2+1
   STA   __local_f1__vv
   LDA   g2
   AND   #$04
   BEQ   .if_else@8
   LDA   __local_f1__vv
   STA   __local_f1__1
   LDA   __local_f1__v1_0
   JSR   f0@run0
   LDA   ae,X
   AND   g2
   CLC
   ADC   __local_f1__1
   AND   e2+1
   STA   e2+1
.if_else@8:
   LDA   __local_f1__vv
   STA   __local_f1__1
   LDA   vg
   CLC
   ADC   __local_f1__1
   TAY
   LDA   __local_f1__vv
   JSR   f0@run0
   TYA
   AND   ae+1,X
   TAY
   LDA   g1
   AND   #$07
   TAX
   LDA   __zpabi_f1__p0
   CLC
   ADC   a1,X
   ORA   e2
   STA   __local_f1__0
   TYA
   CMP   __local_f1__0
   BNE   .if_end@11
   LDA   #$00
   CMP   __local_f1__v1_1
   BNE   .jcmp_skip@1
   LDA   #$FF
   CMP   __local_f1__v1_0
   BEQ   .if_end@12
.jcmp_skip@1:
   LDA   g2
   BPL   .cond_else@13
   LDX   e0+8
   JMP   .cond_end@14
.cond_else@13:
   LDX   #$00
.cond_end@14:
   TXA
   AND   #$07
   STA   HARGS+4
   LDX   #$02
.f1@reroll@0:
   LDA   b0,X
   STA   HARGS,X
   DEX
   BPL   .f1@reroll@0
   LDA   #$00
   STA   HARGS+3
   JSR   lsr32
   LDX   #$02
.f1@reroll@1:
   LDA   HARGS+5,X
   STA   b0,X
   DEX
   BPL   .f1@reroll@1
   LDA   __local_f1__v1_0
   STA   w1
   LDA   __local_f1__v1_1
   STA   w1+1
.if_end@12:
.if_end@11:
   LDA   #$07
   STA   __local_f1__i6
.loop@20_start:
   BEQ   .loop@20_break
.f1@test@0:
   LDA   #$00
   STA   __local_f1__i7_0
   STA   __local_f1__i7_1
.loop@21_continue:
   LDA   __local_f1__i7_1
   BNE   .jcmp_skip@2
   LDA   __local_f1__i7_0
   CMP   #$04
   BEQ   .loop@21_break
.jcmp_skip@2:
   LDA   __local_f1__i7_0
   CLC
   ADC   #$01
   BCC   .carry_inc@0
   INC   __local_f1__i7_1
.carry_inc@0:
   STA   __local_f1__i7_0
   LDA   __local_f1__i7_1
   AND   #$0F
   STA   __local_f1__i7_1
   LDA   __local_f1__vv
   JSR   f0@run5
   STA   __zpabi_f0__p0_0
   LDA   ae+2,X
   STA   __zpabi_f0__p0_1
   LDA   ae+3,X
   TAY
   LDA   ae+4,X
   PHA
   LDA   g1
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   STA   __zpabi_f0__p0_2
   PLA
   STA   __zpabi_f0__p0_3
   JSR   f1@run3
   STA   __zpabi_f0__p1_3
   JSR   f0
   JMP   .loop@21_continue
.loop@21_break:
   DEC   __local_f1__i6
   BNE   .f1@test@0
.loop@20_break:
   LDA   e0
   LDX   g0
   STX   e0
   STA   g0
   LDX   e2
   LDA   e2+1
   RTS

dumpg@run4:
   SUBROUTINE

   STA   __zpabi_mixl__v_3

mixl:
   SUBROUTINE

   LDX   __zpabi_mixl__v_1
   LDA   __zpabi_mixl__v_0
   JSR   mixw
   LDX   __zpabi_mixl__v_3
   LDA   __zpabi_mixl__v_2

mixw:
   SUBROUTINE

   STX   __local_mixw__v_1
   JSR   mix
   LDA   __local_mixw__v_1

mix:
   SUBROUTINE

   STA   __local_mix__v
   LDA   acc
   ASL
   STA   __local_mix__1
   LDA   acc+1
   ROL
   ASL   __local_mix__1
   ROL
   TAY
   LDA   __local_mix__1
   CLC
   ADC   acc
   TAX
   TYA
   ADC   acc+1
   STA   __local_mix__3
   TXA
   CLC
   ADC   __local_mix__v
   STA   __local_mix__2
   BCC   .carry_inc@1
   INC   __local_mix__3
.carry_inc@1:
   LDA   acc+1
   LSR
   CLC
   ADC   __local_mix__2
   STA   acc
   LDA   __local_mix__3
   ADC   #$00
   STA   acc+1
   RTS

main:
   SUBROUTINE

   LDA   w1
   JSR   f0@run5
   STA   HARGS
   LDA   ae+2,X
   STA   HARGS+1
   LDA   ae+3,X
   STA   HARGS+2
   LDA   ae+4,X
   STA   HARGS+3
   LDA   #$06
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   STA   __zpabi_f0__p0_0
   LDA   HARGS+6
   STA   __zpabi_f0__p0_1
   LDA   HARGS+7
   STA   __zpabi_f0__p0_2
   LDA   HARGS+8
   STA   __zpabi_f0__p0_3
   LDA   e0+1
   STA   __zpabi_f0__p1_0
   LDA   e0+2
   STA   __zpabi_f0__p1_1
   LDA   e0+3
   STA   __zpabi_f0__p1_2
   LDA   e0+4
   JSR   main@run2
   JSR   dumpg
   LDA   #$02
   ORA   e0
   JSR   f2@run7
   PHA
   TXA
   JSR   mix
   PLA
   JSR   mix
   JSR   dumpg
   LDA   as+8
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   STA   __zpabi_f2__p0_4
   LDA   as+7
   STA   __zpabi_f2__p0_0
   LDA   as+8
   STA   __zpabi_f2__p0_1
   JSR   main@run1
   LDA   e0+1
   SEC
   SBC   e0+1
   STA   __zpabi_f0__p0_0
   LDA   e0+2
   SBC   e0+2
   STA   __zpabi_f0__p0_1
   LDA   e0+3
   SBC   e0+3
   STA   __zpabi_f0__p0_2
   LDA   e0+4
   SBC   e0+4
   STA   __zpabi_f0__p0_3
   LDA   g1
   AND   #$03
   ASL
   ASL
   TAX
   JSR   f1@run3
   JSR   main@run2
   LDA   e2+1
   LSR
   LDA   #$00
   ROR
   SEC
   SBC   e2+1
   JSR   f2@run7
   PHA
   TXA
   JSR   mix
   PLA
   JSR   mix
   JSR   dumpg
   LDA   g0
   AND   #$03
   STA   __local_main__r4_1
   ASL
   CLC
   ADC   __local_main__r4_1
   TAX
   LDA   as+1,X
   STA   __zpabi_f2__p0_0
   LDA   as+2,X
   STA   __zpabi_f2__p0_1
   LDA   #$00
   STA   __zpabi_f2__p0_2
   STA   __zpabi_f2__p0_3
   STA   __zpabi_f2__p0_4
   JSR   main@run1
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run2:
   SUBROUTINE

   STA   __zpabi_f0__p1_3
   JSR   f0
   LDA   HARGS+8
   STA   __zpabi_mixl__v_0
   LDA   HARGS+9
   STA   __zpabi_mixl__v_1
   LDA   HARGS+10
   STA   __zpabi_mixl__v_2
   LDA   HARGS+11
   STA   __zpabi_mixl__v_3
   JMP   mixl

main@run1:
   SUBROUTINE

   JSR   f2
   LDA   HARGS+16
   STA   __zpabi_mixl__v_0
   LDA   HARGS+17
   STA   __zpabi_mixl__v_1
   LDA   HARGS+18
   STA   __zpabi_mixl__v_2
   LDA   HARGS+19
   JSR   dumpg@run4
   LDA   HARGS+18
   STA   __zpabi_mixl__v_0
   LDA   HARGS+19
   STA   __zpabi_mixl__v_1
   LDA   HARGS+20
   STA   __zpabi_mixl__v_2
   LDA   HARGS+21
   JSR   dumpg@run4

dumpg:
   SUBROUTINE

   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mixw
   LDX   w1+1
   LDA   w1
   JSR   mixw
   LDA   l0
   STA   __zpabi_mixl__v_0
   LDA   l0+1
   STA   __zpabi_mixl__v_1
   LDA   l0+2
   STA   __zpabi_mixl__v_2
   LDA   l0+3
   JSR   dumpg@run4
   LDA   b0
   STA   __zpabi_mixl__v_0
   LDA   b0+1
   STA   __zpabi_mixl__v_1
   LDA   b0+2
   STA   __zpabi_mixl__v_2
   LDA   #$00
   STA   __zpabi_mixl__v_3
   JSR   mixl
   LDA   s0
   JSR   mix
   LDA   s1
   LDX   s1+1
   JSR   mixw
   LDA   e0
   JSR   mix
   LDA   e0+1
   STA   __zpabi_mixl__v_0
   LDA   e0+2
   STA   __zpabi_mixl__v_1
   LDA   e0+3
   STA   __zpabi_mixl__v_2
   LDA   e0+4
   JSR   dumpg@run4
   LDA   e0+5
   JSR   mix
   LDA   e0+6
   LDX   e0+7
   JSR   mixw
   LDA   e0+8
   JSR   mix
   LDA   e1
   JSR   mix
   LDA   e1+1
   LDX   e1+2
   JSR   mixw
   LDA   e2
   JSR   mix
   LDA   e2+1
   JSR   mix
   LDA   q0
   STA   __zpabi_mixl__v_0
   LDA   q0+1
   STA   __zpabi_mixl__v_1
   LDA   q0+2
   STA   __zpabi_mixl__v_2
   LDA   q0+3
   JSR   dumpg@run4
   LDA   q0+2
   STA   __zpabi_mixl__v_0
   LDA   q0+3
   STA   __zpabi_mixl__v_1
   LDA   q0+4
   STA   __zpabi_mixl__v_2
   LDA   q0+5
   JSR   dumpg@run4
   LDA   vg
   JSR   mix
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@1:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@1
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@2:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@2
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@3:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@3
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@4:
   ASL
   ASL
   TAX
   LDA   al,X
   STA   __zpabi_mixl__v_0
   LDA   al+1,X
   STA   __zpabi_mixl__v_1
   LDA   al+2,X
   STA   __zpabi_mixl__v_2
   LDA   al+3,X
   STA   __zpabi_mixl__v_3
   JSR   mixl
   INC   __local_dumpg__3
   LDA   __local_dumpg__3
   CMP   #$04
   BCC   .dumpg@rot@4
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@5:
   ASL
   CLC
   ADC   __local_dumpg__1
   STA   __local_dumpg__i
   TAX
   LDA   as,X
   JSR   mix
   LDY   __local_dumpg__i
   LDA   as+1,Y
   LDX   as+2,Y
   JSR   mixw
   INC   __local_dumpg__1
   LDA   __local_dumpg__1
   CMP   #$04
   BCC   .dumpg@rot@5
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@6:
   SEC
   JSR   f0@run6
   STA   __local_dumpg__3
   TAX
   LDA   ae,X
   JSR   mix
   LDX   __local_dumpg__3
   LDA   ae+1,X
   STA   __zpabi_mixl__v_0
   LDA   ae+2,X
   STA   __zpabi_mixl__v_1
   LDA   ae+3,X
   STA   __zpabi_mixl__v_2
   LDA   ae+4,X
   JSR   dumpg@run4
   LDX   __local_dumpg__3
   LDA   ae+5,X
   JSR   mix
   LDY   __local_dumpg__3
   LDA   ae+6,Y
   LDX   ae+7,Y
   JSR   mixw
   LDX   __local_dumpg__3
   LDA   ae+8,X
   JSR   mix
   INC   __local_dumpg__4
   LDA   __local_dumpg__4
   CMP   #$02
   BCC   .dumpg@rot@6
   RTS

w0:
   DC.W  $0051

e0:
   DC.B  $43
   DC.L  $00000015
   DC.B  $47
   DC.W  $0016
   DC.B  $1E

e1:
   DC.B  $16
   DC.W  $0029

e2:
   DC.B  $41
   DC.B  $41

a0:
   DS.B  16

a1:
   DS.B  8

aw:
   DS.B  16

al:
   DS.B  16

as:
   DS.B  12

ae:
   DS.B  18

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   w1+1
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   STA   s1+1
   STA   q0+1
   STA   q0+2
   STA   q0+3
   STA   q0+4
   STA   q0+5
   STA   q0+6
   STA   q0+7
   LDA   #$5E
   STA   g0
   LDA   #$4D
   STA   g1
   LDA   #$04
   STA   g2
   LDA   #$6E
   STA   w1
   LDA   #$77
   STA   l0
   LDA   #$22
   STA   b0
   LDA   #$2E
   STA   s0
   LDA   #$74
   STA   s1
   LDA   #$56
   STA   q0
   LDA   #$65
   STA   vg
   RTS
