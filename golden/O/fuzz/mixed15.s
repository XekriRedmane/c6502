SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
w1	EQU	$27
e1	EQU	$29
e2	EQU	$2C
s0	EQU	$2E
g1	EQU	$2F
g0	EQU	$30
__local_f0__i2_3	EQU	$80
__local_f1__0	EQU	$80
__local_f2__0	EQU	$80
__local_f3__i7	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f0__i2_0	EQU	$81
__local_f1__i3	EQU	$81
__local_f3__0	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__local_f0__0	EQU	$82
__local_f1__1	EQU	$82
__local_f3__1	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f3__2	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f3__3	EQU	$84
__local_dumpg__i	EQU	$85
__local_f3__4	EQU	$85
__local_dumpg__1	EQU	$86
__local_f3__5	EQU	$86
__local_dumpg__3	EQU	$88
__local_dumpg__4	EQU	$89
__local_mixw__v_1	EQU	$8A
__local_mix__1	EQU	$8D
__local_mix__2	EQU	$8E
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__i2_3,__local_f0__i2_0,__local_f0__0 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__i3,__local_f1__1 indirect=false in_cycle=false
; def f2 params= locals=__local_f2__0,__local_f2__1,__local_f2__2 indirect=false in_cycle=false
; def f3 params= locals=__local_f3__i7,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__5 indirect=false in_cycle=false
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
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item f3 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run0 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item w0 section=.data local=true zero=false
; item l0 section=.data local=true zero=false
; item b0 section=.data local=false zero=false
; item s1 section=.data local=true zero=false
; item e0 section=.data local=true zero=false
; item q0 section=.data local=false zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=12 weights=7:2,8:1,9:1,10:1,11:2
; branches f1 count=3 weights=1:1,2:2
; branches f3 count=26 weights=2:2,10:2,12:2,14:2,16:1,17:1,18:1,19:2,20:16,24:2,25:2
; branches f4 count=6 weights=1:1,2:1,3:1,5:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; zp g2 size=1 at=auto def=true init=$2F
; zp w1 size=2 at=auto def=true init=$2D,$00 local=true
; zp e1 size=3 at=auto def=true init=$2E,$38,$00 local=true
; zp e2 size=2 at=auto def=true init=$52,$39 local=true
; zp s0 size=1 at=auto def=true init=$66 weight=42 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=30
; zp g0 size=1 at=auto def=true init=$74 weight=17
; runtime hargs_size=32 hargs_need=9
; soft_stack
; @zp-link-meta-end

f0:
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

   LDA   g2
   AND   #$0F
   TAX
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f0__i2_3
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__i2_3+1
   LDY   #$00
   LDA   (__local_f0__i2_3),Y
   STA   __local_f0__i2_0
   LDA   a0,X
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   __local_f0__i2_0
   CMP   ae+8,X
   BCC   .cond_else@0
   LDA   e0
   ASL
   ASL
   ASL
   SEC
   SBC   e0
   JMP   .cond_end@1
.cond_else@0:
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f0__i2_3
   LDA   FP+1
   ADC   #$00
   STA   __local_f0__i2_3+1
   LDA   (__local_f0__i2_3),Y
.cond_end@1:
   CMP   #$FA
   BEQ   .case@1
   CMP   #$FB
   BEQ   .case@2
   CMP   #$FC
   BEQ   .case@3
   BNE   .switch@0_break
.case@1:
   LDA   e2+1
   CMP   #$10
   BCS   .switch@0_break
   LDA   q0
   AND   #$78
   STA   q0
   LDA   q0+1
   AND   #$56
   STA   q0+1
   LDA   q0+2
   AND   #$34
   STA   q0+2
   LDA   q0+3
   AND   #$12
   STA   q0+3
   LDA   #$00
   STA   q0+4
   STA   q0+5
   STA   q0+6
   STA   q0+7
   BEQ   .switch@0_break
.case@2:
   LDA   g2
   AND   #$01
   STA   __local_f0__i2_0
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f0__i2_0
   CLC
   ADC   #<ae
   STA   __local_f0__i2_0
   LDA   #>ae
   ADC   #$00
   STA   __local_f0__0
   LDX   #$09
.copy@3:
   DEX
   TXA
   TAY
   LDA   (__local_f0__i2_0),Y
   STA   e0,X
   TXA
   BNE   .copy@3
