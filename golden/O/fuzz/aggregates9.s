SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
z0	EQU	$28
z1	EQU	$29
gl	EQU	$2B
tt	EQU	$2F
zp	EQU	$3F
vw	EQU	$41
gp	EQU	$43
g0	EQU	$45
__local_sum_rest__t_3	EQU	$80
__zpabi_f1__a1_0	EQU	$80
__local_sum_rest__t_2	EQU	$81
__zpabi_f1__a1_1	EQU	$81
__local_sum_rest__t_0	EQU	$82
__zpabi_f1__a1_2	EQU	$82
__local_sum_rest__0	EQU	$83
__zpabi_f1__a1_3	EQU	$83
__local_sum_rest__k	EQU	$84
__local_mix__4	EQU	$8B
__local_mix__5	EQU	$8C
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=true
; def f1 params=__zpabi_f1__a0_0,__zpabi_f1__a0_1,__zpabi_f1__a1_0,__zpabi_f1__a1_1,__zpabi_f1__a1_2,__zpabi_f1__a1_3 locals=__local_f1__rr,__local_f1__0,__local_f1__a0,__local_f1__2 indirect=false in_cycle=false param_regs=A,X,,,, changes=__zpabi_f1__a0_0,__zpabi_f1__a0_1 nz=true preserves=X,Y
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f0 -> f0
; call main -> f0
; call main -> f1
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gu section=.data local=false zero=false
; item gf section=.data local=false zero=false
; item gd section=.data local=false zero=false
; item nod section=.data local=false zero=false
; item ps section=.data local=false zero=false
; item mm section=.data local=false zero=false
; item by section=.data local=false zero=false
; item wt section=.data local=false zero=false
; item m2 section=.bss local=false zero=true
; item buf section=.data local=false zero=false
; item sb section=.data local=false zero=false
; item msg section=.rodata local=false zero=false
; item vb section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=15 weights=8:1,9:1,10:1,11:2,13:2,14:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=9 weights=0:1,1:1,2:1,3:1,4:1,5:1,6:1,7:1,8:1
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp tt size=16 at=auto def=true init=$01,$FF,$02,$03,$04,$05,$00,$00,$00,$80,$00,$00,$00,$00,$00,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vw size=2 at=auto def=true init=$09,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=338
; zp g0 size=1 at=auto def=true init=$03 weight=82
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   ; prologue: 7 arg bytes, 5 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$06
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

   LDY   #$0A
   LDA   (FP),Y
   AND   #$03
   STA   $C0
   BEQ   .if_end@0
   SEC
   SBC   #$01
   STA   $83
   LDA   by+6
   STA   $82
   CLC
   LDA   FP
   ADC   #$02
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$07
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
   LDA   z0
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $82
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
   LDA   ($80),Y
   EOR   by+10
   STA   $81
   LDA   $C0
   AND   #$03
   TAX
   LDA   gu,X
   SEC
   LDY   #$0E
   SBC   (FP),Y
   ORA   $81
   STA   $80
   LDY   #$0C
   LDA   (FP),Y
   AND   $80
   AND   #$07
   BEQ   .case@1
   CMP   #$01
   BEQ   .case@2
   CMP   #$02
   BEQ   .case@4
   CMP   #$03
   BEQ   .lb_skip@0
   CMP   #$04
   BEQ   .case@6
   BNE   .default@7
.case@1:
   LSR   z1+1
   ROR   z1
   LSR   z1+1
   ROR   z1
.lb_skip@0:
   JMP   .switch@0_break
.case@2:
   LDA   #<mm
   STA   $82
   LDX   #>mm
   LDA   #$02
   STA   $81
.f0@rot@0:
   LDA   g0
   CLC
   ADC   vb+1
   STA   g0
   LDA   vb+1
   CLC
   ADC   #$01
   STA   vb+1
   LDA   vb+1
   LSR
   BCC   .if_end@3
   INC   g1
   BNE   .inc_done@0
   INC   g1+1
.inc_done@0:
.if_end@3:
   LDA   $82
   CLC
   ADC   #$06
   STA   $82
   BCC   .loop@3_start
   INX
.loop@3_start:
   DEC   $81
   BNE   .f0@rot@0
   BEQ   .switch@0_break
.case@4:
   LDA   z0
   ORA   #$05
   STA   z0
   JMP   .switch@0_break
.case@6:
.default@7:
   LDY   #$0E
   LDA   (FP),Y
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   $83
   LDA   #>tt
   ADC   #$00
   STA   $84
   LDA   (FP),Y
   LSR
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
.copy@4:
   DEY
   LDA   ($83),Y
   STA   ($81),Y
   TYA
   BNE   .copy@4
.switch@0_break:
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   $81
   LDA   #>tt
   ADC   #$00
   STA   $82
   LDX   #$04
.copy@5:
   DEX
   TXA
   TAY
   LDA   ($81),Y
   STA   $80
   LDY   #$08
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
   BNE   .copy@5

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$0E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$06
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

   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   g0
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@8_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@1
   JMP   .loop@8_break
.lb_skip@1:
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
   BCC   .carry_inc@2
   INC   __local_sum_rest__t_2
.carry_inc@2:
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
   JMP   .loop@8_start
.loop@8_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@1:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@1
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@2:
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
   BCC   .sum_rest@rot@2
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@2
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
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
.shift_loop@0:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@0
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

   ; prologue: 0 arg bytes, 16 local bytes, 4 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$11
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
   LDA   $C3
   INY
   STA   (FP),Y

   LDA   #$00
.loop@11_start:
   STA   $C3
   CMP   #$03
   BCC   .lb_skip@2
   JMP   .loop@11_break
