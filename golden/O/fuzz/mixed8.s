SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
w0	EQU	$27
s1	EQU	$29
vg	EQU	$2B
g0	EQU	$2C
g1	EQU	$2D
s0	EQU	$2E
__zpabi_f1__p1_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f1__p1_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_mixl__v_2	EQU	$82
__zpabi_mixl__v_3	EQU	$83
__local_main__r3_2	EQU	$86
__local_f1__0	EQU	$88
__local_f2__t4	EQU	$88
__local_dumpg__i	EQU	$89
__local_f0__compound_literal_1	EQU	$89
__local_f1__1	EQU	$89
__local_f2__compound_literal_7	EQU	$89
__local_dumpg__1	EQU	$8A
__local_f0__compound_literal_0	EQU	$8A
__local_f1__i3_2	EQU	$8A
__local_f2__compound_literal_6	EQU	$8A
__local_f0__v0	EQU	$8B
__local_f1__i3_1	EQU	$8B
__local_f2__i6	EQU	$8B
__local_dumpg__3	EQU	$8C
__local_f0__0	EQU	$8C
__local_f1__i3_0	EQU	$8C
__local_f2__compound_literal_5	EQU	$8C
__local_dumpg__4	EQU	$8D
__local_f0__1	EQU	$8D
__local_f1__p0	EQU	$8D
__local_f2__p0	EQU	$8D
__local_f0__i1_2	EQU	$8E
__local_f1__addr_%226.1	EQU	$8E
__local_f2__compound_literal_3	EQU	$8E
__local_mixw__v_1	EQU	$8E
__local_f0__i1_0	EQU	$8F
__local_f2__compound_literal_2	EQU	$8F
__local_f0__vv	EQU	$90
__local_f2__compound_literal_1	EQU	$90
__local_f2__compound_literal_0	EQU	$91
__local_mix__1	EQU	$91
__local_f2__0	EQU	$92
__local_mix__2	EQU	$92
__local_mix__3	EQU	$93
__local_mix__v	EQU	$94

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__t2,__local_f0__compound_literal_1,__local_f0__compound_literal_0,__local_f0__v0,__local_f0__0,__local_f0__1,__local_f0__i1_2,__local_f0__i1_0,__local_f0__vv indirect=false in_cycle=false
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__0,__local_f1__1,__local_f1__i3_2,__local_f1__i3_1,__local_f1__i3_0,__local_f1__p0,__local_f1__addr_%226.1,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8,__local_f1__9 indirect=false in_cycle=false param_regs=A,,
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1 locals=__local_f2__t4,__local_f2__compound_literal_7,__local_f2__compound_literal_6,__local_f2__i6,__local_f2__compound_literal_5,__local_f2__p0,__local_f2__compound_literal_3,__local_f2__compound_literal_2,__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__0 indirect=false in_cycle=false param_regs=A,X carry=true preserves=X,Y
; def main params= locals=__local_main__r3_1,__local_main__r3_0,__local_main__r3_2,__local_main__0 indirect=false in_cycle=false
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
; item f0 section=.text local=true zero=false
; item f0@run0 section=.text local=true zero=false
; item f0@run0@run3 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f1@run2 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run1 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item w1 section=.data local=true zero=false
; item l0 section=.data local=false zero=false
; item b0 section=.data local=true zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=true zero=false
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
; branches f0 count=12 weights=0:1,1:2,2:1,3:1,4:2,5:2,11:2
; branches f1 count=10 weights=0:1,2:8,3:8,4:8,5:128,6:8,7:8,8:2,9:16
; branches f2 count=16 weights=1:2,3:2,7:2,10:2,11:1,12:1,13:1,14:16,15:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$1A local=true
; zp w0 size=2 at=auto def=true init=$03,$00 local=true
; zp s1 size=2 at=auto def=true init=$22,$00 local=true
; zp vg size=1 at=auto def=true init=$73 weight=36
; zp g0 size=1 at=auto def=true init=$5A weight=29
; zp g1 size=1 at=auto def=true init=$11 weight=22
; zp s0 size=1 at=auto def=true init=$61 weight=22
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   g2
   CLC
   ADC   g2
   STA   __local_f0__v0
   LDA   #$80
   STA   __local_f0__vv
   LDA   w1
   AND   #$07
   ASL
   TAX
   LDA   w1
   CLC
   ADC   aw,X
   TAY
   LDA   w1+1
   ADC   aw+1,X
   TAX
   TYA
   LDY   #$1A
   STY   e1
   STA   e1+1
   TXA
   STA   e1+2
   LDA   #$04
   STA   __local_f0__i1_0
   LDY   #$01
   LDA   #$00
   STA   __local_f0__i1_2
