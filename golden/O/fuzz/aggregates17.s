SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
z0	EQU	$28
z1	EQU	$29
gl	EQU	$2B
gu	EQU	$2F
gp	EQU	$33
zp	EQU	$35
g0	EQU	$37
__local_sum_rest__t_3	EQU	$80
__zpabi_f2__a1_0	EQU	$80
__zpabi_f3__a0_0	EQU	$80
__local_f0__1	EQU	$81
__local_sum_rest__t_2	EQU	$81
__zpabi_f2__a1_1	EQU	$81
__zpabi_f3__a0_1	EQU	$81
__local_f0__2	EQU	$82
__local_sum_rest__t_0	EQU	$82
__zpabi_f2__a1_2	EQU	$82
__zpabi_f3__a1_0	EQU	$82
__local_f2__0	EQU	$83
__local_sum_rest__0	EQU	$83
__zpabi_f3__a1_1	EQU	$83
__local_f2__1	EQU	$84
__local_sum_rest__k	EQU	$84
__zpabi_f3__a1_2	EQU	$84
__local_f2__2	EQU	$85
__zpabi_f3__a1_3	EQU	$85
__local_f2__3	EQU	$86
__local_f3__compound_literal_5	EQU	$86
__local_f2__a0	EQU	$87
__local_f3__compound_literal_4	EQU	$87
__local_f2__4	EQU	$88
__local_f3__compound_literal_3	EQU	$88
__local_f3__compound_literal_2	EQU	$89
__local_f3__q24	EQU	$8A
__local_f1__0	EQU	$8B
__local_f3__compound_literal_0	EQU	$8B
__local_mix__4	EQU	$8B
__local_f1__1	EQU	$8C
__local_mix__5	EQU	$8C
__local_f1__2	EQU	$8D
__local_mix__v_1	EQU	$8D
__local_f1__3	EQU	$8E
__local_f3__2	EQU	$8E
__local_mix__v_0	EQU	$8E
__local_f1__i4	EQU	$8F
__local_f3__3	EQU	$8F
__local_f1__4	EQU	$90
__local_f3__c21	EQU	$90
__local_f1__5	EQU	$91
__local_f1__i1	EQU	$92
__local_f1__6	EQU	$93
__local_f1__7	EQU	$94
__local_f1__c2	EQU	$95

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__1,__local_f0__2 indirect=false in_cycle=false
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__i4,__local_f1__4,__local_f1__5,__local_f1__i1,__local_f1__6,__local_f1__7,__local_f1__c2,__local_f1__9 indirect=false in_cycle=false
; def f2 params=__zpabi_f2__a0_0,__zpabi_f2__a0_1,__zpabi_f2__a1_0,__zpabi_f2__a1_1,__zpabi_f2__a1_2 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__a0,__local_f2__4,__local_f2__5,__local_f2__6 indirect=false in_cycle=false param_regs=A,X,,, changes=__zpabi_f2__a1_0,__zpabi_f2__a1_1,__zpabi_f2__a1_2 nz=true preserves=X,Y
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__a0_0,__zpabi_f3__a0_1,__zpabi_f3__a1_0,__zpabi_f3__a1_1,__zpabi_f3__a1_2,__zpabi_f3__a1_3 locals=__local_f3__compound_literal_5,__local_f3__compound_literal_4,__local_f3__compound_literal_3,__local_f3__compound_literal_2,__local_f3__q24,__local_f3__compound_literal_0,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__c21,__local_f3__5 indirect=false in_cycle=false param_regs=A,X,,,,,, changes=__zpabi_f3__a1_0,__zpabi_f3__a1_1,__zpabi_f3__a1_2,__zpabi_f3__a1_3
; def main params= locals= indirect=true in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f2 -> f1
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f2@run2 section=.text local=true zero=false
; item f2@run1 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gf section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item tt section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item wt section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vb section=.data local=false zero=false
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item ft@split section=.rodata local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; split ft@split table=ft width=2 count=4
; branches f0 count=1 weights=0:2
; branches f1 count=7 weights=0:1,1:8,2:128,3:16
; branches f2 count=14 weights=13:2
; branches f3 count=6 weights=0:1,1:8,2:8,3:16,4:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=5 weights=0:1,1:1,2:1,3:1,4:1
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp gu size=4 at=auto def=true init=$4D,$00,$00,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32)
; zp zp size=2 at=auto def=true init=<by,>by
; zp g0 size=1 at=auto def=true init=$03 weight=204
; runtime hargs_size=32 hargs_need=11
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

   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   TAY
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   STA   tt+1,X
   LDA   z0
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   __local_f0__1
   LDA   #>tt
   ADC   #$00
   STA   __local_f0__2
   LDX   #$04
