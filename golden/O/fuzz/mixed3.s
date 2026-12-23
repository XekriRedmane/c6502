SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
w1	EQU	$28
s0	EQU	$2A
s1	EQU	$2B
e2	EQU	$2D
g2	EQU	$2F
vg	EQU	$30
__local_f3__0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f0__0	EQU	$81
__local_f2__compound_literal_0	EQU	$81
__local_f3__1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__local_f0__1	EQU	$82
__local_f1__i7	EQU	$82
__local_f2__i12	EQU	$82
__local_f3__i13	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f0__2	EQU	$83
__local_f2__i11_3	EQU	$83
__local_f3__2	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f2__i11_2	EQU	$84
__local_dumpg__i	EQU	$85
__local_f2__i11_1	EQU	$85
__local_dumpg__1	EQU	$86
__local_f2__i11_0	EQU	$86
__local_dumpg__3	EQU	$88
__local_dumpg__4	EQU	$89
__local_mixw__v_1	EQU	$8A
__local_mix__1	EQU	$8D
__local_mix__2	EQU	$8E
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__t6,__local_f0__0,__local_f0__1,__local_f0__2 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__t10,__local_f1__0,__local_f1__i7,__local_f1__v0 indirect=false in_cycle=false
; def f2 params= locals=__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__i12,__local_f2__i11_3,__local_f2__i11_2,__local_f2__i11_1,__local_f2__i11_0 indirect=false in_cycle=false
; def f3 params= locals=__local_f3__0,__local_f3__1,__local_f3__i13,__local_f3__2 indirect=false in_cycle=false
; def f4 params= locals= indirect=false in_cycle=true
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f4 -> f4
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> f4
; call main -> mix
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f0@run1 section=.text local=true zero=false into=f0@run0
; item f0@run0 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run2 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item w0 section=.data local=true zero=false
; item l0 section=.data local=false zero=false
; item b0 section=.data local=false zero=false
; item e0 section=.data local=false zero=false
; item e1 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=11 weights=9:2,10:2
; branches f1 count=2 weights=0:1,1:2
; branches f2 count=12 weights=0:1,1:1,3:8,4:512,5:128,6:1024,7:8,8:8,9:8,10:2,11:16
; branches f3 count=9 weights=1:2,3:2,5:2,6:1,7:1,8:2
; branches f4 count=7 weights=2:8,3:8,4:8,5:2,6:16
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g0 size=1 at=auto def=true init=$3C
; zp g1 size=1 at=auto def=true init=$01 local=true
; zp w1 size=2 at=auto def=true init=$6B,$00 local=true
; zp s0 size=1 at=auto def=true init=$31
; zp s1 size=2 at=auto def=true init=$63,$00
; zp e2 size=2 at=auto def=true init=$36,$32 local=true
; zp g2 size=1 at=auto def=true init=$46 weight=95
; zp vg size=1 at=auto def=true init=$70 weight=20 local=true
; runtime hargs_size=32 hargs_need=0
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   w1
   EOR   #$FF
   STA   __local_f0__2
   LDA   g2
   AND   #$01
   STA   __local_f0__1
   LDA   e2
   SEC
   SBC   ae+17
   STA   __local_f0__0
   LDA   g1
   JSR   f0@run1
   TAY
   LDA   ae+8,Y
   CLC
   ADC   g1
   ORA   __local_f0__0
   CMP   #$2C
   BCS   .lb_skip@0
   JMP   .if_end@0
.lb_skip@0:
   LDA   __local_f0__2
   AND   #$01
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   g1
   CLC
   ADC   ae+8,X
   AND   #$0F
   BEQ   .case@1
   CMP   #$01
   BEQ   .case@2
   CMP   #$02
   BEQ   .case@3
   CMP   #$03
   BEQ   .switch@0_break
   CMP   #$04
   BEQ   .case@5
   CMP   #$05
   BEQ   .case@6
   BNE   .switch@0_break
.case@1:
   LDA   s0
   TAX
   LDA   ae+5,Y
   STA   s0
   TXA
   STA   ae+5,Y
   JMP   .switch@0_break
.case@2:
   LDA   e0
   STA   e2+1
   TAX
   LDA   e2
   RTS
.case@3:
   LDA   g2
   STA   s0
   JMP   .switch@0_break
.case@5:
   LDA   vg
   JSR   f0@run1
   TAX
   LDA   ae+5,X
   STA   s0
   JMP   .switch@0_break
