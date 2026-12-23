SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
l0	EQU	$26
s0	EQU	$2A
vg	EQU	$2B
g1	EQU	$2C
g2	EQU	$2D
s1	EQU	$2E
w0	EQU	$30
g0	EQU	$32
__zpabi_f2__p1	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__zpabi_f2__p2_0	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__zpabi_f2__p2_1	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f2__v0	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f2__i6	EQU	$84
__local_dumpg__i	EQU	$85
__local_f2__compound_literal_3	EQU	$85
__local_dumpg__1	EQU	$86
__local_f2__compound_literal_2	EQU	$86
__local_dumpg__3	EQU	$88
__local_dumpg__4	EQU	$89
__local_f2__0	EQU	$89
__local_f2__1	EQU	$8A
__local_mixw__v_1	EQU	$8A
__local_f0__1	EQU	$8D
__local_mix__1	EQU	$8D
__local_f0__2	EQU	$8E
__local_mix__2	EQU	$8E
__local_f0__i2_2	EQU	$8F
__local_mix__3	EQU	$8F
__local_f0__i2_1	EQU	$90
__local_mix__v	EQU	$90
__local_f0__i2_0	EQU	$91
__local_f0__3	EQU	$92
__local_f0__4	EQU	$93

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__i2_2,__local_f0__i2_1,__local_f0__i2_0,__local_f0__3,__local_f0__4,__local_f0__v0 indirect=false in_cycle=false nz=true
; def f1 params= locals= indirect=false in_cycle=true
; def f2 params=__zpabi_f2__0_0,__zpabi_f2__0_1,__zpabi_f2__p0,__zpabi_f2__p1,__zpabi_f2__p2_0,__zpabi_f2__p2_1 locals=__local_f2__v0,__local_f2__i6,__local_f2__compound_literal_3,__local_f2__compound_literal_2,__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__0,__local_f2__1,__local_f2__2 indirect=false in_cycle=false param_regs=A,X,Y,,,
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f1 -> f0
; call f1 -> f1
; call f2 -> f0
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> mixl
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f0@run1 section=.text local=true zero=false into=f0@run0
; item f0@run0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run2 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item w1 section=.data local=false zero=false
; item b0 section=.data local=false zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=true zero=false
; item e2 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=10 weights=4:1,5:1,6:1,7:16,8:2,9:2
; branches f1 count=14 weights=3:2,8:2,11:1,12:2,13:2
; branches f2 count=2 weights=1:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp l0 size=4 at=auto def=true init=$4D,$00,$00,$00 local=true
; zp s0 size=1 at=auto def=true init=$20
; zp vg size=1 at=auto def=true init=$52
; zp g1 size=1 at=auto def=true init=$6D weight=11 local=true
; zp g2 size=1 at=auto def=true init=$51 weight=10
; zp s1 size=2 at=auto def=true init=$67,$00 weight=18
; zp w0 size=2 at=auto def=true init=$25,$00 weight=13 local=true
; zp g0 size=1 at=auto def=true init=$39 weight=5
; runtime hargs_size=32 hargs_need=10
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   w1
   JSR   f0@run1
   TAX
   LDA   s0
   SEC
   SBC   ae+5,X
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .if_end@0
   LDA   vg
   LSR
   BCS   .if_end@1
   LDA   g2
   AND   #$07
   TAX
   LDA   g2
   ORA   a1,X
   STA   g2
.if_end@1:
.if_end@0:
   LDA   g0
   AND   #$0F
   TAY
   LDA   g0
   JSR   f0@run1
   STA   __local_f0__4
   LDA   g0
   AND   #$03
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   STA   __local_f0__3
   LDA   #$FE
   STA   __local_f0__i2_0
   LDA   #$00
   STA   __local_f0__i2_1
   STA   __local_f0__i2_2
.loop@0_start:
   LDA   __local_f0__i2_0
   CMP   #$04
   LDA   __local_f0__i2_1
   SBC   #$01
   LDA   __local_f0__i2_2
   SBC   #$00
   BCS   .loop@0_break
   LDA   w0
   AND   #$07
   TAX
   LDA   e0
   ADC   a1,X
   CMP   #$4C
   BCC   .if_end@3
   LDA   s1
   CMP   s1
   LDA   s1+1
   SBC   s1+1
   BVC   .jcmp_novf@1
   EOR   #$80
.jcmp_novf@1:
   BPL   .if_else@6
   LDA   vg
   STA   __local_f0__2
   LDA   e0+8
   ORA   vg
   CLC
   ADC   __local_f0__2
   LDX   #$FF
   SEC
.div_loop@2:
   INX
   SBC   #$E5
   BCS   .div_loop@2
   ADC   #$E5
   STA   e2+1
   JMP   .if_end@5
.if_else@6:
   LDA   a0,Y
   LDX   __local_f0__4
   STA   ae+8,X
   LDX   __local_f0__3
   LDA   as,X
   STA   e1
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
.if_end@5:
   INC   e0
