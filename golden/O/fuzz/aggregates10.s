SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
wt	EQU	$29
zp	EQU	$31
g0	EQU	$33
gp	EQU	$34
g1	EQU	$36
__local_main__0	EQU	$80
__local_main__1	EQU	$81
__local_main__2	EQU	$82
__local_main__i	EQU	$84
__local_f0__0	EQU	$85
__local_sum_rest__t_3	EQU	$85
__local_f0__1	EQU	$86
__local_sum_rest__t_2	EQU	$86
__local_f0__q1	EQU	$87
__local_f1__1	EQU	$87
__local_sum_rest__t_0	EQU	$87
__local_f0__compound_literal_3	EQU	$88
__local_f1__q6	EQU	$88
__local_sum_rest__0	EQU	$88
__local_f0__compound_literal_2	EQU	$89
__local_sum_rest__k	EQU	$89
__local_f1__a1	EQU	$8B
__local_f1__a0_1	EQU	$8C
__local_mix__4	EQU	$90
__local_mix__5	EQU	$91
__local_mix__v_1	EQU	$92
__local_mix__v_0	EQU	$93

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1 locals=__local_f0__0,__local_f0__1,__local_f0__q1,__local_f0__compound_literal_3,__local_f0__compound_literal_2,__local_f0__compound_literal_1,__local_f0__compound_literal_0,__local_f0__a0_0 indirect=false in_cycle=false param_regs=A,X preserves=Y
; def f1 params=__zpabi_f1__a0_0,__zpabi_f1__a0_1,__zpabi_f1__a1 locals=__local_f1__0,__local_f1__w7,__local_f1__1,__local_f1__q6,__local_f1__2,__local_f1__3,__local_f1__a1,__local_f1__a0_1 indirect=false in_cycle=false param_regs=A,X,Y nz=true
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> f1
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gl section=.data local=false zero=false
; item gu section=.data local=false zero=false
; item gf section=.data local=false zero=false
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
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=3 weights=1:1,2:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=2 weights=0:1,1:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp wt size=8 at=auto def=true init=$01,$00,$00,$01,$FF,$FF,$80,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp g0 size=1 at=auto def=true init=$03 weight=75
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=108
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=49
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f0:
   SUBROUTINE

   STA   DPTR
   TYA
   PHA
   LDA   DPTR
   TAY
   STX   __local_f0__q1
   LDA   g0
   AND   #$03
   TAX
   LDA   gu,X
   EOR   #$FF
   PHA
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   PLA
   STA   tt,X
   LDA   #$00
   STA   tt+1,X
   STA   tt+3,X
   LDA   #$7F
   STA   tt+2,X
   TYA
   CLC
   ADC   #$0A
   STA   __local_f0__1
   BCC   .carry_inc@0
   INC   __local_f0__q1
.carry_inc@0:
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   TAY
   LDA   (__local_f0__1),Y
   PHA
   TYA
   ASL
   ASL
   TAX
   PLA
   EOR   tt,X
   STA   __local_f0__compound_literal_2
   LDA   #<by
   STA   __local_f0__q1
   LDA   #>by
   STA   __local_f0__compound_literal_3
   JMP   .loop@0_start
.f0@rot@0:
   LDY   #$00
   LDA   (__local_f0__q1),Y
   EOR   __local_f0__compound_literal_2
   INY
   STA   (__local_f0__q1),Y
   LDA   __local_f0__q1
   ADC   #$02
   STA   __local_f0__q1
   BCC   .loop@0_start
   INC   __local_f0__compound_literal_3
.loop@0_start:
   LDA   __local_f0__q1
   CMP   #<(by+32)
   LDA   __local_f0__compound_literal_3
   SBC   #>(by+32)
   BCC   .f0@rot@0
   LDA   #$FF
   STA   __local_f0__q1
   LDA   g1+1
   LSR
   ROR   __local_f0__q1
   LSR
   ROR   __local_f0__q1
   LSR
   TAY
   ROR   __local_f0__q1
   LDA   __local_f0__q1
   STA   __local_f0__0
   TYA
   STA   __local_f0__1
   PLA
   TAY
   RTS

f1:
   SUBROUTINE

   STX   __local_f1__a0_1
   STY   __local_f1__a1
   INY
   TYA
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   CLC
   ADC   #<nod
   STA   __local_f1__1
   LDA   #>nod
   ADC   #$00
   STA   __local_f1__q6
   LDY   #$08
   LDA   (gp),Y
   STA   HARGS
   INY
   LDA   (gp),Y
   STA   HARGS+1
   LDA   #$01
   STA   HARGS+2
   LDA   #$80
   STA   HARGS+3
   JSR   udivmod16
   LDA   __local_f1__a0_1
   EOR   #$FF
   ORA   HARGS+5
   BNE   .cond_else@0
   LDA   gp
   STA   __local_f1__1
   LDA   gp+1
   STA   __local_f1__q6
.cond_else@0:
   LDY   #$00
   LDA   (gp),Y
   LSR
   LDA   #$00
   ROR
   CLC
   ADC   (__local_f1__1),Y
   STA   (__local_f1__1),Y
   LDX   #$01
   LDA   by
   EOR   #$7F
   STA   by
   DEX
   LDA   __local_f1__a1
   CLC
   ADC   #$7F
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@2_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@2_break
.lb_skip@0:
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
   TAX
   LDA   wt,X
   PHA
   LDY   wt+1,X
   TYA
   TAX
   PLA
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

   LDA   #$03
   STA   __local_main__i
.loop@5_start:
   BNE   .main@reach@0
.loop@5_break:
   LDA   z0
   LDX   #$00
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   mix
   LDA   gl
   LDX   gl+1
   JSR   mix
   LDA   gl+2
   LDX   gl+3
   JSR   mix
   LDA   gu
   LDX   gu+1
   JSR   mix
   LDA   gu+2
   LDX   gu+3
   JSR   mix
   LDA   vw
   LDX   vw+1
   JSR   mix
   LDA   vl
   TAY
   LDX   vl+1
   LDA   vl+2
   LDA   vl+3
   TYA
   JSR   mix
   LDA   vl
   LDA   vl+1
   LDA   vl+2
   LDX   vl+3
   JSR   mix
   JSR   sum_rest
   LDA   h+1
   AND   #$7F
   TAX
   LDA   h
   RTS
.main@reach@0:
   LDX   gp+1
   LDA   gp
   JSR   f0
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   TAX
   LDA   wt+1,X
   STA   __local_main__2
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_main__0
   INY
   LDA   (gp),Y
   STA   __local_main__1
   LDY   #$00
   LDA   (__local_main__0),Y
   TAY
   LDA   wt,X
   LDX   __local_main__2
   JSR   f1
   EOR   g1
   STA   g1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDX   gp+1
   LDA   gp
   JSR   f0
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDY   #$08
   LDA   (gp),Y
   SEC
   SBC   nod+8,X
   PHA
   INY
   LDA   (gp),Y
   SBC   nod+9,X
   TAX
   PLA
   LDY   g0
   JSR   f1
   BEQ   .if_end@2
   INC   g0
.if_end@2:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   DEC   __local_main__i
   JMP   .loop@5_start

gl:
   DC.L  $89ABCDEF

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

   LDA   #$00
   STA   wt+1
   STA   wt+2
   STA   wt+7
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