.case@6:
   LDA   g2
   EOR   #$FF
   TAY
   LDA   __local_f0__1
   JSR   f0@run0
   TAX
   TYA
   STA   ae+5,X
.switch@0_break:
   LDA   vg
   JSR   f0@run1
   TAX
   LDA   ae+8,X
   EOR   #$FF
   CLC
   ADC   #$7F
   BEQ   .if_end@1
   LDA   w1
   AND   #$07
   TAX
   LDA   a1,X
   TAY
   LDA   g2
   AND   #$0F
   TAX
   TYA
   STA   a0,X
   LDX   #$09
.copy@3:
   DEX
   BNE   .copy@3
.if_end@1:
.if_end@0:
   LDY   #$00
.f0@rot@0:
   LDA   e0
   PHA
   TYA
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+8,X
   STA   e0
   PLA
   STA   ae+8,X
   INC   g2
   INY
   INY
   CPY   #$08
   BNE   .f0@rot@0
   LDA   g1
   LDX   e2+1
   STX   g1
   STA   e2+1
   TYA
   AND   #$03
   ASL
   TAX
   LDA   as,X
   LDX   e2+1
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

   LDA   #$FD
   STA   __local_f1__i7
   LDY   #$00
.loop@12_start:
   LDA   e0+5
   LDX   s0
   STX   e0+5
   STA   s0
   LDX   #$00
   LDA   ae+8,X
   CLC
   ADC   #$02
   STA   ae+8,X
   INC   __local_f1__i7
   BNE   .inc_done@0
   INY
.inc_done@0:
   LDA   __local_f1__i7
   CMP   #$04
   TYA
   SBC   #$01
   BCC   .loop@12_start
   LDX   e2+1
   LDA   e2
   RTS

f2:
   SUBROUTINE

   LDY   #$C1
   STY   e2+1
   LDA   #$00
   STA   __local_f2__i11_0
   STA   __local_f2__i11_1
   STA   __local_f2__i11_2
   STA   __local_f2__i11_3
.f2@rot@3:
   LDA   __local_f2__i11_2
   BNE   .jcmp_skip@1@licm
   LDA   __local_f2__i11_1
   CMP   #$01
   BNE   .jcmp_skip@1@licm
   LDA   __local_f2__i11_0
   CMP   #$40
   BEQ   .loop@20_break
.jcmp_skip@1@licm:
   LDA   g0
   STA   s0
.jcmp_skip@1:
   LDA   #$00
   STA   __local_f2__i12
   LDY   #$00
.f2@rot@1:
   LDA   __local_f2__i12
   CMP   #$07
   BEQ   .loop@21_break
.jcmp_skip@2:
   LDA   g2
   AND   #$03
   STA   __local_f2__compound_literal_0
   ASL
   CLC
   ADC   __local_f2__compound_literal_0
   TAX
   DEC   as,X
   LDA   __local_f2__i12
   CLC
   ADC   #$01
   BCC   .carry_inc@0
   INY
.carry_inc@0:
   STA   __local_f2__i12
   TYA
   AND   #$0F
   TAY
   BEQ   .f2@rot@1
   BNE   .jcmp_skip@2
.loop@21_break:
   LDA   __local_f2__i11_0
   CLC
   ADC   #$40
   STA   __local_f2__i11_0
   BCC   .loop@20_start
   INC   __local_f2__i11_1
   BNE   .loop@20_start
   INC   __local_f2__i11_2
   BNE   .loop@20_start
   INC   __local_f2__i11_3
.loop@20_start:
   LDA   __local_f2__i11_3
   BEQ   .f2@rot@3
   BNE   .jcmp_skip@1
.loop@20_break:
   LDA   g1
   AND   #$03
   STA   __local_f2__compound_literal_0
   ASL
   CLC
   ADC   __local_f2__compound_literal_0
   TAX
   LDA   as,X
   STA   e1
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
   LDA   e0
   LDX   #$07
   RTS

f3:
   SUBROUTINE

   LDA   vg
   AND   #$07
   TAX
   LDA   a1,X
   STA   __local_f3__0
   LDA   g0
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   LSR   __local_f3__0
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   g2
   AND   __local_f3__0
   STA   __local_f3__2
   LDA   e0
   STA   __local_f3__1
   LDA   __local_f3__2
   AND   #$07
   TAX
   BEQ   .shift_done@6
