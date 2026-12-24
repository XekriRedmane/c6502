SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gf	EQU	$29
gp	EQU	$2D
wt	EQU	$2F
zp	EQU	$37
vw	EQU	$39
g0	EQU	$3B
g1	EQU	$3C
__local_sum_rest__t_3	EQU	$80
__zpabi_f0__a2_0	EQU	$80
__local_sum_rest__t_2	EQU	$81
__zpabi_f0__a2_1	EQU	$81
__local_sum_rest__t_0	EQU	$82
__zpabi_f0__a2_2	EQU	$82
__local_sum_rest__0	EQU	$83
__zpabi_f0__a2_3	EQU	$83
__local_f2__0	EQU	$84
__local_sum_rest__k	EQU	$84
__local_f2__n19	EQU	$85
__local_f2__w7	EQU	$86
__local_f2__w18_1	EQU	$87
__local_f2__q17	EQU	$88
__local_f2__compound_literal_2	EQU	$89
__local_mix__4	EQU	$8B
__local_f2__p13_1	EQU	$8C
__local_mix__5	EQU	$8C
__local_f2__p13_0	EQU	$8D
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E
__local_f2__p9_0	EQU	$8F
__local_f2__p9_1	EQU	$90
__local_f2__v5_3	EQU	$91
__local_f2__a0_1	EQU	$92
__local_f2__a0_0	EQU	$93
__local_f0__1	EQU	$96
__local_f0__2	EQU	$97
__local_f0__a1	EQU	$9C

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a1,__zpabi_f0__a2_0,__zpabi_f0__a2_1,__zpabi_f0__a2_2,__zpabi_f0__a2_3 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__compound_literal_3,__local_f0__compound_literal_2,__local_f0__compound_literal_1,__local_f0__compound_literal_0,__local_f0__a1 indirect=false in_cycle=false param_regs=A,X,Y,,,, nz=true
; def f1 params= locals= indirect=false in_cycle=true
; def f2 params=__zpabi_f2__a0_0,__zpabi_f2__a0_1 locals=__local_f2__0,__local_f2__n19,__local_f2__w7,__local_f2__w18_1,__local_f2__q17,__local_f2__compound_literal_2,__local_f2__compound_literal_1,__local_f2__compound_literal_0,__local_f2__p13_1,__local_f2__p13_0,__local_f2__1,__local_f2__p9_0,__local_f2__p9_1,__local_f2__v5_3,__local_f2__a0_1,__local_f2__a0_0,__local_f2__2 indirect=false in_cycle=false param_regs=A,X
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f1 -> f1
; call f2 -> f0
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gl section=.data local=false zero=false
; item gu section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item tt section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vb section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f1 count=11 weights=6:8,7:8,8:8,9:16,10:1
; branches f2 count=19 weights=1:2,2:1,3:8,4:16,6:1,7:1,8:2,9:1,11:1,12:1,13:1,14:1,15:8,16:8,17:8,18:16
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=4 weights=0:1,1:1,2:16,3:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gf size=4 at=auto def=true init=$00,$00,$20,$40
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32)
; zp wt size=8 at=auto def=true init=$01,$00,$00,$01,$FF,$FF,$80,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vw size=2 at=auto def=true init=$09,$00
; zp g0 size=1 at=auto def=true init=$03 weight=448
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=250
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   STY   __local_f0__a1
   TYA
   SEC
   SBC   #$0F
   PHA
   INY
   TYA
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+14,X
   STA   __local_f0__1
   LDA   nod+15,X
   STA   __local_f0__2
   LDY   #$01
   LDA   (__local_f0__1),Y
   TAX
   INY
   LDA   (__local_f0__1),Y
   STA   mm+11
   TXA
   STA   mm+10
   LDA   #$00
   STA   mm+6
   STA   mm+8
   STA   mm+9
   PLA
   STA   mm+7
   LDA   z0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   __local_f0__a1
   AND   #$03
   TAX
   LDA   #$00
   RTS

f1:
   SUBROUTINE

   ; prologue: 9 arg bytes, 0 local bytes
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
   AND   #$03
   STA   $87
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0E
   LDA   (DPTR),Y
   STA   $84
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   STA   $85
   LDY   #$00
   LDA   ($84),Y
   STA   $81
   CLC
   ADC   (gp),Y
   STA   $80
   LDA   $81
   CMP   $80
   BCS   .if_end@4
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0A
   LDA   (DPTR),Y
   STA   $83
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0B
   LDA   (DPTR),Y
   STA   $82
   LDA   gu
   STA   $81
   LDA   gu+1
   STA   $80
   LDA   $83
   CMP   $81
   LDA   $82
   SBC   $80
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .if_end@4
   LDY   #$0E
   LDA   ($84),Y
   STA   $80
   INY
   LDA   ($84),Y
   STA   $82
   LDA   $80
   CLC
   ADC   #$03
   STA   $81
   BCC   .carry_inc@0
   INC   $82
