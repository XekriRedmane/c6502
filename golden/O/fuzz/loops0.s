SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
gw	EQU	$28
w1	EQU	$2A
gc	EQU	$2C
w0	EQU	$2D
g2	EQU	$2F
sg	EQU	$30
__local_main__0	EQU	$80
__local_main__i	EQU	$81
__local_main__1	EQU	$82
__local_f0__0	EQU	$83
__local_mixw__v_1	EQU	$83
__local_mix__1	EQU	$86
__local_f1__i2	EQU	$87
__local_mix__2	EQU	$87
__local_mix__3	EQU	$88
__local_mix__v	EQU	$89

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0_0,__zpabi_f0__a0_1 locals=__local_f0__0,__local_f0__1 indirect=false in_cycle=false param_regs=A,X preserves=X
; def f1 params= locals=__local_f1__0,__local_f1__1,__local_f1__2,__local_f1__3,__local_f1__i2,__local_f1__4 indirect=false in_cycle=false nz=true
; def h0 params= locals= indirect=false in_cycle=false nz=true preserves=X,Y
; def main params= locals=__local_main__0,__local_main__i,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call f1 -> h0
; call main -> f0
; call main -> f1
; call main -> mix
; call main -> mixw
; call mixw -> mix
; item h0 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item s0 section=.data local=false zero=false
; item sa section=.bss local=false zero=true
; item buf section=.bss local=false zero=true
; item wa section=.bss local=false zero=true
; item ia section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=3 weights=0:1,2:2
; branches f1 count=8 weights=5:2,7:2
; branches main count=8 weights=4:2,5:2,6:2,7:2
; zp g0 size=1 at=auto def=true init=$01
; zp g1 size=1 at=auto def=true init=$07 local=true
; zp gw size=2 at=auto def=true init=$02,$01
; zp w1 size=2 at=auto def=true init=$FF,$00 local=true
; zp gc size=1 at=auto def=true init=$05 weight=13
; zp w0 size=2 at=auto def=true init=$34,$12 weight=10
; zp g2 size=1 at=auto def=true init=$00 weight=4
; zp sg size=1 at=auto def=true init=$FD weight=4
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   LDA   g1
   CLC
   ADC   gc
   STA   g1
   LDA   w0
   CLC
   ADC   gw
   STA   w0
   LDA   w0+1
   ADC   gw+1
   STA   w0+1
   LDA   g0
   RTS

f0:
   SUBROUTINE

   TXA
   PHA
   LDX   g1
   LDY   #$02
.loop@1_start:
   INX
   STX   __local_f0__0
   TYA
   EOR   __local_f0__0
   BPL   .if_end@1
   TYA
   AND   #$07
   ASL
   TAX
   LDA   #$01
   STA   ia,X
   LDA   #$00
   STA   ia+1,X
.if_end@1:
   TYA
   AND   #$1F
   TAX
   LDA   s0+5
   EOR   #$07
   ORA   buf,X
   STA   buf,X
   DEY
   BMI   .f0@asm_ssa_block@2
   LDX   #$FF
   BNE   .loop@1_start
.f0@asm_ssa_block@2:
   LDA   #$00
   TAY
   PLA
   TAX
   TYA
   RTS

f1:
   SUBROUTINE

   LDA   s0+5
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   TAY
   LDA   s0+5
   CMP   w0
   TYA
   SBC   w0+1
   BVC   .jcmp_novf@2
   EOR   #$80
.jcmp_novf@2:
   BPL   .if_else@5
   JSR   h0
.if_else@5:
   LDA   s0+5
   AND   #$1F
   TAY
   LDA   #$00
   STA   __local_f1__i2
.loop@2_continue:
   LDA   __local_f1__i2
   CMP   #$02
   BCS   .loop@2_break
   INC   __local_f1__i2
   LDA   __local_f1__i2
   CMP   #$02
   BCC   .loop@2_continue
   AND   #$03
   ASL
   ASL
   ASL
   TAX
   LDA   sa+1,X
   CMP   s0+1
   LDA   sa+2,X
   SBC   s0+2
   BCC   .loop@2_break
   LDA   s0
   STA   buf,Y
   LDA   gc
   ORA   #$7F
   BEQ   .loop@2_continue
   LDA   #$01
   RTS
.loop@2_break:
   LDA   #$01
   RTS

