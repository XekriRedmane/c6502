SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
z0	EQU	$29
z1	EQU	$2A
zp	EQU	$2C
vb	EQU	$2E
gp	EQU	$31
__zpabi_f0__a0_0	EQU	$80
__zpabi_f0__a0_1	EQU	$81
__zpabi_f0__a0_2	EQU	$82
__zpabi_f0__a0_3	EQU	$83
__zpabi_f0__a0_4	EQU	$84
__zpabi_f0__a0_5	EQU	$85
__local_main__0	EQU	$86
__local_main__1	EQU	$87
__local_f0__0	EQU	$89
__local_sum_rest__t_3	EQU	$89
__local_f0__q6	EQU	$8A
__local_sum_rest__t_2	EQU	$8A
__local_f0__w4_0	EQU	$8B
__local_sum_rest__t_0	EQU	$8B
__local_f0__w4_1	EQU	$8C
__local_sum_rest__0	EQU	$8C
__local_f0__q3	EQU	$8D
__local_sum_rest__k	EQU	$8D
__local_f0__1	EQU	$8E
__local_f0__pp2	EQU	$91
__local_f0__4	EQU	$92
__local_f0__i1	EQU	$93
__local_mix__4	EQU	$94
__local_mix__5	EQU	$95
__local_mix__v_1	EQU	$96
__local_mix__v_0	EQU	$97

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1,__zpabi_f0__a0_2,__zpabi_f0__a0_3,__zpabi_f0__a0_4,__zpabi_f0__a0_5 locals=__local_f0__0,__local_f0__q6,__local_f0__w4_0,__local_f0__w4_1,__local_f0__q3,__local_f0__1,__local_f0__2,__local_f0__3,__local_f0__pp2,__local_f0__4,__local_f0__i1 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call main -> f0
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f0 section=.text local=false zero=false
; item f0@run1 section=.text local=true zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false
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
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches f0 count=19 weights=0:16,1:1,2:8,3:1,4:16,5:16,6:2,8:1,9:1,10:1,11:2,12:128,13:8,14:64,15:64,16:128,17:8,18:8
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp g0 size=1 at=auto def=true init=$03
; zp g1 size=2 at=auto def=true init=$BC,$02
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp zp size=2 at=auto def=true init=<by,>by
; zp vb size=3 at=auto def=true init=$01,$02,$03
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32) weight=1163
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   gp
   CLC
   ADC   #$0A
   STA   __local_f0__0
   LDA   gp+1
   ADC   #$00
   STA   __local_f0__q6
   LDA   g0
   AND   #$03
   TAY
   LDA   (__local_f0__0),Y
   ASL
   ASL
   STA   tt+13
   LDY   #$07
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   (gp),Y
   STA   nod,X
   LDA   #$00
   STA   __local_f0__i1
.loop@0_start:
   LDA   g0
   LSR
   AND   #$03
   ASL
   ASL
   CLC
   ADC   #<tt
   STA   __local_f0__q6
   LDA   #>tt
   ADC   #$00
   STA   __local_f0__w4_0
   LDX   #$04
.copy@0:
   DEX
   TXA
   TAY
   LDA   (__local_f0__q6),Y
   STA   tt+8,X
   TXA
   BNE   .copy@0
   LDA   #<ps
   STA   __local_f0__pp2
   LDA   #>ps
   STA   __local_f0__4
.loop@1_start:
   LDA   __local_f0__pp2
   CMP   #<(ps+6)
   LDA   __local_f0__4
   SBC   #>(ps+6)
   BCS   .loop@1_break
   LDA   #$00
   STA   __local_f0__q6
   BEQ   .loop@2_continue
.cond_else@1:
   LDY   #$00
   LDA   (gp),Y
   TAX
.cond_end@2:
   CPX   #$FE
   BCC   .loop@1_break
   LDA   __local_f0__pp2
   CLC
   ADC   #$02
   STA   __local_f0__pp2
   BCC   .loop@1_start
   INC   __local_f0__4
   BCS   .loop@1_start
.loop@1_break:
   INC   __local_f0__i1
   LDA   __local_f0__i1
   CMP   #$03
   BNE   .loop@0_start
   LDA   #<sb
   STA   __local_f0__q6
   LDA   #>sb
   STA   __local_f0__w4_0
   LDY   #$00
   BEQ   .loop@4_start
.f0@rot@2:
   CMP   #$61
   BCC   .if_end@6
   CMP   #$7B
   BCS   .if_end@6
   SEC
   SBC   #$20
   STA   (__local_f0__q6),Y
.if_end@6:
   INY
   BNE   .loop@4_start
   INC   __local_f0__w4_0
.loop@4_start:
   LDA   (__local_f0__q6),Y
   BNE   .f0@rot@2
   LDX   #$F1
   LDA   #$9B
   RTS
.f0@rot@0:
   INC   __local_f0__q6
.loop@2_continue:
   LDX   __local_f0__q6
   LDA   buf,X
   BNE   .f0@rot@0
   LDA   #<buf
   ADC   __local_f0__q6
   STA   __local_f0__w4_0
   LDA   #>buf
   ADC   #$00
   STA   __local_f0__w4_1
   LDA   #<buf
   STA   __local_f0__q3
   LDA   #>buf
   STA   __local_f0__1
   LDY   #$00
   BEQ   .loop@3_continue
