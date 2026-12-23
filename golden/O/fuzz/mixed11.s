SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
b0	EQU	$2B
s0	EQU	$2E
e1	EQU	$2F
e2	EQU	$32
w0	EQU	$34
s1	EQU	$36
g1	EQU	$38
g0	EQU	$39
w1	EQU	$3A
__local_f1__t4_1	EQU	$80
__local_f2__compound_literal_2	EQU	$80
__local_f3__compound_literal_7	EQU	$80
__zpabi_f4__p0_0	EQU	$80
__zpabi_f6__p1_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f1__t4_0	EQU	$81
__local_f2__compound_literal_1	EQU	$81
__local_f3__compound_literal_6	EQU	$81
__zpabi_f4__p0_1	EQU	$81
__zpabi_f6__p1_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__local_f1__0	EQU	$82
__local_f6__p0_1	EQU	$82
__zpabi_f4__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f1__i3	EQU	$83
__local_f6__p0_0	EQU	$83
__zpabi_f4__p0_3	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f2__i5_1	EQU	$84
__local_f6__0	EQU	$84
__zpabi_f4__p1_0	EQU	$84
__local_dumpg__i	EQU	$85
__local_f2__i5_0	EQU	$85
__local_f6__1	EQU	$85
__zpabi_f4__p1_1	EQU	$85
__local_dumpg__1	EQU	$86
__local_f2__1	EQU	$86
__local_f2__2	EQU	$87
__local_f3__i6	EQU	$87
__local_dumpg__3	EQU	$88
__local_f4__2	EQU	$88
__local_dumpg__4	EQU	$89
__local_f4__3	EQU	$89
__local_f4__4	EQU	$8A
__local_mixw__v_1	EQU	$8A
__local_f4__5	EQU	$8B
__local_mix__1	EQU	$8D
__local_mix__2	EQU	$8E
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__t4_1,__local_f1__t4_0,__local_f1__0,__local_f1__i3 indirect=false in_cycle=false
; def f2 params= locals=__local_f2__compound_literal_2,__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__0,__local_f2__i5_1,__local_f2__i5_0,__local_f2__1,__local_f2__2 indirect=false in_cycle=false
; def f3 params= locals=__local_f3__compound_literal_7,__local_f3__compound_literal_6,__local_f3__v1_1,__local_f3__compound_literal_4,__local_f3__compound_literal_3,__local_f3__compound_literal_2,__local_f3__compound_literal_1,__local_f3__i6,__local_f3__v1_0 indirect=false in_cycle=false
; def f4 params=__zpabi_f4__p0_0,__zpabi_f4__p0_1,__zpabi_f4__p0_2,__zpabi_f4__p0_3,__zpabi_f4__p1_0,__zpabi_f4__p1_1 locals=__local_f4__0,__local_f4__1,__local_f4__2,__local_f4__3,__local_f4__4,__local_f4__5 indirect=false in_cycle=false nz=true
; def f5 params= locals= indirect=true in_cycle=false
; def f6 params=__zpabi_f6__p0_0,__zpabi_f6__p0_1,__zpabi_f6__p1_0,__zpabi_f6__p1_1 locals=__local_f6__p0_1,__local_f6__p0_0,__local_f6__0,__local_f6__1,__local_f6__2,__local_f6__3,__local_f6__addr_@33.v1,__local_f6__5 indirect=false in_cycle=false param_regs=A,X,, carry=true
; def main params= locals= indirect=false in_cycle=false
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
; call main -> f3
; call main -> f4
; call main -> f5
; call main -> f6
; call main -> mix
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item f3 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item f5 section=.text local=true zero=false
; item f6 section=.text local=false zero=false
; item f6@run3 section=.text local=true zero=false
; item f6@run2 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run5 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run6 section=.text local=true zero=false
; item main@run4 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; item e0 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item tab section=.rodata local=true zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f1 count=7 weights=2:8,3:2,4:16,6:2
; branches f2 count=5 weights=1:1,2:1,3:2
; branches f3 count=3 weights=0:1,1:1,2:2
; branches f4 count=4 weights=3:2
; branches f5 count=11 weights=6:8,7:16,8:1,9:2
; branches f6 count=1 weights=0:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$4E
; zp l0 size=4 at=auto def=true init=$32,$00,$00,$00 local=true
; zp b0 size=3 at=auto def=true init=$5E,$00,$00
; zp s0 size=1 at=auto def=true init=$01
; zp e1 size=3 at=auto def=true init=$19,$42,$00
; zp e2 size=2 at=auto def=true init=$25,$3F
; zp w0 size=2 at=auto def=true init=$39,$00 weight=147 local=true
; zp s1 size=2 at=auto def=true init=$04,$00 weight=83
; zp g1 size=1 at=auto def=true init=$66 weight=25 local=true
; zp g0 size=1 at=auto def=true init=$39 weight=18
; zp w1 size=2 at=auto def=true init=$0B,$00 weight=30
; runtime hargs_size=32 hargs_need=10
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f1:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+7,X
   STA   __local_f1__t4_0
   LDA   ae+6,X
   BNE   .carry_inc@0
   DEC   __local_f1__t4_0