.copy@0:
   DEX
   TXA
   TAY
   LDA   (__local_f0__1),Y
   STA   tt+8,X
   TXA
   BNE   .copy@0

   ; epilogue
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

   LDY   #$05
   LDA   (FP),Y
   CLC
   ADC   (FP),Y
   STA   __local_f1__7
   INY
   LDA   (FP),Y
   ADC   (FP),Y
   STA   __local_f1__6
   LDA   #$01
   STA   __local_f1__i1
.loop@0_start:
   BNE   .lb_skip@0
   JMP   .loop@0_break
.lb_skip@0:
   LDA   #<(by+7)
   STA   __local_f1__c2
   LDA   #>(by+7)
   STA   __local_f1__c2+1
   LDA   #$04
   STA   __local_f1__i4
.loop@1_start:
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   CLC
   ADC   gu+1
   CLC
   ADC   #$7F
   STA   __local_f1__3
   LDA   __local_f1__c2+1
   STA   __local_f1__1
   LDA   __local_f1__c2
   CLC
   ADC   #$01
   STA   __local_f1__0
   BCC   .carry_inc@0
   INC   __local_f1__1
.carry_inc@0:
   STA   __local_f1__c2
   LDA   __local_f1__1
   STA   __local_f1__c2+1
   LDA   __local_f1__3
   STA   (__local_f1__0),Y
   LDA   z0
   LSR
   AND   #$01
   ASL
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   CLC
   ADC   #<mm
   STA   __local_f1__1
   LDA   #>mm
   ADC   #$00
   STA   __local_f1__2
   LDX   #$06
.copy@1:
   DEX
   TXA
   TAY
   LDA   (__local_f1__1),Y
   STA   mm,X
   TXA
   BNE   .copy@1
   DEC   __local_f1__i4
   BNE   .loop@1_start
   LDA   __local_f1__c2
   SEC
   SBC   #<by
   STA   __local_f1__1
   LDA   __local_f1__c2+1
   SBC   #>by
   STA   __local_f1__0
   LDA   g1
   CLC
   ADC   __local_f1__1
   STA   g1
   LDA   g1+1
   ADC   __local_f1__0
   STA   g1+1
   LDA   z0
   AND   #$01
   ASL
   STA   __local_f1__1
   ASL
   CLC
   ADC   __local_f1__1
   TAX
   LDY   #$05
   LDA   (FP),Y
   SEC
   SBC   mm+4,X
   PHA
   INY
   LDA   (FP),Y
   SBC   mm+5,X
   STA   __local_f1__i4
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f1__2
   INY
   LDA   (gp),Y
   STA   __local_f1__3
   LDY   #$01
   LDA   (__local_f1__2),Y
   STA   __local_f1__1
   INY
   LDA   (__local_f1__2),Y
   STA   __local_f1__0
   PLA
   ORA   __local_f1__1
   TAY
   LDA   __local_f1__i4
   ORA   __local_f1__0
   TAX
   LDA   z1
   CLC
   ADC   z1
   PHA
   LDA   z1+1
   ADC   z1+1
   STA   __local_f1__0
   PLA
   EOR   __local_f1__7
   STA   __local_f1__1
   LDA   __local_f1__0
   EOR   __local_f1__6
   STA   __local_f1__0
   TYA
   CMP   __local_f1__1
   TXA
   SBC   __local_f1__0
   BCS   .loop@0_break
   DEC   __local_f1__i1
   JMP   .loop@0_start
