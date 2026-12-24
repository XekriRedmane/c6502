SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
s0	EQU	$2B
e1	EQU	$2C
g0	EQU	$2F
w0	EQU	$30
g1	EQU	$32
__zpabi_f2__p0_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f2__p0_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f2__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_f2__p0_3	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_mixw__v_1	EQU	$84
__zpabi_f1__p1_0	EQU	$84
__zpabi_f1__p1_1	EQU	$85
__local_main__r5_1	EQU	$86
__local_main__r4_2	EQU	$88
__local_f0__0	EQU	$8C
__local_f2__0	EQU	$8C
__local_dumpg__i	EQU	$8D
__local_f0__1	EQU	$8D
__local_f2__1	EQU	$8D
__local_dumpg__1	EQU	$8E
__local_f2__2	EQU	$8E
__local_f2__3	EQU	$8F
__local_dumpg__3	EQU	$90
__local_f2__4	EQU	$90
__local_dumpg__4	EQU	$91
__local_f2__5	EQU	$91
__local_f2__6	EQU	$92
__local_f2__7	EQU	$93
__local_mix__1	EQU	$93
__local_f0__i1_2	EQU	$94
__local_f2__i4_1	EQU	$94
__local_mix__2	EQU	$94
__local_f0__i1_0	EQU	$95
__local_f2__i4_0	EQU	$95
__local_mix__3	EQU	$95
__local_f0__8	EQU	$96
__local_f2__i3_1	EQU	$96
__local_mix__v	EQU	$96
__local_f2__i3_0	EQU	$97
__local_f1__1	EQU	$9E
__local_f1__p0	EQU	$A1
__local_f1__4	EQU	$A2

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__6,__local_f0__7,__local_f0__i1_2,__local_f0__i1_0,__local_f0__8,__local_f0__9,__local_f0__10 indirect=false in_cycle=false
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__p0,__local_f1__4 indirect=false in_cycle=false param_regs=A,X,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4,__local_f2__5,__local_f2__6,__local_f2__7,__local_f2__i4_1,__local_f2__i4_0,__local_f2__i3_1,__local_f2__i3_0,__local_f2__q_0,__local_f2__q_1,__local_f2__addr_@10.v0,__local_f2__9,__local_f2__10 indirect=false in_cycle=false
; def main params= locals=__local_main__r5_1,__local_main__r5_0,__local_main__r4_2,__local_main__0,__local_main__1,__local_main__2 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f2 -> f1
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false into=f0@tail0
; item f0@tail0 section=.text local=true zero=false
; item f0@run4 section=.text local=true zero=false
; item f0@run3 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f1@run0 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f2@run2 section=.text local=true zero=false
; item f2@run1 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run5 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item w1 section=.data local=true zero=false
; item b0 section=.data local=true zero=false
; item s1 section=.data local=false zero=false
; item e0 section=.data local=false zero=false
; item e2 section=.data local=true zero=false
; item vg section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=3 weights=0:1,1:1,2:2
; branches f1 count=2 weights=0:2,1:2
; branches f2 count=15 weights=4:1,6:8,7:8,8:8,9:1,10:1,11:8,12:8,13:16,14:1
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$2F local=true
; zp l0 size=4 at=auto def=true init=$45,$00,$00,$00
; zp s0 size=1 at=auto def=true init=$66
; zp e1 size=3 at=auto def=true init=$51,$25,$00
; zp g0 size=1 at=auto def=true init=$04 weight=132
; zp w0 size=2 at=auto def=true init=$22,$00 weight=67 local=true
; zp g1 size=1 at=auto def=true init=$54 weight=4 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   g0
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   LDA   as+2,X
   STA   __local_f0__0
   LDA   aw
   ORA   as+1,X
   STA   aw
   LDA   aw+1
   ORA   __local_f0__0
   STA   aw+1
   LDA   #$03
   STA   __local_f0__i1_0
   LDY   #$01
   LDA   #$00
   STA   __local_f0__i1_2
   SEC
