SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
b0	EQU	$26
s0	EQU	$29
s1	EQU	$2A
e1	EQU	$2C
e2	EQU	$2F
g1	EQU	$31
g2	EQU	$32
__local_f1__i3	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f1__q_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_mixl__v_2	EQU	$82
__zpabi_mixl__v_3	EQU	$83
__local_main__r3_1	EQU	$85
__local_main__r3_2	EQU	$86
__local_f0__0	EQU	$87
__local_dumpg__i	EQU	$88
__local_f0__1	EQU	$88
__local_dumpg__1	EQU	$89
__local_f0__i1	EQU	$89
__local_f0__2	EQU	$8A
__local_dumpg__3	EQU	$8B
__local_dumpg__4	EQU	$8C
__local_f0__4	EQU	$8C
__local_f0__5	EQU	$8D
__local_mixw__v_1	EQU	$8D
__local_f0__6	EQU	$8E
__local_f0__7	EQU	$8F
__local_f0__p0	EQU	$90
__local_mix__1	EQU	$90
__local_f0__8	EQU	$91
__local_mix__2	EQU	$91
__local_mix__3	EQU	$92
__local_mix__v	EQU	$93

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1 locals=__local_f0__0,__local_f0__1,__local_f0__i1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__p0,__local_f0__8 indirect=false in_cycle=false param_regs=A,X,Y carry=true
; def f1 params=__zpabi_f1__p0 locals=__local_f1__i3,__local_f1__q_1,__local_f1__q_0 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__r3_0,__local_main__r3_1,__local_main__r3_2 indirect=false in_cycle=false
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
; item f0 section=.text local=false zero=false
; item f0@run1 section=.text local=true zero=false into=f0@run0
; item f0@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run2 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g0 section=.data local=false zero=false
; item w0 section=.data local=true zero=false
; item w1 section=.data local=true zero=false
; item l0 section=.data local=false zero=false
; item e0 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=10 weights=7:1,8:2
; branches f1 count=2 weights=0:1,1:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp b0 size=3 at=auto def=true init=$39,$00,$00 local=true
; zp s0 size=1 at=auto def=true init=$66
; zp s1 size=2 at=auto def=true init=$0D,$00 local=true
; zp e1 size=3 at=auto def=true init=$1B,$36,$00
; zp e2 size=2 at=auto def=true init=$1C,$61 local=true
; zp g1 size=1 at=auto def=true init=$61 weight=16 local=true
; zp g2 size=1 at=auto def=true init=$53 weight=6 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   STA   __local_f0__p0
   STX   __local_f0__8
   LDA   #$07
   SEC
   SBC   e1
   CMP   #$07
   BCC   .if_else@1
   LDA   g1
   AND   #$07
   ASL
   TAX
   LDA   aw+1,X
   STA   __local_f0__1
   LDA   aw,X
   BNE   .carry_inc@0
   DEC   __local_f0__1
.carry_inc@0:
   DEC   aw,X
   LDA   __local_f0__1
   STA   aw+1,X
   LDY   #$00
   BEQ   .if_end@0
.if_else@1:
   LDY   #$0F
.if_end@0:
   LDA   e0+7
   BNE   .cond_else@2
   LDA   e0+6
   CMP   #$02
   BNE   .cond_else@2
   LDA   e0+1
   EOR   e0+1
   STA   __local_f0__2
   LDA   e0+2
   EOR   e0+2
   STA   __local_f0__i1
   LDA   e0+3
   EOR   e0+3
   STA   __local_f0__1
   LDA   e0+4
   EOR   e0+4
   JMP   .cond_end@3
.cond_else@2:
   JSR   f0@run1
   LDA   ae+1,X
   STA   __local_f0__2
   LDA   ae+2,X
   STA   __local_f0__i1
   LDA   ae+3,X
   STA   __local_f0__1
   LDA   ae+4,X