.loop@0_break:
   LDA   vl
   STA   __local_f1__0
   LDA   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   g0
   CLC
   ADC   __local_f1__0
   STA   g0
   LDA   gu
   STA   vl
   LDA   gu+1
   STA   vl+1
   LDA   gu+2
   STA   vl+2
   LDA   gu+3
   STA   vl+3
   LDA   vl
   LDX   vl+1
   STX   __local_f1__5
   LDX   vl+2
   STX   __local_f1__4
   LDX   vl+3
   STX   __local_f1__i4
   LDX   vl
   STX   __local_f1__3
   LDX   vl+1
   STX   __local_f1__2
   LDX   vl+2
   STX   __local_f1__1
   LDX   vl+3
   STX   __local_f1__0
   SEC
   SBC   __local_f1__3
   STA   __local_f1__3
   LDA   __local_f1__5
   SBC   __local_f1__2
   STA   __local_f1__2
   LDA   __local_f1__4
   SBC   __local_f1__1
   STA   __local_f1__1
   LDA   __local_f1__i4
   SBC   __local_f1__0
   LDX   __local_f1__3
   STX   vl
   LDX   __local_f1__2
   STX   vl+1
   LDX   __local_f1__1
   STX   vl+2
   STA   vl+3
   LDA   vl
   LDX   vl+1
   LDX   vl+2
   LDX   vl+3
   LSR
   BCC   .if_end@3
   INC   g1
   BNE   .inc_done@0
   INC   g1+1
.inc_done@0:
.if_end@3:
   LDA   z0
   AND   #$03
   ASL
   ASL
   TAX

   ; epilogue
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
   RTS

f2:
   SUBROUTINE

   STA   DPTR
   TXA
   PHA
   TYA
   PHA
   LDA   DPTR
   STA   __local_f2__a0
   STX   __local_f2__4
   LDA   z1
   ORA   z1+1
   BNE   .cond_else@4
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f2__2
   INY
   LDA   (gp),Y
   STA   __local_f2__3
   LDY   #$01
   LDA   (__local_f2__2),Y
   STA   __local_f2__1
   INY
   LDA   (__local_f2__2),Y
   JMP   .cond_end@5
.cond_else@4:
   LDA   __zpabi_f2__a1_1
   STA   __local_f2__1
   LDA   __zpabi_f2__a1_2
.cond_end@5:
   STA   __local_f2__0
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   zp
   LDY   #$01
   STA   (SSP),Y
   LDA   zp+1
   INY
   STA   (SSP),Y
   LDA   __local_f2__1
   INY
   STA   (SSP),Y
   LDA   __local_f2__0
   INY
   STA   (SSP),Y
   JSR   f1
   LDA   z0
   AND   #$03
   BNE   .lb_skip@3
   JMP   .lb_skip@1
.lb_skip@3:
   CMP   #$01
   BEQ   .case@4
   CMP   #$02
   BEQ   .case@5
   CMP   #$03
   BNE   .lb_skip@2
   JMP   .case@6
.lb_skip@2:
   JMP   .default@18
.case@4:
   LDA   vw
   LDX   vw+1
   STX   __local_f2__2
   LDX   vw
   STX   __local_f2__1
   LDX   vw+1
   STX   __local_f2__0
   SEC
   SBC   __local_f2__1
   STA   __local_f2__1
   LDA   __local_f2__2
   SBC   __local_f2__0
   LDX   __local_f2__1
   JSR   f2@run1
   STA   __local_f2__0
   LDA   vw+1
   LDA   g0
   CLC
   ADC   __local_f2__0
   STA   g0
   LDA   vw
   LDX   vw+1
   STX   __local_f2__0
   CLC
   ADC   #$FF
   STA   __local_f2__1
   LDA   __local_f2__0
   ADC   #$7F
   LDX   __local_f2__1
   JSR   f2@run1
   STA   __local_f2__0
   LDA   vw+1
   LDA   g0
   CLC
   ADC   __local_f2__0
   STA   g0
