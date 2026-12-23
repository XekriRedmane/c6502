SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
s0	EQU	$2B
e2	EQU	$2C
vg	EQU	$2E
b0	EQU	$2F
g0	EQU	$32
__zpabi_f0__p0_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_mixw__v_1	EQU	$84
__zpabi_f0__p1_0	EQU	$84
__zpabi_f0__p1_1	EQU	$85
__zpabi_f0__p1_2	EQU	$86
__local_f0__p1_2	EQU	$8B
__local_dumpg__i	EQU	$8C
__local_f0__p1_1	EQU	$8C
__local_dumpg__1	EQU	$8D
__local_f0__p1_0	EQU	$8D
__local_dumpg__3	EQU	$8F
__local_f0__i1_2	EQU	$8F
__local_dumpg__4	EQU	$90
__local_f0__i1_1	EQU	$90
__local_f0__i1_0	EQU	$91
__local_mix__1	EQU	$92
__local_mix__2	EQU	$93
__local_mix__3	EQU	$94
__local_mix__v	EQU	$95

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2 locals=__local_f0__p1_2,__local_f0__p1_1,__local_f0__p1_0,__local_f0__0,__local_f0__i1_2,__local_f0__i1_1,__local_f0__i1_0 indirect=false in_cycle=false changes=__zpabi_f0__p1_2
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call main -> dumpg
; call main -> f0
; call main -> mixl
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f0@run5 section=.text local=true zero=false
; item f0@run4 section=.text local=true zero=false into=f0@run2
; item f0@run2 section=.text local=true zero=false
; item dumpg@run3 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item dumpg@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false into=dumpg
; item dumpg section=.text local=false zero=false
; item g1 section=.data local=true zero=false
; item w0 section=.data local=true zero=false
; item w1 section=.data local=false zero=false
; item s1 section=.data local=true zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=true zero=false
; item q0 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=13 weights=6:1,7:2,12:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$67
; zp l0 size=4 at=auto def=true init=$2E,$00,$00,$00
; zp s0 size=1 at=auto def=true init=$2D local=true
; zp e2 size=2 at=auto def=true init=$30,$05
; zp vg size=1 at=auto def=true init=$44 weight=8 local=true
; zp b0 size=3 at=auto def=true init=$6E,$00,$00 weight=18
; zp g0 size=1 at=auto def=true init=$1A weight=3 local=true
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   vg
   JSR   f0@run4
   TAX
   LDA   ae+8,X
   STA   __local_f0__p1_0
   LDA   g0
   AND   #$0F
   TAX
   LDA   a0,X
   SEC
   SBC   vg
   ORA   __local_f0__p1_0
   BEQ   .case@1
   CMP   #$01
   BEQ   .case@2
   CMP   #$02
   BEQ   .case@3
   JMP   .switch@0_break
.case@1:
   LDA   g0
   AND   #$0F
   TAX
   LDA   #$03
   STA   a0,X
   BNE   .switch@0_break
.case@2:
   JSR   f0@run4
   TAY
   LDA   vg
   AND   #$0F
   TAX
   LDA   ae,Y
   CLC
   ADC   a0,X
   STA   ae,Y
   LDA   e1
   BPL   .switch@0_break
   LDA   #$02
   STA   g1
   BNE   .switch@0_break
.case@3:
   LDA   q0
   ORA   q0
   STA   q0
   LDA   q0+1
   ORA   q0+1
   STA   q0+1
   LDA   q0+2
   ORA   q0+2
   STA   q0+2
   LDA   q0+3
   ORA   q0+3
   STA   q0+3
   LDA   q0+4
   ORA   q0+4
   STA   q0+4
   LDA   q0+5
   ORA   q0+5
   STA   q0+5
   LDA   q0+6
   ORA   q0+6
   STA   q0+6
   LDA   q0+7
   ORA   q0+7
   STA   q0+7
.switch@0_break:
   LDA   #$03
   STA   __local_f0__i1_0
   LDA   #$00
   STA   __local_f0__i1_1
   STA   __local_f0__i1_2
   LDX   __zpabi_f0__p1_0
   LDY   __zpabi_f0__p1_1
.f0@rot@0:
   LDA   b0
   STA   __local_f0__p1_0
   LDA   b0+1
   STA   __local_f0__p1_1
   LDA   b0+2
   STA   __local_f0__p1_2
   STX   b0
   STY   b0+1
   LDA   __zpabi_f0__p1_2
   STA   b0+2
   LDA   __local_f0__i1_0
   SEC
   SBC   #$01
   STA   __local_f0__i1_0
   LDA   __local_f0__i1_1
   SBC   #$00
   STA   __local_f0__i1_1
   BCS   .carry_inc@0
   DEC   __local_f0__i1_2
