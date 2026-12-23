SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
b0	EQU	$2B
s0	EQU	$2E
s1	EQU	$2F
e2	EQU	$31
vg	EQU	$33
g0	EQU	$34
g1	EQU	$35
w0	EQU	$36
w1	EQU	$38
__local_f0__t2	EQU	$80
__zpabi_f5__p0_0	EQU	$80
__zpabi_mixl__v_0	EQU	$80
__local_f0__0	EQU	$81
__local_f2__compound_literal_7	EQU	$81
__local_f3__1	EQU	$81
__zpabi_f5__p0_1	EQU	$81
__zpabi_mixl__v_1	EQU	$81
__local_f2__i6_1	EQU	$82
__local_f3__i9	EQU	$82
__zpabi_f5__p0_2	EQU	$82
__zpabi_mixl__v_2	EQU	$82
__local_f2__i6_0	EQU	$83
__zpabi_f5__p2	EQU	$83
__zpabi_mixl__v_3	EQU	$83
__local_f0__3	EQU	$84
__local_f2__i8_2	EQU	$84
__local_f5__i14_1	EQU	$84
__local_dumpg__i	EQU	$85
__local_f2__i8_1	EQU	$85
__local_f5__i14_0	EQU	$85
__local_dumpg__1	EQU	$86
__local_f2__i8_0	EQU	$86
__local_f5__p1	EQU	$86
__local_f2__compound_literal_0	EQU	$87
__local_f5__0	EQU	$87
__local_dumpg__3	EQU	$88
__local_f2__0	EQU	$88
__local_f5__1	EQU	$88
__local_dumpg__4	EQU	$89
__local_f2__compound_literal_5	EQU	$89
__local_f1__compound_literal_1	EQU	$8A
__local_mixw__v_1	EQU	$8A
__local_f1__compound_literal_0	EQU	$8B
__local_f1__i3	EQU	$8C
__local_f1__q_0	EQU	$8D
__local_mix__1	EQU	$8D
__local_f1__q_1	EQU	$8E
__local_mix__2	EQU	$8E
__local_f1__addr_@3.v0	EQU	$8F
__local_mix__3	EQU	$8F
__local_mix__v	EQU	$90

