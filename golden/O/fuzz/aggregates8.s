SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
z0	EQU	$28
z1	EQU	$29
zp	EQU	$2B
gp	EQU	$2D
g0	EQU	$2F
gl	EQU	$30
__local_sum_rest__t_3	EQU	$80
__local_f3__1	EQU	$81
__local_sum_rest__t_2	EQU	$81
__local_f3__2	EQU	$82
__local_sum_rest__t_0	EQU	$82
__local_f3__3	EQU	$83
__local_sum_rest__0	EQU	$83
__local_sum_rest__k	EQU	$84
__local_f3__a0	EQU	$85
__local_mix__4	EQU	$8B
__local_mix__5	EQU	$8C
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=true
; def f1 params= locals= indirect=false in_cycle=true
; def f2 params= locals= indirect=false in_cycle=false
; def f3 params=__zpabi_f3__a0 locals=__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__4,__local_f3__a0 indirect=false in_cycle=false param_regs=A
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f0 -> f0
; call f1 -> f0
; call f1 -> f1
; call f2 -> f0
; call f2 -> f1
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f3
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=true zero=false
; item f1 section=.text local=true zero=false
; item f2 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gu section=.data local=false zero=false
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
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=3 weights=2:2
; branches f1 count=8 weights=0:2,1:1,2:1,3:1,4:2
; branches f2 count=36 weights=10:1,11:8,12:1,13:16,14:16,15:1,16:16,17:1,18:2,19:1,21:1,22:8,23:8,24:16,25:2,26:1,27:8,28:1,29:8,30:8,31:64,32:64,33:128,34:16,35:16
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=994
; zp g0 size=1 at=auto def=true init=$03 weight=158
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89 weight=20
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   ; prologue: 13 arg bytes, 6 local bytes
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$07
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$0B
   LDA   (FP),Y
   AND   #$03
   BNE   .lb_skip@0
   JMP   .if_end@0
.lb_skip@0:
   SEC
   SBC   #$01
   STA   $86
   LDA   #$00
   STA   $85
   STA   $84
   STA   $83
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
   SBC   #$0D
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
   LDA   $86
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
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$89
   INY
   STA   (SSP),Y
   LDA   #$26
   INY
   STA   (SSP),Y
   LDA   #$AB
   INY
   STA   (SSP),Y
   LDA   #$94
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$02
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@0
   INC   g1+1
.carry_inc@0:
.if_end@0:
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $81
   LDA   #>vb
   ADC   #$00
   STA   $82
   LDY   #$00
   LDA   ($81),Y
   CLC
   ADC   #$01
   STA   ($81),Y
   LDA   vb
   EOR   z0
   STA   vb
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $80
   LDA   #>vb
   ADC   #$00
   STA   $81
   LDA   ($80),Y
   CLC
   ADC   g0
   STA   g0
   CLC
   ADC   #$01
   AND   #$01
   CLC
   ADC   #<vb
   STA   $80
   LDA   #>vb
   ADC   #$00
   STA   $81
   LDA   #$0F
   STA   ($80),Y
   LDA   z0
   AND   #$01
   ASL
   STA   $81
   ASL
   CLC
   ADC   $81
   CLC
   ADC   #<mm
   STA   $81
   LDA   #>mm
   ADC   #$00
   STA   $82
   LDX   #$06
.copy@1:
   DEX
   TXA
   TAY
   LDA   ($81),Y
   STA   $80
   LDY   #$09
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   TXA
   TAY
   LDA   $80
   STA   (DPTR),Y
   TXA
   BNE   .copy@1

   ; epilogue
   CLC
   LDA   FP
   ADC   #$15
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$07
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

   ; prologue: 1 arg bytes, 6 local bytes
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$07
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
   STA   $8B
   CLC
   ADC   #$01
   AND   #$03
   STA   $8A
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   $83
   LDA   #>tt
   ADC   #$00
   STA   $84
   LDA   $8B
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   $81
   LDA   #>tt
   ADC   #$00
   STA   $82
   LDY   #$04
.copy@2:
   DEY
   LDA   ($83),Y
   STA   ($81),Y
   TYA
   BNE   .copy@2
   LDA   #<(mm+12)
   STA   $89
   LDA   #>(mm+12)
   STA   $88
   LDA   #<mm
   STA   $86
   LDA   #>mm
   STA   $87