.f0@rot@1:
   LDA   __local_f0__w4_0
   SEC
   SBC   #$01
   STA   __local_f0__w4_0
   BCS   .carry_inc@0
   DEC   __local_f0__w4_1
.carry_inc@0:
   LDA   (__local_f0__w4_0),Y
   TAX
   LDA   (__local_f0__q3),Y
   STA   (__local_f0__w4_0),Y
   TXA
   STA   (__local_f0__q3),Y
   INC   __local_f0__q3
   BNE   .loop@3_continue
   INC   __local_f0__1
.loop@3_continue:
   LDA   __local_f0__q3
   CMP   __local_f0__w4_0
   LDA   __local_f0__1
   SBC   __local_f0__w4_1
   BCC   .f0@rot@1
   JSR   f0@run1
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   (__local_f0__pp2),Y
   STA   __local_f0__w4_0
   LDY   #$01
   LDA   (__local_f0__pp2),Y
   STA   __local_f0__w4_1
   LDA   (__local_f0__w4_0),Y
   SEC
   SBC   #$FE
   PHA
   INY
   LDA   (__local_f0__w4_0),Y
   SBC   #$FE
   STA   __local_f0__q3
   LDA   mm+4
   STA   __local_f0__w4_0
   LDA   mm+5
   LSR
   TAY
   ROR   __local_f0__w4_0
   LDA   __local_f0__w4_0
   EOR   #$FF
   STA   __local_f0__q6
   TYA
   EOR   #$FF
   STA   __local_f0__0
   PLA
   EOR   __local_f0__q6
   STA   __local_f0__q6
   LDA   __local_f0__q3
   EOR   __local_f0__0
   STA   __local_f0__0
   LDA   nod+10,X
   CLC
   ADC   __local_f0__q6
   TAY
   LDA   nod+11,X
   ADC   __local_f0__0
   STA   nod+11,X
   TYA
   STA   nod+10,X
   LDY   #$0B
   LDA   (gp),Y
   TAX
   INY
   LDA   (gp),Y
   PHA
   INY
   LDA   (gp),Y
   STA   __local_f0__w4_0
   LDY   #$00
   LDA   (__local_f0__pp2),Y
   STA   __local_f0__0
   INY
   LDA   (__local_f0__pp2),Y
   STA   __local_f0__q6
   LDY   #$0A
   LDA   (gp),Y
   STA   (__local_f0__0),Y
   TXA
   INY
   STA   (__local_f0__0),Y
   PLA
   INY
   STA   (__local_f0__0),Y
   LDA   __local_f0__w4_0
   INY
   STA   (__local_f0__0),Y
   LDY   #$01
   LDA   (__local_f0__pp2),Y
   STA   __local_f0__w4_0
   DEY
   LDA   (__local_f0__pp2),Y
   CLC
   ADC   #$03
   STA   __local_f0__q6
   BCC   .carry_inc@1
   INC   __local_f0__w4_0
.carry_inc@1:
   JSR   f0@run1
   TAY
   LDA   (__local_f0__q6),Y
   CMP   #$FF
   BCS   .lb_skip@0
   JMP   .cond_else@1
.lb_skip@0:
   LDX   z0
   JMP   .cond_end@2

f0@run1:
   SUBROUTINE

   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@5_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@1
   JMP   .loop@5_break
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
   JMP   .loop@5_start
.loop@5_break:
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

   LDA   #$00
   STA   __zpabi_f0__a0_0
   JSR   f0@run1
   ASL
   ASL
   TAX
   LDA   tt,X
   JSR   main@run2
   LDA   g1
   STA   __zpabi_f0__a0_4
   LDA   g1+1
   STA   __zpabi_f0__a0_5
   JSR   f0
   ORA   #$00
   BEQ   .if_end@7
   INC   g0
.if_end@7:
   LDA   g0
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   #$00
   STA   __zpabi_f0__a0_0
   LDA   nod+62
   STA   __local_main__0
   LDA   nod+63
   STA   __local_main__1
   LDY   #$0E
   LDA   (__local_main__0),Y
   TAX
   INY
   LDA   (__local_main__0),Y
   STA   __local_main__1
   TXA
   CLC
   ADC   #$03
   STA   __local_main__0
   BCC   .carry_inc@4
   INC   __local_main__1
.carry_inc@4:
   LDA   g0
   AND   #$03
   TAY
   LDA   (__local_main__0),Y
   JSR   main@run2
   LDA   #$01
   STA   __zpabi_f0__a0_4
   STA   __zpabi_f0__a0_5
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

main@run2:
   SUBROUTINE

   STA   __zpabi_f0__a0_1
   LDA   #$00
   STA   __zpabi_f0__a0_2
   STA   __zpabi_f0__a0_3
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
   LDA   #<(nod+32)
   STA   gp
   LDA   #>(nod+32)
   STA   gp+1
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   #$01
   STA   vb
   RTS
