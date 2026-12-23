SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
w1	EQU	$27
l0	EQU	$29
s1	EQU	$2D
e0	EQU	$2F
e2	EQU	$38
q0	EQU	$3A
vg	EQU	$42
s0	EQU	$43
g2	EQU	$44
g0	EQU	$45
w0	EQU	$46
__local_f0__0	EQU	$80
__local_f1__0	EQU	$80
__local_f2__0	EQU	$80
__local_f3__compound_literal_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f0__1	EQU	$81
__local_f1__i5_1	EQU	$81
__local_f3__t12	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__local_f0__2	EQU	$82
__local_f1__i5_0	EQU	$82
__local_f3__i7_1	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f0__i2	EQU	$83
__local_f3__compound_literal_1	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f0__addr_@2.v0	EQU	$84
__local_f3__p1	EQU	$84
__local_dumpg__i	EQU	$85
__local_dumpg__1	EQU	$86
__local_f3__1	EQU	$86
__local_f3__2	EQU	$87
__local_dumpg__3	EQU	$88
__local_dumpg__4	EQU	$89
__local_f3__i9	EQU	$8A
__local_mixw__v_1	EQU	$8A
__local_f3__5	EQU	$8B
__local_f3__q_0	EQU	$8C
__local_f3__q_1	EQU	$8D
__local_mix__1	EQU	$8D
__local_f3__addr_@23.v1	EQU	$8E
__local_mix__2	EQU	$8E
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__i2,__local_f0__addr_@2.v0 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__i5_1,__local_f1__i5_0,__local_f1__i3 indirect=false in_cycle=false
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__compound_literal indirect=false in_cycle=false
; def f3 params= locals=__local_f3__compound_literal_0,__local_f3__t12,__local_f3__i7_1,__local_f3__compound_literal_1,__local_f3__p1,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__i9,__local_f3__5,__local_f3__q_0,__local_f3__q_1,__local_f3__addr_@23.v1,__local_f3__7,__local_f3__8 indirect=false in_cycle=false
; def f4 params= locals= indirect=true in_cycle=true
; def f5 params= locals= indirect=false in_cycle=true
; def f6 params= locals= indirect=false in_cycle=true
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f4 -> f4
; call f5 -> f5
; call f6 -> f5
; call f6 -> f6
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> f4
; call main -> f5
; call main -> f6
; call main -> mix
; call main -> mixl
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f5 section=.text local=true zero=false
; item f6 section=.text local=true zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run0 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item b0 section=.data local=false zero=false
; item e1 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item tab section=.rodata local=true zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=8 weights=3:2,5:1,6:1,7:2
; branches f1 count=8 weights=0:2,5:1,6:1,7:2
; branches f2 count=1 weights=0:2
; branches f3 count=25 weights=0:1,1:1,2:2,3:1,4:2,5:1,6:1,7:1,8:1,9:1,10:1,11:1,12:2,13:2,14:1,15:1,16:1,17:16,18:1,19:1,21:1,22:1,23:16,24:16
; branches f4 count=10 weights=4:1,5:16,7:2
; branches f5 count=4 weights=1:8,2:16,3:2
; branches f6 count=8 weights=3:2,5:1,6:2,7:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; branches main count=1 weights=0:2
; zp g1 size=1 at=auto def=true init=$3F
; zp w1 size=2 at=auto def=true init=$0F,$00 local=true
; zp l0 size=4 at=auto def=true init=$56,$00,$00,$00
; zp s1 size=2 at=auto def=true init=$40,$00
; zp e0 size=9 at=auto def=true init=$60,$3F,$00,$00,$00,$1B,$5B,$00,$26 local=true
; zp e2 size=2 at=auto def=true init=$33,$44 local=true
; zp q0 size=8 at=auto def=true init=$49,$00,$00,$00,$00,$00,$00,$00 local=true
; zp vg size=1 at=auto def=true init=$4C weight=121 local=true
; zp s0 size=1 at=auto def=true init=$5E weight=101 local=true
; zp g2 size=1 at=auto def=true init=$25 weight=76 local=true
; zp g0 size=1 at=auto def=true init=$19 weight=45 local=true
; zp w0 size=2 at=auto def=true init=$19,$00 weight=36 local=true
; runtime hargs_size=32 hargs_need=17
; soft_stack
; @zp-link-meta-end

