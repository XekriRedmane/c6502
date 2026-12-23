SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gu	EQU	$29
gp	EQU	$2D
tt	EQU	$2F
zp	EQU	$3F
g0	EQU	$41
g1	EQU	$42
__local_f2__0	EQU	$80
__local_sum_rest__t_3	EQU	$80
__local_f2__1	EQU	$81
__local_sum_rest__t_2	EQU	$81
__local_f2__2	EQU	$82
__local_sum_rest__t_0	EQU	$82
__local_f2__3	EQU	$83
__local_sum_rest__0	EQU	$83
__local_sum_rest__k	EQU	$84
__local_mix__4	EQU	$8B
__local_mix__5	EQU	$8C
__local_mix__v_1	EQU	$8D
__local_mix__v_0	EQU	$8E

; @zp-link-meta-begin
; def f1 params= locals= indirect=false in_cycle=true
; def f2 params=__zpabi_f2__a0_0,__zpabi_f2__a0_1 locals=__local_f2__0,__local_f2__1,__local_f2__2,__local_f2__3,__local_f2__4 indirect=false in_cycle=false param_regs=A,X nz=true
; def main params= locals= indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__4,__local_mix__5,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; def sum_rest params= locals=__local_sum_rest__t_3,__local_sum_rest__t_2,__local_sum_rest__t_0,__local_sum_rest__0,__local_sum_rest__k,__local_sum_rest__1,__local_sum_rest__2 indirect=false in_cycle=false
; call f1 -> f1
; call main -> f1
; call main -> f2
; call main -> mix
; call main -> sum_rest
; call sum_rest -> mix
; item f1 section=.text local=true zero=false
; item f2 section=.text local=false zero=false
; item sum_rest section=.text local=true zero=false into=mix
; item mix section=.text local=true zero=false
; item sum_rest@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item gl section=.data local=false zero=false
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
; item vw section=.data local=false zero=false
; item vl section=.data local=false zero=false
; item h section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; branches sum_rest count=7 weights=0:1,1:1,2:2,3:2
; branches mix count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$09
; zp z1 size=2 at=auto def=true init=$34,$12
; zp gu size=4 at=auto def=true init=$4D,$00,$00,$00
; zp gp size=2 at=auto def=true init=<(nod+32),>(nod+32)
; zp tt size=16 at=auto def=true init=$01,$FF,$02,$03,$04,$05,$00,$00,$00,$80,$00,$00,$00,$00,$00,$00
; zp zp size=2 at=auto def=true init=<by,>by
; zp g0 size=1 at=auto def=true init=$03 weight=25
; zp g1 size=2 at=auto def=true init=$BC,$02 weight=10
; runtime hargs_size=32 hargs_need=11
; soft_stack
; @zp-link-meta-end

f1:
   SUBROUTINE

   ; prologue: 1 arg bytes, 0 local bytes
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
   STA   $80
   BEQ   .if_end@0
   DEC   $80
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
   ORA   #$00
   BEQ   .if_end@1
   INC   g0
.if_end@1:
.if_end@0:
   LDA   vw
   STA   $80
   LDA   vw+1
   STA   $81
   LDA   $80
   SEC
   SBC   #$01
   BCS   .carry_inc@0
   DEC   $81
.carry_inc@0:
   STA   vw
   LDA   $81
   STA   vw+1
   LDA   vw
   STA   $80
   LDA   vw+1
   STA   $81
   INC   $80
   BNE   .inc_done@0
   INC   $81
.inc_done@0:
   LDA   $80
   STA   vw
   LDA   $81
   STA   vw+1
   LDA   vw
   STA   $80
   LDA   vw+1
   LDA   $80
   LSR
   BCC   .if_end@2
   INC   g1
   BNE   .inc_done@1
   INC   g1+1
.inc_done@1:
.if_end@2:
   LDA   vw
   STA   $80
   LDA   vw+1
   STA   $81
   INC   $80
   BNE   .inc_done@2
   INC   $81
.inc_done@2:
   LDA   $80
   STA   vw
   LDA   $81
   STA   vw+1
   LDA   #$00

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$03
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
   PLA
   RTS

f2:
   SUBROUTINE

   LDA   z0
   LSR
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDY   #$0E
   LDA   (gp),Y
   STA   __local_f2__2
   INY
   LDA   (gp),Y
   STA   __local_f2__3
   DEY
   LDA   (__local_f2__2),Y
   STA   __local_f2__0
   INY
   LDA   (__local_f2__2),Y
   STA   __local_f2__1
   LDY   #$04
   LDA   nod+7,X
   CMP   (__local_f2__0),Y
   BNE   .if_end@3
   LDA   g0
   LDY   #$00
   STA   (gp),Y
.if_end@3:
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   TAX
   LDA   mm,X
   SEC
   SBC   #$07
   STA   mm,X
   LDA   z0
   CLC
   ADC   #$01
   AND   #$0F
   TAX
   LDA   by,X
   EOR   #$FF
   RTS

sum_rest:
   SUBROUTINE

   LDA   #$00
   STA   __local_sum_rest__k
.loop@0_start:
   LDA   __local_sum_rest__k
   CMP   #$04
   BCC   .lb_skip@0
   JMP   .loop@0_break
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
   JMP   .loop@0_start
.loop@0_break:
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

   LDA   tt+9
   STA   $80
   DEY
   LDA   (gp),Y
   STA   $81
   LDA   $80
   CLC
   ADC   #$04
   ORA   $81
   STA   z0
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod,X
   CLC
   ADC   #$03
   STA   nod,X
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   g0
   STA   $82
   ASL
   CLC
   ADC   $82
   STA   $C0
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
   LDY   #$05
   LDA   ($80),Y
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
   CLC
   ADC   $C0
   STA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   f2
   CLC
   ADC   g0
   STA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   LDA   z0
   STA   $80
   LDY   #$00
   LDA   (gp),Y
   STA   $81
   LDA   $80
   CLC
   ADC   #$04
   ORA   $81
   STA   z0
   LDA   g0
   CLC
   ADC   #$01
   AND   #$03
   ASL
   ASL
   ASL
   ASL
   TAX
   LDA   nod,X
   CLC
   ADC   #$03
   STA   nod,X
   LDA   g0
   STA   $80
   LDX   #$00
   JSR   mix
   LDX   g1+1
   LDA   g1
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   z0
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   ORA   #$00
   BEQ   .if_end@4
   INC   g0
.if_end@4:
   LDA   g0
   STA   $80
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
   TAY
   LDA   nod+8,Y
   STA   $80
   LDX   nod+9,Y
   JSR   f2
   CLC
   ADC   g0
   STA   g0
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
   LDA   #$BC
   STA   g1
   LDA   #$02
   STA   g1+1
   STA   tt+2
   LDA   #$09
   STA   z0
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #$4D
   STA   gu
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