.carry_inc@0:
   LDX   __local_f0__p1_0
   LDY   __local_f0__p1_1
   LDA   __local_f0__p1_2
   STA   __zpabi_f0__p1_2
   LDA   __local_f0__i1_0
   ORA   __local_f0__i1_1
   ORA   __local_f0__i1_2
   BNE   .f0@rot@0
   INC   ae+10
   BNE   .inc_done@0
   INC   ae+11
   BNE   .inc_done@0
   INC   ae+12
   BNE   .inc_done@0
   INC   ae+13
.inc_done@0:
   JSR   f0@run5
   ASL
   ROL
   ROL
   AND   #$03
   STA   __local_f0__p1_0
   JSR   f0@run5
   STA   __local_f0__p1_1
   LDA   e1
   AND   #$07
   AND   #$07
   ASL
   TAX
   BEQ   .shift_done@1
.shift_loop@0:
   LSR   __local_f0__p1_1
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   LDA   __local_f0__p1_1
   AND   #$F8
   EOR   __local_f0__p1_0
   STA   HARGS+8
   TXA
   STA   HARGS+9
   STA   HARGS+10
   RTS

f0@run5:
   SUBROUTINE

   LDA   vg
   AND   #$07
   TAX
   LDA   a1,X
   RTS

f0@run4:
   SUBROUTINE

   LDA   vg
   AND   #$01

f0@run2:
   SUBROUTINE

   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

dumpg@run3:
   SUBROUTINE

   STA   __zpabi_mixl__v_2
   LDA   #$00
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

dumpg@run1:
   SUBROUTINE

   STA   __zpabi_mixl__v_3
   JMP   mixl

main:
   SUBROUTINE

   LDA   b0
   SEC
   SBC   #$01
   STA   __zpabi_f0__p1_0
   LDA   b0+1
   SBC   #$00
   STA   __zpabi_f0__p1_1
   LDA   b0+2
   SBC   #$00
   STA   __zpabi_f0__p1_2
   LDA   l0
   STA   __zpabi_f0__p0_0
   LDA   l0+1
   STA   __zpabi_f0__p0_1
   LDA   l0+2
   STA   __zpabi_f0__p0_2
   LDA   l0+3
   STA   __zpabi_f0__p0_3
   JSR   main@run0
   LDA   g2
   AND   #$03
   ASL
   ASL
   TAX
   LDA   al,X
   STA   __zpabi_f0__p0_0
   LDA   al+1,X
   STA   __zpabi_f0__p0_1
   LDA   al+2,X
   STA   __zpabi_f0__p0_2
   LDA   al+3,X
   STA   __zpabi_f0__p0_3
   LDA   #$FF
   STA   __zpabi_f0__p1_0
   STA   __zpabi_f0__p1_1
   LDA   #$00
   STA   __zpabi_f0__p1_2
   JSR   main@run0
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run0:
   SUBROUTINE

   JSR   f0
   LDA   HARGS+8
   STA   __zpabi_mixl__v_0
   LDA   HARGS+9
   STA   __zpabi_mixl__v_1
   LDA   HARGS+10
   JSR   dumpg@run3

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
   JSR   dumpg@run1
   LDA   b0
   STA   __zpabi_mixl__v_0
   LDA   b0+1
   STA   __zpabi_mixl__v_1
   LDA   b0+2
   JSR   dumpg@run3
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
   JSR   dumpg@run1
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
   JSR   dumpg@run1
   LDA   q0+2
   STA   __zpabi_mixl__v_0
   LDA   q0+3
   STA   __zpabi_mixl__v_1
   LDA   q0+4
   STA   __zpabi_mixl__v_2
   LDA   q0+5
   JSR   dumpg@run1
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
   JSR   f0@run2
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
   JSR   dumpg@run1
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

g1:
   DC.B  $69

w0:
   DC.W  $0042

w1:
   DC.W  $0009

s1:
   DC.W  $0024

e0:
   DC.B  $16
   DC.L  $00000057
   DC.B  $26
   DC.W  $0054
   DC.B  $2E

e1:
   DC.B  $62
   DC.W  $001E

q0:
   DC.L  $00000011
   DC.L  $00000000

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
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   LDA   #$1A
   STA   g0
   LDA   #$67
   STA   g2
   LDA   #$2E
   STA   l0
   LDA   #$6E
   STA   b0
   LDA   #$2D
   STA   s0
   LDA   #$30
   STA   e2
   LDA   #$05
   STA   e2+1
   LDA   #$44
   STA   vg
   RTS