.carry_inc@0:
   DEC   ae+6,X
   LDA   __local_f1__t4_0
   STA   ae+7,X
   LDY   #$00
   LDA   (__local_f1__0),Y
   STA   e2
   LDA   #$00
   STA   __local_f1__i3
.f1@rot@0:
   LDA   __local_f1__i3
   CMP   #$06
   BEQ   .loop@1_break
.jcmp_skip@0:
   LDA   g2
   AND   #$07
   ASL
   TAX
   LDA   e0+6
   STA   aw,X
   LDA   e0+7
   STA   aw+1,X
   LDA   __local_f1__i3
   CLC
   ADC   #$01
   BCC   .carry_inc@1
   INY
.carry_inc@1:
   STA   __local_f1__i3
   TYA
   AND   #$0F
   TAY
   BEQ   .f1@rot@0
   BNE   .jcmp_skip@0
.loop@1_break:
   LDA   ae+6
   STA   __local_f1__0
   LDA   ae+7
   STA   __local_f1__i3
   LDA   g2
   AND   #$07
   TAX
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_f1__0
   ROL   __local_f1__i3
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   e0+6
   CLC
   ADC   __local_f1__0
   STA   __local_f1__t4_0
   LDA   e0+7
   ADC   __local_f1__i3
   STA   __local_f1__t4_1
   LDY   #$03
   LDA   (FP),Y
   ORA   __local_f1__t4_0
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ORA   __local_f1__t4_1
   STA   (FP),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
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
   RTS

f2:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   SEC
   LDA   e0+7
   SBC   #$80
   BCC   .cond_else@0
   LDA   g2
   AND   #$0F
   TAX
   LDA   a0,X
   LSR
   LSR
   JMP   .cond_end@1
.cond_else@0:
   LDA   e1
   ADC   e2
.cond_end@1:
   STA   __local_f2__2
   AND   #$03
   STA   __local_f2__compound_literal_1
   ASL
   CLC
   ADC   __local_f2__compound_literal_1
   TAX
   LDA   w0
   EOR   #$FF
   TAY
   LDA   w0+1
   EOR   #$FF
   PHA
   LDA   #$E4
   SEC
   SBC   e0+6
   STA   __local_f2__compound_literal_1
   LDA   #$4D
   SBC   e0+7
   STA   __local_f2__compound_literal_2
   TYA
   ORA   __local_f2__compound_literal_1
   STA   __local_f2__compound_literal_1
   PLA
   ORA   __local_f2__compound_literal_2
   STA   __local_f2__compound_literal_2
   LDA   as+1,X
   EOR   __local_f2__compound_literal_1
   TAY
   LDA   as+2,X
   EOR   __local_f2__compound_literal_2
   STA   as+2,X
   TYA
   STA   as+1,X
   LDY   #$03
   LDA   (FP),Y
   AND   #$03
   STA   __local_f2__1
   INY
   LDA   (FP),Y
   LDA   #$FF
   STA   __local_f2__i5_0
   STA   __local_f2__i5_1
