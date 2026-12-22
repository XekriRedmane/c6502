SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
w0	EQU	$26
l0	EQU	$28
b0	EQU	$2C
s1	EQU	$2F
e0	EQU	$31
e1	EQU	$3A
vg	EQU	$3D
w1	EQU	$3E
g1	EQU	$40
g0	EQU	$41
g2	EQU	$42
__zpabi_f2__p1_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f2__p1_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f2__p1_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__zpabi_mixl__v_3	EQU	$83
__local_dumpg__i	EQU	$87
__local_dumpg__1	EQU	$88
__local_f1__2	EQU	$88
__local_f1__3	EQU	$89
__local_dumpg__3	EQU	$8A
__local_f1__i4	EQU	$8A
__local_f2__i6	EQU	$8A
__local_dumpg__4	EQU	$8B
__local_f0__0	EQU	$8B
__local_f2__i5_1	EQU	$8B
__local_f0__1	EQU	$8C
__local_f2__i5_0	EQU	$8C
__local_mixw__v_1	EQU	$8C
__local_f0__2	EQU	$8D
__local_f2__v0_0	EQU	$8D
__local_f0__3	EQU	$8E
__local_f2__v0_1	EQU	$8E
__local_f0__4	EQU	$8F
__local_mix__1	EQU	$8F
__local_mix__2	EQU	$90
__local_f0__p0_1	EQU	$91
__local_mix__3	EQU	$91
__local_f0__p0_0	EQU	$92
__local_mix__v	EQU	$92
__local_f0__i2	EQU	$93
__local_f0__i1_2	EQU	$94
__local_f0__i1_1	EQU	$95
__local_f0__i1_0	EQU	$96
__local_f0__v0_1	EQU	$97
__local_f0__v0_0	EQU	$98
__local_f0__p1	EQU	$99

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__4,__local_f0__5,__local_f0__p0_1,__local_f0__p0_0,__local_f0__i2,__local_f0__i1_2,__local_f0__i1_1,__local_f0__i1_0,__local_f0__v0_1,__local_f0__v0_0,__local_f0__p1 indirect=false in_cycle=false param_regs=A,X,Y
; def f1 params=__zpabi_f1__p0 locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__i4 indirect=false in_cycle=false param_regs=A
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2 locals=__local_f2__t7_0,__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__i6,__local_f2__i5_1,__local_f2__i5_0,__local_f2__v0_0,__local_f2__v0_1 indirect=false in_cycle=false param_regs=A,X,,, changes=__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p1_2
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f1 -> f0
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f0@run2 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f1@run0 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run3 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run1 section=.text local=true zero=false
; item s0 section=.data local=false zero=false
; item e2 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=15 weights=5:1,6:2,7:2,9:2,10:2,11:8,12:8,13:8,14:8
; branches f1 count=3 weights=0:2,2:2
; branches f2 count=20 weights=1:2,2:1,3:2,5:1,6:1,7:1,12:1,13:1,14:16,15:1,16:16,17:1,18:1,19:1
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp w0 size=2 at=auto def=true init=$11,$00 local=true
; zp l0 size=4 at=auto def=true init=$66,$00,$00,$00 local=true
; zp b0 size=3 at=auto def=true init=$5A,$00,$00
; zp s1 size=2 at=auto def=true init=$2A,$00 local=true
; zp e0 size=9 at=auto def=true init=$0C,$2D,$00,$00,$00,$37,$28,$00,$4E
; zp e1 size=3 at=auto def=true init=$3D,$38,$00 local=true
; zp vg size=1 at=auto def=true init=$6B local=true
; zp w1 size=2 at=auto def=true init=$60,$00 weight=77
; zp g1 size=1 at=auto def=true init=$75 weight=4 local=true
; zp g0 size=1 at=auto def=true init=$41 weight=3 local=true
; zp g2 size=1 at=auto def=true init=$2D weight=3
; runtime hargs_size=32 hargs_need=9
; @zp-link-meta-end