f0:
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

   LDA   e2+1
   ORA   e0+8
   STA   __local_f0__addr_@2.v0
   LDA   #<__local_f0__addr_@2.v0
   STA   __local_f0__2
   LDA   g0
   EOR   e2+1
   AND   #$04
   BNE   .f0@jthread@0
   LDA   g0
   BEQ   .if_else@3
.f0@jthread@0:
   LDA   vg
   AND   __local_f0__addr_@2.v0
   STA   __local_f0__addr_@2.v0
   JMP   .if_end@2
.if_else@3:
   LDY   #$05
   LDA   (FP),Y
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae,X
   SEC
   SBC   e2+1
   SEC
   SBC   a1+6
   CMP   #$FF
   BCS   .if_end@6
   INC   g0
.if_end@6:
   LDA   __local_f0__addr_@2.v0
   AND   #$01
   STA   __local_f0__1
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f0__1
   CLC
   ADC   #<ae
   STA   __local_f0__1
   LDA   #>ae
   ADC   #$00
   STA   __local_f0__2
   LDX   #$09
.copy@7:
   DEX
   TXA
   TAY
   LDA   (__local_f0__1),Y
   STA   e0,X
   TXA
   BNE   .copy@7
.if_end@2:
   LDA   #$00
   STA   __local_f0__i2
.loop@0_start:
   LDA   __local_f0__i2
   CMP   #$03
   BCS   .loop@0_break
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__1
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__1+1
   LDY   #$01
   LDA   (__local_f0__1),Y
   CLC
   ADC   #$01
   STA   (__local_f0__1),Y
   LDA   e0+5
   STA   __local_f0__1
   LDA   __local_f0__addr_@2.v0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   e0+5
   CMP   ae+5,X
   BNE   .if_else@9
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__0+1
   DEY
   LDA   (__local_f0__0),Y
   CMP   #$10
   BNE   .cond_else@10
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__0+1
   LDA   (__local_f0__0),Y
   JMP   .cond_end@11
.if_else@9:
   INC   e0
.if_end@8:
   INC   __local_f0__i2
   JMP   .loop@0_start
.loop@0_break:
   LDA   vg
   CLC
   ADC   ae+8
   TAY
   LDA   __local_f0__i2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   EOR   ae+8,X
   LSR
   LSR
   LSR
   TAY
   LDA   __local_f0__addr_@2.v0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   STA   ae+8,X
   LDA   __local_f0__i2
   LDX   #$03

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.cond_else@10:
   LDA   #$10
.cond_end@11:
   ASL
   CMP   as
   BCS   .if_end@8
   LDX   e2+1
   LDA   e2

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$05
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

f1:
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

   LDA   #<(ae+9)
   STA   __local_f1__i5_1
   LDX   #$09
.copy@13:
   DEX
   LDA   ae+9,X
   STA   e0,X
   TXA
   BNE   .copy@13
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   LDY   #$00
   LDA   (__local_f1__0),Y
   AND   #$0F
   BEQ   .case@3
   CMP   #$01
   BEQ   .case@4
   CMP   #$02
   BEQ   .case@5
   BNE   .switch@2_break
.case@3:
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   e0+5
   STA   ae+5,X
   JMP   .switch@2_break
.case@4:
   LDA   e1+1
   STA   e0+6
   LDA   e1+2
   STA   e0+7
.case@5:
   LDX   e2+1
   LDA   e2

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$05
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
.switch@2_break:
   LDA   #$07
   STA   __local_f1__i5_0
   LDA   #$00
   STA   __local_f1__i5_1
.f1@rot@0:
   DEC   g2
   LDA   g2
   CLC
   ADC   #$83
   CMP   #$7F
   BCS   .if_end@14
   LDA   #$00
   STA   e0+8
.if_end@14:
   LDA   __local_f1__i5_0
   SEC
   SBC   #$01
   STA   __local_f1__i5_0
   BCS   .loop@6_start
   DEC   __local_f1__i5_1