.lb_skip@2:
   LDA   z0
   STA   $8B
   LDA   gp
   ADC   #$0A
   STA   $87
   LDA   gp+1
   ADC   #$00
   STA   $85
   LDA   g0
   LSR
   AND   #$01
   ASL
   CLC
   ADC   $87
   STA   $84
   BCC   .carry_inc@3
   INC   $85
.carry_inc@3:
   LDY   #$00
   LDA   ($84),Y
   STA   $8A
   INY
   LDA   ($84),Y
   STA   $89
   LDA   nod+30
   STA   $84
   LDA   nod+31
   STA   $85
   DEY
   LDA   ($84),Y
   STA   $88
   LDA   $C3
   AND   #$03
   TAY
   ASL
   ASL
   ASL
   ASL
   STA   $87
   LDA   #>(nod+3)
   STA   $85
   LDA   #<(nod+3)
   CLC
   ADC   $87
   STA   $84
   BCC   .carry_inc@4
   INC   $85
.carry_inc@4:
   LDA   $88
   AND   ($84),Y
   STA   $86
   CLC
   LDA   FP
   ADC   #$05
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$07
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
   LDA   $8B
   INY
   STA   (SSP),Y
   LDA   #$02
   INY
   STA   (SSP),Y
   LDA   $8A
   INY
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@5
   INC   g1+1
.carry_inc@5:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   gp
   CLC
   ADC   #$0A
   STA   $87
   LDA   gp+1
   ADC   #$00
   STA   $86
   LDA   z0
   AND   #$01
   ASL
   CLC
   ADC   $87
   STA   $85
   BCC   .carry_inc@6
   INC   $86
.carry_inc@6:
   LDY   #$00
   LDA   ($85),Y
   STA   $84
   INY
   LDA   ($85),Y
   TAX
   LDY   #$07
   LDA   (gp),Y
   STA   __zpabi_f1__a1_0
   LDA   #$00
   STA   __zpabi_f1__a1_1
   STA   __zpabi_f1__a1_3
   LDA   #$04
   STA   __zpabi_f1__a1_2
   LDA   $84
   JSR   f1
   EOR   g1
   STA   g1
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   $89
   LDA   gp
   CLC
   ADC   #$0A
   STA   $87
   LDA   gp+1
   ADC   #$00
   STA   $85
   LDA   $C3
   CLC
   ADC   #$01
   STA   $C2
   AND   #$01
   ASL
   STA   $86
   CLC
   ADC   $87
   STA   $84
   BCC   .carry_inc@7
   INC   $85
.carry_inc@7:
   LDA   ($84),Y
   STA   HARGS
   INY
   LDA   ($84),Y
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $88
   LDA   HARGS+5
   STA   $87
   LDY   #$0A
   LDA   z0
   AND   (gp),Y
   STA   $86
   CLC
   LDA   FP
   ADC   #$09
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$07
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
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   #$02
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
   JSR   f0
   LDY   #$09
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@8
   INC   g1+1
.carry_inc@8:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   wt+4
   STA   $89
   LDA   wt+5
   STA   $88
   LDA   gp
   CLC
   ADC   #$0A
   STA   $85
   LDA   gp+1
   ADC   #$00
   STA   $87
   LDA   z0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   CLC
   ADC   $85
   STA   $86
   BCC   .carry_inc@9
   INC   $87
.carry_inc@9:
   LDY   #$00
   LDA   ($86),Y
   STA   $85
   INY
   LDA   ($86),Y
   STA   $84
   LDA   $89
   ORA   $85
   STA   $C1
   LDA   $88
   ORA   $84
   STA   $C0
   LDA   $C3
   LSR
   AND   #$0F
   TAX
   LDA   by,X
   STA   $8A
   LDY   #$0E
   LDA   (gp),Y
   STA   $85
   INY
   LDA   (gp),Y
   STA   $86
   DEY
   LDA   ($85),Y
   STA   $84
   INY
   LDA   ($85),Y
   STA   $86
   LDA   $84
   CLC
   ADC   #$03
   STA   $85
   BCC   .carry_inc@10
   INC   $86
.carry_inc@10:
   LDA   z0
   LSR
   AND   #$03
   TAY
   LDA   ($85),Y
   STA   $89
   LDY   #$0E
   LDA   (gp),Y
   STA   $84
   INY
   LDA   (gp),Y
   STA   $85
   LDY   #$01
   LDA   ($84),Y
   STA   $88
   INY
   LDA   ($84),Y
   STA   $87
   LDA   nod+5
   STA   $86
   CLC
   LDA   FP
   ADC   #$0D
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $84
   DEY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $8A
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
   JSR   f0
   LDY   #$0D
   LDA   (FP),Y
   STA   __zpabi_f1__a1_0
   INY
   LDA   (FP),Y
   STA   __zpabi_f1__a1_1
   INY
   LDA   (FP),Y
   STA   __zpabi_f1__a1_2
   INY
   LDA   (FP),Y
   STA   __zpabi_f1__a1_3
   LDX   $C0
   LDA   $C1
   JSR   f1
   CLC
   ADC   g0
   STA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   $C2
   JMP   .loop@11_start
.loop@11_break:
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
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   CLC
   LDA   FP
   ADC   #$12
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$11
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

vl:
   DC.L  $00010000

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   tt+6
   STA   tt+7
   STA   tt+8
   STA   tt+10
   STA   tt+11
   STA   tt+12
   STA   tt+13
   STA   tt+14
   STA   tt+15
   STA   vw+1
   LDA   #$03
   STA   g0
   STA   tt+3
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   STA   tt+2
   LDA   #$09
   STA   z0
   STA   vw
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
   LDA   #$01
   STA   tt
   LDA   #$FF
   STA   tt+1
   LDA   #$04
   STA   tt+4
   LDA   #$05
   STA   tt+5
   LDA   #$80
   STA   tt+9
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   RTS