.f0@rot@0:
   LDA   g2
   AND   #$01
   JSR   f0@run3
   TAX
   LDA   ae+1,X
   SEC
   SBC   #$FF
   STA   l0
   LDA   ae+2,X
   SBC   l0+1
   STA   l0+1
   LDA   ae+3,X
   SBC   l0+2
   STA   l0+2
   LDA   ae+4,X
   SBC   l0+3
   STA   l0+3
   LDA   __local_f0__i1_0
   SEC
   SBC   #$01
   STA   __local_f0__i1_0
   BCS   .loop@0_start
   CPY   #$01
   DEY
   BCS   .loop@0_start
   DEC   __local_f0__i1_2
.loop@0_start:
   CMP   #$FF
   TYA
   SBC   #$00
   LDA   __local_f0__i1_2
   SBC   #$00
   BCS   .f0@rot@0
   LDA   b0
   SEC
   SBC   #$95
   TAY
   LDA   b0+1
   SBC   #$00
   PHA
   LDA   b0+2
   SBC   #$00
   STA   __local_f0__8
   LDA   #$00
   SBC   #$00
   STA   __local_f0__1
   LDA   g2
   JSR   f0@run4
   TYA
   STA   al,X
   PLA
   STA   al+1,X
   LDA   __local_f0__8
   STA   al+2,X
   LDA   __local_f0__1
   STA   al+3,X

f0@tail0:
   SUBROUTINE

   LDX   e2+1
   LDA   e2
   RTS

f0@run4:
   SUBROUTINE

   AND   #$03
   ASL
   ASL
   TAX
   RTS

f0@run3:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0
   STX   __local_f1__4
   LDA   g1
   JSR   f0@run4
   LDY   #$00
   LDA   (__local_f1__p0),Y
   CMP   #$FF
   LDA   e2
   SEC
   SBC   #$FE
   STA   e2
   LDX   #$08
.copy@2:
   DEX
   BPL   .copy@2
   LDY   #$86
.loop@1_start:
   LDA   g2
   AND   #$03
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   LDA   #$59
   STA   as+1,X
   LDA   #$14
   STA   as+2,X
   DEY
   BMI   .loop@1_start
   TYA
   JSR   f1@run0
   LDA   l0
   STA   ae+1,X
   LDA   l0+1
   STA   ae+2,X
   LDA   l0+2
   STA   ae+3,X
   LDA   l0+3
   STA   ae+4,X
   LDA   e1+1
   LDX   e1
   LDY   e1+2
   RTS

f1@run0:
   SUBROUTINE

   AND   #$01
   SEC
   JSR   f0@run3
   TAX
   RTS

f2:
   SUBROUTINE

   LDA   g0
   JSR   f2@run1
   LDA   #<g2
   STA   __zpabi_f1__p1_0
   LDA   #>g2
   STA   __zpabi_f1__p1_1
   TYA
   JSR   f1
   LDA   g1
   JSR   f1@run0
   LDA   ae+8,X
   TAY
   LDA   w0
   AND   #$0F
   TAX
   TYA
   STA   a0,X
   LDA   w0
   JSR   f2@run2
   CMP   l0
   LDA   ae+2,X
   SBC   l0+1
   LDA   ae+3,X
   SBC   l0+2
   LDA   ae+4,X
   SBC   l0+3
   BCS   .cond_else@5
   LDA   e0+1
   STA   __local_f2__3
   LDA   e0+2
   STA   __local_f2__2
   LDA   e0+3
   STA   __local_f2__1
   LDA   e0+4
   BCC   .cond_end@6
.loop@2_break:
   JMP   f0@tail0
.cond_else@5:
   LDA   g2
   JSR   f0@run4
   LDA   al,X
   STA   __local_f2__3
   LDA   al+1,X
   STA   __local_f2__2
   LDA   al+2,X
   STA   __local_f2__1
   LDA   al+3,X