.lb_skip@1:
   JMP   .switch@2_break
.case@5:
   LDY   #$00
   LDA   (__local_f2__a0),Y
   LSR
   LDA   #$00
   ROR
   STA   (__local_f2__a0),Y
   JMP   .switch@2_break
.case@6:
   LDA   zp+1
   CMP   __local_f2__4
   BNE   .jcmp_skip@0
   LDA   zp
   CMP   __local_f2__a0
   BEQ   .switch@2_break
.jcmp_skip@0:
   LDY   #$00
   LDA   (__local_f2__a0),Y
   STA   __local_f2__4
   LDA   z0
   CLC
   ADC   #$01
   STA   __local_f2__a0
   AND   #$03
   ASL
   ASL
   STA   __local_f2__3
   LDA   #>(tt+2)
   STA   __local_f2__1
   LDA   #<(tt+2)
   CLC
   ADC   __local_f2__3
   STA   __local_f2__0
   BCC   .carry_inc@1
   INC   __local_f2__1
.carry_inc@1:
   LDA   __local_f2__a0
   AND   #$01
   TAY
   LDA   __local_f2__4
   STA   (__local_f2__0),Y
   JMP   .switch@2_break
.default@18:
   LDA   gp+1
   CMP   gp+1
   BNE   .jcmp_skip@1
   LDA   gp
   CMP   gp
   BEQ   .if_end@10
.jcmp_skip@1:
   LDA   __zpabi_f2__a1_0
   LSR
   LDA   #$00
   ROR
   LSR
   LSR
   LSR
   LSR
   LSR
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS
.if_end@10:
.switch@2_break:
   LDA   #$00
   CMP   nod+58
   LDA   #$80
   SBC   nod+59
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BPL   .if_end@11
   LDY   #$07
   LDA   (gp),Y
   EOR   #$FF
   STA   __local_f2__3
   LDA   nod+62
   STA   __local_f2__1
   LDA   nod+63
   STA   __local_f2__2
   LDY   #$0E
   LDA   (__local_f2__1),Y
   TAX
   INY
   LDA   (__local_f2__1),Y
   STA   __local_f2__2
   TXA
   CLC
   ADC   #$03
   STA   __local_f2__1
   BCC   .carry_inc@2
   INC   __local_f2__2
.carry_inc@2:
   JSR   f2@run2
   TAY
   LDA   __local_f2__3
   STA   (__local_f2__1),Y
.if_end@11:
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f2__1
   LDA   gp+1
   ADC   #$00
   STA   __local_f2__2
   JSR   f2@run2
   TAY
   LDA   (__local_f2__1),Y
   LDX   #$FF
   SEC
.div_loop@3:
   INX
   SBC   #$FF
   BCS   .div_loop@3
   ADC   #$FF
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS

f2@run2:
   SUBROUTINE

   LDA   g0
   LSR
   AND   #$03
   RTS

f2@run1:
   SUBROUTINE

   STX   vw
   STA   vw+1
   LDA   vw
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__2
   STX   __local_f3__3
   LDA   #<(by+6)
   STA   __local_f3__c21
   LDA   #>(by+6)
   STA   __local_f3__c21+1
   LDX   #$03
.loop@21_start:
   LDA   __local_f3__c21
   STA   __local_f3__compound_literal_4
   LDA   __local_f3__c21+1
   STA   __local_f3__compound_literal_3
   LDY   #$00
   LDA   (__local_f3__compound_literal_4),Y
   INY
   STA   (__local_f3__compound_literal_4),Y
   LDA   __local_f3__c21
   STA   __local_f3__compound_literal_5
   LDA   __local_f3__c21+1
   STA   __local_f3__compound_literal_4
   INC   __local_f3__compound_literal_5
   BNE   .inc_done@1
   INC   __local_f3__compound_literal_4