.carry_inc@0:
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   ($81),Y
   LDY   #$00
   STA   (zp),Y
.if_end@4:
   LDA   #<mm
   STA   $86
   LDX   #>mm
.loop@0_start:
   CMP   #<(mm+12)
   TXA
   SBC   #>(mm+12)
   BCS   .loop@0_break
   LDA   #<ps
   STA   $82
   LDY   #>ps
   JMP   .loop@1_start
.loop@0_break:
   LDA   $87
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   STA   $82
   LDY   #$0E
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   LDY   #$00
   LDA   ($80),Y
   CLC
   ADC   $82
   STA   tt+1,X
   LDA   $87
   BEQ   .if_end@6
   SEC
   SBC   #$01
   STA   $80
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   INY
   STA   (SSP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #<g0
   INY
   STA   (SSP),Y
   LDA   #>g0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$80
   INY
   STA   (SSP),Y
   LDA   #$BE
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $81
   STX   $82
   LDY   #$00
   LDA   ($81),Y
   CLC
   ADC   #$03
   STA   ($81),Y
.if_end@6:
   LDA   z0
   AND   #$0F
   CLC
   ADC   #<by
   STA   $80
   LDA   #>by
   ADC   #$00
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$0B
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
.f1@rot@0:
   LDA   vw
   STA   $80
   LDA   vw+1
   LDA   g0
   ADC   $80
   STA   g0
   LDA   vw
   STA   $80
   LDA   vw+1
   LDA   $80
   LSR
   BCC   .if_end@5
   INC   g1
   BNE   .inc_done@0
   INC   g1+1
.inc_done@0:
.if_end@5:
   LDA   $82
   CLC
   ADC   #$02
   STA   $82
   BCC   .loop@1_start
   INY
.loop@1_start:
   CMP   #<(ps+6)
   TYA
   SBC   #>(ps+6)
   BCC   .f1@rot@0
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $85
   LDA   #$00
   STA   $84
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0E
   LDA   (DPTR),Y
   STA   $82
   LDY   #$04
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   STA   $83
   DEY
   LDA   ($82),Y
   STA   $80
   INY
   LDA   ($82),Y
   STA   $81
   LDY   #$03
   LDA   g0
   EOR   ($80),Y
   STA   tt+6
   LDA   #$00
   STA   tt+7
   STA   tt+5
   LDA   $85
   STA   tt+4
   LDA   $86
   CLC
   ADC   #$06
   STA   $86
   BCC   .lb_skip@0
   INX
.lb_skip@0:
   JMP   .loop@0_start

f2:
   SUBROUTINE

   STA   __local_f2__a0_0
   STX   __local_f2__a0_1
   LDA   tt+11
   STA   __local_f2__v5_3
   LDA   #<sb
   STA   __local_f2__q17
   LDA   #>sb
   STA   __local_f2__compound_literal_2
   LDA   #<msg
   STA   __local_f2__w7
   LDA   #>msg
   STA   __local_f2__w18_1
   LDY   #$00
   BEQ   .loop@2_continue
.f2@rot@3:
   INC   __local_f2__n19
.loop@7_continue:
   LDX   __local_f2__n19
   LDA   buf,X
   BNE   .f2@rot@3
   LDA   #<buf
   CLC
   ADC   __local_f2__n19
   STA   __local_f2__w7
   LDA   #>buf
   ADC   #$00
   STA   __local_f2__w18_1
   LDA   #<buf
   STA   __local_f2__q17
   LDA   #>buf
   STA   __local_f2__compound_literal_2
   LDY   #$00
.loop@8_continue:
   LDA   __local_f2__q17
   CMP   __local_f2__w7
   LDA   __local_f2__compound_literal_2
   SBC   __local_f2__w18_1
   BCS   .loop@3_continue
   LDA   __local_f2__w7
   SEC
   SBC   #$01
   STA   __local_f2__w7
   BCS   .carry_inc@5
   DEC   __local_f2__w18_1
.carry_inc@5:
   LDA   (__local_f2__w7),Y
   TAX
   LDA   (__local_f2__q17),Y
   STA   (__local_f2__w7),Y
   TXA
   STA   (__local_f2__q17),Y
   INC   __local_f2__q17
   BNE   .loop@8_continue
   INC   __local_f2__compound_literal_2
   JMP   .loop@8_continue
.loop@3_break:
   RTS
.f2@rot@1:
   CMP   (__local_f2__w7),Y
   BNE   .loop@2_break
   INC   __local_f2__q17
   BNE   .inc_done@1
   INC   __local_f2__compound_literal_2
.inc_done@1:
   INC   __local_f2__w7
   BNE   .loop@2_continue
   INC   __local_f2__w18_1
.loop@2_continue:
   LDA   (__local_f2__q17),Y
   STA   __local_f2__n19
   BNE   .f2@rot@1
.loop@2_break:
   LDY   #$00
   LDA   (__local_f2__w7),Y
   EOR   #$FF
   SEC
   ADC   __local_f2__n19
   EOR   g1
   STA   g1
   LDA   #<(nod+64)
   STA   __local_f2__p9_0
   LDA   #>(nod+64)
   STA   __local_f2__p9_1
.loop@3_continue:
   LDA   __local_f2__p9_1
   CMP   #>nod
   BNE   .jcmp_skip@1
   LDA   __local_f2__p9_0
   CMP   #<nod
   BEQ   .loop@3_break
.jcmp_skip@1:
   LDA   __local_f2__p9_0
   SEC
   SBC   #$10
   STA   __local_f2__p9_0
   BCS   .carry_inc@3
   DEC   __local_f2__p9_1
.carry_inc@3:
   LDA   g0
   LSR
   AND   #$01
   TAX
   LDA   __local_f2__p9_0
   CLC
   ADC   #$03
   STA   __local_f2__n19
   LDA   __local_f2__p9_1
   ADC   #$00
   STA   __local_f2__w7
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   tt+6,X
   STA   (__local_f2__n19),Y
   LDY   #$0E
   LDA   (__local_f2__p9_0),Y
   STA   __local_f2__w7
   INY
   LDA   (__local_f2__p9_0),Y
   STA   __local_f2__w18_1
   LDY   #$01
   LDA   (__local_f2__w7),Y
   STA   __local_f2__n19
   INY
   LDA   (__local_f2__w7),Y
   STA   __local_f2__0
   LDA   g1
   CLC
   ADC   __local_f2__n19
   STA   __local_f2__n19
   LDA   g1+1
   ADC   __local_f2__0
   STA   __local_f2__0
   LDA   gu
   CMP   __local_f2__n19
   LDA   gu+1
   SBC   __local_f2__0
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BPL   .f2@reach@0
.if_else@11:
   LDA   #$00
   STA   __local_f2__n19
   JMP   .loop@7_continue
.f2@reach@0:
   LDA   z0
   LSR
   AND   #$03
   TAX
   LDY   #$00
   LDA   (__local_f2__p9_0),Y
   AND   gu,X
   STA   __local_f2__p13_1
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDY   #$0A
   LDA   (__local_f2__p9_0),Y
   ORA   nod+10,X
   STA   __zpabi_f0__a2_0
   INY
   LDA   (__local_f2__p9_0),Y
   ORA   nod+11,X
   STA   __zpabi_f0__a2_1
   INY
   LDA   (__local_f2__p9_0),Y
   ORA   nod+12,X
   STA   __zpabi_f0__a2_2
   INY
   LDA   (__local_f2__p9_0),Y
   ORA   nod+13,X
   STA   __zpabi_f0__a2_3
   LDX   #$FF
   LDY   __local_f2__p13_1
   TXA
   JSR   f0
   CLC
   ADC   gu
   STA   gu
   BCC   .carry_inc@7
   INC   gu+1
.carry_inc@7:
   LDA   #<(tt+16)
   STA   __local_f2__p13_0
   LDA   #>(tt+16)
   STA   __local_f2__p13_1
.loop@5_continue:
   LDA   __local_f2__p13_1
   CMP   #>tt
   BNE   .jcmp_skip@3
   LDA   __local_f2__p13_0
   CMP   #<tt
   BNE   .lb_skip@1
   JMP   .loop@3_continue
.lb_skip@1:
.jcmp_skip@3:
   LDA   __local_f2__p13_0
   SEC
   SBC   #$04
   STA   __local_f2__p13_0
   BCS   .carry_inc@4
   DEC   __local_f2__p13_1
.carry_inc@4:
   LDY   #$0A
   LDA   (gp),Y
   CLC
   ADC   __local_f2__v5_3
   PHA
   LDY   #$08
   LDA   (gp),Y
   STA   __local_f2__n19
   INY
   LDA   (gp),Y
   STA   __local_f2__0
   LDA   __local_f2__a0_0
   SEC
   SBC   __local_f2__n19
   STA   __local_f2__w18_1
   LDA   __local_f2__a0_1
   SBC   __local_f2__0
   STA   __local_f2__w7
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   STA   __local_f2__n19
   ASL
   ORA   __local_f2__n19
   TAX
   LDA   #$00
   STA   mm,X
   STA   mm+2,X
   STA   mm+3,X
   PLA
   STA   mm+1,X
   LDA   __local_f2__w18_1
   STA   mm+4,X
   LDA   __local_f2__w7
   STA   mm+5,X
   LDX   #$01
   DEX
   BEQ   .loop@5_continue

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@9_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@2
   JMP   .loop@9_break
.lb_skip@2:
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
   BCC   .carry_inc@6
   INC   __local_sum_rest__t_2
.carry_inc@6:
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
   TAX
   LDA   wt,X
   PHA
   LDY   wt+1,X
   TYA
   TAX
   PLA
   JSR   mix
   LDA   __local_sum_rest__k
   ORA   __local_sum_rest__t_2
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
   ORA   __local_sum_rest__t_2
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
   JMP   .loop@9_start
.loop@9_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@5:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@5
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@6:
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
   BCC   .sum_rest@rot@6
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

   LDA   #$00
   STA   $C0
.loop@12_start:
   LDA   $C0
   CMP   #$03
   BCC   .lb_skip@3
   JMP   .loop@12_break
.lb_skip@3:
   EOR   #$FF
   STA   $84
   LDY   #$0A
   LDA   (gp),Y
   STA   __zpabi_f0__a2_0
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_1
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_2
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a2_3
   LDX   #$7F
   LDY   $84
   LDA   #$FF
   JSR   f0
   BEQ   .if_end@13
   INC   g0
.if_end@13:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   $84
   INY
   LDA   (gp),Y
   STA   $85
   LDY   #$00
   LDA   ($84),Y
   STA   $84
   SEC
   LDA   SSP
   SBC   #$09
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   LDA   #<z0
   INY
   STA   (SSP),Y
   LDA   #>z0
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$C0
   INY
   STA   (SSP),Y
   LDA   #$3F
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $85
   STX   $86
   LDY   #$00
   LDA   ($85),Y
   CLC
   ADC   #$03
   STA   ($85),Y
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   wt+6
   STA   $87
   LDA   wt+7
   STA   $86
   LDY   #$01
   LDA   (gp),Y
   STA   $84
   INY
   LDA   (gp),Y
   STA   $85
   LDA   $87
   SEC
   SBC   $84
   STA   $84
   LDA   $86
   SBC   $85
   TAX
   LDA   $84
   JSR   f2
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   mm+10
   STA   $85
   LDY   mm+11
   LDA   tt+12
   LDX   #$FF
   SEC
.div_loop@9:
   INX
   SBC   #$7F
   BCS   .div_loop@9
   STX   $84
   LDA   gf
   STA   __zpabi_f0__a2_0
   LDA   gf+1
   STA   __zpabi_f0__a2_1
   LDA   gf+2
   STA   __zpabi_f0__a2_2
   LDA   gf+3
   STA   __zpabi_f0__a2_3
   TYA
   TAX
   LDY   $84
   LDA   $85
   JSR   f0
   BEQ   .if_end@14
   INC   g0
.if_end@14:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$03
   LDA   (gp),Y
   STA   $88
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   STA   $87
   LDA   #>nod
   ADC   #$00
   STA   $86
   LDA   #$05
   CLC
   ADC   gp
   STA   $85
   LDA   #$00
   ADC   gp+1
   STA   $84
   SEC
   LDA   SSP
   SBC   #$09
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
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   #$C0
   INY
   STA   (SSP),Y
   LDA   #$E1
   INY
   STA   (SSP),Y
   LDA   #$E4
   INY
   STA   (SSP),Y
   LDA   #$4B
   INY
   STA   (SSP),Y
   JSR   f1
   STA   $85
   STX   $86
   LDY   #$00
   LDA   ($85),Y
   CLC
   ADC   #$03
   STA   ($85),Y
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$08
   LDA   (gp),Y
   STA   $85
   INY
   LDA   (gp),Y
   STA   $84
   TAX
   DEX
   LDA   $85
   JSR   f2
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   INC   $C0
   JMP   .loop@12_start
.loop@12_break:
   LDA   z0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $84
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $84
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $84
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $84
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $84
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $84
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $84
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $84
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $84
   LDA   h+1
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

gl:
   DC.L  $89ABCDEF

gu:
   DC.L  $0000004D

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

vl:
   DC.L  $00010000

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   gf
   STA   gf+1
   STA   wt+1
   STA   wt+2
   STA   wt+7
   STA   vw+1
   LDA   #$03
   STA   g0
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   LDA   #$09
   STA   z0
   STA   vw
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #$20
   STA   gf+2
   LDA   #$40
   STA   gf+3
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #$01
   STA   wt
   STA   wt+3
   LDA   #$FF
   STA   wt+4
   STA   wt+5
   LDA   #$80
   STA   wt+6
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
