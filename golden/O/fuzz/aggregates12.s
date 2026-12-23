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
vb	EQU	$41
gp	EQU	$44
g0	EQU	$46
__local_sum_rest__t_3	EQU	$80
__zpabi_f1__a0_0	EQU	$80
__local_sum_rest__t_2	EQU	$81
__zpabi_f1__a0_1	EQU	$81
__local_sum_rest__t_0	EQU	$82
__zpabi_f1__a0_2	EQU	$82
__local_sum_rest__0	EQU	$83
__zpabi_f1__a2	EQU	$83
__local_sum_rest__k	EQU	$84
__local_f1__q6	EQU	$85
__local_f1__1	EQU	$86
__local_f1__2	EQU	$87
__local_f1__3	EQU	$88
__local_mix__4	EQU	$8B
__local_mix__5	EQU	$8C
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=true
; def f1 params=__zpabi_f1__0_0,__zpabi_f1__0_1,__zpabi_f1__a0_0,__zpabi_f1__a0_1,__zpabi_f1__a0_2,__zpabi_f1__a1,__zpabi_f1__a2 locals=__local_f1__0,__local_f1__q6,__local_f1__1,__local_f1__2,__local_f1__3 indirect=false in_cycle=false param_regs=A,X,,,,Y,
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
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=8 weights=3:1,4:1,5:1,6:2
; branches f1 count=5 weights=0:1,3:2,4:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=6 weights=0:1,1:16,2:1,3:1,4:1,5:1
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp tt size=16 at=auto def=true init=$01,$FF,$02,$03,$04,$05,$00,$00,$00,$80,$00,$00,$00,$00,$00,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vb size=3 at=auto def=true init=$01,$02,$03
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=226
; zp g0 size=1 at=auto def=true init=$03 weight=54
; runtime hargs_size=32 hargs_need=20
; soft_stack
; @zp-link-meta-end

f0:
   SUBROUTINE

   ; prologue: 9 arg bytes, 5 local bytes, 1 callee-saved bytes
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
   BNE   .lb_skip@0
   JMP   .if_end@0