.cond_end@3:
   STA   __local_f0__0
   LDA   a0,Y
   STA   __local_f0__4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_f0__5
   STA   __local_f0__6
   LSR
   ROR   __local_f0__6
   ROR   __local_f0__5
   ROR   __local_f0__4
   LSR
   STA   __local_f0__7
   ROR   __local_f0__6
   ROR   __local_f0__5
   ROR   __local_f0__4
   LDA   __local_f0__2
   ORA   __local_f0__4
   TAY
   LDA   __local_f0__i1
   ORA   __local_f0__5
   PHA
   LDA   __local_f0__1
   ORA   __local_f0__6
   STA   __local_f0__i1
   LDA   __local_f0__0
   ORA   __local_f0__7
   STA   __local_f0__1
   LDA   g2
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   STA   al,X
   PLA
   STA   al+1,X
   LDA   __local_f0__i1
   STA   al+2,X
   LDA   __local_f0__1
   STA   al+3,X
   LDA   #$FC
   STA   __local_f0__i1
   LDX   #$00
   LDY   #$00
.f0@rot@0:
   LDA   (__local_f0__p0),Y
   PHA
   LDA   ae+8
   STA   (__local_f0__p0),Y
   PLA
   STA   ae+8
   LDA   l0
   STA   e0+1
   LDA   l0+1
   STA   e0+2
   LDA   l0+2
   STA   e0+3
   LDA   l0+3
   STA   e0+4
   INC   __local_f0__i1
   BNE   .loop@0_start
   INX
.loop@0_start:
   LDA   __local_f0__i1
   CMP   #$04
   TXA
   SBC   #$01
   BCC   .f0@rot@0
   LDA   e2
   AND   e2
   STA   e2
   CMP   g2
   BEQ   .cmp_true@2
   CLC
   RTS
.cmp_true@2:
   SEC
   RTS

f0@run1:
   SUBROUTINE

   LDA   g1

f0@run0:
   SUBROUTINE

   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   RTS

f1:
   SUBROUTINE

   LDA   g2
   JSR   f0@run0
   LDA   ae,X
   TAY
   JSR   f0@run1
   TYA
   CLC
   ADC   ae,X
   STA   g1
   LDA   #$01
   STA   __local_f1__i3
   LDY   #$00
.f1@rot@1:
   LDA   __local_f1__i3
   SEC
   SBC   #$01
   STA   __local_f1__i3
   BCS   .carry_inc@1
   DEY
.carry_inc@1:
   LDA   g1
   AND   #$0F
   TAX
   LDA   #$90
   STA   a0,X
   TYA
   BPL   .f1@rot@1
   LDA   g2
   JSR   f0@run0
   LDA   ae+5,X
   TAY
   LDA   s0
   STA   ae+5,X
   TYA
   STA   s0
   LDA   g1
   AND   #$03
   STA   __local_f1__q_1
   ASL
   CLC
   ADC   __local_f1__q_1
   TAY
   LDA   as,Y
   PHA
   LDX   as+1,Y
   LDA   as+2,Y
   TAY
   PLA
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

   LDY   e0+5
   LDA   #<g1
   LDX   #>g1
   JSR   f0
   LDA   #$00
   ROL
   JSR   mix
   LDA   ae+5
   JSR   f1
   STY   __local_main__r3_2
   STX   __local_main__r3_1
   JSR   mix
   LDX   __local_main__r3_2
   LDA   __local_main__r3_1
   JSR   mixw
   JSR   dumpg
   JSR   f0@run1
   LDY   ae,X
   LDA   #<g0
   LDX   #>g0
   JSR   f0
   LDA   #$00
   ROL
   JSR   mix
   JSR   dumpg
   JSR   f0@run1
   LDA   ae+5,X
   JSR   f1
   STY   __local_main__r3_2
   STX   __local_main__r3_1
   JSR   mix
   LDX   __local_main__r3_2
   LDA   __local_main__r3_1
   JSR   mixw
   JSR   dumpg
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

g0:
   DC.B  $20

w0:
   DC.W  $000C

w1:
   DC.W  $0072

l0:
   DC.L  $0000004D

e0:
   DC.B  $02
   DC.L  $00000003
   DC.B  $53
   DC.W  $0045
   DC.B  $01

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
   STA   b0+1
   STA   b0+2
   STA   s1+1
   STA   e1+2
   LDA   #$61
   STA   g1
   STA   e2+1
   LDA   #$53
   STA   g2
   LDA   #$39
   STA   b0
   LDA   #$66
   STA   s0
   LDA   #$0D
   STA   s1
   LDA   #$1B
   STA   e1
   LDA   #$36
   STA   e1+1
   LDA   #$1C
   STA   e2
   RTS