.inc_done@1:
   LDA   __local_f3__compound_literal_5
   STA   __local_f3__c21
   LDA   __local_f3__compound_literal_4
   STA   __local_f3__c21+1
   LDA   #<(by+3)
   STA   __local_f3__q24
   LDA   #>(by+3)
   STA   __local_f3__compound_literal_0
   LDA   #<by
   STA   __local_f3__compound_literal_3
   LDA   #>by
   STA   __local_f3__compound_literal_2
   LDA   #$08
   STA   __local_f3__compound_literal_4
   DEY
.loop@22_start:
   LDA   (__local_f3__compound_literal_3),Y
   INC   __local_f3__compound_literal_3
   BNE   .inc_done@2
   INC   __local_f3__compound_literal_2
.inc_done@2:
   EOR   #$02
   STA   (__local_f3__q24),Y
   INC   __local_f3__q24
   BNE   .inc_done@3
   INC   __local_f3__compound_literal_0
.inc_done@3:
   DEC   __local_f3__compound_literal_4
   BNE   .loop@22_start
   DEX
   BNE   .loop@21_start
   LDA   __local_f3__c21
   SEC
   SBC   #<by
   STA   __local_f3__compound_literal_4
   LDA   __local_f3__c21+1
   SBC   #>by
   STA   __local_f3__compound_literal_5
   LDA   g1
   CLC
   ADC   __local_f3__compound_literal_4
   STA   g1
   LDA   g1+1
   ADC   __local_f3__compound_literal_5
   STA   g1+1
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f3__q24
   INY
   LDA   (gp),Y
   STA   __local_f3__compound_literal_0
   LDA   g0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   ps
   STA   __local_f3__compound_literal_5
   LDA   ps+1
   STA   __local_f3__compound_literal_4
   LDY   #$0C
   LDA   by,X
   EOR   (__local_f3__compound_literal_5),Y
   TAY
   LDA   g0
   LSR
   AND   #$01
   TAX
   TYA
   CLC
   ADC   tt+14,X
   STA   __local_f3__compound_literal_4
   ASL
   ASL
   ASL
   SEC
   SBC   __local_f3__compound_literal_4
   LDY   #$00
   AND   (__local_f3__q24),Y
   STA   (__local_f3__q24),Y
   LDA   z0
   LSR
   AND   #$01
   ASL
   TAX
   LDA   ps,X
   TAY
   LDA   ps+1,X
   PHA
   LDA   ps+1
   PHA
   LDA   ps
   STA   ps,X
   PLA
   STA   ps+1,X
   TYA
   STA   ps
   PLA
   STA   ps+1
   LDA   vl
   LDX   vl+1
   STX   __local_f3__compound_literal_2
   LDX   vl+2
   STX   __local_f3__compound_literal_3
   LDX   vl+3
   STX   __local_f3__compound_literal_4
   SEC
   SBC   #$01
   STA   __local_f3__compound_literal_5
   LDA   __local_f3__compound_literal_2
   SBC   #$00
   STA   __local_f3__compound_literal_2
   LDA   __local_f3__compound_literal_3
   SBC   #$00
   STA   __local_f3__compound_literal_3
   BCS   .carry_inc@3
   DEC   __local_f3__compound_literal_4
.carry_inc@3:
   LDA   __local_f3__compound_literal_5
   STA   vl
   LDA   __local_f3__compound_literal_2
   STA   vl+1
   LDA   __local_f3__compound_literal_3
   STA   vl+2
   LDA   __local_f3__compound_literal_4
   STA   vl+3
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   __zpabi_f3__a1_0,Y
   EOR   #$FF
   TAX
   JSR   f2@run2
   TAY
   TXA
   STA   __zpabi_f3__a1_0,Y
   LDY   #$07
   LDA   (gp),Y
   STA   __local_f3__compound_literal_3
   JSR   f2@run2
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+14,X
   STA   __local_f3__compound_literal_5
   LDA   nod+15,X
   STA   __local_f3__compound_literal_4
   LDY   #$00
   LDA   (__local_f3__compound_literal_5),Y
   EOR   #$FF
   SEC
   ADC   __local_f3__compound_literal_3
   INY
   STA   (__local_f3__2),Y
   LDA   #$00
   DEY
   STA   (__local_f3__2),Y
   LDY   #$02
   STA   (__local_f3__2),Y
   INY
   STA   (__local_f3__2),Y
   INY
   STA   (__local_f3__2),Y
   LDA   #$80
   INY
   STA   (__local_f3__2),Y
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@37_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@4
   JMP   .loop@37_break
