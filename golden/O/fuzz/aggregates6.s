SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gl	EQU	$29
wt	EQU	$2D
zp	EQU	$35
vb	EQU	$37
vl	EQU	$3A
gp	EQU	$3E
g0	EQU	$40
g1	EQU	$41
gf	EQU	$43
__local_f0__compound_literal_0	EQU	$80
__zpabi_f1__a0_0	EQU	$80
__local_f0__compound_literal_3	EQU	$81
__zpabi_f1__a0_1	EQU	$81
__zpabi_f1__a0_2	EQU	$82
__zpabi_f1__a0_3	EQU	$83
__zpabi_f1__a1_0	EQU	$84
__zpabi_f1__a1_1	EQU	$85
__local_main__0	EQU	$86
__local_main__1	EQU	$87
__local_main__2	EQU	$88
__local_main__i	EQU	$89
__local_sum_rest__t_3	EQU	$8A
__local_f1__a2	EQU	$8B
__local_sum_rest__t_2	EQU	$8B
__local_f1__p1_1	EQU	$8C
__local_sum_rest__t_0	EQU	$8C
__local_f1__p1_0	EQU	$8D
__local_sum_rest__0	EQU	$8D
__local_sum_rest__k	EQU	$8E
__local_mix__4	EQU	$95
__local_mix__5	EQU	$96
__local_mix__v_1	EQU	$97
__local_mix__v_0	EQU	$98

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1 locals=__local_f0__compound_literal_0,__local_f0__compound_literal_3,__local_f0__compound_literal_2,__local_f0__compound_literal_1,__local_f0__0 indirect=false in_cycle=false param_regs=A,X
; def f1 params=__zpabi_f1__a0_0,__zpabi_f1__a0_1,__zpabi_f1__a0_2,__zpabi_f1__a0_3,__zpabi_f1__a1_0,__zpabi_f1__a1_1,__zpabi_f1__a2 locals=__local_f1__0,__local_f1__a2,__local_f1__p1_1,__local_f1__p1_0,__local_f1__1,__local_f1__2 indirect=false in_cycle=false param_regs=,,,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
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
; item vw section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f1 count=6 weights=0:16,1:16,3:1,4:2,5:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=4 weights=0:1,1:16,2:1,3:16
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp wt size=8 at=auto def=true init=$01,$00,$00,$01,$FF,$FF,$80,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp vb size=3 at=auto def=true init=$01,$02,$03
; zp vl size=4 at=auto def=true init=$00,$00,$01,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=611
; zp g0 size=1 at=auto def=true init=$03 weight=49
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=64
; zp gf size=4 at=auto def=true init=$00,$00,$20,$40 weight=17
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f0__compound_literal_0
   INY
   LDA   (gp),Y
   STA   __local_f0__compound_literal_3
   LDY   #$00
   LDA   (__local_f0__compound_literal_0),Y
   AND   (zp),Y
   TAY
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   LDA   by+8
   SEC
   SBC   tt,X
   PHA
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   TAX
   TYA
   STA   tt,X
   LDA   #$00
   STA   tt+1,X
   STA   tt+3,X
   PLA
   STA   tt+2,X
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f0__compound_literal_0
   INY
   LDA   (gp),Y
   STA   __local_f0__compound_literal_3
   LDY   #$00
   LDA   (__local_f0__compound_literal_0),Y
   STA   __local_f0__compound_literal_3
   LSR
   LDA   #$00
   ROR
   SEC
   SBC   __local_f0__compound_literal_3
   LDX   #$7F
   LDY   #$67
   RTS

f1:
   SUBROUTINE

   STY   __local_f1__a2
   LDA   #<mm
   STA   __local_f1__p1_0
   LDA   #>mm
   STA   __local_f1__p1_1
.loop@0_start:
   LDX   #$10
.copy@0:
   DEX
   TXA
   TAY
   LDA   nod,X
   STA   (gp),Y
   TXA
   BNE   .copy@0
   LDY   #$00
   LDA   (zp),Y
   CLC
   ADC   __local_f1__a2
   EOR   __local_f1__a2
   LSR
   TXA
   ROR
   AND   __local_f1__a2
   STA   __local_f1__a2
   LDA   (__zpabi_f1__a1_0),Y
   LDX   #$FF
   SEC
