SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
w0	EQU	$26
w1	EQU	$28
e0	EQU	$2A
e2	EQU	$33
q0	EQU	$35
s1	EQU	$3D
g0	EQU	$3F
g1	EQU	$40
g2	EQU	$41
__zpabi_f1__p1_0	EQU	$80
__zpabi_f2__p1_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f1__p1_1	EQU	$81
__zpabi_f2__p1_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f1__p2_0	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_f1__p2_1	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_main__r5_0	EQU	$84
__local_main__r5_1	EQU	$85
__local_main__r5_2	EQU	$86
__local_f1__compound_literal	EQU	$89
__local_f2__0	EQU	$89
__local_dumpg__i	EQU	$8A
__local_f0__compound_literal_1	EQU	$8A
__local_f1__0	EQU	$8A
__local_f2__1	EQU	$8A
__local_dumpg__1	EQU	$8B
__local_f1__1	EQU	$8B
__local_f1__2	EQU	$8C
__local_dumpg__3	EQU	$8D
__local_f0__i1	EQU	$8D
__local_f1__p0	EQU	$8D
__local_dumpg__4	EQU	$8E
__local_f1__3	EQU	$8E
__local_f1__4	EQU	$8F
__local_mixw__v_1	EQU	$8F
__local_f1__i2_1	EQU	$91
__local_f1__i2_0	EQU	$92
__local_mix__1	EQU	$92
__local_mix__2	EQU	$93
__local_mix__3	EQU	$94
__local_mix__v	EQU	$95

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__compound_literal_2,__local_f0__compound_literal_1,__local_f0__compound_literal_0,__local_f0__0,__local_f0__i1,__local_f0__1,__local_f0__2,__local_f0__addr_@1.v1,__local_f0__4 indirect=false in_cycle=false
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__compound_literal,__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__p0,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__i2_1,__local_f1__i2_0 indirect=false in_cycle=false param_regs=A,X,,,, changes=__zpabi_f1__p1_0,__zpabi_f1__p1_1
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1 locals=__local_f2__0,__local_f2__1,__local_f2__v0_1,__local_f2__v0_0 indirect=false in_cycle=false param_regs=A,X,,
; def main params= locals=__local_main__r5_0,__local_main__r5_1,__local_main__r5_2,__local_main__0,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f2@run1 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run0 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false
; item l0 section=.data local=false zero=false
; item b0 section=.data local=false zero=false
; item s0 section=.data local=false zero=false
; item e1 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=5 weights=1:1,2:8,3:2,4:16
; branches f1 count=4 weights=1:2,2:1,3:1
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp w0 size=2 at=auto def=true init=$6E,$00
; zp w1 size=2 at=auto def=true init=$00,$00
; zp e0 size=9 at=auto def=true init=$33,$0B,$00,$00,$00,$02,$07,$00,$54
; zp e2 size=2 at=auto def=true init=$36,$11 local=true
; zp q0 size=8 at=auto def=true init=$47,$00,$00,$00,$00,$00,$00,$00
; zp s1 size=2 at=auto def=true init=$41,$00 weight=13 local=true
; zp g0 size=1 at=auto def=true init=$12 weight=5 local=true
; zp g1 size=1 at=auto def=true init=$2F weight=5 local=true
; zp g2 size=1 at=auto def=true init=$52 weight=3 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   #$01
   AND   ae+15
   STA   __local_f0__compound_literal_1
   LDA   #$01
   AND   ae+16
   LDX   __local_f0__compound_literal_1
   STX   e1+1
   LDX   e0+1
   STX   e1
   STA   e1+2
   LDA   #$00
   STA   __local_f0__i1
   TAX
.f0@rot@0:
   LDA   __local_f0__i1
   CMP   #$07
   BEQ   .loop@0_break
   BNE   .jcmp_skip@0
.f0@rot@1:
   LDA   __local_f0__i1
   CLC
   ADC   #$01
   BCC   .carry_inc@0
   INX
.carry_inc@0:
   STA   __local_f0__i1
   TXA
   AND   #$0F
   TAX
   BEQ   .f0@rot@0
.jcmp_skip@0:
   LDA   #$01
   STA   s1
   STA   s1+1
   LDA   #$FF
   ORA   ae+15
   TAY
   LDA   #$FF
   ORA   ae+16
   PHA
   TYA
   SEC
   SBC   ae+15
   STA   __local_f0__compound_literal_1
   PLA
   SBC   ae+16
   TAY
   LDA   __local_f0__compound_literal_1
   CMP   #$01
   TYA
   SBC   #$01
   BCS   .f0@rot@1