.if_end@3:
   INC   __local_f0__i2_0
   BNE   .loop@0_start
   INC   __local_f0__i2_1
   BNE   .loop@0_start
   INC   __local_f0__i2_2
   JMP   .loop@0_start
.loop@0_break:
   INC   g2
   LDA   e0+8
   EOR   a0+15
   STA   __local_f0__1
   LDA   g0
   SBC   #$03
   EOR   __local_f0__1
   RTS

f0@run1:
   SUBROUTINE

   AND   #$01

f0@run0:
   SUBROUTINE

   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   RTS

f1:
   SUBROUTINE

   ; prologue: 4 arg bytes, 2 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$03
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y

   LDA   #$80
   EOR   vg
   SEC
   SBC   #$51
   STA   $C1
   CLC
   LDA   FP
   ADC   #$08
   STA   $81
   LDA   FP+1
   ADC   #$00
   STA   $82
   LDY   #$05
   LDA   (FP),Y
   BNE   .if_end@7
   LDA   e0+5
   STA   $83
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   $82
   LDA   e1+1
   STA   $80
   LDA   e1+2
   STA   $81
   LDA   $83
   SEC
   SBC   $80
   STA   $80
   LDA   $82
   SBC   $81
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$08
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS
.if_end@7:
   LDA   #$05
   STA   $C0
   LDY   #$00
.loop@1_start:
   STA   s0
   LDA   vg
   STA   ($81),Y
   DEC   $C0
   LDA   $C0
   BNE   .loop@1_start
   LDA   g2
   AND   #$40
   BEQ   .if_else@9
   LDA   vg
   STA   $81
   LDA   e2
   BNE   .cond_else@10
   LDA   e0
   JMP   .cond_end@11
.cond_else@10:
   LDA   $C1
   AND   #$07
   TAX
   LDA   a1,X
.cond_end@11:
   AND   $81
   STA   $80
   LDA   $C1
   CMP   $80
   BCS   .if_else@13
   LDA   w0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+6,X
   STA   $81
   LDA   ae+7,X
   STA   $80
   LDA   $81
   ORA   #$CA
   STA   $81
   LDA   $80
   ORA   #$CC
   EOR   #$01
   STA   $80
   LDA   w0
   AND   $81
   STA   w0
   LDA   w0+1
   AND   $80
   STA   w0+1
   JMP   .if_end@8
.if_else@13:
   AND   #$01
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   STA   $80
   CPY   $80
   BEQ   .if_end@8
   DEC   e0+8
   JSR   f0
   JMP   .if_end@8
.if_else@9:
   STA   s0
   LDY   #$05
   LDA   (FP),Y
   LDX   #$FF
   SEC
.div_loop@5:
   INX
   SBC   #$7F
   BCS   .div_loop@5
   STX   $80
   LDA   #$00
   CMP   $80
   BNE   .if_else@16
   LDA   $C1
   BNE   .if_end@17
   JSR   f0
.if_end@17:
   JSR   f0
   STA   g2
.if_else@16:
.if_end@8:
   LDA   #$00
   STA   $80
   LDX   #$01
   STA   s0
.loop@2_start:
   INC   $80
   BNE   .inc_done@1
   INX
.inc_done@1:
   LDA   $80
   CMP   #$04
   TXA
   SBC   #$01
   BCC   .loop@2_start
   LDA   g0
   STA   $80
   LDY   #$05
   LDA   (FP),Y
   AND   #$0F
   TAX
   LDA   a0,X
   STA   g0
   LDA   $80
   STA   a0,X
   LDA   (FP),Y
   SBC   #$01
   STA   $82
   INY
   LDA   (FP),Y
   EOR   #$01
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $82
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   f1
   STA   w1
   STX   w1+1
   LDY   #$05
   LDA   (FP),Y
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as,X
   STA   $88
   LDA   e0+1
   STA   $83
   LDA   e0+2
   STA   $82
   LDA   e0+3
   STA   $81
   LDA   e0+4
   STA   $80
   LDA   $83
   CLC
   ADC   #$50
   STA   $87
   LDA   $82
   ADC   #$91
   STA   $86
   LDA   $81
   ADC   #$5B
   STA   $85
   LDA   $80
   ADC   #$EA
   STA   $84
   LDA   $C1
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   STA   $82
   LDA   aw+1,X
   STA   $81
   LDA   $88
   STA   e0
   LDA   $87
   STA   e0+1
   LDA   $86
   STA   e0+2
   LDA   $85
   STA   e0+3
   LDA   $84
   STA   e0+4
   LDA   #$07
   STA   e0+5
   LDA   $82
   STA   e0+6
   LDA   $81
   STA   e0+7
   LDA   #$03
   STA   e0+8
   LDA   #$FF
   LDX   #$08
.shift_loop@6:
   LSR
   DEX
   BNE   .shift_loop@6
   AND   #$F8
   EOR   #$7F

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$08
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS

f2:
   SUBROUTINE

   STA   __local_f2__0
   STX   __local_f2__1
   LDA   __zpabi_f2__p1
   JSR   f0@run1
   TAX
   LDY   ae+5,X
   LDA   #$00
   AND   vg
   BNE   .if_end@18
   LDA   s1
   STA   e1