; @zp-link-meta-begin
; def dumpg params= locals=__local_dumpg__0,__local_dumpg__i,__local_dumpg__1,__local_dumpg__2,__local_dumpg__3,__local_dumpg__4 indirect=false in_cycle=false
; def f0 params= locals=__local_f0__t2,__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__compound_literal_2,__local_f1__compound_literal_1,__local_f1__compound_literal_0,__local_f1__i3,__local_f1__q_0,__local_f1__q_1,__local_f1__addr_@3.v0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__4,__local_f1__5,__local_f1__6,__local_f1__7,__local_f1__8 indirect=false in_cycle=false
; def f2 params= locals=__local_f2__compound_literal_8,__local_f2__compound_literal_7,__local_f2__i6_1,__local_f2__i6_0,__local_f2__i8_2,__local_f2__i8_1,__local_f2__i8_0,__local_f2__compound_literal_0,__local_f2__0,__local_f2__compound_literal_5 indirect=false in_cycle=false
; def f3 params= locals=__local_f3__0,__local_f3__1,__local_f3__i9 indirect=false in_cycle=false
; def f4 params= locals= indirect=true in_cycle=false
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p0_2,__zpabi_f5__p1,__zpabi_f5__p2 locals=__local_f5__i14_1,__local_f5__i14_0,__local_f5__p1,__local_f5__0,__local_f5__1 indirect=false in_cycle=false param_regs=,,,Y,
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixl params=__zpabi_mixl__v_0,__zpabi_mixl__v_1,__zpabi_mixl__v_2,__zpabi_mixl__v_3 locals= indirect=false in_cycle=false
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call dumpg -> mix
; call dumpg -> mixl
; call dumpg -> mixw
; call f5 -> f1
; call main -> dumpg
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> f4
; call main -> f5
; call main -> mixw
; call mixl -> mixw
; call mixw -> mix
; item f0 section=.text local=true zero=false
; item f0@run0 section=.text local=true zero=false
; item f0@run0@run3 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f2@run1 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f5 section=.text local=false zero=false
; item dumpg section=.text local=false zero=false
; item dumpg@run4 section=.text local=true zero=false into=mixl
; item mixl section=.text local=false zero=false into=mixw
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false into=f2
; item f2 section=.text local=false zero=false
; item e0 section=.data local=true zero=false
; item e1 section=.data local=true zero=false
; item a0 section=.bss local=false zero=true
; item a1 section=.bss local=false zero=true
; item aw section=.bss local=false zero=true
; item al section=.bss local=false zero=true
; item as section=.bss local=false zero=true
; item ae section=.bss local=false zero=true
; item tab section=.rodata local=true zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=10 weights=2:1,3:1,4:2,8:2,9:2
; branches f1 count=13 weights=0:1,2:1,3:16,4:1,5:1,6:1,7:1,8:2,10:2,11:1,12:2
; branches f3 count=6 weights=2:1,3:2,4:2,5:2
; branches f4 count=14 weights=1:2,2:1,3:1,5:1,6:1,7:1,8:1,9:1,10:2,11:2,12:2
; branches f5 count=2 weights=0:1,1:2
; branches dumpg count=6 weights=0:2,1:2,2:2,3:2,4:2,5:2
; branches f2 count=12 weights=1:1,2:16,3:2,4:1,5:2,6:8,7:8,8:128,9:8
; zp g2 size=1 at=auto def=true init=$1B
; zp l0 size=4 at=auto def=true init=$36,$00,$00,$00
; zp b0 size=3 at=auto def=true init=$0F,$00,$00
; zp s0 size=1 at=auto def=true init=$50
; zp s1 size=2 at=auto def=true init=$4A,$00 local=true
; zp e2 size=2 at=auto def=true init=$57,$17
; zp vg size=1 at=auto def=true init=$49
; zp g0 size=1 at=auto def=true init=$09 weight=177
; zp g1 size=1 at=auto def=true init=$4A weight=47
; zp w0 size=2 at=auto def=true init=$37,$00 weight=21 local=true
; zp w1 size=2 at=auto def=true init=$1E,$00 weight=12
; runtime hargs_size=32 hargs_need=10
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   e0+5
   STA   __local_f0__3
   LDA   e0+8
   AND   #$0F
   CMP   #$09
   BCS   .default@9
   ASL
   TAY
   LDA   .jtab@0+1,Y
   PHA
   LDA   .jtab@0,Y
   PHA
   RTS
.jtab@0:
   DC.W  .default@9-1
   DC.W  .switch@0_break-1
   DC.W  .case@2-1
   DC.W  .case@3-1
   DC.W  .case@4-1
   DC.W  .switch@0_break-1
   DC.W  .switch@0_break-1
   DC.W  .case@7-1
   DC.W  .switch@0_break-1
.case@7:
   LDA   w1
   AND   #$03
   STA   __local_f0__0
   ASL
   CLC
   ADC   __local_f0__0
   TAX
   LDA   __local_f0__3
   CLC
   ADC   as,X
   EOR   #$80
   TAY
   LDA   g2
   AND   #$03
   STA   __local_f0__0
   ASL
   CLC
   ADC   __local_f0__0
   TAX
   TYA
   STA   as,X
   RTS
.default@9:
   LDA   __local_f0__3
   AND   #$03
   STA   __local_f0__0
   ASL
   CLC
   ADC   __local_f0__0
   TAX
   LDA   e0+8
   ORA   as,X
   STA   e0+8
.switch@0_break:
   LDA   __local_f0__3
   JSR   f0@run0
   TAX
   LDA   ae+9
   EOR   #$FF
   CLC
   ADC   ae,X
   BNE   .if_end@2
   LDA   e1+1
   STA   e1
