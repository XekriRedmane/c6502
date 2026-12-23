SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
z0	EQU	$28
z1	EQU	$29
zp	EQU	$2B
vl	EQU	$2D
gp	EQU	$31
g0	EQU	$33
__zpabi_f0__a1_0	EQU	$80
__zpabi_f0__a1_1	EQU	$81
__zpabi_f0__a1_2	EQU	$82
__zpabi_f0__a1_3	EQU	$83
__local_f0__0	EQU	$86
__local_sum_rest__t_3	EQU	$86
__local_f0__w7	EQU	$87
__local_sum_rest__t_2	EQU	$87
__local_f0__pp9	EQU	$88
__local_sum_rest__t_0	EQU	$88
__local_f0__q6	EQU	$89
__local_sum_rest__0	EQU	$89
__local_f0__a2	EQU	$8A
__local_sum_rest__k	EQU	$8A
__local_f0__p1	EQU	$8B
__local_f0__3	EQU	$8E
__local_mix__4	EQU	$91
__local_mix__5	EQU	$92
__local_mix__v_1	EQU	$93
__local_mix__v_0	EQU	$94

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a1_0,__zpabi_f0__a1_1,__zpabi_f0__a1_2,__zpabi_f0__a1_3,__zpabi_f0__a2 locals=__local_f0__0,__local_f0__w7,__local_f0__pp9,__local_f0__q6,__local_f0__a2,__local_f0__p1,__local_f0__1,__local_f0__2,__local_f0__3 indirect=false in_cycle=false param_regs=A,X,,,,,Y
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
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
; item gl section=.data local=false zero=false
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
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=13 weights=2:8,3:1,4:8,5:16,6:64,7:128,8:2,9:2,10:64,11:64,12:128
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp vl size=4 at=auto def=true init=$00,$00,$01,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=596
; zp g0 size=1 at=auto def=true init=$03 weight=138
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   g0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   by,X
   EOR   #$FF
   STA   __local_f0__q6
   LDA   gp
   CLC
   ADC   #$03
   STA   __local_f0__w7
   LDA   gp+1
   ADC   #$00
   STA   __local_f0__pp9
   TYA
   LSR
   AND   #$03
   TAY
   LDA   (__local_f0__w7),Y
   CLC
   ADC   g0
   EOR   #$FF
   SEC
   ADC   __local_f0__q6
   STA   __local_f0__pp9
   LDY   #$00
   LDA   (zp),Y
   EOR   #$FF
   STA   __local_f0__w7
   LDA   g0
   AND   #$03
   TAX
   LDA   gu,X
   ASL
   ASL
   ASL
   ASL
   EOR   __local_f0__w7
   CLC
   ADC   __local_f0__pp9
   STA   __local_f0__3
   DEC   z0
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDY   #$0A
   LDA   (gp),Y
   STA   __local_f0__q6
   INY
   LDA   (gp),Y
   STA   __local_f0__pp9
   INY
   LDA   (gp),Y
   STA   __local_f0__w7
   INY
   LDA   (gp),Y
   STA   __local_f0__0
   LDA   nod+10,X
   SEC
   SBC   __local_f0__q6
   TAY
   LDA   nod+11,X
   SBC   __local_f0__pp9
   PHA
   LDA   nod+12,X
   SBC   __local_f0__w7
   STA   __local_f0__w7
   LDA   nod+13,X
   SBC   __local_f0__0
   STA   __local_f0__0
   TYA
   EOR   #$FF
   STA   __local_f0__q6
   PLA
   EOR   #$FF
   STA   __local_f0__pp9
   LDA   gl
   CMP   __local_f0__q6
   LDA   gl+1
   SBC   __local_f0__pp9
   LDA   gl+2
   SBC   __local_f0__w7
   LDA   gl+3
   SBC   __local_f0__0
   BCC   .f0@reach@0
.loop@0_break:
.if_end@0:
   LDX   #$FF
   TXA
   RTS
.f0@reach@0:
   LDA   #<mm
   STA   __local_f0__p1
   LDX   #>mm