.loop@0_break:
   INC   e0+8
   LDX   e2+1
   LDA   e2
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0
   STX   __local_f1__3
   LDA   __zpabi_f1__p1_0
   CMP   #$FF
   LDA   __zpabi_f1__p1_1
   SBC   #$7F
   BCS   .if_end@3
   LDA   g2
   AND   #$03
   STA   __local_f1__0
   ASL
   CLC
   ADC   __local_f1__0
   TAX
   LDA   g1
   CLC
   ADC   as,X
   CLC
   LDY   #$00
   ADC   (__local_f1__p0),Y
   STA   (__local_f1__p0),Y
.if_end@3:
   LDX   #$09
.copy@4:
   DEX
   BNE   .copy@4
   LDA   #$03
   STA   __local_f1__i2_0
   LDA   #$00
   STA   __local_f1__i2_1
.loop@1_start:
   LDA   __local_f1__i2_0
   ORA   __local_f1__i2_1
   BNE   .f1@reach@0
.loop@1_break:
   LDA   e2
   RTS
.f1@reach@0:
   LDA   e0+6
   STA   __local_f1__4
   LDA   e0+7
   LSR
   ROR   __local_f1__4
   LSR
   ROR   __local_f1__4
   LSR
   TAY
   ROR   __local_f1__4
   LDA   ae+15
   EOR   e1+1
   STA   __local_f1__0
   LDA   ae+16
   EOR   e1+2
   STA   __local_f1__compound_literal
   LDA   __local_f1__4
   CLC
   ADC   __local_f1__0
   TAX
   TYA
   ADC   __local_f1__compound_literal
   TAY
   LDA   __local_f1__i2_0
   LSR
   LDA   #$00
   ROR
   PHA
   LDA   #$00
   SEC
   SBC   __local_f1__i2_0
   STA   __local_f1__2
   PLA
   SBC   __local_f1__i2_1
   PHA
   LDA   __local_f1__i2_0
   EOR   #$FF
   STA   __local_f1__0
   LDA   __local_f1__i2_1
   EOR   #$FF
   STA   __local_f1__compound_literal
   LDA   __local_f1__2
   CLC
   ADC   __local_f1__0
   STA   __local_f1__0
   PLA
   ADC   __local_f1__compound_literal
   STA   __local_f1__compound_literal
   TXA
   SEC
   SBC   __local_f1__0
   PHA
   TYA
   SBC   __local_f1__compound_literal
   STA   __local_f1__1
   LDA   w1
   AND   #$03
   STA   __local_f1__0
   ASL
   CLC
   ADC   __local_f1__0
   TAX
   PLA
   STA   as+1,X
   LDA   __local_f1__1
   STA   as+2,X
   LDA   __local_f1__i2_0
   SEC
   SBC   #$01
   STA   __local_f1__i2_0
   BCS   .lb_skip@0
   DEC   __local_f1__i2_1
.lb_skip@0:
   JMP   .loop@1_start

f2:
   SUBROUTINE

   LDA   s1
   CMP   s1
   LDA   s1+1
   SBC   s1+1
   BVC   .jcmp_novf@1
   EOR   #$80
.jcmp_novf@1:
   BPL   .cond_else@5
   LDY   #$C0
   LDA   #$B8
   BNE   .cond_end@6
.cond_else@5:
   LDA   g0
   AND   #$01
   SEC
   JSR   f2@run1
   TAX
   LDY   ae+6,X
   LDA   ae+7,X
.cond_end@6:
   STA   __local_f2__0
   TYA
   ORA   w0
   STA   __local_f2__1
   LDA   __local_f2__0
   ORA   w0+1
   STA   __local_f2__0
   LDA   s0
   STA   e0+5
   LDA   w0
   BNE   .carry_inc@2
   DEC   w0+1
.carry_inc@2:
   DEC   w0
   LDA   __local_f2__1
   CMP   #$02
   LDA   __local_f2__0
   SBC   #$00
   BCS   .if_else@9
   LDA   g1
   AND   #$03
   STA   __local_f2__1
   ASL
   CLC
   ADC   __local_f2__1
   TAX
   LDA   s1
   STA   as+1,X
   LDA   s1+1
   STA   as+2,X
   JMP   .if_end@8
.if_else@9:
   LDA   b0
   EOR   e1+1
   STA   b0
   LDA   b0+1
   EOR   e1+2
   STA   b0+1
   LDA   g0
   AND   #$01
   JSR   f2@run1
   TAX
   LDA   ae+6,X
   STA   __local_f2__0
   LDA   ae+7,X
   STA   __local_f2__1
   INC   __local_f2__0
   BNE   .inc_done@0
   INC   __local_f2__1
.inc_done@0:
   LDA   __local_f2__0
   STA   ae+6,X
   LDA   __local_f2__1
   STA   ae+7,X