.loop@0_start:
   LDA   g0
   CMP   #$08
   BCS   .default@10
   ASL
   TAX
   LDA   #>(.switch@1_break-1)
   PHA
   LDA   #<(.switch@1_break-1)
   PHA
   LDA   .jtab@0+1,X
   PHA
   LDA   .jtab@0,X
   PHA
   RTS
.jtab@0:
   DC.W  .case@2-1
   DC.W  .case@3-1
   DC.W  .case@4-1
   DC.W  .case@5-1
   DC.W  .case@6-1
   DC.W  .case@7-1
   DC.W  .case@7-1
   DC.W  .case@9-1
.case@6:
   LDA   w0
   JSR   f0@run0
   TAX
   LDA   vg
   SEC
   SBC   #$04
   EOR   #$FF
   AND   ae,X
   STA   ae,X
   RTS
.case@7:
.case@8:
   PLA
   PLA
   LDX   as+9
   LDA   as+10
   LDY   as+11
   RTS
.case@9:
   LDA   e0
   STA   ae+8
   LDX   #$09
.copy@2:
   DEX
   BNE   .copy@2
   RTS
.default@10:
   LDA   #$10
   STA   __local_f0__v0
.switch@1_break:
   LDA   __local_f0__i1_0
   SEC
   SBC   #$01
   STA   __local_f0__i1_0
   BCS   .carry_inc@1
   CPY   #$01
   DEY
   BCS   .carry_inc@1
   DEC   __local_f0__i1_2
.carry_inc@1:
   CMP   #$FF
   TYA
   SBC   #$00
   LDA   __local_f0__i1_2
   SBC   #$00
   BCS   .loop@0_start
   LDA   #$01
   STA   e2+1
   LDA   g2
   AND   #$03
   STA   __local_f0__compound_literal_1
   ASL
   CLC
   ADC   __local_f0__compound_literal_1
   TAX
   LDA   as,X
   AND   #$4F
   TAX
   LDA   e1+1
   LDY   e1+2
   RTS
.case@2:
   LDA   __local_f0__vv
   AND   e0+8
   EOR   #$FF
   SEC
   ADC   a1
   STA   __local_f0__compound_literal_0
   LDA   e1
   SEC
   SBC   vg
   AND   #$03
   CLC
   ADC   __local_f0__compound_literal_0
   STA   e2+1
   RTS
.case@3:
   LDA   __local_f0__v0
   STA   ae+5
.case@4:
   LDX   #$01
.f0@reroll@0:
   LDA   aw+10,X
   STA   e1+1,X
   DEX
   BPL   .f0@reroll@0
   LDA   e2+1
   SEC
   SBC   #$FF
   STA   __local_f0__compound_literal_1
   LDA   #$00
   SBC   #$00
   LDX   __local_f0__compound_literal_1
   STX   __local_f0__1
   AND   #$0F
   STA   __local_f0__0
   LDA   __local_f0__v0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   AND   #$0F
   STA   __local_f0__compound_literal_0
   LDA   g2
   AND   #$0F
   TAX
   LDA   __local_f0__v0
   ORA   a0,X
   AND   __local_f0__1
   STA   __local_f0__compound_literal_1
   LDA   __local_f0__0
   AND   __local_f0__compound_literal_0
   BNE   .jcmp_skip@2
   LDA   #$F6
   CMP   __local_f0__compound_literal_1
   BEQ   .if_else@1