.loop@0_start:
   CLC
   LDA   gl
   EOR   #$FF
   STA   $83
   LDA   gl+1
   EOR   #$FF
   STA   $82
   LDA   gl+2
   EOR   #$FF
   STA   $81
   LDA   gl+3
   EOR   #$FF
   STA   $80
   LDA   gl
   AND   $83
   STA   $83
   LDA   gl+1
   AND   $82
   STA   $82
   LDA   gl+2
   AND   $81
   STA   $81
   LDA   gl+3
   AND   $80
   STA   $80
   LDA   $83
   ORA   $82
   ORA   $81
   ORA   $80
   BEQ   .if_end@3
   LDA   g0
   LDY   #$07
   STA   (gp),Y
.if_end@3:
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDY   #$0A
   LDA   (gp),Y
   STA   $85
   INY
   LDA   (gp),Y
   STA   $84
   LDA   z0
   ADC   #$01
   AND   #$01
   ASL
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   mm+4,X
   STA   $81
   LDA   mm+5,X
   STA   $80
   LDA   $81
   ASL
   LDA   $80
   ROL
   STA   $83
   LDA   #$00
   ROL
   STA   $82
   LDY   #$01
   LDA   (gp),Y
   STA   $81
   INY
   LDA   (gp),Y
   STA   $80
   LDA   $83
   SEC
   SBC   $81
   STA   $81
   LDA   $82
   SBC   $80
   STA   $80
   LDA   $85
   CLC
   ADC   $81
   STA   $81
   LDA   $84
   ADC   $80
   STA   $80
   LDA   $81
   LDY   #$0A
   STA   (gp),Y
   LDA   $80
   INY
   STA   (DPTR),Y
   LDA   $86
   CLC
   ADC   #$06
   STA   $86
   BCC   .carry_inc@1
   INC   $87
.carry_inc@1:
   LDA   $87
   CMP   #>(mm+12)
   BEQ   .lb_skip@1
.lb_skip@2:
   JMP   .loop@0_start
.lb_skip@1:
   LDA   $86
   CMP   #<(mm+12)
   BNE   .lb_skip@2
   LDA   zp+1
   CMP   zp+1
   BNE   .jcmp_skip@0
   LDA   zp
   CMP   zp
   BEQ   .if_end@4
.jcmp_skip@0:
   LDY   #$00
   LDA   (zp),Y
   ORA   #$7F
   ASL
   SEC
   SBC   #$58
   LDY   #$0D
   STA   (gp),Y
.if_end@4:
   LDA   $8B
   BEQ   .if_end@5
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
   JSR   f1
.if_end@5:
   LDY   #$00
   LDA   (zp),Y
   STA   $88
   LDA   #$00
   STA   $87
   STA   $86
   LDA   #$80
   STA   $85
   LDA   #$BE
   STA   $84
   LDY   #$0A
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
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
   SBC   #$0D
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
   LDA   $88
   INY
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
   LDA   z1
   INY
   STA   (SSP),Y
   LDA   z1+1
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$05
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   g1
   CLC
   ADC   $81
   STA   g1
   LDA   g1+1
   ADC   $80
   STA   g1+1

   ; epilogue
   CLC
   LDA   FP
   ADC   #$09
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
   RTS

f2:
   SUBROUTINE

   ; prologue: 6 arg bytes, 14 local bytes, 2 callee-saved bytes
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

   LDY   #$11
   LDA   (FP),Y
   BNE   .cond_else@6
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   STA   $80
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAX
   JMP   .cond_end@7
.cond_else@6:
   LDA   z1
   STA   $80
.cond_end@7:
   LDA   $80
   AND   #$03
   BEQ   .case@2
   CMP   #$01
   BEQ   .case@3
   CMP   #$02
   BNE   .lb_skip@6
   JMP   .case@4
.lb_skip@6:
   JMP   .default@8
.case@2:
.case@3:
   CLC
   LDA   FP
   ADC   #$16
   STA   $86
   LDA   FP+1
   ADC   #$00
   STA   $87
   LDA   z1
   AND   g1
   STA   $81
   LDA   z1+1
   AND   g1+1
   STA   $80
   LDA   $81
   STA   $85
   CLC
   ADC   $80
   STA   $84
   LDY   #$01
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
   STA   $82
   CLC
   LDA   FP
   ADC   #$03
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   DEY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   gu
   INY
   STA   (SSP),Y
   LDA   gu+1
   INY
   STA   (SSP),Y
   LDA   gu+2
   INY
   STA   (SSP),Y
   LDA   gu+3
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$04
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .switch@1_break
   INC   g1+1
   BCS   .switch@1_break
.default@8:
   LDY   #$15
   LDA   (FP),Y
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+1,X
   STA   $81
   LDA   nod+2,X
   STA   $80
   LDA   #$01
   SEC
   SBC   $81
   STA   $81
   LDA   #$00
   SBC   $80
   STA   $80
   LDA   g1
   SEC
   SBC   $81
   STA   g1
   LDA   g1+1
   SBC   $80
   STA   g1+1