.loop@0_start:
   CMP   #<(mm+12)
   TXA
   SBC   #>(mm+12)
   BCS   .loop@0_break
   LDA   #<(tt+16)
   STA   __local_f0__w7
   LDA   #>(tt+16)
   STA   __local_f0__pp9
.loop@1_continue:
   LDA   __local_f0__pp9
   CMP   #>tt
   BNE   .jcmp_skip@0
   LDA   __local_f0__w7
   CMP   #<tt
   BEQ   .loop@1_break
.jcmp_skip@0:
   LDA   __local_f0__w7
   SEC
   SBC   #$04
   STA   __local_f0__w7
   BCS   .carry_inc@0
   DEC   __local_f0__pp9
.carry_inc@0:
   LDA   vl
   STA   __local_f0__0
   LDA   vl+1
   LDA   vl+2
   LDA   vl+3
   LDA   g0
   CLC
   ADC   __local_f0__0
   STA   g0
   LDY   #$01
   LDA   (__local_f0__w7),Y
   BNE   .loop@1_continue
   LDA   __local_f0__3
   DEY
   STA   (gp),Y
   JMP   .loop@1_continue
.f0@rot@1:
   LDA   tt+1
   EOR   #$80
   STA   tt+1
   LDA   __local_f0__pp9
   ADC   #$02
   STA   __local_f0__pp9
   BCC   .loop@3_start
   INY
.loop@3_start:
   CMP   #<(ps+6)
   TYA
   SBC   #>(ps+6)
   BCC   .f0@rot@1
   LDA   __local_f0__p1
   CLC
   ADC   #$06
   STA   __local_f0__p1
   BCC   .loop@0_start
   INX
   BCS   .loop@0_start
.loop@1_break:
   LDA   #<buf
   STA   __local_f0__q6
   LDA   #>buf
   STA   __local_f0__a2
   LDA   #<msg
   STA   __local_f0__w7
   LDA   #>msg
   STA   __local_f0__pp9
   LDY   #$00
.loop@2_continue:
   LDA   (__local_f0__w7),Y
   INC   __local_f0__w7
   BNE   .inc_done@0
   INC   __local_f0__pp9
.inc_done@0:
   STA   (__local_f0__q6),Y
   INC   __local_f0__q6
   BNE   .inc_done@1
   INC   __local_f0__a2
.inc_done@1:
   ORA   #$00
   BNE   .loop@2_continue
   LDA   #<ps
   STA   __local_f0__pp9
   LDY   #>ps
   JMP   .loop@3_start

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@4_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@4_break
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
   BCC   .carry_inc@3
   INC   __local_sum_rest__t_2
.carry_inc@3:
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
   JMP   .loop@4_start
.loop@4_break:
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@3:
   LDX   __local_sum_rest__t_2
   LDA   by,X
   LDX   #$00
   JSR   mix
   INC   __local_sum_rest__t_2
   LDA   __local_sum_rest__t_2
   CMP   #$28
   BCC   .sum_rest@rot@3
   LDA   #$00
   STA   __local_sum_rest__t_2
.sum_rest@rot@4:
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
   BCC   .sum_rest@rot@4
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

   LDA   gf
   STA   __zpabi_f0__a1_0
   LDA   gf+1
   STA   __zpabi_f0__a1_1
   LDA   gf+2
   STA   __zpabi_f0__a1_2
   LDA   gf+3
   STA   __zpabi_f0__a1_3
   LDA   g1
   LDX   g1+1
   LDY   #$FF
   JSR   f0
   CLC
   ADC   g0
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDX   mm+11
   LDY   #$07
   LDA   (gp),Y
   CLC
   ADC   #$03
   TAY
   LDA   #$00
   STA   __zpabi_f0__a1_0
   STA   __zpabi_f0__a1_1
   LDA   #$C0
   STA   __zpabi_f0__a1_2
   LDA   #$3F
   STA   __zpabi_f0__a1_3
   LDA   mm+10
   JSR   f0
   CLC
   ADC   g0
   STA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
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

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   vl
   STA   vl+1
   STA   vl+3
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
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   #$01
   STA   vl+2
   RTS