mixw:
   SUBROUTINE

   STX   __local_mixw__v_1
   JSR   mix
   LDA   __local_mixw__v_1

mix:
   SUBROUTINE

   STA   __local_mix__v
   LDA   acc
   ASL
   STA   __local_mix__1
   LDA   acc+1
   ROL
   ASL   __local_mix__1
   ROL
   TAY
   LDA   __local_mix__1
   CLC
   ADC   acc
   TAX
   TYA
   ADC   acc+1
   STA   __local_mix__3
   TXA
   CLC
   ADC   __local_mix__v
   STA   __local_mix__2
   BCC   .carry_inc@0
   INC   __local_mix__3
.carry_inc@0:
   LDA   acc+1
   LSR
   CLC
   ADC   __local_mix__2
   STA   acc
   LDA   __local_mix__3
   ADC   #$00
   STA   acc+1
   RTS

main:
   SUBROUTINE

   LDX   #$01
   LDA   #$00
   JSR   f0
   STA   __local_main__0
   ORA   #$00
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAX
   LDA   __local_main__0
   JSR   mixw
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   gc
   JSR   mix
   LDX   gw+1
   LDA   gw
   JSR   mixw
   LDA   sg
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mixw
   LDX   w1+1
   LDA   w1
   JSR   mixw
   LDA   s0
   JSR   mix
   JSR   main@run0
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   JSR   f1
   LDX   #$00
   JSR   mixw
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   gc
   JSR   mix
   LDX   gw+1
   LDA   gw
   JSR   mixw
   LDA   sg
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mixw
   LDX   w1+1
   LDA   w1
   JSR   mixw
   LDA   s0
   JSR   mix
   JSR   main@run0
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   LDX   #$00
   LDA   #$01
   JSR   f0
   STA   __local_main__0
   ORA   #$00
   BMI   .sx_neg@5
   TXA
   BEQ   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   TAX
   LDA   __local_main__0
   JSR   mixw
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   gc
   JSR   mix
   LDX   gw+1
   LDA   gw
   JSR   mixw
   LDA   sg
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mixw
   LDX   w1+1
   LDA   w1
   JSR   mixw
   LDA   s0
   JSR   mix
   JSR   main@run0
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   JSR   f1
   LDX   #$00
   JSR   mixw
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   gc
   JSR   mix
   LDX   gw+1
   LDA   gw
   JSR   mixw
   LDA   sg
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mixw
   LDX   w1+1
   LDA   w1
   JSR   mixw
   LDA   s0
   JSR   mix
   JSR   main@run0
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@1:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$40
   BCC   .main@rot@1
   LDA   #$00
   STA   __local_main__i
.main@rot@2:
   ASL
   TAY
   LDA   wa,Y
   LDX   wa+1,Y
   JSR   mixw
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$10
   BCC   .main@rot@2
   LDA   #$00
   STA   __local_main__i
.main@rot@3:
   ASL
   TAY
   LDA   ia,Y
   LDX   ia+1,Y
   JSR   mixw
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$08
   BCC   .main@rot@3
   LDA   #$00
   STA   __local_main__1
.main@rot@4:
   ASL
   ASL
   ASL
   STA   __local_main__i
   TAX
   LDA   sa,X
   JSR   mix
   LDY   __local_main__i
   LDA   sa+1,Y
   LDX   sa+2,Y
   JSR   mixw
   LDX   __local_main__i
   LDA   sa+6,X
   JSR   mix
   INC   __local_main__1
   LDA   __local_main__1
   CMP   #$04
   BCC   .main@rot@4
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run0:
   SUBROUTINE

   LDA   s0+1
   LDX   s0+2
   RTS

s0:
   DC.B  $01
   DC.W  $4567
   DC.B  $FE
   DC.B  $01, $02, $03, $04

sa:
   DS.B  32

buf:
   DS.B  64

wa:
   DS.B  32

ia:
   DS.B  16

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2
   STA   w1+1
   LDA   #$01
   STA   g0
   STA   gw+1
   LDA   #$07
   STA   g1
   LDA   #$05
   STA   gc
   LDA   #$02
   STA   gw
   LDA   #$FD
   STA   sg
   LDA   #$34
   STA   w0
   LDA   #$12
   STA   w0+1
   LDA   #$FF
   STA   w1
   RTS