.lb_skip@0:
   SEC
   SBC   #$01
   STA   $84
   LDA   z0
   LSR
   AND   #$01
   ASL
   STA   $81
   ASL
   CLC
   ADC   $81
   TAX
   LDA   mm+4,X
   STA   $83
   LDA   mm+5,X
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
   SBC   #$09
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
   LDA   $84
   INY
   STA   (SSP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$07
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
   BCC   .carry_inc@0
   INC   g1+1
.carry_inc@0:
.if_end@0:
   LDA   $C0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod+10,X
   STA   $83
   LDA   nod+13,X
   STA   $80
   LDA   #<(vb+1)
   STA   $81
   LDA   #>(vb+1)
   STA   $82
   LDA   vb+1
   SEC
   SBC   #$01
   STA   vb+1
   LDA   g0
   AND   #$01
   TAY
   LDA   vb+1,Y
   CLC
   ADC   #$04
   STA   vb+1,Y
   LDA   g0
   AND   #$01
   TAY
   LDA   #$E6
   STA   vb+1,Y
   LDA   #<buf
   STA   $81
   LDA   #>buf
   STA   $82
   LDY   #$00
   BEQ   .loop@0_start
.f0@rot@0:
   CMP   #$61
   BCC   .if_end@3
   CMP   #$7B
   BCS   .if_end@3
   SEC
   SBC   #$20
   STA   ($81),Y
.if_end@3:
   INC   $81
   BNE   .loop@0_start
   INC   $82
.loop@0_start:
   LDA   ($81),Y
   BNE   .f0@rot@0
   LDA   z0
   LSR
   AND   #$03
   STA   $80
   ASL
   ASL
   TAX
   LDA   tt+1,X
   BNE   .if_end@4
   LDY   #$0E
   LDA   (gp),Y
   STA   $80
   INY
   LDA   (gp),Y
   STA   $81
   LDA   $C0
   LDY   #$00
   STA   ($80),Y
.if_end@4:
   LDA   g0
   CLC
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
   LDY   #$08
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $C0
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$00
   INY
   STA   (DPTR),Y
   LDA   $81
   INY
   STA   (DPTR),Y
   LDA   #$00
   INY
   STA   (DPTR),Y

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   CLC
   LDA   FP
   ADC   #$10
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

   STA   __local_f1__2
   STX   __local_f1__3
   LDA   #<msg
   STA   __local_f1__q6
   LDA   #>msg
   STA   __local_f1__1
   LDX   #$00
   LDY   #$00
.loop@1_continue:
   LDA   (__local_f1__q6),Y
   INC   __local_f1__q6
   BNE   .inc_done@1
   INC   __local_f1__1
.inc_done@1:
   ORA   #$00
   BEQ   .loop@1_break
   INX
   JMP   .loop@1_continue
.loop@1_break:
   TXA
   BEQ   .if_end@5
   INC   g0
.if_end@5:
   LDA   gu+1
   STA   vb+1
   LDA   __zpabi_f1__a2
   LSR
   AND   #$0F
   TAX
   LDA   by,X
   LDX   #$FF
   SEC
.div_loop@0:
   INX
   SBC   #$05
   BCS   .div_loop@0
   ADC   #$05
   ASL
   STA   __local_f1__q6
   LSR
   TYA
   ROR
   SEC
   SBC   __local_f1__q6
   STA   HARGS
   STY   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   STA   vb+1
   LDX   #$04
.copy@6:
   DEX
   TXA
   TAY
   LDA   gu,X
   STA   (__local_f1__2),Y
   TXA
   BNE   .copy@6
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@2_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@1
   JMP   .loop@2_break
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
   BCC   .carry_inc@1
   INC   __local_sum_rest__t_2
.carry_inc@1:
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
   JMP   .loop@2_start
.loop@2_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@2:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@2
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@3:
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
   BCC   .sum_rest@rot@3
   LDA   zp+1
   CMP   #>by
   BNE   .thread@0
   LDA   zp
   CMP   #<by
   BEQ   .cmp_true@3
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@3:
   LDA   #$01
.cmp_end@4:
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
.shift_loop@1:
   ASL   __local_mix__4
   ROL   __local_mix__5
   DEX
   BNE   .shift_loop@1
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

   ; prologue: 0 arg bytes, 17 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$13
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$12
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
.loop@5_start:
   LDA   $C0
   CMP   #$03
   BCC   .lb_skip@2
   JMP   .loop@5_break
.lb_skip@2:
   LDA   g0
   ADC   #$01
   STA   $84
   AND   #$03
   TAX
   LDA   gu,X
   STA   $8A
   LDX   #$03
.main@reroll@0:
   LDA   gl,X
   STA   HARGS,X
   DEX
   BPL   .main@reroll@0
   LDA   #$E9
   STA   HARGS+4
   LDA   #$50
   STA   HARGS+5
   LDA   #$8F
   STA   HARGS+6
   LDA   #$78
   STA   HARGS+7
   JSR   udivmod32
   LDA   HARGS+12
   STA   $89
   LDA   HARGS+13
   STA   $88
   LDA   HARGS+14
   STA   $87
   LDA   HARGS+15
   STA   $86
   CLC
   LDA   FP
   ADC   #$02
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   SEC
   LDA   SSP
   SBC   #$09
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
   LDA   #$3B
   INY
   STA   (SSP),Y
   LDA   #$15
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$04
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@2
   INC   g1+1
.carry_inc@2:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$02
   STA   __zpabi_f1__a0_0
   LDA   #$00
   STA   __zpabi_f1__a0_1
   LDA   #$01
   STA   __zpabi_f1__a0_2
   LDY   g0
   LDA   $C0
   SEC
   SBC   #$DB
   STA   __zpabi_f1__a2
   CLC
   LDA   FP
   ADC   #$06
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   $84
   LDX   $85
   JSR   f1
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@3
   INC   g1+1
.carry_inc@3:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   STA   $8B
   LDA   gl
   EOR   #$FF
   STA   $8A
   LDA   gl+1
   EOR   #$FF
   STA   $89
   LDA   gl+2
   EOR   #$FF
   STA   $88
   LDA   gl+3
   EOR   #$FF
   STA   $87
   LDA   z0
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod,X
   STA   $86
   CLC
   LDA   FP
   ADC   #$0A
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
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
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $8B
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$0C
   LDA   (FP),Y
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@4
   INC   g1+1
.carry_inc@4:
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDY   #$00
   LDA   (gp),Y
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
   LDA   by+3
   STA   $86
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   STA   $84
   ASL
   ASL
   TAX
   LDA   tt+1,X
   BEQ   .cond_else@7
   LDX   $C0
   JMP   .cond_end@8
.cond_else@7:
   LDY   #$0E
   LDA   (gp),Y
   STA   $84
   LDY   #$00
   LDA   ($84),Y
   TAX
.cond_end@8:
   CLC
   LDA   FP
   ADC   #$0E
   STA   $84
   LDA   FP+1
   ADC   #$00
   STA   $85
   LDA   $89
   STA   __zpabi_f1__a0_0
   LDA   $88
   STA   __zpabi_f1__a0_1
   LDA   $87
   STA   __zpabi_f1__a0_2
   STX   __zpabi_f1__a2
   LDA   $84
   LDX   $85
   LDY   $86
   JSR   f1
   LDY   #$0E
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $84
   LDA   g1
   CLC
   ADC   $85
   STA   g1
   LDA   g1+1
   ADC   $84
   STA   g1+1
   LDA   g0
   STA   $84
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   INC   $C0
   JMP   .loop@5_start
.loop@5_break:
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
   ADC   #$13
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$12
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

vw:
   DC.W  $0009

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
   LDA   #$03
   STA   g0
   STA   tt+3
   STA   vb+2
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   STA   tt+2
   STA   vb+1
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
   LDA   #$01
   STA   tt
   STA   vb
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