.if_end@8:
   LDA   e1+1
   TAY
   LDA   e1+2
   PHA
   LDA   g0
   AND   #$03
   STA   __local_f2__1
   ASL
   CLC
   ADC   __local_f2__1
   TAX
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
   TYA
   STA   as+1,X
   PLA
   STA   as+2,X
   LDA   e1
   LDX   e1+1
   LDY   e1+2
   RTS

f2@run1:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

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
   JSR   dumpg@run0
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
   JSR   dumpg@run0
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
   JSR   dumpg@run0
   LDA   q0+2
   STA   __zpabi_mixl__v_0
   LDA   q0+3
   STA   __zpabi_mixl__v_1
   LDA   q0+4
   STA   __zpabi_mixl__v_2
   LDA   q0+5
   JSR   dumpg@run0
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@2:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@2
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@3:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@3
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@4:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@4
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@5:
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
   BCC   .dumpg@rot@5
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@6:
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
   BCC   .dumpg@rot@6
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@7:
   SEC
   JSR   f2@run1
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
   JSR   dumpg@run0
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
   BCC   .dumpg@rot@7
   RTS

dumpg@run0:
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
   BCC   .carry_inc@3
   INC   __local_mix__3
.carry_inc@3:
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

   JSR   f0
   STX   __local_main__r5_0
   JSR   mix
   LDA   __local_main__r5_0
   JSR   mix
   JSR   dumpg
   LDX   #>(ae+9)
   LDA   g1
   STA   __zpabi_f1__p1_0
   LDA   #$00
   STA   __zpabi_f1__p1_1
   JSR   main@run2
   LDA   #<(ae+9)
   JSR   f1
   JSR   mix
   LDA   g1
   AND   #$03
   STA   __local_main__r5_1
   ASL
   CLC
   ADC   __local_main__r5_1
   TAX
   LDA   as,X
   TAY
   LDA   e1+1
   STA   __zpabi_f2__p1_0
   LDA   e1+2
   STA   __zpabi_f2__p1_1
   LDX   #$00
   TYA
   JSR   f2
   STY   __local_main__r5_2
   STX   __local_main__r5_1
   JSR   mix
   LDX   __local_main__r5_2
   LDA   __local_main__r5_1
   JSR   mixw
   JSR   f0
   STX   __local_main__r5_0
   JSR   mix
   LDA   __local_main__r5_0
   JSR   mix
   JSR   dumpg
   LDA   e0+6
   STA   __zpabi_f1__p1_0
   LDA   e0+7
   STA   __zpabi_f1__p1_1
   JSR   main@run2
   LDX   #>e0
   LDA   #<e0
   JSR   f1
   JSR   mix
   LDA   g2
   AND   #$03
   STA   __local_main__r5_1
   ASL
   CLC
   ADC   __local_main__r5_1
   TAY
   LDA   as+1,Y
   STA   __local_main__r5_0
   LDX   as+2,Y
   INC   __local_main__r5_0
   BNE   .inc_done@1
   INX
.inc_done@1:
   LDA   #$00
   STA   __zpabi_f2__p1_0
   STA   __zpabi_f2__p1_1
   LDA   __local_main__r5_0
   JSR   f2
   STY   __local_main__r5_2
   STX   __local_main__r5_1
   JSR   mix
   LDX   __local_main__r5_2
   LDA   __local_main__r5_1
   JSR   mixw
   JSR   dumpg
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run2:
   SUBROUTINE

   LDA   s1
   STA   __zpabi_f1__p2_0
   LDA   s1+1
   STA   __zpabi_f1__p2_1
   RTS

l0:
   DC.L  $0000002F

b0:
   DC.B  $73
   DS.B  2

s0:
   DC.B  $49

e1:
   DC.B  $36
   DC.W  $0038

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
   STA   w0+1
   STA   w1
   STA   w1+1
   STA   s1+1
   STA   e0+2
   STA   e0+3
   STA   e0+4
   STA   e0+7
   STA   q0+1
   STA   q0+2
   STA   q0+3
   STA   q0+4
   STA   q0+5
   STA   q0+6
   STA   q0+7
   LDA   #$12
   STA   g0
   LDA   #$2F
   STA   g1
   LDA   #$52
   STA   g2
   LDA   #$6E
   STA   w0
   LDA   #$41
   STA   s1
   LDA   #$33
   STA   e0
   LDA   #$0B
   STA   e0+1
   LDA   #$02
   STA   e0+5
   LDA   #$07
   STA   e0+6
   LDA   #$54
   STA   e0+8
   LDA   #$36
   STA   e2
   LDA   #$11
   STA   e2+1
   LDA   #$47
   STA   q0
   RTS