.case@3:
.switch@0_break:
   LDA   #$FB
   STA   __local_f0__i2_0
   LDX   #$00
   LDY   #$00
   LDA   #$00
   STA   __local_f0__i2_3
   LDA   #$A2
   STA   s0
.f0@rot@0:
   INC   __local_f0__i2_0
   BNE   .loop@4_start
   INX
   BNE   .loop@4_start
   INY
   BNE   .loop@4_start
   INC   __local_f0__i2_3
.loop@4_start:
   LDA   __local_f0__i2_0
   CMP   #$04
   TXA
   SBC   #$01
   TYA
   SBC   #$00
   LDA   __local_f0__i2_3
   SBC   #$00
   BCC   .f0@rot@0
   LDY   #$05
   LDA   (FP),Y
   STA   e2
   INY
   LDA   (FP),Y
   STA   e2+1
   LDX   #$00
   LDA   #$7A

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f1:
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

   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   LDY   #$00
   LDA   (__local_f1__0),Y
   STA   __local_f1__i3
   LDA   e1
   STA   HARGS
   LDA   g2
   STA   HARGS+1
   JSR   mul8
   LDA   __local_f1__i3
   CLC
   ADC   HARGS+2
   CMP   #$02
   BEQ   .if_end@4
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   LDY   #$01
   LDA   (__local_f1__0),Y
   STA   __local_f1__1
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   DEY
   LDA   (__local_f1__0),Y
   CLC
   ADC   __local_f1__1
   STA   __local_f1__1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f1__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f1__0+1
   LDA   (__local_f1__0),Y
   EOR   __local_f1__1
   STA   e2
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+6,X
   SEC
   SBC   #$5A
   TAY
   LDA   ae+7,X
   SBC   #$0B
   PHA
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   STA   ae+6,X
   PLA
   STA   ae+7,X
.if_end@4:
   LDA   #$00
   STA   __local_f1__i3
.loop@5_start:
   LSR
   LSR
   LSR
   CMP   #$07
   BCS   .if_end@5
   LDA   __local_f1__i3
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+8,X
   STA   e2
.if_end@5:
   INC   __local_f1__i3
   LDA   __local_f1__i3
   CMP   #$03
   BCC   .loop@5_start
   LDA   g0
   AND   #$01
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAY
   LDA   ae+6,Y
   LDX   ae+7,Y

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f2:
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

   LDA   g0
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   EOR   #$FF
   STA   __local_f2__0
   LDA   g2
   CMP   #$FF
   BEQ   .if_end@6
   LDA   #$68
   STA   s1
   LDA   #$E8
   STA   s1+1
.if_end@6:
   LDA   e1+1
   AND   __local_f2__0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   e2+1
   STA   ae+1,X
   LDA   #$00
   STA   ae+2,X
   STA   ae+3,X
   STA   ae+4,X
   LDA   g2
   AND   #$07
   TAX
   LDA   g0
   STA   a1,X
   LDA   w0
   EOR   #$FF
   TAY
   LDA   w0+1
   EOR   #$FF
   TAX
   TYA

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS

f3:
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

   LDA   e1
   STA   __local_f3__1
   CLC
   ADC   #$02
   STA   __local_f3__5
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$00
   LDA   (__local_f3__i7),Y
   BNE   .f3@reach@0
.case@8:
   LDA   e2
   AND   #$07
   AND   #$07
   ASL
   ASL
   ASL
   TAX
   LDA   #$03
   CPX   #$00
   BEQ   .shift_done@1
.shift_loop@0:
   LSR
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   AND   #$70
   EOR   e0+8
   TAY
   LDA   __local_f3__5
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   STA   ae,X
   LDX   #$9B
   LDA   #$C3

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.f3@reach@0:
   CMP   #$01
   BNE   .lb_skip@3
   JMP   .case@9
.lb_skip@3:
   CMP   #$02
   BEQ   .case@10
   CMP   #$03
   BEQ   .case@11
   CMP   #$04
   BEQ   .case@12
   CMP   #$05
   BNE   .lb_skip@2
   JMP   .case@13
.lb_skip@2:
   CMP   #$07
   BNE   .lb_skip@1
   JMP   .case@14
.lb_skip@1:
   JMP   .switch@7_break
.case@10:
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   INY
   LDA   (__local_f3__i7),Y
   STA   e1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDA   __local_f3__1
   STA   (__local_f3__i7),Y
   JMP   .switch@7_break