.div_loop@0:
   INX
   SBC   #$07
   BCS   .div_loop@0
   TXA
   BEQ   .loop@0_break
   LDA   __local_f1__p1_0
   ADC   #$06
   STA   __local_f1__p1_0
   BCC   .carry_inc@0
   INC   __local_f1__p1_1
.carry_inc@0:
   LDA   __local_f1__p1_1
   CMP   #>(mm+12)
   BNE   .loop@0_start
   LDA   __local_f1__p1_0
   CMP   #<(mm+12)
   BNE   .loop@0_start
.loop@0_break:
   LDA   __zpabi_f1__a0_0
   STA   HARGS+8
   LDA   __zpabi_f1__a0_1
   STA   HARGS+9
   LDA   __zpabi_f1__a0_2
   STA   HARGS+10
   LDA   __zpabi_f1__a0_3
   STA   HARGS+11
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@1_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@1_break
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
   JMP   .loop@1_start
.loop@1_break:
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

   LDA   #$03
   STA   __local_main__i
.loop@4_start:
   BNE   .main@reach@0
.loop@4_break:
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
   LDY   #$08
   LDA   (gp),Y
   STA   __local_main__0
   INY
   LDA   (gp),Y
   STA   __local_main__2
   LDA   __local_main__0
   LSR
   LDA   #$00
   ROR
   TAY
   LDA   #$00
   SEC
   SBC   __local_main__0
   PHA
   TYA
   SBC   __local_main__2
   TAX
   PLA
   JSR   f0
   TXA
   CLC
   ADC   g1
   STA   g1
   TYA
   ADC   g1+1
   STA   g1+1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$C0
   STA   __zpabi_f1__a0_0
   LDA   #$E1
   STA   __zpabi_f1__a0_1
   LDA   #$E4
   STA   __zpabi_f1__a0_2
   LDA   #$4B
   STA   __zpabi_f1__a0_3
   LDA   #<g0
   STA   __zpabi_f1__a1_0
   LDA   #>g0
   STA   __zpabi_f1__a1_1
   LDY   g0
   JSR   f1
   LDA   HARGS+8
   STA   __zpabi_f1__a0_0
   LDA   HARGS+9
   STA   __zpabi_f1__a0_1
   LDA   HARGS+10
   STA   __zpabi_f1__a0_2
   LDA   HARGS+11
   STA   __zpabi_f1__a0_3
   LDA   g0
   CLC
   ADC   #$01
   AND   #$01
   ASL
   STA   __local_main__1
   ASL
   CLC
   ADC   __local_main__1
   TAX
   LDA   mm+2,X
   CLC
   ADC   z0
   TAY
   LDA   #<z0
   STA   __zpabi_f1__a1_0
   LDA   #>z0
   STA   __zpabi_f1__a1_1
   JSR   f1
   LDX   #$03
.main@reroll@0:
   LDA   HARGS+8,X
   STA   gf,X
   DEX
   BPL   .main@reroll@0
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDX   z1+1
   LDA   z1
   JSR   f0
   CLC
   ADC   g1
   STA   g1
   BCC   .carry_inc@2
   INC   g1+1
.carry_inc@2:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   CLC
   ADC   #$01
   AND   #$0F
   CLC
   ADC   #<by
   STA   __zpabi_f1__a1_0
   LDA   #>by
   ADC   #$00
   STA   __zpabi_f1__a1_1
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_main__0
   LDA   gp+1
   ADC   #$00
   STA   __local_main__1
   LDA   z0
   AND   #$03
   TAY
   LDA   (__local_main__0),Y
   TAY
   LDA   #$00
   STA   __zpabi_f1__a0_0
   STA   __zpabi_f1__a0_1
   LDA   #$C0
   STA   __zpabi_f1__a0_2
   LDA   #$3F
   STA   __zpabi_f1__a0_3
   JSR   f1
   LDX   #$03
.main@reroll@1:
   LDA   HARGS+8,X
   STA   gf,X
   DEX
   BPL   .main@reroll@1
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   DEC   __local_main__i
   JMP   .loop@4_start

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

vw:
   DC.W  $0009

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
   STA   vl
   STA   vl+1
   STA   vl+3
   LDA   #$03
   STA   g0
   STA   vb+2
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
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
   STA   vb
   STA   vl+2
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