.if_end@2:
   LDA   #$FF
   STA   __local_f0__t2
   LDX   #$00
   LDY   #$00
   LDA   #$D1
   STA   g1
.f0@rot@0:
   INC   __local_f0__t2
   BNE   .loop@15_start
   INX
   BNE   .loop@15_start
   INY
.loop@15_start:
   LDA   __local_f0__t2
   CMP   #$04
   TXA
   SBC   #$01
   TYA
   SBC   #$00
   BCC   .f0@rot@0
   LDA   g2
   LDX   g0
   STX   g2
   STA   g0
   RTS
.case@2:
   LDA   w0
   AND   #$03
   STA   __local_f0__0
   ASL
   CLC
   ADC   __local_f0__0
   TAX
   LDA   w0
   SEC
   SBC   #$FF
   STA   __local_f0__0
   LDA   w0+1
   SBC   #$00
   STA   __local_f0__t2
   LDA   as+1,X
   ORA   __local_f0__0
   STA   s1
   LDA   as+2,X
   ORA   __local_f0__t2
   STA   s1+1
   JMP   .switch@0_break
.case@3:
   INC   e1
   JMP   .switch@0_break
.case@4:
   LDA   vg
   AND   #$04
   BEQ   .cond_else@0
   LDA   #$10
   BNE   .cond_end@1
.cond_else@0:
   LDA   __local_f0__3
   EOR   #$FF
.cond_end@1:
   STA   __local_f0__0
   LDA   e2+1
   AND   #$07
   TAY
   TAX
   BEQ   .shift_done@1
.shift_loop@0:
   LSR   __local_f0__0
   DEX
   BNE   .shift_loop@0
.shift_done@1:
   AND   #$07
   ASL
   STA   HARGS+4
   LDX   #$03
.f0@reroll@0:
   LDA   l0,X
   STA   HARGS,X
   DEX
   BPL   .f0@reroll@0
   JSR   lsr32
   LDA   HARGS+5
   AND   #$0F
   EOR   __local_f0__0
   STA   e2+1
   JMP   .switch@0_break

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

   LDA   g0
   AND   #$01
   STA   __local_f1__compound_literal_1
   ASL
   ASL
   ASL
   CLC
   ADC   __local_f1__compound_literal_1
   TAX
   LDA   ae,X
   STA   __local_f1__addr_@3.v0
   LDA   ae+5,X
   STA   __local_f1__addr_@3.v0+5
   LDA   #<__local_f1__addr_@3.v0
   STA   __local_f1__q_0
   LDA   #>__local_f1__addr_@3.v0
   STA   __local_f1__q_1
   LDA   #$FA
   STA   __local_f1__i3
   LDY   #$00
.loop@16_continue:
   LDA   __local_f1__i3
   BMI   .jcmp_sign@2
   CMP   #$02
   BCS   .loop@16_break
.jcmp_sign@2:
   INC   __local_f1__i3
   LDA   g0
   JSR   f0@run0
   TAX
   LDA   ae+8,X
   STA   __local_f1__compound_literal_0
   LDA   w1
   AND   #$0F
   TAX
   LDA   a0,X
   AND   #$07
   TAX
   BEQ   .shift_done@4
.shift_loop@3:
   LSR   __local_f1__compound_literal_0
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDA   e2
   EOR   #$FF
   AND   __local_f1__compound_literal_0
   CMP   #$FA
   BEQ   .case@18
   CMP   #$FB
   BEQ   .case@19
   CMP   #$FC
   BEQ   .case@20
   CMP   #$FD
   BEQ   .case@21
   CMP   #$FE
   BEQ   .loop@16_continue
   CMP   #$FF
   BEQ   .case@23
   ORA   #$00
   BEQ   .loop@16_continue
   CMP   #$01
   BEQ   .case@25
   BNE   .loop@16_continue
.case@23:
   LDA   #$FD
   STA   e0+8
   RTS