.loop@2_start:
   LDA   e2+1
   SEC
   SBC   e0+8
   CLC
   ADC   __local_f2__2
   AND   #$40
   BNE   .f2@reach@0
.if_end@4:
.if_end@2:
   INC   __local_f2__i5_0
   BNE   .inc_done@0
   INC   __local_f2__i5_1
.inc_done@0:
   LDA   __local_f2__i5_0
   CMP   #$02
   LDA   __local_f2__i5_1
   EOR   #$80
   SBC   #$80
   BCC   .loop@2_start
   LDA   g1
   AND   #$01
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDY   #$03
   LDA   (FP),Y
   PHA
   INY
   LDA   (FP),Y
   STA   __local_f2__compound_literal_2
   LDA   ae,X
   STA   e1
   PLA
   STA   e1+1
   LDA   __local_f2__compound_literal_2
   STA   e1+2

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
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
   RTS
.f2@reach@0:
   LDA   w0
   AND   #$03
   STA   __local_f2__compound_literal_1
   ASL
   CLC
   ADC   __local_f2__compound_literal_1
   TAX
   LDA   as+1,X
   TAY
   LDA   as+2,X
   PHA
   LDA   g1
   AND   #$03
   STA   __local_f2__compound_literal_1
   ASL
   CLC
   ADC   __local_f2__compound_literal_1
   TAX
   TYA
   STA   as+1,X
   PLA
   STA   as+2,X
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDY   #$03
   LDA   (FP),Y
   CLC
   ADC   ae+6,X
   PHA
   INY
   LDA   (FP),Y
   ADC   ae+7,X
   STA   __local_f2__compound_literal_2
   LDA   __local_f2__1
   ASL
   ASL
   TAX
   PLA
   STA   al,X
   LDA   __local_f2__compound_literal_2
   STA   al+1,X
   LDA   #$00
   STA   al+2,X
   STA   al+3,X
   LDA   g0
   BMI   .lb_skip@0
   JMP   .if_end@4
.lb_skip@0:

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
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
   RTS

f3:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   LDY   s1
   LDA   #$03
   STA   __local_f3__i6
.f3@rot@2:
   LDA   e0+6
   BNE   .carry_inc@2
   DEC   e0+7
.carry_inc@2:
   DEC   e0+6
   LDA   w1
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   STA   __local_f3__compound_literal_7
   LDA   aw+1,X
   STA   __local_f3__compound_literal_6
   INC   __local_f3__compound_literal_7
   BNE   .inc_done@1
   INC   __local_f3__compound_literal_6
.inc_done@1:
   LDA   __local_f3__compound_literal_7
   STA   aw,X
   LDA   __local_f3__compound_literal_6
   STA   aw+1,X
   DEC   __local_f3__i6
   BNE   .f3@rot@2
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   PHA
   LDX   #$00
   LDA   #$01
   STA   e0
   TXA
   STA   e0+1
   STA   e0+2
   STA   e0+4
   LDA   #$01
   STA   e0+3
   PLA
   STA   e0+5
   LDA   ae+1,X
   STA   e0+6
   LDA   ae+2,X
   STA   e0+7
   STY   e0+8

   ; epilogue
   CLC
   LDA   FP
   ADC   #$04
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
   RTS

f4:
   SUBROUTINE

   LDA   ae+17
   ORA   ae+9
   EOR   #$FF
   SEC
   ADC   ae+14
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BMI   .if_end@6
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
   LDA   aw+10
   STA   e1+1
   LDA   aw+11
   STA   e1+2