.lb_skip@4:
   ASL
   ASL
   ASL
   ASL
   STA   __local_sum_rest__0
   TAX
   LDA   nod,X
   LDX   #$00
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+1,Y
   LDX   nod+2,Y
   JSR   mix
   LDA   #>(nod+3)
   STA   __local_sum_rest__t_2
   LDA   #<(nod+3)
   CLC
   ADC   __local_sum_rest__0
   STA   __local_sum_rest__t_3
   BCC   .carry_inc@4
   INC   __local_sum_rest__t_2
.carry_inc@4:
   LDY   __local_sum_rest__k
   LDA   (__local_sum_rest__t_3),Y
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+3,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+7,X
   LDX   #$00
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+8,Y
   LDX   nod+9,Y
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+10,Y
   LDX   nod+11,Y
   JSR   mix
   LDY   __local_sum_rest__0
   LDA   nod+12,Y
   LDX   nod+13,Y
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   nod+14,X
   SEC
   SBC   #<nod
   STA   HARGS
   LDA   nod+15,X
   JSR   sum_rest@run0
   JSR   mix
   LDA   __local_sum_rest__k
   ASL
   ASL
   STA   __local_sum_rest__t_2
   TAX
   LDA   tt,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   tt+1,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   tt+3,X
   LDX   #$00
   JSR   mix
   LDA   __local_sum_rest__k
   ASL
   TAY
   LDA   wt,Y
   LDX   wt+1,Y
   JSR   mix
   LDA   __local_sum_rest__k
   CLC
   ADC   __local_sum_rest__t_2
   TAX
   LDA   m2,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   m2+1,X
   LDX   #$00
   JSR   mix
   LDA   __local_sum_rest__k
   AND   #$01
   STA   __local_sum_rest__0
   ASL
   STA   __local_sum_rest__t_2
   ASL
   CLC
   ADC   __local_sum_rest__t_2
   STA   __local_sum_rest__t_3
   CLC
   ADC   #<mm
   STA   __local_sum_rest__t_2
   LDA   #>mm
   ADC   #$00
   STA   __local_sum_rest__t_0
   LDY   __local_sum_rest__t_3
   LDA   mm+4,Y
   LDX   mm+5,Y
   JSR   mix
   LDY   __local_sum_rest__k
   LDA   (__local_sum_rest__t_2),Y
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__0
   LDA   vb,X
   STA   __local_sum_rest__t_3
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__k
   JMP   .loop@37_start
.loop@37_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@0:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@0
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@1:
   LDX   __local_sum_rest__t_2
   LDA   buf,X
   LDX   #$00
   JSR   mix
   LDX   __local_sum_rest__t_2
   LDA   sb,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$10
   BCC   .sum_rest@rot@1
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   LDX   #$00
   JSR   mix
   LDA   gp
   SEC
   SBC   #<nod
   STA   HARGS
   LDA   gp+1
   JSR   sum_rest@run0
   JSR   mix
   LDX   gf+1
   LDA   gf
   JSR   mix
   LDX   gf+3
   LDA   gf+2

mix:
   SUBROUTINE

   STA   __local_mix__v_0
   STX   __local_mix__v_1
   LDA   h
   STA   __local_mix__4
   LDA   h+1
   STA   __local_mix__5
   LDX   #$05
.shift_loop@4:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@4
   LSR
   LSR
   LSR
   ORA   __local_mix__4
   EOR   __local_mix__v_0
   TAY
   LDA   __local_mix__5
   EOR   __local_mix__v_1
   TAX
   TYA
   CLC
   ADC   #$01
   STA   h
   TXA
   ADC   #$00
   STA   h+1
   RTS

