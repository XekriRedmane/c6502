SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
l0	EQU	$27
e2	EQU	$2B
vg	EQU	$2D
g0	EQU	$2E
__zpabi_mixl__v_0	EQU	$80
__zpabi_mixl__v_1	EQU	$81
__zpabi_mixl__v_2	EQU	$82
__zpabi_mixl__v_3	EQU	$83
__local_f0__0	EQU	$85
__local_dumpg__i	EQU	$86
__local_f0__1	EQU	$86
__local_dumpg__1	EQU	$87
__local_f0__2	EQU	$87
__local_f0__v1_0	EQU	$88
__local_dumpg__3	EQU	$89
__local_f0__v1_3	EQU	$89
__local_dumpg__4	EQU	$8A
__local_f0__v1_2	EQU	$8A
__local_f0__v1_1	EQU	$8B
__local_mixw__v_1	EQU	$8B
__local_mix__1	EQU	$8E
__local_mix__2	EQU	$8F
__local_mix__3	EQU	$90
__local_mix__v	EQU	$91

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__v1_0,__local_f0__v1_3,__local_f0__v1_2,__local_f0__v1_1,__local_f0__3 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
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
; item f0 section=.text local=true zero=false
; item f0@run2 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run1 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item g2 section=.data local=false zero=false
; item w0 section=.data local=true zero=false
; item w1 section=.data local=true zero=false
; item b0 section=.data local=false zero=false
; item s0 section=.data local=false zero=false
; item s1 section=.data local=false zero=false
; item e0 section=.data local=true zero=false
; item e1 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=4 weights=0:1,1:2,2:1,3:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g1 size=1 at=auto def=true init=$5A local=true
; zp l0 size=4 at=auto def=true init=$6C,$00,$00,$00 local=true
; zp e2 size=2 at=auto def=true init=$4C,$12 local=true
; zp vg size=1 at=auto def=true init=$75 local=true
; zp g0 size=1 at=auto def=true init=$25 weight=3
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   g1
   JSR   f0@run2
   TAY
   LDA   al+1,X
   PHA
   LDA   al+2,X
   STA   __local_f0__v1_2
   LDA   al+3,X
   STA   __local_f0__v1_3
   LDA   vg
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   ORA   al,X
   STA   __local_f0__v1_0
   PLA
   ORA   al+1,X
   STA   __local_f0__v1_1
   LDA   __local_f0__v1_2
   ORA   al+2,X
   STA   __local_f0__v1_2
   LDA   __local_f0__v1_3
   ORA   al+3,X
   STA   __local_f0__v1_3
   LDY   #$05
.loop@0_start:
   LDA   l0
   SEC
   SBC   #$01
   STA   l0
   LDA   l0+1
   SBC   #$00
   STA   l0+1
   LDA   l0+2
   SBC   #$00
   STA   l0+2
   BCS   .carry_inc@0
   DEC   l0+3
.carry_inc@0:
   DEY
   BNE   .loop@0_start
   LDA   g0
   JSR   f0@run2
   PHA
   LDA   al+1,X
   STA   __local_f0__2
   LDA   al+2,X
   STA   __local_f0__1
   LDA   al+3,X
   STA   __local_f0__0
   LDA   l0
   STA   al,X
   LDA   l0+1
   STA   al+1,X
   LDA   l0+2
   STA   al+2,X
   LDA   l0+3
   STA   al+3,X
   PLA
   STA   l0
   LDA   __local_f0__2
   STA   l0+1
   LDA   __local_f0__1
   STA   l0+2
   LDA   __local_f0__0
   STA   l0+3
   LDX   #$07
.f0@rot@0:
   LDA   __local_f0__v1_0
   SEC
   SBC   #$01
   STA   __local_f0__v1_0
   LDA   __local_f0__v1_1
   SBC   #$00
   STA   __local_f0__v1_1
   LDA   __local_f0__v1_2
   SBC   #$00
   STA   __local_f0__v1_2
   BCS   .carry_inc@1
   DEC   __local_f0__v1_3
.carry_inc@1:
   DEX
   BNE   .f0@rot@0
   LDA   vg
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   LDA   as+1,X
   EOR   #$FF
   PHA
   LDA   as+2,X
   EOR   #$FF
   STA   __local_f0__2
   TYA
   AND   #$0F
   TAX
   PLA
   ORA   a0,X
   EOR   #$61
   STA   e1+1
   LDA   #$55
   EOR   __local_f0__2
   STA   e1+2
   TXA
   SEC
   SBC   __local_f0__v1_0
   STA   __local_f0__v1_0
   LDA   #$01
   SBC   __local_f0__v1_1
   STA   __local_f0__2
   TXA
   SBC   __local_f0__v1_2
   STA   __local_f0__1
   TXA
   SBC   __local_f0__v1_3
   STA   __local_f0__0
   LDA   #$67
   CLC
   ADC   __local_f0__v1_0
   STA   HARGS+8
   LDA   #$45
   ADC   __local_f0__2
   STA   HARGS+9
   LDA   #$23
   ADC   __local_f0__1
   STA   HARGS+10
   LDA   #$01
   ADC   __local_f0__0
   STA   HARGS+11
   RTS

f0@run2:
   SUBROUTINE

   AND   #$03
   ASL
   ASL
   TAX
   LDA   al,X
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
   JSR   dumpg@run1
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
   SBC   #$01
   AND   #$09
   EOR   #$09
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

dumpg@run1:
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
   BCC   .carry_inc@2
   INC   __local_mix__3
.carry_inc@2:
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

   JSR   main@run0
   JSR   main@run0
   JSR   dumpg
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
   STA   __zpabi_mixl__v_2
   LDA   HARGS+11
   STA   __zpabi_mixl__v_3
   JMP   mixl

g2:
   DC.B  $75

w0:
   DC.W  $0031

w1:
   DC.W  $006E

b0:
   DC.B  $46
   DS.B  2

s0:
   DC.B  $68

s1:
   DC.W  $0070

e0:
   DC.B  $45
   DC.L  $0000000F
   DC.B  $5B
   DC.W  $0051
   DC.B  $08

e1:
   DC.B  $0A
   DC.W  $0040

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
   LDA   #$25
   STA   g0
   LDA   #$5A
   STA   g1
   LDA   #$6C
   STA   l0
   LDA   #$4C
   STA   e2
   LDA   #$12
   STA   e2+1
   LDA   #$75
   STA   vg
   RTS