.if_end@6:
   LDA   e1+1
   STA   __local_f4__5
   LDA   e1+2
   STA   __local_f4__4
   LDA   w0
   STA   __local_f4__2
   LDA   w0+1
   STA   __local_f4__3
   LDX   #$05
.shift_loop@4:
   LSR   __local_f4__3
   ROR   __local_f4__2
   DEX
   BNE   .shift_loop@4
   AND   #$F8
   EOR   __local_f4__2
   STA   HARGS+2
   LDA   __local_f4__3
   STA   HARGS+3
   LDA   __local_f4__5
   STA   HARGS
   LDA   __local_f4__4
   STA   HARGS+1
   JSR   mul16
   LDA   __local_f4__5
   CLC
   ADC   HARGS+4
   STA   e1+1
   LDA   __local_f4__4
   ADC   HARGS+5
   STA   e1+2
   LDA   #$10
   RTS

f5:
   SUBROUTINE

   ; prologue: 5 arg bytes, 0 local bytes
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

   LDA   e1+1
   CLC
   ADC   #$0F
   STA   e1+1
   LDA   e1+2
   ADC   #$C3
   STA   e1+2
   STA   $80
   STA   HARGS+1
   LDA   e1+1
   STA   $81
   STA   HARGS
   LDA   #$E9
   STA   HARGS+2
   LDA   #$03
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   STA   $81
   LDA   HARGS+7
   STA   $80
   LDA   #$84
   EOR   $81
   STA   $83
   LDA   #$BE
   EOR   $80
   STA   $82
   LDA   e0+6
   STA   $81
   LDA   e0+7
   STA   $80
   LDA   $83
   CMP   $81
   LDA   $82
   SBC   $80
   BCC   .if_end@8
   LDA   e1+1
   ORA   e1+2
   BEQ   .if_else@10
   LDA   e1+1
   STA   $80
   LDA   e1+2
   ASL   $80
   ROL
   ASL   $80
   ROL
   STA   $81
   LDA   $80
   CMP   s1
   LDA   $81
   SBC   s1+1
   BVC   .jcmp_novf@6
   EOR   #$80
.jcmp_novf@6:
   BPL   .lb_skip@1
   JMP   .f5@reach@0
.lb_skip@1:
.if_else@12:
   LDA   w1
   AND   #$07
   TAX
   LDA   #$02
   STA   a1,X
   BNE   .if_end@9
.if_else@10:
   LDA   w0
   STA   w1
   LDA   w0+1
   STA   w1+1
.if_end@9:
.if_end@8:
   LDA   #$06
   STA   $87
   LDY   #$01
   LDA   #$00
   STA   $86
.f5@rot@4:
   LDA   s1
   ORA   s1+1
   BNE   .loop@13_break
   LDA   #$05
   STA   $86
   LDA   #$00
   STA   $85
.f5@rot@3:
   LDA   w0
   CLC
   ADC   #$E7
   STA   $83
   LDA   w0+1
   ADC   #$8A
   LSR
   ROR   $83
   LSR
   ROR   $83
   LSR
   STA   $84
   ROR   $83
   LDA   w0
   AND   #$1F
   EOR   $83
   STA   $82
   LDA   $84
   STA   $81
   LDA   g2
   AND   #$07
   ASL
   TAX
   LDA   $82
   STA   aw,X
   LDA   $81
   STA   aw+1,X
   LDA   $86
   SEC
   SBC   #$01
   STA   $86
   BCS   .loop@14_start
   DEC   $85
.loop@14_start:
   ORA   $85
   BNE   .f5@rot@3
   LDA   $87
   SEC
   SBC   #$01
   STA   $87
   BCS   .loop@13_start
   DEY
.loop@13_start:
   CMP   #$FF
   TYA
   SBC   #$00
   BCS   .f5@rot@4