.case@11:
   LDY   #$03
   LDA   (FP),Y
   STA   e2
   INY
   LDA   (FP),Y
   STA   e2+1
   JMP   .switch@7_break
.case@12:
   LDA   w1
   AND   #$07
   TAX
   LDA   a1,X
   STA   __local_f3__0
   CMP   e0+5
   BEQ   .if_else@12
   LDX   #$09
.copy@13:
   DEX
   BNE   .copy@13
   BEQ   .if_end@11
.if_else@12:
   LDA   #$03
   CLC
   ADC   g0
   STA   __local_f3__1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$00
   LDA   (__local_f3__i7),Y
   EOR   #$FE
   AND   __local_f3__1
   PHA
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   PLA
   INY
   STA   (__local_f3__i7),Y
.if_end@11:
.case@13:
   LDA   g0
   AND   #$01
   STA   __local_f3__0
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f3__0
   CLC
   ADC   #<ae
   STA   __local_f3__0
   LDA   #>ae
   ADC   #$00
   STA   __local_f3__1
   LDX   #$09
.copy@14:
   DEX
   TXA
   TAY
   LDA   (__local_f3__0),Y
   STA   e0,X
   TXA
   BNE   .copy@14
.case@14:
   LDA   g1
   AND   #$03
   STA   __local_f3__0
   ASL
   CLC
   ADC   __local_f3__0
   TAX
   LDA   as,X
   STA   e1
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
.switch@7_break:
   LDA   g2
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   e2+1
   STA   __local_f3__1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$01
   LDA   __local_f3__1
   CLC
   ADC   (__local_f3__i7),Y
   ORA   ae+8,X
   STA   ae+8,X
   LDA   __local_f3__5
   AND   #$0F
   STA   __local_f3__4
   LDA   __local_f3__5
   AND   #$07
   STA   __local_f3__3
   LDA   #$06
   STA   __local_f3__i7
.loop@15_continue:
   LDA   __local_f3__i7
   CMP   #$FF
   BEQ   .f3@asm_ssa_split@2
   DEC   __local_f3__i7
   LDA   g1
   BEQ   .loop@15_continue
   LDX   __local_f3__4
   LDA   a0,X
   AND   g1
   STA   __local_f3__2
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__0+1
   LDY   #$00
   LDA   (__local_f3__0),Y
   ORA   __local_f3__2
   BMI   .loop@15_break
   LDA   __local_f3__i7
   SEC
   SBC   g2
   BVC   .jcmp_novf@4
   EOR   #$80
.jcmp_novf@4:
   BMI   .f3@ssa_block@17
   LDA   __local_f3__i7
   SEC
   SBC   __local_f3__5
   BVC   .jcmp_novf@5
   EOR   #$80
.jcmp_novf@5:
   BMI   .loop@15_continue
.f3@ssa_block@17:
   LDX   #$09
.copy@20:
   DEX
   LDA   ae+9,X
   STA   e0,X
   TXA
   BNE   .copy@20
   LDX   __local_f3__3
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__0
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__0+1
   LDY   #$01
   LDA   a1,X
   SEC
   SBC   (__local_f3__0),Y
   STA   a1,X
   JMP   .loop@15_continue
.f3@asm_ssa_split@2:
.loop@15_break:
   LDA   __local_f3__i7
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+5,X
   TAY
   LDA   g0
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   TYA
   STA   ae+5,X
   LDX   w0+1
   LDA   w0

   ; epilogue
   PHA
   TXA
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
   TAX
   PLA
   RTS
.case@9:
   LDA   g2
   LSR
   BCS   .lb_skip@0
   JMP   .switch@7_break
.lb_skip@0:
   LDY   #$03
   LDA   (FP),Y
   STA   e2
   STA   __local_f3__0
   INY
   LDA   (FP),Y
   STA   e2+1
   LDA   __local_f3__0
   CMP   e2+1
   BCS   .cond_else@9
   LDA   __local_f3__5
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+8,X
   JMP   .cond_end@10
.cond_else@9:
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$00
   LDA   (__local_f3__i7),Y
   AND   #$07
   TAX
   LDA   __local_f3__5
   CPX   #$00
   BEQ   .shift_done@3