.case@25:
   LDA   w0
   AND   #$0F
   TAX
   LDA   a0,X
   SEC
   SBC   e2+1
   STA   a1+3
   JMP   .loop@16_continue
.loop@16_break:
   LDA   __local_f1__addr_@3.v0
   LSR
   LSR
   LSR
   LSR
   LSR
   STA   __local_f1__compound_literal_1
   LDA   w0
   AND   #$0F
   TAX
   LDA   a0,X
   LSR
   LSR
   ASL
   ROL
   ROL
   AND   #$03
   ORA   __local_f1__compound_literal_1
   STA   e1
   RTS
.case@18:
   DEC   e2
   LDA   #$42
   SEC
   SBC   g0
   STA   e1
   STX   e1+1
   LDA   #$80
   STA   e1+2
.case@19:
   LDA   #$91
   SEC
   SBC   e0
   STA   (__local_f1__q_0),Y
   JMP   .loop@16_continue
.case@20:
   LDA   __local_f1__addr_@3.v0+5
   LDX   e0+5
   STX   __local_f1__addr_@3.v0+5
   STA   e0+5
   JMP   .loop@16_continue
.case@21:
   LDA   g1
   JSR   f0@run0
   CLC
   ADC   #<ae
   STA   __local_f1__q_0
   LDA   #>ae
   ADC   #$00
   STA   __local_f1__q_1
   JMP   .loop@16_continue

f2@run1:
   SUBROUTINE

   AND   #$07
   TAX
   LDA   a1,X
   RTS

f3:
   SUBROUTINE

   LDA   e0+8
   AND   #$3E
   JSR   f2@run1
   CLC
   ADC   g0
   STA   __local_f3__i9
   LDA   g0
   AND   #$03
   STA   __local_f3__1
   ASL
   CLC
   ADC   __local_f3__1
   TAX
   LDA   as+1,X
   STA   e1+1
   LDA   as+2,X
   STA   e1+2
   LDA   as,X
   STA   e1
   EOR   #$FF
   CMP   __local_f3__i9
   BCC   .f3@jthread@0
   LDA   g2
   JSR   f2@run1
   CMP   s0
   BNE   .if_end@11
.f3@jthread@0:
.if_end@11:
   LDA   #$00
   STA   __local_f3__i9
   LDY   #$00
.loop@30_start:
   LDA   vg
   STA   __local_f3__1
   LDA   __local_f3__i9
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae+8,X
   ORA   g0
   EOR   __local_f3__1
   EOR   #$E6
   STA   g1
   LDA   __local_f3__i9
   CLC
   ADC   #$40
   STA   __local_f3__i9
   BCC   .carry_inc@1
   INY
.carry_inc@1:
   CPY   #$01
   BNE   .loop@30_start
   CMP   #$80
   BNE   .loop@30_start
   LDX   #$09
.copy@12:
   DEX
   BNE   .copy@12
   RTS

f4:
   SUBROUTINE

   ; prologue: 2 arg bytes, 3 local bytes, 3 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$04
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
   LDA   $C2
   INY
   STA   (FP),Y

   LDA   #$B5
   STA   $81
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   CLC
   LDA   FP
   ADC   #$06
   STA   $C1
   LDA   FP+1
   ADC   #$00
   STA   $C2
   LDA   al+8
   SEC
   SBC   #$01
   STA   al+8
   LDA   al+9
   SBC   #$00
   STA   al+9
   LDA   al+10
   SBC   #$00
   STA   al+10
   BCS   .carry_inc@2
   DEC   al+11
.carry_inc@2:
   LDA   #$00
.f4@rot@2:
   DEC   e2+1
   CLC
   ADC   #$02
   STA   $C0
   CMP   #$0C
   BNE   .f4@rot@2
   LDA   #$00
   STA   $83
   LDY   #$00
   STA   $82