.if_end@18:
   LDA   #$04
   STA   __local_f2__i6
.f2@rot@0:
   DEC   __local_f2__i6
   LDA   s0
   STA   __local_f2__v0
   STY   s0
   LDA   #$87
   LDY   #$00
   STA   (__zpabi_f2__p2_0),Y
   LDY   __local_f2__v0
   LDA   __local_f2__i6
   CMP   #$FF
   BNE   .f2@rot@0
   JSR   f0
   LDA   #$03
   ASL
   ASL
   TAX
   LDA   al,X
   SEC
   SBC   l0
   TAY
   LDA   al+1,X
   SBC   l0+1
   PHA
   LDA   al+2,X
   SBC   l0+2
   STA   __local_f2__compound_literal_2
   LDA   al+3,X
   SBC   l0+3
   STA   __local_f2__compound_literal_3
   LDA   g1
   AND   #$07
   ASL
   TAX
   LDA   #$FF
   CLC
   ADC   aw,X
   STA   __local_f2__i6
   LDA   #$FF
   ADC   aw+1,X
   STA   __local_f2__v0
   TYA
   LDY   #$00
   STA   (__local_f2__0),Y
   PLA
   INY
   STA   (__local_f2__0),Y
   LDA   __local_f2__compound_literal_2
   INY
   STA   (__local_f2__0),Y
   LDA   __local_f2__compound_literal_3
   INY
   STA   (__local_f2__0),Y
   LDA   __local_f2__i6
   INY
   STA   (__local_f2__0),Y
   LDA   __local_f2__v0
   INY
   STA   (__local_f2__0),Y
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
   JSR   f0@run0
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
   BCC   .dumpg@rot@6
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

   ; prologue: 0 arg bytes, 13 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0E
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y

   JSR   f0
   STA   $84
   JSR   mix
   JSR   dumpg
   LDA   e2+1
   STA   $86
   LDA   g2
   AND   #$03
   STA   $85
   ASL
   CLC
   ADC   $85
   TAX
   LDA   $86
   CLC
   ADC   as,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$04
   LDY   #$01
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDA   #$0F
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $84
   JSR   mixw
   LDA   g0
   AND   #$07
   TAX
   LDY   a1,X
   LDA   g1
   CLC
   ADC   e0
   STA   __zpabi_f2__p1
   CLC
   LDA   FP
   ADC   #$02
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   #<e0
   STA   __zpabi_f2__p2_0
   LDA   #>e0
   STA   __zpabi_f2__p2_1
   LDA   $84
   LDX   $85
   JSR   f2
   LDY   #$02
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   INY
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   LDA   $87
   STA   __zpabi_mixl__v_0
   LDA   $86
   STA   __zpabi_mixl__v_1
   LDA   $85
   STA   __zpabi_mixl__v_2
   LDA   $84
   STA   __zpabi_mixl__v_3
   JSR   mixl
   LDY   #$06
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   JSR   f0
   STA   $84
   JSR   mix
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$FD
   INY
   STA   (SSP),Y
   LDA   #$0F
   INY
   STA   (SSP),Y
   LDA   #$03
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $84
   JSR   mixw
   LDA   ae+17
   STA   $85
   LSR
   STA   $C0
   LDA   w0
   AND   #$0F
   TAX
   LDA   a0,X
   AND   #$07
   AND   #$07
   STA   $84
   ASL
   STA   HARGS+8
   LDA   $85
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   JSR   lsr64
   LDA   $C0
   EOR   HARGS+9
   TAY
   LDA   e1
   STA   $86
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   CLC
   ADC   #<ae
   STA   __zpabi_f2__p2_0
   LDA   #>ae
   ADC   #$00
   STA   __zpabi_f2__p2_1
   CLC
   LDA   FP
   ADC   #$08
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   $86
   STA   __zpabi_f2__p1
   LDA   $84
   LDX   $85
   JSR   f2
   LDY   #$08
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   INY
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   LDA   $87
   STA   __zpabi_mixl__v_0
   LDA   $86
   STA   __zpabi_mixl__v_1
   LDA   $85
   STA   __zpabi_mixl__v_2
   LDA   $84
   STA   __zpabi_mixl__v_3
   JSR   mixl
   LDY   #$0C
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   JSR   dumpg
   LDA   acc
   STA   $84
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $84

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0F
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0E
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS

w1:
   DC.W  $0055

b0:
   DC.B  $65
   DS.B  2

e0:
   DC.B  $3A
   DC.L  $0000004C
   DC.B  $50
   DC.W  $005A
   DC.B  $25

e1:
   DC.B  $2E
   DC.W  $0021

e2:
   DC.B  $2C
   DC.B  $3F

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
   STA   s1+1
   LDA   #$39
   STA   g0
   LDA   #$6D
   STA   g1
   LDA   #$51
   STA   g2
   LDA   #$25
   STA   w0
   LDA   #$4D
   STA   l0
   LDA   #$20
   STA   s0
   LDA   #$67
   STA   s1
   LDA   #$52
   STA   vg
   RTS