.shift_loop@2:
   LSR
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   STA   __local_f3__1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$00
   LDA   (__local_f3__i7),Y
   AND   #$07
   AND   #$07
   ASL
   STA   HARGS+4
   LDX   #$03
.f3@reroll@0:
   LDA   l0,X
   STA   HARGS,X
   DEX
   BPL   .f3@reroll@0
   JSR   lsr32
   LDA   __local_f3__1
   EOR   HARGS+5
.cond_end@10:
   STA   __local_f3__1
   CLC
   LDA   FP
   ADC   #$05
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   LDY   #$01
   LDA   #$02
   SEC
   SBC   (__local_f3__i7),Y
   SEC
   ADC   __local_f3__1
   PHA
   CLC
   LDA   FP
   ADC   #$03
   STA   __local_f3__i7
   LDA   FP+1
   ADC   #$00
   STA   __local_f3__i7+1
   PLA
   DEY
   STA   (__local_f3__i7),Y
   JMP   .switch@7_break

f4:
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

   INY
   LDA   (FP),Y
   BNE   .if_end@21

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
.if_end@21:
   EOR   #$FF
   STA   $83
   LDA   #$00
   STA   $82
.f4@rot@1:
   LDA   e0+5
   SEC
   SBC   g1
   BVC   .jcmp_novf@6
   EOR   #$80
.jcmp_novf@6:
   BMI   .if_end@22
   LDA   g0
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as,X
   SEC
   SBC   $82
   EOR   #$FF
   SEC
   ADC   $83
   BVC   .jcmp_novf@7
   EOR   #$80
.jcmp_novf@7:
   BMI   .loop@16_break
.if_end@22:
   LDA   $82
   AND   #$0F
   TAX
   LDA   #$10
   STA   a0,X
   INC   $82
   LDA   $82
   CMP   #$02
   BCC   .f4@rot@1
.loop@16_break:
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $81
   LDA   e2+1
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
   JSR   f4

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

   SEC
   LDA   SSP
   SBC   #$04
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
   LDY   #$04
   STA   (SSP),Y
   JSR   f0
   STA   $80
   JSR   mixw
   JSR   dumpg
   LDA   e1
   STA   $81
   LDA   w0
   AND   #$07
   TAX
   LDA   $81
   CLC
   ADC   a1,X
   STA   $81
   LDA   g1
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
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   e2
   INY
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $80
   JSR   mixw
   JSR   dumpg
   LDA   g1
   STA   $81
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   e2
   INY
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   JSR   f2
   STA   $80
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$04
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
   LDY   #$04
   STA   (SSP),Y
   JSR   f3
   STA   $80
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   LDY   #$01
   STA   (SSP),Y
   LDA   #$0E
   INY
   STA   (SSP),Y
   JSR   f4
   SEC
   LDA   SSP
   SBC   #$04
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
   LDY   #$04
   STA   (SSP),Y
   JSR   f0
   STA   $80
   JSR   mixw
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$04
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
   LDY   #$04
   STA   (SSP),Y
   JSR   f1
   STA   $80
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$04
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
   LDY   #$04
   STA   (SSP),Y
   JSR   f2
   STA   $80
   JSR   mixw
   JSR   dumpg
   LDA   #$14
   STA   $81
   LDA   g1
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$14
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   e2
   INY
   STA   (SSP),Y
   LDA   e2+1
   INY
   STA   (SSP),Y
   JSR   f3
   STA   $80
   JSR   mixw
   LDA   g0
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as,X
   STA   $81
   LDA   g2
   AND   #$0F
   TAX
   LDA   $81
   ORA   a0,X
   STA   $80
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$00
   LDY   #$01
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f4
   JSR   dumpg
   LDA   acc
   STA   $80
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $80
   RTS

w0:
   DC.W  $002B

l0:
   DC.L  $00000021

b0:
   DC.B  $77
   DS.B  2

s1:
   DC.W  $0027

e0:
   DC.B  $49
   DC.L  $0000003A
   DC.B  $35
   DC.W  $003E
   DC.B  $0A

q0:
   DC.L  $0000003E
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
   STA   e1+2
   LDA   #$74
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$2F
   STA   g2
   LDA   #$2D
   STA   w1
   LDA   #$66
   STA   s0
   LDA   #$2E
   STA   e1
   LDA   #$38
   STA   e1+1
   LDA   #$52
   STA   e2
   LDA   #$39
   STA   e2+1
   RTS