.loop@32_start:
   LDA   $82
   BNE   .jcmp_skip@10
   CPY   #$00
   BNE   .jcmp_skip@10
   LDA   $83
   CMP   #$40
   BEQ   .loop@32_break
.jcmp_skip@10:
   LDA   w0
   AND   #$0F
   TAX
   LDA   a0,X
   AND   #$0F
   BEQ   .case@34
   CMP   #$01
   BEQ   .case@35
   CMP   #$03
   BNE   .lb_skip@2
   JMP   .case@36
.lb_skip@2:
   CMP   #$04
   BEQ   .case@37
   BNE   .switch@33_break
.case@34:
   LDA   e2
   STA   $80
   LDA   $81
   STA   e2
   LDA   $80
   STA   $81
   JMP   .switch@33_break
.case@35:
   INC   e2+1
   JMP   .switch@33_break
.case@37:
   LDA   $81
   STA   g2
.switch@33_break:
   LDA   $83
   CLC
   ADC   #$40
   STA   $83
   BCC   .loop@32_start
   INY
   BNE   .loop@32_start
   INC   $82
   BCS   .loop@32_start
.loop@32_break:
   LDA   vg
   CMP   #$0D
   BCC   .cond_else@15
   LDA   b0
   EOR   #$FF
   STA   $81
.cond_else@15:
   LDA   vg
   AND   #$07
   TAX
   LDA   $81
   STA   a1,X
   LDA   w0
   LDX   w0+1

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
   INY
   LDA   (FP),Y
   STA   $C2
   CLC
   LDA   FP
   ADC   #$07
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
.case@36:
   LDA   g1
   AND   #$01
   SEC
   SBC   #$01
   AND   #$09
   EOR   #$09
   TAX
   LDA   ae,X
   AND   #$03
   TAX
   LDA   tab,X
   STA   $80
   STA   DPTR
   LDA   tab+4,X
   STA   $81
   STA   DPTR+1
   JSR   icall
   LDA   $C0
   AND   #$03
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   as+1,X
   STA   $83
   LDA   as+2,X
   STA   $82
   LDY   #$00
   LDA   ($C1),Y
   STA   $80
   INY
   LDA   ($C1),Y
   STA   $81
   LDA   $83
   CLC
   ADC   $80
   STA   $80
   LDA   $82
   ADC   $81
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   CLC
   LDA   FP
   ADC   #$07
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

f5:
   SUBROUTINE

   STY   __local_f5__p1
   LDA   vg
   STA   e0+5
   LDA   #$06
   STA   __local_f5__i14_0
   LDA   #$01
   STA   __local_f5__i14_1
.f5@rot@3:
   JSR   f1
   LDA   __local_f5__p1
   STA   e1
   LDA   __local_f5__i14_0
   BNE   .carry_inc@4
   DEC   __local_f5__i14_1
.carry_inc@4:
   DEC   __local_f5__i14_0
   LDA   __local_f5__i14_0
   CMP   #$FF
   LDA   __local_f5__i14_1
   SBC   #$00
   BCS   .f5@rot@3
   LDA   w1
   JSR   f0@run0
   STA   __local_f5__1
   TAX
   LDA   ae,X
   STA   __local_f5__0
   LDA   e1
   ASL
   LDA   #$00
   ROL
   PHA
   LDA   g0
   AND   #$07
   AND   #$07
   ASL
   ASL
   STA   HARGS+8
   LDA   e1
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
   PLA
   EOR   HARGS+9
   EOR   __local_f5__0
   LDX   __local_f5__1
   STA   ae,X
   LDA   g0
   JSR   f0@run0
   TAY
   LDA   ae+6,Y
   LDX   ae+7,Y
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
   JSR   dumpg@run4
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
   JSR   dumpg@run4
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
.dumpg@rot@4:
   LDX   __local_dumpg__i
   LDA   a0,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$10
   BCC   .dumpg@rot@4
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@5:
   LDX   __local_dumpg__i
   LDA   a1,X
   JSR   mix
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@5
   LDA   #$00
   STA   __local_dumpg__i