sum_rest@run0:
   SUBROUTINE

   SBC   #>nod
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDX   HARGS+5
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 14 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$10
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0F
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

   LDA   #$03
   STA   $C1
.loop@40_start:
   BNE   .lb_skip@5
   JMP   .loop@40_break
.lb_skip@5:
   LDA   z0
   AND   #$03
   TAX
   LDA   ft@split,X
   STA   $88
   LDA   ft@split+4,X
   STA   $89
   LDY   #$0A
   LDA   (gp),Y
   STA   $87
   INY
   LDA   (gp),Y
   STA   $86
   LDA   z1
   EOR   $87
   STA   $87
   LDA   z1+1
   EOR   $86
   STA   $86
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<g0
   LDY   #$01
   STA   (SSP),Y
   LDA   #>g0
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $88
   STA   DPTR
   LDA   $89
   STA   DPTR+1
   JSR   icall
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   AND   #$0F
   CLC
   ADC   #<by
   STA   $8B
   LDA   #>by
   ADC   #$00
   STA   $8A
   LDA   gp
   CLC
   ADC   #$0A
   STA   $89
   LDA   gp+1
   ADC   #$00
   STA   $87
   LDA   g0
   AND   #$01
   ASL
   CLC
   ADC   $89
   STA   $86
   BCC   .carry_inc@5
   INC   $87
.carry_inc@5:
   LDY   #$00
   LDA   ($86),Y
   STA   $89
   INY
   LDA   ($86),Y
   STA   $88
   LDA   wt
   STA   $87
   LDA   wt+1
   STA   $86
   LDA   $89
   SEC
   SBC   $87
   STA   $87
   LDA   $88
   SBC   $86
   STA   $86
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8B
   STA   (SSP),Y
   LDA   $8A
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f1
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   __zpabi_f2__a1_0
   LDY   #$08
   LDA   (gp),Y
   STA   __zpabi_f2__a1_1
   INY
   LDA   (gp),Y
   STA   __zpabi_f2__a1_2
   LDX   #>z0
   LDA   #<z0
   JSR   f2
   BEQ   .if_end@19
   INC   g0
.if_end@19:
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+10,X
   STA   $89
   LDA   nod+11,X
   STA   $88
   LDA   #$00
   STA   __zpabi_f3__a1_0
   STA   __zpabi_f3__a1_1
   LDA   #$80
   STA   __zpabi_f3__a1_2
   LDA   #$BE
   STA   __zpabi_f3__a1_3
   CLC
   LDA   FP
   ADC   #$03
   STA   $86
   LDA   FP+1
   ADC   #$00
   STA   $87
   LDA   $89
   STA   __zpabi_f3__a0_0
   LDA   $88
   STA   __zpabi_f3__a0_1
   LDX   $87
   LDA   $86
   JSR   f3
   LDY   #$07
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   LDA   g1
   CLC
   ADC   $87
   STA   g1
   LDA   g1+1
   ADC   $86
   STA   g1+1
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   ft@split+3
   STA   $8A
   LDA   ft@split+7
   STA   $8B
   LDA   #<(by+10)
   STA   $89
   LDA   #>(by+10)
   STA   $88
   LDA   z0
   AND   #$03
   ASL
   TAX
   LDA   wt,X
   STA   $87
   LDA   wt+1,X
   STA   $86
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<(by+10)
   LDY   #$01
   STA   (SSP),Y
   LDA   #>(by+10)
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $8A
   STA   DPTR
   LDA   $8B
   STA   DPTR+1
   JSR   icall
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<z0
   LDY   #$01
   STA   (SSP),Y
   LDA   #>z0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$80
   INY
   STA   (SSP),Y
   JSR   f1
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $88
   ASL
   CLC
   ADC   $88
   STA   $C0
   LDY   #$0E
   LDA   (gp),Y
   STA   $86
   INY
   LDA   (gp),Y
   STA   $87
   LDY   #$00
   LDA   ($86),Y
   STA   __zpabi_f2__a1_0
   LDA   gp
   CLC
   ADC   #$0A
   STA   $89
   LDA   gp+1
   ADC   #$00
   STA   $87
   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   STA   $88
   CLC
   ADC   $89
   STA   $86
   BCC   .carry_inc@6
   INC   $87