.cond_end@6:
   STA   __local_f2__0
   LDA   __local_f2__3
   ORA   __local_f2__2
   ORA   __local_f2__1
   ORA   __local_f2__0
   BEQ   .if_end@7
   LDA   #$78
   STA   e0+1
   LDA   #$56
   STA   e0+2
   LDA   #$34
   STA   e0+3
   LDA   #$12
   STA   e0+4
.if_end@7:
   LDA   b0
   SEC
   SBC   #$01
   STA   b0
   LDA   b0+1
   SBC   #$00
   STA   b0+1
   BCS   .carry_inc@3
   DEC   b0+2
.carry_inc@3:
   LDA   #$00
   STA   __local_f2__i3_0
.loop@2_start:
   STA   __local_f2__i3_1
   BNE   .jcmp_skip@0
   LDA   __local_f2__i3_0
   CMP   #$04
   BEQ   .loop@2_break
.jcmp_skip@0:
   LDA   #$00
   STA   __local_f2__i4_0
   STA   __local_f2__i4_1
.loop@3_start:
   LDA   l0
   EOR   #$FF
   STA   __local_f2__7
   LDA   l0+1
   EOR   #$FF
   STA   __local_f2__6
   LDA   l0+2
   EOR   #$FF
   STA   __local_f2__5
   LDA   l0+3
   EOR   #$FF
   STA   __local_f2__4
   LDA   g2
   JSR   f2@run2
   CMP   __local_f2__7
   LDA   ae+2,X
   SBC   __local_f2__6
   LDA   ae+3,X
   SBC   __local_f2__5
   LDA   ae+4,X
   SBC   __local_f2__4
   BVC   .jcmp_novf@1
   EOR   #$80
.jcmp_novf@1:
   BMI   .if_else@9
   LDA   g0
   JSR   f2@run1
   LDA   #<g0
   STA   __zpabi_f1__p1_0
   LDA   #>g0
   STA   __zpabi_f1__p1_1
   TYA
   JSR   f1
   STY   e1+2
   STX   e1
   STA   e1+1
.if_else@9:
   LDA   e0+1
   CMP   #$FF
   LDA   e0+2
   SBC   #$00
   LDA   e0+3
   SBC   #$00
   LDA   e0+4
   SBC   #$00
   BCC   .lb_skip@1
   JMP   .if_end@10
.lb_skip@1:
   LDA   g0
   JSR   f1@run0
   LDA   e0+1
   CLC
   ADC   ae,X
   TAY
   LDA   e0+2
   ADC   #$00
   TAX
   LDA   e0+3
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_f2__5
   LDA   #$00
   SEC
   SBC   __zpabi_f2__p0_0
   STA   __local_f2__3
   LDA   #$00
   SBC   __zpabi_f2__p0_1
   STA   __local_f2__2
   LDA   #$00
   SBC   __zpabi_f2__p0_2
   STA   __local_f2__1
   LDA   __zpabi_f2__p0_0
   SBC   __zpabi_f2__p0_3
   STA   __local_f2__0
   LDA   l0
   ORA   __local_f2__3
   STA   __local_f2__3
   LDA   l0+1
   ORA   __local_f2__2
   STA   __local_f2__2
   LDA   l0+2
   ORA   __local_f2__1
   STA   __local_f2__1
   LDA   l0+3
   ORA   __local_f2__0
   STA   __local_f2__0
   TYA
   CLC
   ADC   __local_f2__3
   STA   l0
   TXA
   ADC   __local_f2__2
   STA   l0+1
   PLA
   ADC   __local_f2__1
   STA   l0+2
   LDA   __local_f2__5
   ADC   __local_f2__0
   STA   l0+3
   LDA   e1
   BMI   .loop@3_break
   LDA   w0
   JSR   f0@run4
   LDA   al,X
   CMP   #$01
   LDA   al+1,X
   SBC   #$01
   LDA   al+2,X
   SBC   #$00
   BCC   .loop@3_break
.if_end@10:
   LDA   __local_f2__i4_0
   CLC
   ADC   #$01
   BCC   .carry_inc@4
   INC   __local_f2__i4_1