f0:
   SUBROUTINE

   STY   __local_f0__p1
   LDA   e2
   STA   __local_f0__v0_0
   LDA   e2+1
   STA   __local_f0__v0_1
   LDA   s1+1
   CMP   s1+1
   BNE   .if_else@1
   LDA   s1
   CMP   s1
   BNE   .if_else@1
   BIT   e0+5
   BVC   .if_end@0
   LDA   g1
   CLC
   ADC   g0
   STA   g1
   LDA   w1
   BNE   .carry_inc@0
   DEC   w1+1
.carry_inc@0:
   DEC   w1
   JMP   .if_end@0
.if_else@1:
   LDA   #$03
   STA   e2
   LDA   e0+6
   EOR   #$01
   STA   e0+6
.if_end@0:
   TYA
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAY
   LDA   #$05
   STA   __local_f0__i1_0
   LDA   #$00
   STA   __local_f0__i1_2
   STA   __local_f0__i2
   LDA   #$01
   STA   __local_f0__i1_1
   STA   __local_f0__p0_0
   STA   __local_f0__p0_1
.loop@0_start:
   LDA   __local_f0__i1_0
   CMP   #$FF
   LDA   __local_f0__i1_1
   SBC   #$00
   LDA   __local_f0__i1_2
   SBC   #$00
   BCC   .loop@0_break
   LDA   #$00
   SBC   e1
   TAX
   LDA   #$00
   SBC   #$00
   STA   __local_f0__3
   LDA   #$00
   SBC   #$00
   STA   __local_f0__2
   LDA   #$00
   SBC   #$00
   STA   __local_f0__1
   LDA   #$00
   SBC   #$00
   STA   __local_f0__0
   TXA
   ORA   __local_f0__3
   ORA   __local_f0__2
   ORA   __local_f0__1
   ORA   __local_f0__0
   BEQ   .f0@reach@0
.loop@1_break:
.loop@0_continue:
   LDA   __local_f0__i1_0
   SEC
   SBC   #$01
   STA   __local_f0__i1_0
   LDA   __local_f0__i1_1
   SBC   #$00
   STA   __local_f0__i1_1
   BCS   .loop@0_start
   DEC   __local_f0__i1_2
   BCC   .loop@0_start
.loop@0_break:
   LDA   vg
   JSR   f0@run2
   STA   __local_f0__1
   LDA   aw+1,X
   STA   __local_f0__2
   LDA   __local_f0__v0_1
   AND   #$07
   TAX
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_f0__1
   ROL   __local_f0__2
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   g2
   AND   #$0F
   TAX
   LDA   a0,X
   ORA   __local_f0__v0_0
   EOR   __local_f0__1
   TAY
   LDA   __local_f0__i2
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   TYA
   STA   as+1,X
   LDA   __local_f0__2
   STA   as+2,X
   LDA   #$00
   RTS
.f0@reach@0:
   STA   __local_f0__i2
.loop@1_start:
   LDA   __local_f0__i2
   CMP   #$03
   BCS   .loop@1_break
   LDA   s1
   ORA   s1+1
   BNE   .if_else@6
   LDA   __local_f0__i2
   AND   #$07
   ASL
   TAX
   LDA   #$F8
   STA   aw,X
   LDA   #$76
   STA   aw+1,X
   LDA   #$01
   STA   __local_f0__p0_0
   LDA   #$00
   JMP   .if_end@5
.if_else@6:
   LDA   __local_f0__i2
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   LDA   w0
   SEC
   SBC   as+1,X
   PHA
   LDA   w0+1
   SBC   as+2,X
   STA   __local_f0__4
   LDA   w0
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   LDA   as+1,Y
   SEC
   SBC   as+1,X
   STA   __local_f0__1
   LDA   as+2,Y
   SBC   as+2,X
   STA   __local_f0__0
   PLA
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   LDA   __local_f0__4
   ADC   __local_f0__0
   CMP   #$7F
   BNE   .jcmp_skip@0
   LDA   __local_f0__1
   CMP   #$FF
   BEQ   .if_end@7
.jcmp_skip@0:
   LDA   ae+6
   CLC
   ADC   e0+6
   TAX
   LDA   ae+7
   ADC   e0+7
   PHA
   LDA   w1
   ORA   w0
   STA   __local_f0__1
   LDA   w1+1
   ORA   w0+1
   STA   __local_f0__0
   TXA
   CLC
   ADC   __local_f0__1
   STA   __local_f0__1
   PLA
   ADC   __local_f0__0
   ORA   __local_f0__1
   BNE   .if_end@8
   LDA   #$01
   RTS
