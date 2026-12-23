SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g2	EQU	$27
l0	EQU	$28
b0	EQU	$2C
w1	EQU	$2F
vg	EQU	$31
s0	EQU	$32
__zpabi_f0__p0_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f0__p0_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f0__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_f0__p0_3	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f0__i3_3	EQU	$84
__local_dumpg__i	EQU	$85
__local_f0__i3_2	EQU	$85
__local_dumpg__1	EQU	$86
__local_f0__i3_0	EQU	$86
__local_dumpg__3	EQU	$88
__local_dumpg__4	EQU	$89
__local_f0__i2	EQU	$8A
__local_mixw__v_1	EQU	$8A
__local_mix__1	EQU	$8D
__local_mix__2	EQU	$8E
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p0_2,__zpabi_f0__p0_3 locals=__local_f0__i3_3,__local_f0__i3_2,__local_f0__i3_0,__local_f0__0,__local_f0__i4_1,__local_f0__i4_0,__local_f0__i2 indirect=false in_cycle=false
; def f1 params= locals= indirect=false in_cycle=true
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f1 -> f1
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> mix
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f0@run1 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run0 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item w0 section=.data local=true zero=false
; item s1 section=.data local=false zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=false zero=false
; item e2 section=.data local=true zero=false
; item q0 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=10 weights=1:1,2:2,3:8,4:8,5:8,6:8,7:8,8:16,9:1
; branches f1 count=3 weights=1:2,2:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g0 size=1 at=auto def=true init=$6B
; zp g2 size=1 at=auto def=true init=$06
; zp l0 size=4 at=auto def=true init=$1F,$00,$00,$00
; zp b0 size=3 at=auto def=true init=$1B,$00,$00 local=true
; zp w1 size=2 at=auto def=true init=$30,$00 weight=131
; zp vg size=1 at=auto def=true init=$58 weight=4
; zp s0 size=1 at=auto def=true init=$17 weight=3 local=true
; runtime hargs_size=32 hargs_need=0
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   e0+8
   STA   __local_f0__i3_3
   LDA   #$FE
   STA   __local_f0__i2
   LDY   #$00
.loop@6_start:
   LDA   __local_f0__i2
   CMP   #$04
   TYA
   SBC   #$01
   BCS   .loop@6_break
   LDA   #$FB
   STA   __local_f0__i3_0
   LDX   #$00
   LDA   #$00
   STA   __local_f0__i3_2
   STA   __local_f0__i3_3
   BEQ   .loop@7_continue
.loop@6_break:
   LDA   g1
   AND   #$01
   STA   __local_f0__i3_2
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f0__i3_2
   CLC
   ADC   #<ae
   STA   __local_f0__i3_2
   LDA   #>ae
   ADC   #$00
   STA   __local_f0__i3_0
   LDX   #$09
.copy@1:
   DEX
   TXA
   TAY
   LDA   (__local_f0__i3_2),Y
   STA   e0,X
   TXA
   BNE   .copy@1
   LDA   s1
   LDX   s1+1
   RTS
.f0@rot@0:
   INC   __local_f0__i3_0
   BNE   .inc_done@0
   INX
   BNE   .inc_done@0
   INC   __local_f0__i3_2
   BNE   .inc_done@0
   INC   __local_f0__i3_3
.inc_done@0:
   CMP   __zpabi_f0__p0_0
   SBC   __zpabi_f0__p0_1
   LDA   #$FF
   SBC   __zpabi_f0__p0_2
   LDA   #$00
   SBC   __zpabi_f0__p0_3
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BMI   .loop@7_continue
   LDA   b0+1
   ORA   #$01
   STA   b0+1