.switch@1_break:
   LDY   #$14
   LDA   (FP),Y
   LSR
   LSR
   LSR
   LSR
   LSR
   STA   $89
   LDA   z0
   LSR
   AND   #$01
   ASL
   TAX
   LDA   gu,X
   STA   $81
   LDA   gu+1,X
   STA   $80
   LDA   g1
   CMP   $81
   LDA   g1+1
   SBC   $80
   BCC   .lb_skip@5
   JMP   .if_else@13
.lb_skip@5:
   CLC
   LDA   FP
   ADC   #$16
   STA   $86
   LDA   FP+1
   ADC   #$00
   STA   $87
   LDY   #$0E
   LDA   (gp),Y
   STA   $82
   INY
   LDA   (gp),Y
   STA   $83
   LDY   #$01
   LDA   ($82),Y
   STA   $81
   INY
   LDA   ($82),Y
   STA   $80
   LDA   z1
   ORA   $81
   STA   $85
   LDA   z1+1
   ORA   $80
   STA   $84
   LDY   #$0A
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
   STA   $82
   CLC
   LDA   FP
   ADC   #$09
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0D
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
   LDY   #$15
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   gu
   INY
   STA   (SSP),Y
   LDA   gu+1
   INY
   STA   (SSP),Y
   LDA   gu+2
   INY
   STA   (SSP),Y
   LDA   gu+3
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$0D
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   g1
   CLC
   ADC   $81
   STA   g1
   LDA   g1+1
   ADC   $80
   STA   g1+1
   JMP   .if_end@12
.if_else@13:
   LDY   #$16
   LDA   (FP),Y
   AND   #$03
   ASL
   ASL
   TAX
   LDA   tt+1,X
   BNE   .if_end@14
   LDY   #$11
   LDA   (FP),Y
   STA   z0
.if_end@14:
   LDA   #<ps
   STA   $88
   LDX   #>ps
.loop@12_start:
   CMP   #<(ps+6)
   TXA
   SBC   #>(ps+6)
   BCC   .f2@reach@0
.loop@12_break:
   LDA   #<m2
   STA   $82
   LDA   #>m2
   STA   $83
   JMP   .loop@14_start
.f2@reach@0:
   LDA   vl
   STA   $87
   LDA   vl+1
   STA   $86
   LDA   vl+2
   STA   $85
   LDA   vl+3
   STA   $84
   LDA   vl
   STA   $83
   LDA   vl+1
   STA   $82
   LDA   vl+2
   STA   $81
   LDA   vl+3
   STA   $80
   LDA   $87
   SEC
   SBC   $83
   STA   $83
   LDA   $86
   SBC   $82
   STA   $82
   LDA   $85
   SBC   $81
   STA   $81
   LDA   $84
   SBC   $80
   STA   $80
   LDA   $83
   STA   vl
   LDA   $82
   STA   vl+1
   LDA   $81
   STA   vl+2
   LDA   $80
   STA   vl+3
   LDA   #<nod
   STA   $82
   LDA   #>nod
   STA   $83
.loop@13_start:
   LDA   $83
   CMP   #>(nod+64)
   BNE   .jcmp_skip@4
   LDA   $82
   CMP   #<(nod+64)
   BEQ   .loop@13_break
.jcmp_skip@4:
   LDA   $82
   CLC
   ADC   #$10
   STA   $82
   BCC   .loop@13_start
   INC   $83
   BCS   .loop@13_start
.loop@13_break:
   LDA   $88
   CLC
   ADC   #$02
   STA   $88
   BCC   .lb_skip@3
   INX
.lb_skip@3:
   JMP   .loop@12_start
.f2@rot@4:
   LDY   #$00
.f2@rot@2:
   LDA   ($82),Y
   STA   $81
   TYA
   ADC   #$0D
   EOR   $81
   STA   ($82),Y
   INY
   CPY   #$04
   BCC   .f2@rot@2
   LDA   $82
   CLC
   ADC   #$04
   STA   $82
   BCC   .loop@14_start
   INC   $83
.loop@14_start:
   LDA   #<(m2+16)
   STA   $81
   LDA   $82
   CMP   #<(m2+16)
   LDA   $83
   SBC   #>(m2+16)
   BCC   .f2@rot@4
.if_end@12:
   LDA   #<(nod+64)
   STA   $C1
   LDA   #>(nod+64)
   STA   $C0