.loop@6_start:
   ORA   __local_f1__i5_1
   BNE   .f1@rot@0
   LDX   e2+1
   LDA   e2

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f2:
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

   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f2__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f2__0+1
   LDY   #$00
   LDA   (__local_f2__0),Y
   TAY
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   STA   ae+5,X
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+8,X
   PHA
   LDY   #$05
   LDA   (FP),Y
   AND   #$07
   TAX
   PLA
   AND   a1,X
   CLC
   ADC   #$01
   TAY
   LDA   #$01
   ADC   #$00
   PHA
   LDA   vg
   AND   #$07
   ASL
   TAX
   TYA
   STA   aw,X
   PLA
   STA   aw+1,X
   LDX   #$04
.f2@rot@1:
   DEX
   BNE   .f2@rot@1
   LDY   #$05
   LDA   (FP),Y
   STA   ae+9
   LDA   as,X
   ORA   #$07
   TAX
   LDA   #$96

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f3:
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

   LDA   a0+8
   STA   __local_f3__5
   LDA   #$03
   STA   __local_f3__compound_literal_1
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__compound_literal_0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__compound_literal_0+1
   LDY   #$00
   LDA   (__local_f3__compound_literal_0),Y
   DEY
   STA   __local_f3__addr_@23.v1
   STY   __local_f3__addr_@23.v1+1
   LDA   #$7F
   STA   __local_f3__addr_@23.v1+2
   LDA   #<__local_f3__addr_@23.v1
   STA   __local_f3__q_0
   LDA   #>__local_f3__addr_@23.v1
   STA   __local_f3__q_1
   LDA   __local_f3__5
   STA   e0+8
   LDA   #$FE
   STA   __local_f3__p1
   LDA   #$00
   STA   __local_f3__i7_1
.f3@rot@2:
   LDA   __local_f3__addr_@23.v1
   STA   __local_f3__t12
   LDA   g0
   STA   HARGS
   LDA   #$56
   STA   HARGS+1
   JSR   mul8
   LDA   __local_f3__t12
   SEC
   SBC   HARGS+2
   CMP   __local_f3__5
   BCS   .if_else@16
   LDA   vg
   STA   __local_f3__5
   LDA   vg
   AND   #$03
   STA   __local_f3__t12
   ASL
   CLC
   ADC   __local_f3__t12
   TAX
   LDA   as,X
   CLC
   ADC   g1
   STA   __local_f3__t12
   LDY   #$03
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   DEY
   STA   (FP),Y
   JMP   .if_end@15
.if_else@16:
   LDA   g2
   AND   #$0F
   TAX
   LDA   #$10
   STA   a0,X
.if_end@15:
   INC   __local_f3__p1
   BNE   .loop@8_start
   INC   __local_f3__i7_1
.loop@8_start:
   LDA   __local_f3__p1
   CMP   #$04
   LDA   __local_f3__i7_1
   SBC   #$01
   BCC   .f3@rot@2
   LDA   #$FD
   STA   __local_f3__i9
   LDY   #$05
   LDA   (FP),Y
   STA   __local_f3__p1
.loop@9_start:
   LDA   __local_f3__i9
   BNE   .f3@reach@1
.loop@9_break:
   LDA   __local_f3__p1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   #$C4
   STA   ae,X
   LDX   __local_f3__compound_literal_1
   LDA   __local_f3__5

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.case@11:
   LDA   e2
   PHA
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__compound_literal_0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__compound_literal_0+1
   LDY   #$00
   LDA   (__local_f3__compound_literal_0),Y
   STA   e2
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__compound_literal_0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__compound_literal_0+1
   PLA
   STA   (__local_f3__compound_literal_0),Y
   JMP   .switch@10_break
.f3@reach@1:
   CMP   #$01
   BEQ   .case@11
   CMP   #$02
   BNE   .f3@reach@2
.case@12:
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+1,X
   TAY
   LDA   ae+2,X
   PHA
   LDA   ae+3,X
   STA   __local_f3__2
   LDA   ae+4,X
   STA   __local_f3__1
   LDA   e0+3
   STA   __local_f3__t12
   LDA   e0+1
   STA   ae+1,X
   LDA   e0+2
   STA   ae+2,X
   LDA   e0+3
   STA   ae+3,X
   LDA   e0+4
   STA   ae+4,X
   TYA
   STA   e0+1
   PLA
   STA   e0+2
   LDA   __local_f3__2
   STA   e0+3
   LDA   __local_f3__1
   STA   e0+4
   JMP   .switch@10_break
