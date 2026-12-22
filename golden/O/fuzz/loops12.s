SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
__local_main__i	EQU	$81
__local_mix__1	EQU	$83
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_mix__v	EQU	$86

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p locals= indirect=false in_cycle=false param_regs=A nz=true
; def f1 params=__zpabi_f1__p locals= indirect=false in_cycle=false param_regs=A nz=true
; def f2 params=__zpabi_f2__p locals=__local_f2__b indirect=false in_cycle=false param_regs=A nz=true
; def h params=__zpabi_h__a locals=__local_h__a indirect=false in_cycle=false param_regs=A nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f2 -> h
; call main -> f0
; call main -> f1
; call main -> mix
; item h section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=1 weights=0:2
; zp g0 size=1 at=auto def=true init=$01 weight=2126
; zp g1 size=1 at=auto def=true init=$00 weight=516
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h:
   SUBROUTINE

   CLC
   ADC   g0
   RTS

f0:
   SUBROUTINE

   LDA   #$01
   STA   g0
   RTS

f1:
   SUBROUTINE

   LDA   #$00
   STA   buf+2
   LDA   #$01
   STA   buf+1
   RTS

f2:
   SUBROUTINE

   LDY   #$00
   STY   g0
   STA   buf+2
   CMP   #$04
   BCS   .f2@l2
   LDA   #$02
   RTS
.f2@l1:
   LDA   #$02
   RTS
.f2@l2:
   LDA   #$01
   JSR   h
   JMP   .f2@l1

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

   LDA   #$80
   JSR   f0
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   #$80
   JSR   f1
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   #$00
   JSR   f0
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   #$01
   JSR   f1
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@0:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$08
   BCC   .main@rot@0
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

buf:
   DS.B  8

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g1
   LDA   #$01
   STA   g0
   RTS