.loop@18_continue:
   LDA   $C0
   CMP   #>nod
   BNE   .jcmp_skip@5
   LDA   $C1
   CMP   #<nod
   BEQ   .loop@18_break
.jcmp_skip@5:
   LDA   $C1
   SEC
   SBC   #$10
   STA   $C1
   BCS   .carry_inc@7
   DEC   $C0
.carry_inc@7:
   LDY   #$11
   LDA   (FP),Y
   EOR   #$07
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
   JSR   f1
   LDA   #<sb
   STA   $83
   LDA   #>sb
   STA   $84
   LDA   #<msg
   STA   $81
   LDA   #>msg
   STA   $82
   LDY   #$00
.loop@19_continue:
   LDA   ($81),Y
   INC   $81
   BNE   .inc_done@2
   INC   $82
.inc_done@2:
   STA   ($83),Y
   INC   $83
   BNE   .inc_done@3
   INC   $84
.inc_done@3:
   ORA   #$00
   BNE   .loop@19_continue
   BEQ   .loop@18_continue
.loop@18_break:

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$16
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
   RTS
.case@4:
   LDX   #$01
.loop@5_start:
   BNE   .lb_skip@4
   JMP   .switch@1_break
.lb_skip@4:
   LDA   #<nod
   STA   $86
   LDA   #>nod
   STA   $87
.loop@6_start:
   LDA   $87
   CMP   #>(nod+64)
   BNE   .jcmp_skip@3
   LDA   $86
   CMP   #<(nod+64)
   BEQ   .loop@6_break
.jcmp_skip@3:
   LDA   #<buf
   STA   $84
   LDA   #>buf
   STA   $85
   LDA   #<buf
   STA   $82
   LDA   #>buf
   STA   $83
   LDY   #$00
   BEQ   .loop@7_continue
.f2@rot@0:
   CMP   ($82),Y
   BNE   .loop@7_break
   INC   $84
   BNE   .inc_done@0
   INC   $85
.inc_done@0:
   INC   $82
   BNE   .loop@7_continue
   INC   $83
.loop@7_continue:
   LDA   ($84),Y
   STA   $81
   BNE   .f2@rot@0
.loop@7_break:
   LDY   #$00
   LDA   ($82),Y
   EOR   #$FF
   SEC
   ADC   $81
   STA   $81
   LDA   g0
   ASL
   CLC
   ADC   g0
   CLC
   ADC   $81
   STA   g0
   LDY   #$0E
   LDA   ($86),Y
   STA   $83
   INY
   LDA   ($86),Y
   STA   $84
   LDY   #$01
   LDA   ($83),Y
   ORA   z0
   STA   ($83),Y
   LDA   $86
   CLC
   ADC   #$10
   STA   $86
   BCC   .loop@6_start
   INC   $87
   BCS   .loop@6_start
.loop@6_break:
   DEX
   JMP   .loop@5_start

f3:
   SUBROUTINE

   STA   __local_f3__a0
   LDA   g0
   AND   #$03
   ASL
   ASL
   STA   __local_f3__1
   LDA   __local_f3__a0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   CLC
   ADC   __local_f3__1
   TAX
   LDA   nod+39
   STA   m2,X
   TYA
   ASL
   ASL
   TAX
   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f3__1
   LDA   gp+1
   ADC   #$00
   STA   __local_f3__3
   LDA   z0
   AND   #$01
   ASL
   CLC
   ADC   __local_f3__1
   STA   __local_f3__2
   BCC   .carry_inc@8
   INC   __local_f3__3
.carry_inc@8:
   LDY   #$00
   LDA   (gp),Y
   CLC
   ADC   __local_f3__a0
   EOR   #$FF
   SEC
   ADC   (__local_f3__2),Y
   CLC
   ADC   tt+1,X
   CLC
   ADC   #$F2
   STA   tt+1,X
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDY   #$07
   LDA   nod,X
   SEC
   SBC   (gp),Y
   EOR   #$FF
   CMP   #$04
   BCS   .if_end@15
   LDA   gu
   EOR   #$07
   LDY   #$00
   STA   (zp),Y
.if_end@15:
   LDA   #<(by+15)
   LDX   #>(by+15)
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@20_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@7
   JMP   .loop@20_break
.lb_skip@7:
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
   BCC   .carry_inc@9
   INC   __local_sum_rest__t_2
.carry_inc@9:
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
   JMP   .loop@20_start
