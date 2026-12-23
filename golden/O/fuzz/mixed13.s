SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g2	EQU	$27
w1	EQU	$28
e1	EQU	$2A
e2	EQU	$2D
q0	EQU	$2F
g0	EQU	$37
w0	EQU	$38
l0	EQU	$3A
b0	EQU	$3E
s0	EQU	$41
__zpabi_f1__p2_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f1__p2_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_mixl__v_2	EQU	$82
__zpabi_mixl__v_3	EQU	$83
__local_main__1	EQU	$85
__local_f0__0	EQU	$86
__local_dumpg__i	EQU	$87
__local_f0__1	EQU	$87
__local_f1__1	EQU	$87
__local_dumpg__1	EQU	$88
__local_f0__i3	EQU	$88
__local_f0__v0	EQU	$89
__local_dumpg__3	EQU	$8A
__local_dumpg__4	EQU	$8B
__local_mixw__v_1	EQU	$8C
__local_f0__p0	EQU	$8E
__local_mix__1	EQU	$8F
__local_mix__2	EQU	$90
__local_mix__3	EQU	$91
__local_mix__v	EQU	$92

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0 locals=__local_f0__0,__local_f0__1,__local_f0__i3,__local_f0__v0,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__p0 indirect=false in_cycle=false param_regs=A
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__0,__local_f1__1,__local_f1__2 indirect=false in_cycle=false param_regs=A,X,, changes=__zpabi_f1__p1
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> mix
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f0@run3 section=.text local=true zero=false
; item f0@run0 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run2 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run1 section=.text local=true zero=false
; item s1 section=.data local=true zero=false
; item e0 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=5 weights=4:2
; branches f1 count=2 weights=0:1
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g1 size=1 at=auto def=true init=$12
; zp g2 size=1 at=auto def=true init=$5D
; zp w1 size=2 at=auto def=true init=$25,$00
; zp e1 size=3 at=auto def=true init=$2E,$37,$00 local=true
; zp e2 size=2 at=auto def=true init=$0F,$2C local=true
; zp q0 size=8 at=auto def=true init=$39,$00,$00,$00,$00,$00,$00,$00
; zp g0 size=1 at=auto def=true init=$53 weight=5
; zp w0 size=2 at=auto def=true init=$09,$00 weight=9
; zp l0 size=4 at=auto def=true init=$10,$00,$00,$00 weight=17
; zp b0 size=3 at=auto def=true init=$6A,$00,$00 weight=9
; zp s0 size=1 at=auto def=true init=$6F weight=3 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   STA   __local_f0__p0
   LDA   g0
   AND   #$07
   TAX
   LDY   a1,X
   LDA   g1
   JSR   f0@run0
   TAX
   LDA   ae+8,X
   CMP   e0
   BCS   .lb_skip@0
   JMP   .if_else@1
.lb_skip@0:
   LDA   __local_f0__p0
   AND   #$03
   ASL
   ASL
   TAX
   LDA   g0
   CMP   #$4E
   BCC   .cond_else@2
   LDA   #$FF
   STA   __local_f0__v0
   STA   __local_f0__i3
   STA   __local_f0__1
   BNE   .cond_end@3
.cond_else@2:
   LDA   #$78
   STA   __local_f0__v0
   LDA   #$56
   STA   __local_f0__i3
   LDA   #$34
   STA   __local_f0__1
   LDA   #$12
.cond_end@3:
   STA   __local_f0__0
   LDA   al,X
   SEC
   SBC   __local_f0__v0
   PHA
   LDA   al+1,X
   SBC   __local_f0__i3
   STA   __local_f0__i3
   LDA   al+2,X
   SBC   __local_f0__1
   STA   __local_f0__1
   LDA   al+3,X
   SBC   __local_f0__0
   STA   __local_f0__0
   PLA
   STA   al,X
   LDA   __local_f0__i3
   STA   al+1,X
   LDA   __local_f0__1
   STA   al+2,X
   LDA   __local_f0__0
   STA   al+3,X
   TYA
   JSR   f0@run0
   TAX
   INC   ae,X
