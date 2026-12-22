SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
gc	EQU	$27
g1	EQU	$28
__local_main__i	EQU	$81
__local_main__1	EQU	$82
__local_mixw__v_1	EQU	$83
__local_mix__1	EQU	$86
__local_mix__2	EQU	$87
__local_mix__3	EQU	$88
__local_mix__v	EQU	$89

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a0 locals=__local_f0__a0 indirect=false in_cycle=false param_regs=A preserves=X
; def h0 params= locals= indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; def mixw params=__zpabi_mixw__v_0,__zpabi_mixw__v_1 locals=__local_mixw__v_1,__local_mixw__v_0 indirect=false in_cycle=false param_regs=A,X
; call main -> f0
; call main -> mix
; call main -> mixw
; call mixw -> mix
; item h0 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item mixw section=.text local=false zero=false into=mix
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g2 section=.bss local=false zero=true
; item gw section=.data local=false zero=false
; item sg section=.data local=false zero=false
; item w0 section=.data local=false zero=false
; item w1 section=.data local=true zero=false
; item s0 section=.data local=false zero=false
; item sa section=.bss local=false zero=true
; item buf section=.bss local=false zero=true
; item wa section=.bss local=false zero=true
; item ia section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=2 weights=1:2
; branches main count=4 weights=0:2,1:2,2:2,3:2
; zp g0 size=1 at=auto def=true init=$01
; zp gc size=1 at=auto def=true init=$05
; zp g1 size=1 at=auto def=true init=$07 weight=4 local=true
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

   TAY
   TXA
   PHA
   TYA
   LDX   #$07
.loop@1_start:
   ORA   #$00
   BPL   .f0@out
   DEX
   BNE   .loop@1_start
.f0@out:
   PLA
   TAX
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

   LDA   #$03
   JSR   f0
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
   LDA   s0+1
   LDX   s0+2
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   LDA   #$03
   JSR   f0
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
   LDA   s0+1
   LDX   s0+2
   JSR   mixw
   LDA   s0+3
   JSR   mix
   LDA   s0+5
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@0:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$40
   BCC   .main@rot@0
   LDA   #$00
   STA   __local_main__i
.main@rot@1:
   ASL
   TAY
   LDA   wa,Y
   LDX   wa+1,Y
   JSR   mixw
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$10
   BCC   .main@rot@1
   LDA   #$00
   STA   __local_main__i
.main@rot@2:
   ASL
   TAY
   LDA   ia,Y
   LDX   ia+1,Y
   JSR   mixw
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$08
   BCC   .main@rot@2
   LDA   #$00
   STA   __local_main__1
.main@rot@3:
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
   BCC   .main@rot@3
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

g2:
   DS.B  1

gw:
   DC.W  $0102

sg:
   DC.B  $FD

w0:
   DC.W  $1234

w1:
   DC.W  $00FF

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

   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$05
   STA   gc
   RTS