.if_end@8:
.if_end@7:
   LDA   __local_f0__p1
   JSR   f0@run2
   PHA
   LDA   aw+1,X
   STA   __local_f0__0
   LDA   __local_f0__p0_0
   STA   aw,X
   LDA   __local_f0__p0_1
   STA   aw+1,X
   PLA
   STA   __local_f0__p0_0
   LDA   __local_f0__0
.if_end@5:
   STA   __local_f0__p0_1
   INC   __local_f0__i2
   JMP   .loop@1_start

f0@run2:
   SUBROUTINE

   AND   #$07
   ASL
   TAX
   LDA   aw,X
   RTS

f1:
   SUBROUTINE

   LDA   g0
   JSR   f1@run0
   TAX
   LDA   #$FB
   STA   __local_f1__i4
.f1@rot@0:
   INC   __local_f1__i4
   BNE   .f1@rot@0
   LDA   w1
   JSR   f1@run0
   TAY
   LDA   w1
   EOR   #$FF
   STA   __local_f1__2
   LDA   w1+1
   EOR   #$FF
   STA   __local_f1__3
   LDA   g1
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   LSR   __local_f1__3
   ROR   __local_f1__2
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   ae+6,Y
   EOR   __local_f1__2
   PHA
   LDA   ae+7,Y
   EOR   __local_f1__3
   STA   ae+7,Y
   PLA
   STA   ae+6,Y
   LDA   ae+6,X
   PHA
   LDA   ae+7,X
   EOR   #$80
   TAX
   LDY   e0+6
   PLA
   JSR   f0
   LDX   #$00
   RTS

f1@run0:
   SUBROUTINE

   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f2:
   SUBROUTINE

   LDA   vg
   JSR   f1@run0
   TAX
   LDA   ae+6,X
   STA   __local_f2__v0_0
   LDA   ae+7,X
   STA   __local_f2__v0_1
   LDA   g2
   AND   #$07
   TAX
   BEQ   .shift_done@6
.shift_loop@5:
   ASL   __local_f2__v0_0
   ROL   __local_f2__v0_1
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   #$05
   STA   __local_f2__i5_0
   LDA   #$01
   STA   __local_f2__i5_1
   SEC
.f2@rot@1:
   LDA   __local_f2__i5_0
   SBC   #$01
   STA   __local_f2__i5_0
   LDA   __local_f2__i5_1
   SBC   #$00
   STA   __local_f2__i5_1
   BCS   .loop@3_start
   DEX
.loop@3_start:
   LDA   __local_f2__i5_0
   CMP   #$FF
   LDA   __local_f2__i5_1
   SBC   #$00
   TXA
   SBC   #$00
   BCS   .f2@rot@1
   LDA   #$06
   STA   __local_f2__i6
.loop@4_start:
   LDA   __local_f2__i6
   CMP   #$FF
   BEQ   .loop@4_break
   LDA   __local_f2__v0_0
   BEQ   .case@6
   CMP   #$01
   BEQ   .case@7
   CMP   #$02
   BNE   .f2@reach@0
.case@8:
   LDA   #$22
   STA   s1
   LDA   #$0E
   STA   s1+1
   JMP   .switch@5_break
.loop@4_break:
   LDA   as+10
   STA   s1
   LDA   as+11
   STA   s1+1
   LDA   e1+2
   CMP   w0+1
   BNE   .thread@0
   LDA   e1+1
   CMP   w0
   BEQ   .cmp_true@8
.thread@0:
   LDA   #$00
   RTS
.cmp_true@8:
   LDA   #$01
   RTS
.case@9:
   LDA   w1
   ASL
   STA   w0
   LDA   w1+1
   ROL
   ASL   w0
   ROL
   ASL   w0
   ROL
   STA   w0+1
   LDA   e1+1
   CMP   #$03
   LDA   e1+2
   SBC   __local_f2__v0_1
   BVC   .cmp_novf@7
   EOR   #$80
.cmp_novf@7:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS
.f2@reach@0:
   CMP   #$03
   BEQ   .case@9
   CMP   #$04
   BEQ   .case@10
   CMP   #$05
   BEQ   .case@11
   JMP   .switch@5_break