.loop@20_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@7:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@7
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@8:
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
   BCC   .sum_rest@rot@8
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@8
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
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
.shift_loop@6:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@6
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

   ; prologue: 0 arg bytes, 12 local bytes
   SEC
   LDA   SSP
   SBC   #$0E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0D
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod,X
   STA   $8A
   LDA   gl
   STA   $89
   LDA   gl+1
   STA   $88
   LDA   gl+2
   STA   $87
   LDA   gl+3
   STA   $86
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   LDY   #$01
   LDA   ($80),Y
   STA   $85
   INY
   LDA   ($80),Y
   STA   $84
   LDY   #$0A
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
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
   SBC   #$0D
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
   LDA   $8A
   INY
   STA   (SSP),Y
   LDA   zp
   INY
   STA   (SSP),Y
   LDA   zp+1
   INY
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   $88
   INY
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
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$05
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   g1
   CLC
   ADC   $81
   STA   g1
   LDA   g1+1
   ADC   $80
   STA   g1+1
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   AND   #$03
   TAX
   LDA   mm+6,X
   STA   $84
   LDY   #$0E
   LDA   (gp),Y
   STA   $82
   INY
   LDA   (gp),Y
   STA   $83
   DEY
   LDA   ($82),Y
   STA   $80
   INY
   LDA   ($82),Y
   STA   $81
   LDY   #$06
   LDA   $84
   EOR   ($80),Y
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
   JSR   f1
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   $82
   INY
   LDA   (gp),Y
   STA   $83
   DEY
   LDA   ($82),Y
   STA   $80
   INY
   LDA   ($82),Y
   STA   $81
   LDY   #$04
   LDA   ($80),Y
   STA   $83
   LDY   #$0E
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   DEY
   LDA   ($80),Y
   STA   $82
   INY
   LDA   ($80),Y
   STA   $81
   LDA   $82
   CLC
   ADC   #$03
   STA   $80
   BCC   .carry_inc@10
   INC   $81
.carry_inc@10:
   LDA   z0
   AND   #$03
   TAY
   LDA   $83
   SEC
   SBC   ($80),Y
   STA   $82
   TYA
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+12,X
   STA   $81
   LDA   tt+5
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g0
   LDY   #$01
   STA   (SSP),Y
   LDA   zp
   INY
   STA   (SSP),Y
   LDA   zp+1
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f2
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0E
   LDA   (gp),Y
   STA   $81
   INY
   LDA   (gp),Y
   STA   $82
   DEY
   LDA   ($81),Y
   STA   $80
   INY
   LDA   ($81),Y
   STA   $82
   LDA   $80
   CLC
   ADC   #$03
   STA   $81
   BCC   .carry_inc@11
   INC   $82
.carry_inc@11:
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   ($81),Y
   STA   $80
   JSR   f3
   STA   $81
   STX   $82
   LDY   #$00
   LDA   ($81),Y
   CLC
   ADC   #$03
   STA   ($81),Y
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$0A
   LDA   (gp),Y
   CLC
   ADC   g0
   STA   $88
   LDA   gl
   STA   $87
   LDA   gl+1
   STA   $86
   LDA   gl+2
   STA   $85
   LDA   gl+3
   STA   $84
   LDA   (gp),Y
   STA   $83
   INY
   LDA   (gp),Y
   STA   $82
   CLC
   LDA   FP
   ADC   #$07
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0D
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
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   zp
   INY
   STA   (SSP),Y
   LDA   zp+1
   INY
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
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDA   #$FE
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$0B
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   g1
   CLC
   ADC   $81
   STA   g1
   LDA   g1+1
   ADC   $80
   STA   g1+1
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   f1
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   mm+6
   STA   $83
   LDA   gp
   CLC
   ADC   #$0A
   STA   $81
   LDA   gp+1
   ADC   #$00
   STA   $82
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   LDA   ($81),Y
   STA   $80
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   LDY   #$01
   STA   (SSP),Y
   LDA   #<z0
   INY
   STA   (SSP),Y
   LDA   #>z0
   INY
   STA   (SSP),Y
   LDA   z0
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   LDA   #$8F
   INY
   STA   (SSP),Y
   JSR   f2
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$04
   JSR   f3
   STA   $81
   STX   $82
   LDY   #$00
   LDA   ($81),Y
   CLC
   ADC   #$03
   STA   ($81),Y
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   STA   $80
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   STA   $80
   LDX   gl+3
   JSR   mix
   LDA   gu
   STA   $80
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   STA   $80
   LDX   gu+3
   JSR   mix
   LDA   vw
   STA   $80
   LDX   vw+1
   JSR   mix
   LDA   vl
   STA   $80
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   $80
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   STA   $80
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h
   STA   $80
   LDA   h+1
   AND   #$7F
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$0E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0D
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

gu:
   DC.L  $0000004D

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

h:
   DS.B  2

__zp_init:
   SUBROUTINE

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
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