.jcmp_skip@2:
   LDA   s0
   LDX   __local_f0__v0
   STX   s0
   STA   __local_f0__v0
   RTS
.if_else@1:
   LDA   e2
   SEC
   SBC   vg
   STA   __local_f0__compound_literal_1
   LDA   __local_f0__vv
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   LSR   __local_f0__compound_literal_1
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   a0+7
   AND   __local_f0__compound_literal_1
   STA   a0+7
   RTS
.case@5:
   LDA   w0
   AND   #$07
   TAX
   LDA   e2+1
   EOR   e0+8
   AND   a1,X
   ORA   e1
   STA   e1
   RTS

f0@run0:
   SUBROUTINE

   AND   #$01
   SEC
   JSR   f0@run0@run3
   RTS

f0@run0@run3:
   SUBROUTINE

   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0
   ASL
   LDA   #$00
   ROL
   TAY
   LSR
   STA   __local_f1__1
   TYA
   STA   __local_f1__addr_%226.1
   LDA   #$00
   STA   __local_f1__addr_%226.1+1
   STA   __local_f1__addr_%226.1+2
   STA   __local_f1__addr_%226.1+3
   STA   __local_f1__addr_%226.1+4
   STA   __local_f1__addr_%226.1+5
   STA   __local_f1__addr_%226.1+6
   STA   __local_f1__addr_%226.1+7
   LDA   g0
   AND   #$07
   AND   #$07
   TAY
   LDA   __local_f1__addr_%226.1,Y
   AND   #$1F
   EOR   __local_f1__1
   STA   e0+8
   LDA   __local_f1__p0
   JSR   f0@run0
   TAX
   LDA   ae+5,X
   STA   ae+14
   LDA   #$00
   STA   __local_f1__i3_0
   STA   __local_f1__i3_1
   STA   __local_f1__i3_2
.f1@rot@0:
   LDA   __local_f1__i3_1
   CMP   #$01
   BNE   .jcmp_skip@5
   LDA   __local_f1__i3_0
   CMP   #$40
   BEQ   .loop@11_break
.jcmp_skip@5:
   LDA   #$00
   SEC
   SBC   g2
   AND   #$40
   BNE   .f1@jthread@0
   LDA   g0
   SEC
   SBC   #$02
   CMP   g2
   BCS   .if_else@8
.f1@jthread@0:
   INC   __local_f1__p0
   JMP   .if_end@7
.if_else@8:
   LDA   #$02
   CLC
   ADC   __local_f1__p0
   BNE   .if_end@9
   LDA   g1
   CLC
   ADC   #$21
   EOR   #$FF
   SEC
   ADC   e2+1
   STA   e2+1
.if_end@9:
.if_end@7:
   LDX   #$09
.copy@11:
   DEX
   TXA
   TAY
   LDA   (__zpabi_f1__p1_0),Y
   STA   e0,X
   TXA
   BNE   .copy@11
   LDA   __local_f1__i3_0
   CLC
   ADC   #$40
   STA   __local_f1__i3_0
   BCC   .loop@11_start
   INC   __local_f1__i3_1
   BNE   .loop@11_start
   INC   __local_f1__i3_2
.loop@11_start:
   LDA   __local_f1__i3_2
   BEQ   .f1@rot@0
   BNE   .jcmp_skip@5
.loop@11_break:
   LDA   g2
   CLC
   ADC   g2
   TAY
   LDA   g1
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   PHA
   LDA   aw+1,X
   STA   __local_f1__i3_2
   LDA   __local_f1__p0
   AND   #$03
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   PLA
   AND   as+1,X
   STA   __local_f1__1
   LDA   __local_f1__i3_2
   AND   as+2,X
   STA   __local_f1__0
   TYA
   SEC
   SBC   __local_f1__1
   TAY
   LDA   #$00
   SBC   __local_f1__0
   PHA
   LDA   vg
   JSR   f0@run0
   TAX
   TYA
   STA   ae+6,X
   PLA
   STA   ae+7,X
   LDA   __local_f1__p0
   JSR   f1@run2
   LSR
   LSR
   LSR
   LSR
   LSR
   LDX   #$00
   RTS

