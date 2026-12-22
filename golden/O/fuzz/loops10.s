SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$27
m0	EQU	$28
g2	EQU	$29
m1	EQU	$2A
__local_h0__i	EQU	$81
__local_main__i	EQU	$81
__local_h0__s	EQU	$82
__local_mix__1	EQU	$83
__local_f0__c	EQU	$84
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_mix__v	EQU	$86

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b,__zpabi_f0__c locals=__local_f0__i2,__local_f0__a,__local_f0__c indirect=false in_cycle=false param_regs=A,X,Y nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h1
; call main -> f0
; call main -> mix
; item h0 section=.text local=false zero=false
; item f0 section=.text local=true zero=false into=h1
; item h1 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item w0 section=.bss local=false zero=true
; item w1 section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=4 weights=1:2,3:2
; branches main count=3 weights=2:2
; zp g0 size=1 at=auto def=true init=$01
; zp g1 size=1 at=auto def=true init=$07 weight=35
; zp m0 size=1 at=auto def=true init=$03 weight=19 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=3
; zp m1 size=1 at=auto def=true init=$00 weight=3 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   CLC
   ADC   #$04
   TAY
   LDA   #$00
   STA   __local_h0__s
   LDA   #$04
   STA   __local_h0__i
.loop@0_start:
   LDA   __local_h0__s
   CLC
   ADC   g0
   EOR   m0
   STA   __local_h0__s
   TYA
   AND   #$1F
   TAX
   LDA   buf,X
   CLC
   ADC   __local_h0__s
   STA   buf,X
   DEY
   DEC   __local_h0__i
   BNE   .loop@0_start
   LDA   __local_h0__s
   CLC
   ADC   g1
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__c
   LDY   #$04
.loop@1_start:
   CPY   g1
   BCC   .loop@1_break
   DEY
   BNE   .loop@1_start
.loop@1_break:
   TXA
   AND   #$1F
   TAX
   LDA   m0
   CMP   buf,X
   LDX   #$04
   BCS   .f0@mid2
.loop@2_start:
.f0@mid2:
   LDA   __local_f0__c
   STA   g1
   DEX
   BNE   .loop@2_start

h1:
   SUBROUTINE

   LDA   g0
   EOR   g2
   EOR   m1
   RTS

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

   LDX   #$02
   LDY   #$80
   LDA   #$00
   JSR   f0
   JSR   mix
   LDX   #$02
   LDY   #$80
   LDA   #$00
   JSR   f0
   BEQ   .if_end@3
   LDA   #$01
   JSR   mix
.if_end@3:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$09
   LDY   #$03
   LDA   #$00
   JSR   f0
   JSR   mix
   LDX   #$09
   LDY   #$03
   LDA   #$00
   JSR   f0
   BEQ   .if_end@4
   LDA   #$01
   JSR   mix
.if_end@4:
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   m0
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@0:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$28
   BCC   .main@rot@0
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

buf:
   DS.B  40

w0:
   DS.B  2

w1:
   DC.W  $1234

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2
   STA   m1
   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$03
   STA   m0
   RTS