.loop@13_break:
   LDA   e0+1
   SEC
   SBC   #$01
   STA   e0+1
   LDA   e0+2
   SBC   #$00
   STA   e0+2
   LDA   e0+3
   SBC   #$00
   STA   e0+3
   BCS   .carry_inc@6
   DEC   e0+4
.carry_inc@6:
   LDA   $86

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$07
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
.f5@reach@0:
   LDA   g1
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAY
   LDA   g1
   AND   #$07
   ASL
   TAX
   LDA   as+1,Y
   ORA   aw,X
   STA   $81
   LDA   as+2,Y
   ORA   aw+1,X
   STA   as+2,Y
   LDA   $81
   STA   as+1,Y
   LDA   g2
   AND   #$07
   TAX
   LDA   g0
   ORA   a1,X
   AND   #$03
   TAX
   LDA   tab,X
   STA   $82
   LDA   tab+4,X
   STA   $83
   LDA   g0
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as+1,X
   CLC
   ADC   #$01
   STA   $81
   LDA   as+2,X
   ADC   #$00
   STA   $80
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   $82
   STA   DPTR
   LDA   $83
   STA   DPTR+1
   JSR   icall
   JMP   .if_end@9

f6:
   SUBROUTINE

   STX   __local_f6__p0_1
   EOR   #$FF
   SEC
   ADC   #$FF
   TAY
   LDA   #$7F
   SBC   __local_f6__p0_1
   PHA
   LDA   g2
   AND   #$07
   ASL
   TAX
   TYA
   CLC
   ADC   aw,X
   STA   __local_f6__1
   PLA
   ADC   aw+1,X
   TAY
   LDA   e1+1
   AND   #$FA
   STA   __local_f6__p0_1
   LDA   e1+2
   AND   #$C8
   STA   __local_f6__p0_0
   LDA   #$FF
   ORA   __local_f6__p0_1
   CLC
   ADC   __local_f6__1
   PHA
   TYA
   ADC   __local_f6__p0_0
   STA   __local_f6__0
   LDA   g2
   AND   #$03
   STA   __local_f6__p0_0
   ASL
   CLC
   ADC   __local_f6__p0_0
   TAX
   PLA
   STA   as+1,X
   LDA   __local_f6__0
   STA   as+2,X
   LDA   g0
   JSR   f6@run2
   STA   w0
   LDA   aw+1,X
   STA   w0+1
   LDX   #$09
.copy@15:
   DEX
   BNE   .copy@15
   JSR   f6@run3
   CLC
   SBC   e0+6
   LDA   ae+7,X
   SBC   e0+7
   RTS

f6@run3:
   SUBROUTINE

   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+6,X
   RTS

f6@run2:
   SUBROUTINE

   AND   #$07
   ASL
   TAX
   LDA   aw,X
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
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@5:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@5
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@6:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@6
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@7:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@7
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@8:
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
   BCC   .dumpg@rot@8
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@9:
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
   BCC   .dumpg@rot@9
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@10:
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
   BCC   .dumpg@rot@10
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
   BCC   .carry_inc@7
   INC   __local_mix__3