f1@run2:
   SUBROUTINE

   JSR   f0@run0
   TAX
   LDA   ae+8,X
   RTS

f2:
   SUBROUTINE

   STA   DPTR
   TXA
   PHA
   TYA
   PHA
   LDA   DPTR
   STA   __local_f2__p0
   STX   __local_f2__compound_literal_3
   LDA   g1
   JSR   f1@run2
   CLC
   ADC   g2
   STA   __local_f2__compound_literal_7
   LDA   vg
   AND   #$07
   TAX
   LDA   a1,X
   EOR   #$FF
   CLC
   ADC   __local_f2__compound_literal_7
   STA   __local_f2__0
   LDA   g0
   JSR   f1@run2
   CLC
   ADC   #$10
   ORA   g2
   STA   __local_f2__compound_literal_5
   LDA   w0
   CLC
   ADC   w0
   STA   __local_f2__compound_literal_6
   LDA   w0+1
   ADC   w0+1
   STA   __local_f2__i6
   LDA   __local_f2__compound_literal_5
   AND   #$07
   TAX
   BEQ   .shift_done@7
.shift_loop@6:
   LSR   __local_f2__i6
   ROR   __local_f2__compound_literal_6
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDA   __local_f2__compound_literal_5
   AND   #$07
   AND   #$07
   TAX
   ASL
   AND   #$07
   TAY
   TXA
   LSR
   LSR
   TAX
   LDA   l0,X
   STA   __local_f2__t4
   TYA
   TAX
   BEQ   .shift_done@9
.shift_loop@8:
   LSR   __local_f2__t4
   DEX
   BNE   .shift_loop@8
.shift_done@9:
   LDA   __local_f2__t4
   AND   #$03
   EOR   __local_f2__compound_literal_6
   STA   __local_f2__compound_literal_7
   LDA   __local_f2__i6
   CMP   #$7F
   BNE   .if_else@13
   LDA   __local_f2__compound_literal_7
   CMP   #$FF
   BNE   .if_else@13
   LDA   g1
   AND   #$03
   STA   __local_f2__compound_literal_7
   ASL
   CLC
   ADC   __local_f2__compound_literal_7
   TAX
   LDA   as,X
   AND   #$9C
   STA   as,X
   LDA   __local_f2__0
   EOR   #$FF
   LSR
   LSR
   BNE   .lb_skip@0
   LDX   #$09
.copy@15:
   DEX
   BNE   .copy@15
   LDA   e0
   CMP   #$03
   BNE   .lb_skip@0
   LDA   s0
   LDX   e0+5
   STX   s0
   STA   e0+5
.lb_skip@0:
   JMP   .if_end@12
.if_else@13:
   LDA   #$7F
   CLC
   ADC   e0
   PHA
   LDA   __local_f2__compound_literal_5
   AND   #$03
   STA   __local_f2__compound_literal_7
   ASL
   CLC
   ADC   __local_f2__compound_literal_7
   TAX
   LDY   #$00
   LDA   (__local_f2__p0),Y
   AND   as,X
   STA   __local_f2__t4
   PLA
   CMP   __local_f2__t4
   BCC   .if_else@18
   LDX   #$09
.copy@19:
   DEX
   BNE   .copy@19
   LDA   g0
   AND   #$01
   JSR   f0@run0@run3
   TAX
   LDA   s0
   STA   ae+5,X