.f3@reach@2:
   CMP   #$03
   BEQ   .case@13
   CMP   #$04
   BEQ   .case@14
   CMP   #$05
   BEQ   .case@15
   CMP   #$06
   BEQ   .case@16
   BNE   .default@17
.case@13:
   LDA   #<e1
   STA   __local_f3__q_0
   LDA   #>e1
   STA   __local_f3__q_1
   JMP   .switch@10_break
.case@14:
   LDA   vg
   STA   __local_f3__i7_1
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__compound_literal_0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__compound_literal_0+1
   LDY   #$00
   LDA   (__local_f3__compound_literal_0),Y
   STA   __local_f3__t12
   LDA   w0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   __local_f3__t12
   CLC
   ADC   ae,X
   ORA   __local_f3__i7_1
   STA   vg
   JMP   .switch@10_break
.case@15:
   LDA   s0
   STA   e0+5
   LDA   w1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   STA   s0
   JMP   .switch@10_break
.case@16:
   LDA   __local_f3__5
   ASL
   LDA   #$00
   ROL
   STA   e1
.default@17:
   INC   __local_f3__p1
.switch@10_break:
   LDA   __local_f3__p1
   AND   #$0F
   BNE   .f3@reach@0
.case@19:
   LDA   s0
   TAY
   LDA   w0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   STA   s0
   TYA
   STA   ae+5,X
   LDA   #$FF
   LDX   g0

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.case@20:
   LDY   #$00
   LDA   (__local_f3__q_0),Y
   STA   __local_f3__i7_1
   LDA   e0+6
   EOR   w1
   STA   __local_f3__t12
   LDA   e0+7
   EOR   w1+1
   LDX   __local_f3__t12
   STX   e1+1
   LDX   __local_f3__i7_1
   STX   e1
   STA   e1+2
   JMP   .switch@18_break
.case@21:
   LDA   __local_f3__compound_literal_1
   CLC
   ADC   #$AD
   STA   __local_f3__compound_literal_1
   JMP   .switch@18_break
.f3@reach@0:
   CMP   #$02
   BEQ   .case@20
   CMP   #$03
   BEQ   .case@21
   CMP   #$04
   BNE   .f3@reach@3
.case@22:
   LDA   vg
   AND   g2
   STA   e0+6
   LDA   #$00
   STA   e0+7
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAY
   LDA   ae+8,Y
   STA   __local_f3__t12
   LDA   e0+5
   SEC
   SBC   e0+5
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .cond_else@19
   LDA   ae
   EOR   g1
   STA   __local_f3__compound_literal_0
   JMP   .cond_end@20
.cond_else@19:
   LDA   __local_f3__addr_@23.v1
   LDX   #$FF
   SEC
.div_loop@1:
   INX
   SBC   #$B9
   BCS   .div_loop@1
   STX   __local_f3__compound_literal_0
.cond_end@20:
   LDA   __local_f3__t12
   SEC
   SBC   __local_f3__compound_literal_0
   STA   ae+8,Y
   JMP   .switch@18_break
.f3@reach@3:
   CMP   #$05
   BEQ   .case@23
   CMP   #$06
   BEQ   .case@24
   CMP   #$07
   BEQ   .case@25
   CMP   #$08
   BEQ   .case@26
   JMP   .default@27
.case@23:
   LDA   e0+5
   CMP   s0
   BEQ   .if_else@22
   LDA   __local_f3__i9
   SEC
   SBC   e2+1
   STA   e0+5
   JMP   .switch@18_break
.if_else@22:
   LDA   e2
   STA   __local_f3__5
   LDA   e2+1
   STA   __local_f3__compound_literal_1
   JMP   .switch@18_break
.case@24:
   LDA   __local_f3__p1
   AND   #$80
   STA   __local_f3__p1
   JMP   .switch@18_break
.case@25:
   LDA   ae+14
   STA   s0
   LDX   e2+1
   LDA   e2

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.case@26:
   LDX   #$07