.carry_inc@6:
   LDA   ($86),Y
   STA   __zpabi_f2__a1_1
   INY
   LDA   ($86),Y
   STA   __zpabi_f2__a1_2
   LDX   #>z0
   LDA   #<z0
   JSR   f2
   CLC
   ADC   $C0
   STA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0A
   LDA   (gp),Y
   STA   __zpabi_f3__a0_0
   INY
   LDA   (gp),Y
   STA   __zpabi_f3__a0_1
   CLC
   LDA   FP
   ADC   #$09
   STA   $86
   LDA   FP+1
   ADC   #$00
   STA   $87
   LDA   gu
   STA   __zpabi_f3__a1_0
   LDA   gu+1
   STA   __zpabi_f3__a1_1
   LDA   gu+2
   STA   __zpabi_f3__a1_2
   LDA   gu+3
   STA   __zpabi_f3__a1_3
   LDX   $87
   LDA   $86
   JSR   f3
   LDY   #$0A
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@7
   INC   g1+1
.carry_inc@7:
   LDA   g0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   DEC   $C1
   JMP   .loop@40_start
.loop@40_break:
   LDA   z0
   STA   $86
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $86
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $86
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $86
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $86
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $86
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $86
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $86
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $86
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $86
   LDA   h+1
   AND   #$7F
   TAX
   LDA   $86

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
   ADC   #$10
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0F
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

gf:
   DC.L  $40200000

gd:
   DC.L  $00000000
   DC.L  $C01F0000

nod:
   DC.B  $01
   DC.W  $0002
   DC.B  $03, $04, $05, $06
   DC.B  $07
   DC.W  $0008
   DC.L  $00000009
   DC.W  nod+16
   DC.B  $0B
   DC.W  $012C
   DC.B  $01, $00, $00, $00
   DC.B  $02
   DC.W  $0258
   DC.B  $01, $02, $03, $04
   DC.W  nod+32
   DS.B  14
   DC.W  nod+48
   DC.B  $FF
   DS.B  13
   DC.W  nod

ps:
   DC.W  nod+32
   DC.W  nod
   DC.W  nod+16

tt:
   DC.B  $01
   DC.B  $FF
   DC.B  $02, $03
   DC.B  $04
   DC.B  $05
   DS.B  3
   DC.B  $80
   DS.B  6

mm:
   DC.B  $01, $02, $03, $04
   DC.W  $0005
   DC.B  $09, $00, $00, $00
   DC.W  $03E8

by:
   DC.B  $01, $02, $03, $FA, $80, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00

wt:
   DC.W  $0001
   DC.W  $0100
   DC.W  $FFFF
   DC.W  $0080

m2:
   DS.B  16

buf:
   DC.B  $48, $65, $6C, $6C, $6F, $2C, $20, $77, $6F, $72, $00, $00, $00, $00, $00, $00

sb:
   DC.B  $68, $65, $6C, $70, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00

msg:
   DC.B  $73, $6F, $6D, $65, $20, $74, $65, $78, $74, $20, $7A, $00

vb:
   DC.B  $01, $02, $03

vw:
   DC.W  $0009

vl:
   DC.L  $00010000

ft@split:
   DC.B  <f0
   DC.B  <f1
   DC.B  <f1
   DC.B  <f0
   DC.B  >f0
   DC.B  >f1
   DC.B  >f1
   DC.B  >f0

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   gu+1
   STA   gu+2
   STA   gu+3
   LDA   #$03
   STA   g0
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   LDA   #$09
   STA   z0
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #$EF
   STA   gl
   LDA   #$CD
   STA   gl+1
   LDA   #$AB
   STA   gl+2
   LDA   #$89
   STA   gl+3
   LDA   #$4D
   STA   gu
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