.shift_loop@5:
   LSR   __local_f3__1
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   e2
   EOR   e2
   AND   __local_f3__1
   STA   __local_f3__i13
   LDA   g1
   LSR
   LSR
   LSR
   STA   __local_f3__1
   LDA   __local_f3__2
   JSR   f0@run1
   TAX
   LDA   ae+8,X
   ORA   __local_f3__i13
   EOR   __local_f3__1
   CMP   #$07
   BCS   .if_end@11
   LDX   #$09
.copy@12:
   DEX
   LDA   ae+9,X
   STA   e0,X
   TXA
   BNE   .copy@12
.if_end@11:
   LDA   #$06
   STA   __local_f3__i13
   LDX   #$01
   LDY   #$00
   SEC
.f3@rot@5:
   LDA   ae+5
   PHA
   LDA   e0+5
   STA   ae+5
   PLA
   STA   e0+5
   LDA   __local_f3__i13
   SBC   #$01
   STA   __local_f3__i13
   BCS   .loop@22_start
   CPX   #$01
   DEX
   BCS   .loop@22_start
   DEY
.loop@22_start:
   CMP   #$FF
   TXA
   SBC   #$00
   TYA
   SBC   #$00
   BCS   .f3@rot@5
   LDA   e0+5
   LDX   s0
   STX   e0+5
   STA   s0
   LDX   e2+1
   LDA   e2
   RTS

f4:
   SUBROUTINE

   ; prologue: 3 arg bytes, 0 local bytes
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

   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $85
   LDY   #$03
   LDA   (FP),Y
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   (FP),Y
   BNE   .if_end@13
   LDA   s1

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$05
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
.if_end@13:
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   STA   $84
   LDA   #$00
   STA   $83
   STA   $82
.f4@rot@6:
   LDA   $83
   CMP   #$01
   BEQ   .loop@23_break
.jcmp_skip@7:
   LDA   vg
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   BEQ   .f4@jthread@0
   LDA   e0
   BNE   .if_end@16
.f4@jthread@0:
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDX   $84
   CLC
   ADC   as,X
   STA   $80
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDA   $80
   LDY   #$00
   STA   (DPTR),Y
.if_end@16:
   LDA   $83
   CLC
   ADC   #$01
   BCC   .carry_inc@4
   INC   $82
.carry_inc@4:
   STA   $83
   LDA   $82
   AND   #$0F
   STA   $82
   BEQ   .f4@rot@6
   BNE   .jcmp_skip@7
.loop@23_break:
   LDA   w1
   EOR   #$FF
   STA   $82
   LDA   w1+1
   EOR   #$FF
   STA   $81
   LDA   $82
   EOR   e1
   STA   w0
   LDA   $81
   STA   w0+1
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $82
   LDA   $85
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   CLC
   ADC   #<as
   STA   $81
   LDA   #>as
   ADC   #$00
   STA   $80
   SEC
   LDA   SSP
   SBC   #$03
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
   JSR   f4
   STA   g1
   LDA   g0

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$05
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
.dumpg@rot@8:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@8
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@9:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@9
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@10:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@10
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@11:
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
   BCC   .dumpg@rot@11
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@12:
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
   BCC   .dumpg@rot@12
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@13:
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
   BCC   .dumpg@rot@13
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
   BCC   .carry_inc@5
   INC   __local_mix__3
.carry_inc@5:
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

   ; prologue: 0 arg bytes, 1 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$02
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
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   f1
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   f2
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   f3
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   LDY   #$01
   STA   (SSP),Y
   LDA   #<e1
   INY
   STA   (SSP),Y
   LDA   #>e1
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $80
   JSR   mix
   JSR   f0
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   JSR   f1
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   JSR   f2
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   f3
   STA   $80
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   #<e1
   INY
   STA   (SSP),Y
   LDA   #>e1
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $80
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   STA   $80
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$03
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

w0:
   DC.W  $005B

l0:
   DC.L  $00000051

b0:
   DC.B  $51
   DS.B  2

e0:
   DC.B  $61
   DC.L  $0000004B
   DC.B  $05
   DC.W  $0026
   DC.B  $63

e1:
   DC.B  $3C
   DC.W  $004C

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
   STA   s1+1
   LDA   #$3C
   STA   g0
   LDA   #$01
   STA   g1
   LDA   #$46
   STA   g2
   LDA   #$6B
   STA   w1
   LDA   #$31
   STA   s0
   LDA   #$63
   STA   s1
   LDA   #$36
   STA   e2
   LDA   #$32
   STA   e2+1
   LDA   #$70
   STA   vg
   RTS