.f3@reroll@0:
   LDA   q0,X
   STA   HARGS,X
   DEX
   BPL   .f3@reroll@0
   LDA   #$79
   STA   HARGS+8
   LDA   #$56
   STA   HARGS+9
   LDA   #$34
   STA   HARGS+10
   LDA   #$12
   STA   HARGS+11
   LDA   #$00
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDX   #$07
.f3@reroll@1:
   LDA   HARGS+16,X
   STA   q0,X
   DEX
   BPL   .f3@reroll@1
.default@27:
   LDA   vg
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   s0
   STA   ae+5,X
.switch@18_break:
   INC   __local_f3__i9
   JMP   .loop@9_start

f4:
   SUBROUTINE

   ; prologue: 4 arg bytes, 0 local bytes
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

   LDA   e0
   STA   $80
   INY
   LDA   (FP),Y
   BNE   .if_end@23
   LDA   $80
   AND   #$80
   BEQ   .cmp_end@2
   LDA   #$01
.cmp_end@2:

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$06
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
.if_end@23:
   LDY   #$05
   LDA   (FP),Y
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   SEC
   SBC   e1
   BVC   .jcmp_novf@3
   EOR   #$80
.jcmp_novf@3:
   BPL   .if_end@24
   DEY
   LDA   (FP),Y
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   #$FE
   CLC
   ADC   as,X
   AND   #$03
   TAX
   LDA   tab,X
   STA   $80
   LDA   tab+4,X
   STA   $81
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   $80
   STA   DPTR
   LDA   $81
   STA   DPTR+1
   JSR   icall
.if_end@24:
   LDA   #$00
   STA   $84
.f4@rot@3:
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   STA   $81
   LDA   aw+1,X
   STA   $80
   LDA   g1
   AND   #$07
   TAX
   LDA   w0
   STA   $82
   LDA   w0+1
   STA   $83
   CPX   #$00
   BEQ   .shift_done@5
.shift_loop@4:
   LSR   $83
   ROR   $82
   DEX
   BNE   .shift_loop@4
.shift_done@5:
   LDA   $81
   ORA   $82
   STA   $81
   LDA   $80
   ORA   $83
   ORA   $81
   BEQ   .loop@28_break
   INC   $84
   LDA   $84
   CMP   #$03
   BCC   .f4@rot@3
.loop@28_break:
   LDA   #$00
   STA   s1
   STA   s1+1
   LDY   #$03
   LDA   (FP),Y
   ORA   #$8E
   STA   $82
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $81
   LDA   e0+8
   SEC
   SBC   $84
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $81
   LDY   #$01
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   #$02
   INY
   STA   (SSP),Y
   JSR   f4
   LDA   ae
   LDY   #$03
   CMP   (FP),Y
   BEQ   .cmp_true@6
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$06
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

f5:
   SUBROUTINE

   ; prologue: 4 arg bytes, 4 local bytes
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$05
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   e0+6
   STA   $83
   LDA   e0+7
   STA   $82
   LDY   #$09
   LDA   (FP),Y
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   STA   $81
   LDA   aw+1,X
   STA   $80
   LDA   $81
   CLC
   ADC   w0
   STA   $81
   LDA   $80
   ADC   w0+1
   STA   $80
   LDA   $83
   LDY   #$01
   STA   (FP),Y
   LDA   $82
   INY
   STA   (FP),Y
   LDA   $81
   INY
   STA   (FP),Y
   LDA   $80
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   BNE   .if_end@29
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$02
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$04
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS
.if_end@29:
   LDA   vg
   SEC
   SBC   #$01
   STA   vg
   LDA   #$07
   STA   $89
.loop@29_start:
   LDA   #$04
   STA   $88
   LDA   #$00
   STA   $87
   STA   $86
   STA   $85
   STA   $84
   STA   $83
   STA   $82
   STA   $81
.f5@rot@4:
   LDA   $88
   SEC
   SBC   #$01
   STA   $88
   LDA   $87
   SBC   #$00
   STA   $87
   LDA   $86
   SBC   #$00
   STA   $86
   LDA   $85
   SBC   #$00
   STA   $85
   LDA   $84
   SBC   #$00
   STA   $84
   LDA   $83
   SBC   #$00
   STA   $83
   LDA   $82
   SBC   #$00
   STA   $82
   BCS   .carry_inc@1
   DEC   $81
