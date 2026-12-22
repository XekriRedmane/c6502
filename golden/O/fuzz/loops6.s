SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m0	EQU	$26
g1	EQU	$27
g0	EQU	$28
m1	EQU	$29
w1	EQU	$2A
w0	EQU	$2C
g2	EQU	$2E
__local_h0__i	EQU	$81
__local_main__i	EQU	$81
__local_h0__s	EQU	$82
__local_mix__1	EQU	$83
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_mix__v	EQU	$86

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0 indirect=false in_cycle=false
; def f1 params=__zpabi_f1__a,__zpabi_f1__b locals=__local_f1__t1,__local_f1__0,__local_f1__i3,__local_f1__b,__local_f1__a indirect=false in_cycle=false param_regs=A,X nz=true preserves=Y
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f1 -> h1
; call main -> f0
; call main -> f1
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=2 weights=0:2,1:2
; branches main count=3 weights=2:2
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=70
; zp g0 size=1 at=auto def=true init=$01 weight=29
; zp m1 size=1 at=auto def=true init=$00 weight=14 local=true
; zp w1 size=2 at=auto def=true init=$34,$12 weight=28
; zp w0 size=2 at=auto def=true init=$00,$00 weight=16
; zp g2 size=1 at=auto def=true init=$00 weight=5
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

h1:
   SUBROUTINE

   LDA   g0
   EOR   g2
   EOR   m1
   RTS

f0:
   SUBROUTINE

   LDX   g1
   LDY   #$09
.loop@1_start:
   DEY
   INX
   TYA
   BNE   .loop@1_start
   AND   #$1F
   TAX
   LDA   buf,X
   LDX   #$04
.loop@2_start:
   STA   m0
   LDA   w1
   STA   w0
   LDA   w1+1
   ORA   #$02
   STA   w0+1
   LDA   m0
   STA   m1
   DEX
   BNE   .loop@2_start
   RTS

f1:
   SUBROUTINE

   TYA
   PHA
   TXA
   AND   #$1F
   TAY
   JSR   h1
   TAX
   PLA
   TAY
   TXA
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
   BCC   .carry_inc@1
   INC   __local_mix__3
.carry_inc@1:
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

   JSR   f0
   LDA   #$00
   JSR   mix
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
   LDX   #$95
   LDA   #$7F
   JSR   f1
   JSR   mix
   LDX   #$95
   LDA   #$7F
   JSR   f1
   BEQ   .if_end@6
   LDA   #$01
   JSR   mix
.if_end@6:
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
   JSR   f0
   LDA   #$00
   JSR   mix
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
   LDX   #$00
   LDA   #$02
   JSR   f1
   JSR   mix
   LDX   #$00
   LDA   #$02
   JSR   f1
   BEQ   .if_end@7
   LDA   #$01
   JSR   mix
.if_end@7:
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

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g2
   STA   m1
   STA   w0
   STA   w0+1
   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$03
   STA   m0
   LDA   #$34
   STA   w1
   LDA   #$12
   STA   w1+1
   RTS