.if_else@18:
   LDA   g1
   AND   #$0F
   TAX
   LDA   a0,X
   AND   __local_f2__compound_literal_5
   STA   __local_f2__compound_literal_0
   LDA   __local_f2__0
   AND   #$03
   ASL
   ASL
   TAX
   LDA   al,X
   STA   __local_f2__compound_literal_1
   LDA   al+1,X
   STA   __local_f2__compound_literal_2
   LDA   al+2,X
   STA   __local_f2__compound_literal_3
   LDA   al+3,X
   STA   __local_f2__p0
   LDA   vg
   JSR   f0@run0
   TAX
   LDA   ae+6,X
   EOR   e0+6
   STA   __local_f2__compound_literal_6
   LDA   ae+7,X
   EOR   e0+7
   LDX   e0+5
   STX   __local_f2__t4
   LDX   __local_f2__compound_literal_0
   STX   e0
   LDX   __local_f2__compound_literal_1
   STX   e0+1
   LDX   __local_f2__compound_literal_2
   STX   e0+2
   LDX   __local_f2__compound_literal_3
   STX   e0+3
   LDX   __local_f2__p0
   STX   e0+4
   LDX   s0
   STX   e0+5
   LDX   __local_f2__compound_literal_6
   STX   e0+6
   STA   e0+7
   LDA   __local_f2__t4
   STA   e0+8
.if_end@12:
   LDA   #$07
   STA   __local_f2__i6
.loop@17_start:
   LDA   __local_f2__0
   LSR
   BCC   .cond_else@20
   LDY   __local_f2__i6
   BCS   .cond_end@21
.cond_else@20:
   LDA   g1
   CMP   #$10
   BNE   .cond_else@22
   LDY   e0+8
   JMP   .cond_end@23
.cond_else@22:
   LDA   w0
   AND   #$07
   TAX
   LDY   a1,X
.cond_end@23:
.cond_end@21:
   STY   e0+5
   LDA   __local_f2__i6
   AND   #$01
   STA   __local_f2__compound_literal_7
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f2__compound_literal_7
   CLC
   ADC   #<ae
   STA   __local_f2__compound_literal_7
   LDA   #>ae
   ADC   #$00
   STA   __local_f2__compound_literal_6
   LDX   #$09
.copy@24:
   DEX
   TXA
   TAY
   LDA   (__local_f2__compound_literal_7),Y
   STA   e0,X
   TXA
   BNE   .copy@24
   DEC   __local_f2__i6
   BNE   .loop@17_start
   CLC
   PLA
   TAY
   PLA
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
   JSR   f0@run0@run3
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
   BCC   .dumpg@rot@7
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
   STY   __local_main__r3_2
   PHA
   TXA
   JSR   mix
   LDX   __local_main__r3_2
   PLA
   JSR   mixw
   JSR   dumpg
   LDA   #<e0
   STA   __zpabi_f1__p1_0
   LDA   #>e0
   STA   __zpabi_f1__p1_1
   LDA   #$80
   JSR   f1
   JSR   mixw
   LDX   #>g2
   LDA   #<g2
   JSR   f2
   LDA   #$00
   ROL
   JSR   mix
   JSR   dumpg
   JSR   f0
   STY   __local_main__r3_2
   PHA
   TXA
   JSR   mix
   LDX   __local_main__r3_2
   PLA
   JSR   mixw
   JSR   dumpg
   LDA   g0
   SEC
   SBC   e0
   TAY
   LDA   g1
   JSR   f0@run0
   CLC
   ADC   #<ae
   STA   __zpabi_f1__p1_0
   LDA   #>ae
   ADC   #$00
   STA   __zpabi_f1__p1_1
   TYA
   JSR   f1
   JSR   mixw
   LDA   #<(a0+4)
   LDX   #>(a0+4)
   JSR   f2
   LDA   #$00
   ROL
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

w1:
   DC.W  $003A

l0:
   DC.L  $00000049

b0:
   DC.B  $0B
   DS.B  2

e0:
   DC.B  $30
   DC.L  $0000005C
   DC.B  $0E
   DC.W  $0054
   DC.B  $21

e1:
   DC.B  $31
   DC.W  $004F

e2:
   DC.B  $54
   DC.B  $07

q0:
   DC.L  $00000058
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
   STA   w0+1
   STA   s1+1
   LDA   #$5A
   STA   g0
   LDA   #$11
   STA   g1
   LDA   #$1A
   STA   g2
   LDA   #$03
   STA   w0
   LDA   #$61
   STA   s0
   LDA   #$22
   STA   s1
   LDA   #$73
   STA   vg
   RTS