.carry_inc@1:
   LDA   vg
   AND   #$07
   TAX
   LDA   a1,X
   ORA   #$FE
   STA   a1,X
   LDA   $88
   ORA   $87
   ORA   $86
   ORA   $85
   ORA   $84
   ORA   $83
   ORA   $82
   ORA   $81
   BNE   .f5@rot@4
   DEC   $89
   BPL   .loop@29_start
   LDA   g0
   STA   e0+8
   LDY   #$09
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $83
   LDA   ae+5
   STA   $82
   CLC
   LDA   FP
   ADC   #$01
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f5
   DEC   e2
   LDY   #$07
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$02
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$03
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y
   LDY   #$04
   LDA   (FP),Y
   DEY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f6:
   SUBROUTINE

   ; prologue: 1 arg bytes, 4 local bytes
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$05
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   INY
   LDA   (FP),Y
   BNE   .if_end@30
   LDA   e0+1
   STA   $83
   LDA   e0+2
   STA   $82
   LDA   e0+3
   STA   $81
   LDA   e0+4
   STA   $80
   LDA   $83
   AND   l0
   STA   $87
   LDA   $82
   AND   l0+1
   STA   $86
   LDA   $81
   AND   l0+2
   STA   $85
   LDA   $80
   AND   l0+3
   STA   $84
   LDA   g2
   AND   #$03
   ASL
   ASL
   TAX
   LDA   al,X
   CLC
   ADC   $87
   STA   HARGS+8
   LDA   al+1,X
   ADC   $86
   STA   HARGS+9
   LDA   al+2,X
   ADC   $85
   STA   HARGS+10
   LDA   al+3,X
   ADC   $84
   STA   HARGS+11

   ; epilogue
   CLC
   LDA   FP
   ADC   #$07
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS
.if_end@30:
   LDA   vg
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   STA   $81
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   STA   $80
   EOR   #$FF
   SEC
   ADC   $81
   BVC   .jcmp_novf@8
   EOR   #$80
.jcmp_novf@8:
   BMI   .if_end@31
   LDX   #$09
.copy@32:
   DEX
   LDA   e0,X
   STA   $80
   STA   e0,X
   TXA
   BNE   .copy@32
   LDA   e2
   LDY   #$07
   CMP   (FP),Y
   BNE   .if_end@33
   LDA   b0
   STA   $82
   STA   e0+1
   TXA
   STA   e0+2
   STA   e0+3
   STA   e0+4
.if_end@33:
.if_end@31:
   LDA   #$05
   STA   $80
   LDX   #$00
.f6@rot@5:
   LDA   $80
   SEC
   SBC   #$01
   STA   $80
   BCS   .carry_inc@2
   DEX
.carry_inc@2:
   LDA   g2
   SEC
   SBC   g2
   STA   g2
   TXA
   BPL   .f6@rot@5
   CLC
   LDA   FP
   ADC   #$01
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$80
   INY
   STA   (SSP),Y
   JSR   f5
   LDY   #$07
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
   JSR   f6
   LDX   #$03
.f6@reroll@0:
   LDA   HARGS+8,X
   STA   l0,X
   DEX
   BPL   .f6@reroll@0
   LDA   w0
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as,X
   LSR
   LSR
   LSR
   STA   $81
   LDA   g1
   AND   e2+1
   EOR   #$FF
   SEC
   ADC   $81
   STA   $82
   LDA   g0
   LSR
   LSR
   STA   $81
   ASL
   CLC
   ADC   $81
   EOR   $82
   STA   g0
   LDA   e0+1
   STA   $80
   LDA   e0+2
   STA   $81
   LDA   e0+3
   STA   $82
   LDA   e0+4
   ASL   $80
   ROL   $81
   ROL   $82
   ROL
   ASL   $80
   ROL   $81
   ROL   $82
   ROL
   STA   $83
   LDA   l0
   CLC
   ADC   $80
   STA   HARGS+8
   LDA   l0+1
   ADC   $81
   STA   HARGS+9
   LDA   l0+2
   ADC   $82
   STA   HARGS+10
   LDA   l0+3
   ADC   $83
   STA   HARGS+11

   ; epilogue
   CLC
   LDA   FP
   ADC   #$07
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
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
.dumpg@rot@6:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@6
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@7:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@7
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@8:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@8
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@9:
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
   BCC   .dumpg@rot@9
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@10:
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
   BCC   .dumpg@rot@10
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@11:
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
   BCC   .dumpg@rot@11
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

   ; prologue: 0 arg bytes, 9 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0A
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

   LDA   g0
   EOR   #$80
   STA   $86
   LDA   g1
   SEC
   SBC   ae+8
   STA   $85
   LDA   g1
   AND   #$07
   TAX
   LDA   a1,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $86
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f0
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   LDA   e2
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   e2+1
   DEY
   STA   (SSP),Y
   JSR   f1
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   LDA   g0
   AND   #$07
   TAX
   LDA   a1,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f2
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDA   g1
   INY
   STA   (SSP),Y
   JSR   f3
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   LDA   g2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   $87
   LDA   e0+8
   LDX   #$FF
   SEC