.xjump@0:
   LDA   __local_f0__p0
   STA   __local_f0__v0
   JMP   .if_end@0
.if_else@1:
   LDA   g2
   CMP   #$03
   BCC   .xjump@0
   TYA
   AND   #$01
   JSR   f0@run3
   TAX
   LDA   ae+5,X
   STA   __local_f0__v0
   LDA   __local_f0__p0
   STA   ae+5,X
.if_end@0:
   AND   #$0F
   TAX
   LDA   #$83
   STA   __local_f0__i3
.f0@rot@0:
   LDA   __local_f0__i3
   AND   g1
   STA   __local_f0__0
   TYA
   CLC
   ADC   __local_f0__0
   CLC
   ADC   a0,X
   STA   e0
   DEC   __local_f0__i3
   BMI   .f0@rot@0
   LDA   __local_f0__v0
   STA   e0+5
   LDX   #$BC
   LDA   #$FE
   RTS

f0@run3:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f0@run0:
   SUBROUTINE

   AND   #$01
   SEC
   JSR   f0@run3
   RTS

f1:
   SUBROUTINE

   LDA   g2
   AND   #$03
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   LDA   as,X
   STA   e1
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
   LDY   #$FE
.loop@12_start:
   TYA
   BMI   .jcmp_sign@0
   CMP   #$02
   BCS   .loop@12_break
.jcmp_sign@0:
   LDA   w0
   AND   #$03
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   INY
   JMP   .loop@12_start
.loop@12_break:
   LDA   #$B4
   STA   e2+1
   LDA   #$FF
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
   JSR   dumpg@run2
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
   JSR   dumpg@run2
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
   JSR   dumpg@run2
   LDA   q0+2
   STA   __zpabi_mixl__v_0
   LDA   q0+3
   STA   __zpabi_mixl__v_1
   LDA   q0+4
   STA   __zpabi_mixl__v_2
   LDA   q0+5
   JSR   dumpg@run2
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
   JSR   f0@run3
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
   JSR   dumpg@run2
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

dumpg@run2:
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
   BCC   .carry_inc@0
   INC   __local_mix__3
.carry_inc@0:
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

   LDA   g1
   AND   #$03
   STA   __local_main__1
   ASL
   CLC
   ADC   __local_main__1
   TAX
   LDA   as,X
   JSR   f0
   JSR   mixw
   JSR   dumpg
   LDA   g0
   JSR   f0@run0
   TAY
   LDX   ae+8,Y
   LDA   g2
   JSR   main@run1
   LDA   #$03
   JSR   f1
   JSR   mix
   LDA   e0
   CLC
   ADC   e1
   JSR   f0
   JSR   mixw
   JSR   dumpg
   LDA   #$80
   CLC
   ADC   e0+8
   TAY
   LDA   g1
   JSR   main@run1
   LDX   #$80
   TYA
   JSR   f1
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run1:
   SUBROUTINE

   JSR   f0@run0
   CLC
   ADC   #<ae
   STA   __zpabi_f1__p2_0
   LDA   #>ae
   ADC   #$00
   STA   __zpabi_f1__p2_1
   RTS

s1:
   DC.W  $005F

e0:
   DC.B  $20
   DC.L  $0000002D
   DC.B  $1D
   DC.W  $003E
   DC.B  $60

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
   STA   w1+1
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   STA   e1+2
   STA   q0+1
   STA   q0+2
   STA   q0+3
   STA   q0+4
   STA   q0+5
   STA   q0+6
   STA   q0+7
   LDA   #$53
   STA   g0
   LDA   #$12
   STA   g1
   LDA   #$5D
   STA   g2
   LDA   #$09
   STA   w0
   LDA   #$25
   STA   w1
   LDA   #$10
   STA   l0
   LDA   #$6A
   STA   b0
   LDA   #$6F
   STA   s0
   LDA   #$2E
   STA   e1
   LDA   #$37
   STA   e1+1
   LDA   #$0F
   STA   e2
   LDA   #$2C
   STA   e2+1
   LDA   #$39
   STA   q0
   RTS