.dumpg@rot@6:
   ASL
   TAY
   LDA   aw,Y
   LDX   aw+1,Y
   JSR   mixw
   INC   __local_dumpg__i
   LDA   __local_dumpg__i
   CMP   #$08
   BCC   .dumpg@rot@6
   LDA   #$00
   STA   __local_dumpg__3
.dumpg@rot@7:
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
   BCC   .dumpg@rot@7
   LDA   #$00
   STA   __local_dumpg__1
.dumpg@rot@8:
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
   BCC   .dumpg@rot@8
   LDA   #$00
   STA   __local_dumpg__4
.dumpg@rot@9:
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
   JSR   dumpg@run4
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
   BCC   .dumpg@rot@9
   RTS

dumpg@run4:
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

   JSR   f0
   JSR   dumpg
   JSR   main@run2
   JSR   f3
   JSR   dumpg
   LDA   aw+14
   STA   $85
   LDA   aw+15
   STA   $84
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $85
   LDY   #$01
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $84
   JSR   mixw
   JSR   dumpg
   LDA   e2+1
   STA   $84
   LDA   #$00
   STA   __zpabi_f5__p0_0
   STA   __zpabi_f5__p0_1
   STA   __zpabi_f5__p0_2
   LDA   $84
   STA   __zpabi_f5__p2
   LDY   #$FE
   JSR   f5
   STA   $84
   JSR   mixw
   JSR   f0
   JSR   main@run2
   JSR   dumpg
   JSR   f3
   LDA   g2
   AND   #$07
   ASL
   TAX
   LDA   aw,X
   CLC
   ADC   #$F9
   STA   $85
   LDA   aw+1,X
   ADC   #$A2
   STA   $84
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $85
   LDY   #$01
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   JSR   f4
   STA   $84
   JSR   mixw
   JSR   dumpg
   LDY   e0+8
   LDA   b0
   STA   __zpabi_f5__p0_0
   LDA   b0+1
   STA   __zpabi_f5__p0_1
   LDA   b0+2
   STA   __zpabi_f5__p0_2
   LDA   g1
   STA   __zpabi_f5__p2
   JSR   f5
   STA   $84
   JSR   mixw
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   STA   $84
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   $84
   RTS

main@run2:
   SUBROUTINE

   JSR   f1
   JSR   dumpg

f2:
   SUBROUTINE

   LDA   e0+8
   EOR   #$FF
   EOR   g1
   STA   __local_f2__compound_literal_5
   SEC
   SBC   #$07
   STA   __local_f2__i8_2
   LDA   #$FE
   STA   __local_f2__i6_0
   LDA   #$FF
   STA   __local_f2__i6_1
.loop@27_start:
   LDA   __local_f2__i6_0
   ORA   __local_f2__i6_1
   BEQ   .loop@27_break
   LDA   g1
   EOR   e0+8
   AND   __local_f2__i8_2
   CMP   #$06
   BEQ   .if_end@5
   DEC   g2
   LDA   vg
   JSR   f2@run1
   LSR
   STA   __local_f2__compound_literal_7
   LDA   vg
   JSR   f2@run1
   LSR
   AND   #$01
   EOR   __local_f2__compound_literal_7
   TAY
   LDA   g2
   JSR   f0@run0
   TAX
   TYA
   AND   ae+8,X
   STA   HARGS
   LDA   e2
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   e0
.if_end@5:
   LDA   g0
   LDX   #$FF
   SEC
.div_loop@5:
   INX
   SBC   #$6D
   BCS   .div_loop@5
   ADC   #$6D
   CLC
   ADC   g0
   TAY
   LDA   __local_f2__compound_literal_5
   AND   #$0F
   TAX
   TYA
   STA   a0,X
   INC   __local_f2__i6_0
   BNE   .loop@27_start
   INC   __local_f2__i6_1
   JMP   .loop@27_start