.div_loop@9:
   INX
   SBC   #$03
   BCS   .div_loop@9
   STX   $86
   LDA   e0
   STA   $85
   LDA   vg
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   $85
   CLC
   ADC   ae+8,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $84
   JSR   mix
   CLC
   LDA   FP
   ADC   #$02
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   s0
   INY
   STA   (SSP),Y
   JSR   f5
   LDY   #$02
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   LDY   #$04
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   LDY   #$01
   STA   (SSP),Y
   JSR   f6
   LDA   HARGS+8
   STA   __zpabi_mixl__v_0
   LDA   HARGS+9
   STA   __zpabi_mixl__v_1
   LDA   HARGS+10
   STA   __zpabi_mixl__v_2
   LDA   HARGS+11
   STA   __zpabi_mixl__v_3
   JSR   mixl
   LDA   e2
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   e2+1
   DEY
   STA   (SSP),Y
   JSR   f0
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   LDA   e0+8
   STA   $85
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   $85
   CLC
   ADC   ae+8,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   LDA   w1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   #$10
   SEC
   SBC   ae+8,X
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f2
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   LDA   #$1A
   ORA   e0
   STA   $84
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   e2
   LDY   #$01
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f3
   STA   $84
   STX   $C0
   JSR   mix
   LDA   $C0
   JSR   mix
   JSR   dumpg
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae,X
   STA   $85
   LDA   s1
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
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $84
   JSR   mix
   JSR   dumpg
   LDA   vg
   STA   $86
   CLC
   LDA   FP
   ADC   #$06
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   LDY   #$01
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f5
   LDY   #$06
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   LDY   #$08
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   TAX
   LDA   $85
   JSR   mixw
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   LDY   #$01
   STA   (SSP),Y
   JSR   f6
   LDA   HARGS+8
   STA   __zpabi_mixl__v_0
   LDA   HARGS+9
   STA   __zpabi_mixl__v_1
   LDA   HARGS+10
   STA   __zpabi_mixl__v_2
   LDA   HARGS+11
   STA   __zpabi_mixl__v_3
   JSR   mixl
   JSR   dumpg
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
   ADC   #$0B
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0A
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

b0:
   DC.B  $15
   DS.B  2

e1:
   DC.B  $2B
   DC.W  $0033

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
   STA   s1+1
   STA   e0+2
   STA   e0+3
   STA   e0+4
   STA   e0+7
   STA   q0+1
   STA   q0+2
   STA   q0+3
   STA   q0+4
   STA   q0+5
   STA   q0+6
   STA   q0+7
   LDA   #$19
   STA   g0
   STA   w0
   LDA   #$3F
   STA   g1
   STA   e0+1
   LDA   #$25
   STA   g2
   LDA   #$0F
   STA   w1
   LDA   #$56
   STA   l0
   LDA   #$5E
   STA   s0
   LDA   #$40
   STA   s1
   LDA   #$60
   STA   e0
   LDA   #$1B
   STA   e0+5
   LDA   #$5B
   STA   e0+6
   LDA   #$26
   STA   e0+8
   LDA   #$33
   STA   e2
   LDA   #$44
   STA   e2+1
   LDA   #$49
   STA   q0
   LDA   #$4C
   STA   vg
   RTS