.loop@7_continue:
   LDA   __local_f0__i3_0
   CMP   #$04
   TXA
   SBC   #$01
   LDA   __local_f0__i3_2
   SBC   #$00
   LDA   __local_f0__i3_3
   SBC   #$00
   BCC   .f0@rot@0
   LDA   w1
   AND   #$01
   JSR   f0@run1
   PHA
   LDA   ae+2,X
   STA   __local_f0__i3_0
   LDA   ae+3,X
   STA   __local_f0__i3_2
   LDA   ae+4,X
   STA   __local_f0__i3_3
   LDA   l0
   STA   ae+1,X
   LDA   l0+1
   STA   ae+2,X
   LDA   l0+2
   STA   ae+3,X
   LDA   l0+3
   STA   ae+4,X
   PLA
   STA   l0
   LDA   __local_f0__i3_0
   STA   l0+1
   LDA   __local_f0__i3_2
   STA   l0+2
   LDA   __local_f0__i3_3
   STA   l0+3
   INC   __local_f0__i2
   BNE   .lb_skip@0
   INY
.lb_skip@0:
   JMP   .loop@6_start

f0@run1:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+1,X
   RTS

f1:
   SUBROUTINE

   ; prologue: 1 arg bytes, 0 local bytes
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

   LDA   w1
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   STA   $83
   LDA   aw+1,X
   STA   $82
   INY
   LDA   (FP),Y
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as+1,X
   STA   $81
   LDA   as+2,X
   STA   $80
   LDA   $83
   SEC
   SBC   $81
   STA   $81
   LDA   $82
   SBC   $80
   STA   $80
   LDA   w0
   EOR   $81
   STA   $84
   LDA   w0+1
   EOR   $80
   STA   $83
   LDA   (FP),Y
   BNE   .if_end@2
   LDA   g2

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$03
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
.if_end@2:
   LDA   e0+1
   CLC
   ADC   #$E3
   STA   e0+1
   LDA   e0+2
   ADC   #$AA
   STA   e0+2
   LDA   e0+3
   ADC   #$12
   STA   e0+3
   LDA   e0+4
   ADC   #$14
   STA   e0+4
   LDA   #$BF
   STA   $82
   LDA   e0+6
   STA   $81
   LDA   e0+7
   STA   $80
   LDA   #$BF
   STA   e1
   LDA   $81
   STA   e1+1
   LDA   $80
   STA   e1+2
   LDY   #$81
.f1@rot@1:
   INC   g0
   TYA
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   #$02
   STA   ae+5,X
   DEY
   BMI   .f1@rot@1
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   $84
   STA   ae+6,X
   LDA   $83
   STA   ae+7,X
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $80
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   STA   g2
   LDX   #$02
.f1@reroll@0:
   LDA   as+6,X
   STA   e1,X
   DEX
   BPL   .f1@reroll@0
   LDA   e0

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$03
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
   LDA   vg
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

   LDA   #$01
   STA   __zpabi_f0__p0_1
   LDA   #$00
   STA   __zpabi_f0__p0_0
   STA   __zpabi_f0__p0_2
   STA   __zpabi_f0__p0_3
   JSR   f0
   STA   $84
   JSR   mixw
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   STA   $84
   JSR   mix
   LDA   w0
   AND   #$01
   SEC
   JSR   f0@run1
   STA   $87
   LDA   ae+2,X
   STA   $86
   LDA   ae+3,X
   STA   $85
   LDA   ae+4,X
   STA   $84
   LDA   $87
   STA   __zpabi_f0__p0_0
   LDA   $86
   STA   __zpabi_f0__p0_1
   LDA   $85
   STA   __zpabi_f0__p0_2
   LDA   $84
   STA   __zpabi_f0__p0_3
   JSR   f0
   STA   $84
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$00
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   STA   $84
   JSR   mix
   JSR   dumpg
   LDA   acc
   STA   $84
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $84
   RTS

g1:
   DC.B  $63

w0:
   DC.W  $002F

s1:
   DC.W  $0061

e0:
   DC.B  $4F
   DC.L  $0000004F
   DC.B  $38
   DC.W  $0010
   DC.B  $10

e1:
   DC.B  $1A
   DC.W  $0063

e2:
   DC.B  $15
   DC.B  $25

q0:
   DC.L  $00000045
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
   STA   w1+1
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   LDA   #$6B
   STA   g0
   LDA   #$06
   STA   g2
   LDA   #$30
   STA   w1
   LDA   #$1F
   STA   l0
   LDA   #$1B
   STA   b0
   LDA   #$17
   STA   s0
   LDA   #$58
   STA   vg
   RTS
