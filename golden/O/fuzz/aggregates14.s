SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gl	EQU	$29
gu	EQU	$2D
gf	EQU	$31
wt	EQU	$35
zp	EQU	$3D
g0	EQU	$3F
gp	EQU	$40
g1	EQU	$42
__zpabi_f0__a0_0	EQU	$80
__zpabi_f0__a0_1	EQU	$81
__zpabi_f0__a0_2	EQU	$82
__zpabi_f0__a0_3	EQU	$83
__local_main__i	EQU	$88
__local_f0__0	EQU	$89
__local_sum_rest__t_3	EQU	$89
__local_f0__1	EQU	$8A
__local_sum_rest__t_2	EQU	$8A
__local_f0__2	EQU	$8B
__local_sum_rest__t_0	EQU	$8B
__local_f0__3	EQU	$8C
__local_sum_rest__0	EQU	$8C
__local_f0__i3	EQU	$8D
__local_sum_rest__k	EQU	$8D
__local_f0__c1	EQU	$90
__local_mix__4	EQU	$94
__local_mix__5	EQU	$95
__local_mix__v_1	EQU	$96
__local_mix__v_0	EQU	$97

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a0_2,__zpabi_f0__a0_3,__zpabi_f0__a1 locals=__local_f0__0,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__i3,__local_f0__4,__local_f0__5,__local_f0__c1,__local_f0__7 indirect=false in_cycle=false param_regs=,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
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
; branches f0 count=5 weights=0:1,1:1,2:2
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; branches main count=2 weights=0:1,1:1
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gl size=4 at=auto def=true init=$EF,$CD,$AB,$89
; zp gu size=4 at=auto def=true init=$4D,$00,$00,$00
; zp gf size=4 at=auto def=true init=$00,$00,$20,$40
; zp wt size=8 at=auto def=true init=$01,$00,$00,$01,$FF,$FF,$80,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp g0 size=1 at=auto def=true init=$03 weight=66
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=82
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=18
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   #<(by+2)
   STA   __local_f0__c1
   LDA   #>(by+2)
   STA   __local_f0__c1+1
   LDA   #$05
   STA   __local_f0__i3
   LDY   #$00
.loop@0_start:
   LDA   __local_f0__c1
   STA   __local_f0__2
   LDA   __local_f0__c1+1
   STA   __local_f0__3
   LDA   __local_f0__c1
   CLC
   ADC   #$01
   BCC   .carry_inc@2
   INC   __local_f0__c1+1
.carry_inc@2:
   STA   __local_f0__c1
   LDA   g0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   (__local_f0__2),Y
   CLC
   ADC   by,X
   STA   (__local_f0__2),Y
   LDA   z0
   AND   #$01
   STA   __local_f0__3
   ASL
   STA   __local_f0__1
   ASL
   CLC
   ADC   __local_f0__1
   TAX
   LDA   mm+5,X
   STA   __local_f0__1
   LDA   mm+4,X
   BNE   .carry_inc@0
   DEC   __local_f0__1
.carry_inc@0:
   DEC   mm+4,X
   LDA   __local_f0__1
   STA   mm+5,X
   DEC   __local_f0__i3
   BNE   .loop@0_start
   LDA   __local_f0__c1
   SEC
   SBC   #<by
   STA   __local_f0__1
   LDA   __local_f0__c1+1
   SBC   #>by
   STA   __local_f0__0
   LDA   g1
   CLC
   ADC   __local_f0__1
   STA   g1
   LDA   g1+1
   ADC   __local_f0__0
   STA   g1+1
   LDY   #$07
   LDX   __local_f0__3
   LDA   (gp),Y
   CMP   tt+6,X
   BCS   .cond_else@0
   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod,X
   EOR   #$FF
   JMP   .cond_end@1
.cond_else@0:
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   TAX
   LDY   #$00
   LDA   (zp),Y
   CLC
   ADC   tt,X
.cond_end@1:
   CMP   z0
   BCS   .if_end@2
   LDA   z0
   SEC
   SBC   g0
   STA   z0
.if_end@2:
   LDA   __zpabi_f0__a0_0
   STA   HARGS+8
   LDA   __zpabi_f0__a0_1
   STA   HARGS+9
   LDA   __zpabi_f0__a0_2
   STA   HARGS+10
   LDA   __zpabi_f0__a0_3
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
   LDY   #$0A
   LDA   (gp),Y
   STA   __zpabi_f0__a0_0
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a0_1
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a0_2
   INY
   LDA   (gp),Y
   STA   __zpabi_f0__a0_3
   LDY   tt+5
   JSR   f0
   LDA   HARGS+8
   BEQ   .if_end@4
   INC   g0
.if_end@4:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   gl
   EOR   gu
   STA   __zpabi_f0__a0_0
   LDA   gl+1
   EOR   gu+1
   STA   __zpabi_f0__a0_1
   LDA   gl+2
   EOR   gu+2
   STA   __zpabi_f0__a0_2
   LDA   gl+3
   EOR   gu+3
   STA   __zpabi_f0__a0_3
   LDA   z0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   TAX
   LDY   tt+1,X
   JSR   f0
   LDA   g0
   CLC
   ADC   HARGS+8
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   DEC   __local_main__i
   JMP   .loop@4_start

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
   STA   gu+1
   STA   gu+2
   STA   gu+3
   STA   gf
   STA   gf+1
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