.carry_inc@7:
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
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f0
   LDA   g1
   JSR   f6@run2
   STA   $87
   LDA   aw+1,X
   STA   $86
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f1
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   w0
   LDY   #$01
   STA   (SSP),Y
   LDA   w0+1
   INY
   STA   (SSP),Y
   JSR   f2
   JSR   dumpg
   LDA   s1
   STA   $87
   LDA   s1+1
   STA   $86
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f3
   JSR   dumpg
   LDA   aw+10
   STA   __zpabi_f4__p0_0
   LDA   aw+11
   STA   __zpabi_f4__p0_1
   LDA   as+7
   STA   __zpabi_f4__p0_2
   LDA   as+8
   STA   __zpabi_f4__p0_3
   LDA   w0
   JSR   main@run1
   JSR   mix
   LDA   s1
   STA   $88
   LDA   s1+1
   STA   $87
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   $86
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $88
   LDY   #$01
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   #<g0
   INY
   STA   (SSP),Y
   LDA   #>g0
   INY
   STA   (SSP),Y
   JSR   f5
   STA   $86
   JSR   mix
   LDA   g0
   JSR   f6@run2
   STA   $89
   LDA   aw+1,X
   STA   $88
   JSR   main@run6
   LDA   $89
   EOR   $86
   STA   $86
   LDA   $88
   EOR   $87
   TAX
   JSR   main@run4
   JSR   f6
   LDA   #$00
   ROL
   STA   $86
   JSR   mix
   JSR   dumpg
   JSR   main@run0
   LDA   w1
   SEC
   SBC   $87
   STA   $87
   LDA   w1+1
   SBC   $86
   STA   $86
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f1
   JSR   dumpg
   JSR   main@run6
   LDA   $86
   SEC
   SBC   #$FF
   STA   $86
   BCS   .carry_inc@8
   DEC   $87
.carry_inc@8:
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $86
   LDY   #$01
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   JSR   f2
   JSR   main@run0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $87
   LDY   #$01
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f3
   LDA   w0
   STA   __zpabi_f4__p0_0
   LDA   w0+1
   STA   __zpabi_f4__p0_1
   JSR   f6@run3
   STA   __zpabi_f4__p0_2
   LDA   ae+7,X
   STA   __zpabi_f4__p0_3
   LDA   g2
   JSR   main@run1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$29
   LDY   #$01
   STA   (SSP),Y
   LDA   #$FB
   INY
   STA   (SSP),Y
   LDA   #$93
   INY
   STA   (SSP),Y
   LDA   #<g0
   INY
   STA   (SSP),Y
   LDA   #>g0
   INY
   STA   (SSP),Y
   JSR   f5
   STA   $86
   JSR   mix
   LDA   w0
   STA   $86
   LDX   w0+1
   JSR   main@run4
   JSR   f6
   LDA   #$00
   ROL
   STA   $86
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   STA   $86
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $86
   RTS

main@run6:
   SUBROUTINE

   LDA   e1+1
   STA   $86
   LDA   e1+2
   STA   $87
   RTS

main@run4:
   SUBROUTINE

   LDA   s1
   STA   __zpabi_f6__p1_0
   LDA   s1+1
   STA   __zpabi_f6__p1_1
   LDA   $86
   RTS

main@run1:
   SUBROUTINE

   JSR   f6@run2
   STA   $87
   STA   __zpabi_f4__p1_0
   LDA   aw+1,X
   STA   $86
   STA   __zpabi_f4__p1_1
   JSR   f4
   STA   $86
   RTS

main@run0:
   SUBROUTINE

   LDA   g1
   AND   #$03
   STA   $87
   ASL
   CLC
   ADC   $87
   TAX
   LDA   as+1,X
   STA   $87
   LDA   as+2,X
   STA   $86
   RTS

e0:
   DC.B  $4C
   DC.L  $00000003
   DC.B  $63
   DC.W  $003B
   DC.B  $29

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

tab:
   DC.B  <f0
   DC.B  <f1
   DC.B  <f2
   DC.B  <f3
   DC.B  >f0
   DC.B  >f1
   DC.B  >f2
   DC.B  >f3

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
   STA   e1+2
   LDA   #$39
   STA   g0
   STA   w0
   LDA   #$66
   STA   g1
   LDA   #$4E
   STA   g2
   LDA   #$0B
   STA   w1
   LDA   #$32
   STA   l0
   LDA   #$5E
   STA   b0
   LDA   #$01
   STA   s0
   LDA   #$04
   STA   s1
   LDA   #$19
   STA   e1
   LDA   #$42
   STA   e1+1
   LDA   #$25
   STA   e2
   LDA   #$3F
   STA   e2+1
   RTS