.case@6:
   LDA   #$50
   STA   __zpabi_f2__p1_1
   LDA   #$A0
   STA   __zpabi_f2__p1_2
   JMP   .switch@5_break
.case@7:
   LDA   vg
   JSR   f1@run0
   TAX
   LDA   ae+1,X
   STA   HARGS
   LDA   ae+2,X
   STA   HARGS+1
   LDA   ae+3,X
   STA   HARGS+2
   LDA   ae+4,X
   STA   HARGS+3
   LDA   #$05
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   STA   HARGS
   LDA   HARGS+6
   CLC
   ADC   #$01
   STA   HARGS+1
   LDA   HARGS+7
   ADC   #$00
   STA   HARGS+2
   LDA   HARGS+8
   ADC   #$00
   STA   HARGS+3
   LDA   __local_f2__i6
   JSR   f0@run2
   AND   #$07
   STA   HARGS+4
   JSR   asl32
   LDX   #$03
.f2@reroll@0:
   LDA   HARGS+5,X
   STA   e0+1,X
   DEX
   BPL   .f2@reroll@0
   BMI   .switch@5_break
.case@10:
   LDX   #$02
.f2@reroll@1:
   LDA   as+6,X
   STA   e1,X
   DEX
   BPL   .f2@reroll@1
   BMI   .switch@5_break
.case@11:
   LDA   e1+2
   STA   __local_f2__v0_0
   LDA   __local_f2__i5_0
   ORA   __local_f2__i5_1
   BEQ   .f2@ssa_block@9
   LDA   #$00
   STA   __local_f2__v0_1
   BEQ   .if_end@9
.f2@ssa_block@9:
   LDA   vg
   CLC
   ADC   #$01
   STA   vg
   LDA   s1
   LDX   s1+1
   STX   __local_f2__v0_1
   LDX   __local_f2__v0_0
   STX   s1
   LDX   #$00
   STX   s1+1
   STA   __local_f2__v0_0
.if_end@9:
.switch@5_break:
   DEC   __local_f2__i6
   JMP   .loop@4_start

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
   JSR   dumpg@run3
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
   JSR   dumpg@run3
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
   JSR   dumpg@run3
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

dumpg@run3:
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

   LDA   e1+1
   EOR   #$FF
   TAY
   LDA   e1+2
   EOR   #$FF
   TAX
   TYA
   LDY   #$7F
   JSR   f0
   JSR   mix
   LDA   e2
   JSR   f1
   JSR   mixw
   JSR   dumpg
   JSR   main@run1
   LDX   #$03
   LDA   #$E8
   JSR   f2
   JSR   mix
   JSR   dumpg
   LDY   vg
   LDX   #$81
   LDA   #$AD
   JSR   f0
   JSR   mix
   JSR   dumpg
   LDA   ae+14
   JSR   f1
   JSR   mixw
   LDA   e0+6
   SEC
   SBC   #$FF
   TAY
   LDA   e0+7
   SBC   #$7F
   TAX
   JSR   main@run1
   TYA
   JSR   f2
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

   LDA   e1
   STA   __zpabi_f2__p1_0
   LDA   e1+1
   STA   __zpabi_f2__p1_1
   LDA   e1+2
   STA   __zpabi_f2__p1_2
   RTS

s0:
   DC.B  $0C

e2:
   DC.B  $46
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
   STA   w0+1
   STA   w1+1
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   STA   s1+1
   STA   e0+2
   STA   e0+3
   STA   e0+4
   STA   e0+7
   STA   e1+2
   LDA   #$41
   STA   g0
   LDA   #$75
   STA   g1
   LDA   #$2D
   STA   g2
   STA   e0+1
   LDA   #$11
   STA   w0
   LDA   #$60
   STA   w1
   LDA   #$66
   STA   l0
   LDA   #$5A
   STA   b0
   LDA   #$2A
   STA   s1
   LDA   #$0C
   STA   e0
   LDA   #$37
   STA   e0+5
   LDA   #$28
   STA   e0+6
   LDA   #$4E
   STA   e0+8
   LDA   #$3D
   STA   e1
   LDA   #$38
   STA   e1+1
   LDA   #$6B
   STA   vg
   RTS