.carry_inc@4:
   STA   __local_f2__i4_0
   LDA   __local_f2__i4_1
   AND   #$0F
   STA   __local_f2__i4_1
   BEQ   .lb_skip@0
.lb_skip@2:
   JMP   .loop@3_start
.lb_skip@0:
   LDA   __local_f2__i4_0
   CMP   #$04
   BNE   .lb_skip@2
.loop@3_break:
   LDA   __local_f2__i3_0
   CLC
   ADC   #$01
   BCC   .carry_inc@5
   INC   __local_f2__i3_1
.carry_inc@5:
   STA   __local_f2__i3_0
   LDA   __local_f2__i3_1
   AND   #$0F
   JMP   .loop@2_start

f2@run2:
   SUBROUTINE

   JSR   f1@run0
   LDA   ae+1,X
   RTS

f2@run1:
   SUBROUTINE

   AND   #$07
   ASL
   CLC
   ADC   #<aw
   TAY
   LDA   #>aw
   ADC   #$00
   TAX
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
   JSR   dumpg@run5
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
   JSR   dumpg@run5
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
   JSR   dumpg@run5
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

dumpg@run5:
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
   BCC   .carry_inc@6
   INC   __local_mix__3
.carry_inc@6:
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
   STX   __local_main__r5_1
   JSR   mix
   LDA   __local_main__r5_1
   JSR   mix
   JSR   dumpg
   LDA   #<g1
   STA   __zpabi_f1__p1_0
   LDA   #>g1
   STA   __zpabi_f1__p1_1
   LDX   #>w0
   LDA   #<w0
   JSR   f1
   STY   __local_main__r4_2
   PHA
   TXA
   JSR   mix
   LDX   __local_main__r4_2
   PLA
   JSR   mixw
   LDA   #$78
   STA   __zpabi_f2__p0_0
   LDA   #$56
   STA   __zpabi_f2__p0_1
   LDA   #$34
   STA   __zpabi_f2__p0_2
   LDA   #$12
   STA   __zpabi_f2__p0_3
   JSR   f2
   STX   __local_main__r5_1
   JSR   mix
   LDA   __local_main__r5_1
   JSR   mix
   JSR   f0
   STX   __local_main__r5_1
   JSR   mix
   LDA   __local_main__r5_1
   JSR   mix
   JSR   dumpg
   LDA   g1
   JSR   f2@run1
   LDA   vg
   AND   #$0F
   CLC
   ADC   #<a0
   STA   __zpabi_f1__p1_0
   LDA   #>a0
   ADC   #$00
   STA   __zpabi_f1__p1_1
   TYA
   JSR   f1
   STY   __local_main__r4_2
   PHA
   TXA
   JSR   mix
   LDX   __local_main__r4_2
   PLA
   JSR   mixw
   JSR   dumpg
   LDA   w1
   JSR   f2@run2
   STA   __zpabi_f2__p0_0
   LDA   ae+2,X
   STA   __zpabi_f2__p0_1
   LDA   ae+3,X
   STA   __zpabi_f2__p0_2
   LDA   ae+4,X
   STA   __zpabi_f2__p0_3
   JSR   f2
   STX   __local_main__r5_1
   JSR   mix
   LDA   __local_main__r5_1
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

w1:
   DC.W  $005D

b0:
   DC.B  $48
   DS.B  2

s1:
   DC.W  $002A

e0:
   DC.B  $34
   DC.L  $00000020
   DC.B  $38
   DC.W  $0059
   DC.B  $0C

e2:
   DC.B  $4B
   DC.B  $19

vg:
   DC.B  $77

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
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   e1+2
   LDA   #$04
   STA   g0
   LDA   #$54
   STA   g1
   LDA   #$2F
   STA   g2
   LDA   #$22
   STA   w0
   LDA   #$45
   STA   l0
   LDA   #$66
   STA   s0
   LDA   #$51
   STA   e1
   LDA   #$25
   STA   e1+1
   RTS