.loop@27_break:
   LDA   #$19
   CLC
   ADC   __local_f2__compound_literal_5
   AND   #$07
   STA   __local_f2__0
   LDA   #$FB
   STA   __local_f2__compound_literal_0
.loop@28_continue:
   LDA   __local_f2__compound_literal_0
   BNE   .lb_skip@1
   JMP   .loop@28_break
.lb_skip@1:
   INC   __local_f2__compound_literal_0
   LDA   #$06
   STA   __local_f2__i8_0
   LDA   #$01
   STA   __local_f2__i8_1
   LDA   #$00
   STA   __local_f2__i8_2
.loop@29_start:
   LDA   __local_f2__i8_0
   CMP   #$FF
   LDA   __local_f2__i8_1
   SBC   #$00
   LDA   __local_f2__i8_2
   SBC   #$00
   BCC   .loop@28_continue
   LDA   vg
   BNE   .if_end@6
   LDA   g2
   AND   #$01
   JSR   f0@run0@run3
   TAX
   LDA   ae+8
   CLC
   ADC   ae,X
   AND   __local_f2__compound_literal_0
   ORA   a0+12
   STA   a0+12
   LDA   __local_f2__compound_literal_0
   AND   #$0F
   TAX
   LDA   __local_f2__compound_literal_0
   SEC
   SBC   e0
   STA   HARGS+1
   LDA   a0,X
   STA   HARGS
   JSR   mul8
   LDA   HARGS+2
   LDX   __local_f2__0
   BEQ   .shift_done@7
.shift_loop@6:
   LSR
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   STA   __local_f2__i6_0
   LDA   __local_f2__0
   AND   #$03
   ASL
   ASL
   STA   HARGS+4
   LDA   HARGS+2
   STA   HARGS
   TXA
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   JSR   lsr32
   LDA   HARGS+5
   AND   #$F8
   EOR   __local_f2__i6_0
   TAY
   LDA   g0
   JSR   f0@run0
   TAX
   TYA
   STA   ae+8,X
.if_end@6:
   LDA   __local_f2__i8_0
   SEC
   SBC   #$01
   STA   __local_f2__i8_0
   LDA   __local_f2__i8_1
   SBC   #$00
   STA   __local_f2__i8_1
   BCS   .lb_skip@0
   DEC   __local_f2__i8_2
.lb_skip@0:
   JMP   .loop@29_start
.loop@28_break:
   LDA   l0
   ORA   #$78
   STA   __local_f2__i8_0
   LDA   l0+1
   ORA   #$56
   STA   __local_f2__i8_1
   LDA   l0+2
   ORA   #$34
   STA   __local_f2__i8_2
   LDA   l0+3
   ORA   #$12
   STA   __local_f2__i6_0
   LDA   s0
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   LDX   #$10
   STX   e0
   LDX   __local_f2__i8_0
   STX   e0+1
   LDX   __local_f2__i8_1
   STX   e0+2
   LDX   __local_f2__i8_2
   STX   e0+3
   LDX   __local_f2__i6_0
   STX   e0+4
   LDX   __local_f2__compound_literal_5
   STX   e0+5
   LDX   s0
   STX   e0+6
   STA   e0+7
   LDA   #$58
   STA   e0+8
   RTS

e0:
   DC.B  $1C
   DC.L  $00000005
   DC.B  $47
   DC.W  $0011
   DC.B  $25

e1:
   DC.B  $45
   DC.W  $000F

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
   LDA   #$09
   STA   g0
   LDA   #$4A
   STA   g1
   STA   s1
   LDA   #$1B
   STA   g2
   LDA   #$37
   STA   w0
   LDA   #$1E
   STA   w1
   LDA   #$36
   STA   l0
   LDA   #$0F
   STA   b0
   LDA   #$50
   STA   s0
   LDA   #$57
   STA   e2
   LDA   #$17
   STA   e2+1
   LDA   #$49
   STA   vg
   RTS
