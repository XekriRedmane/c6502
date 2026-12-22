SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
m1	EQU	$27
m0	EQU	$28
g1	EQU	$29
g0	EQU	$2A
w0	EQU	$2B
w1	EQU	$2D
__local_main__i	EQU	$81
__local_f1__i6	EQU	$82
__local_f2__i7	EQU	$82
__local_f1__a	EQU	$83
__local_f2__c	EQU	$83
__local_mix__1	EQU	$83
__local_f0__i1	EQU	$84
__local_f2__b	EQU	$84
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_h0__i	EQU	$86
__local_mix__v	EQU	$86
__local_h0__s	EQU	$87

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__i3,__local_f0__0,__local_f0__i1 indirect=false in_cycle=false nz=true
; def f1 params=__zpabi_f1__a,__zpabi_f1__b locals=__local_f1__i6,__local_f1__a indirect=false in_cycle=false param_regs=A,X nz=true
; def f2 params=__zpabi_f2__a,__zpabi_f2__b,__zpabi_f2__c locals=__local_f2__i7,__local_f2__c,__local_f2__b indirect=false in_cycle=false param_regs=A,X,Y carry=true
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h0
; call f1 -> h1
; call f2 -> h1
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; item h0 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item f1 section=.text local=false zero=false into=h1
; item h1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=1 weights=0:1
; branches f1 count=5 weights=0:2,1:2,2:2
; branches f2 count=6 weights=0:2,4:2
; branches main count=7 weights=6:2
; zp g2 size=1 at=auto def=true init=$00 weight=50
; zp m1 size=1 at=auto def=true init=$00 weight=34 local=true
; zp m0 size=1 at=auto def=true init=$03 weight=32 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=27
; zp g0 size=1 at=auto def=true init=$01 weight=23
; zp w0 size=2 at=auto def=true init=$00,$00 weight=29
; zp w1 size=2 at=auto def=true init=$34,$12 weight=23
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

   LDA   #$02
   STA   buf
   LDA   #$03
   STA   __local_f0__i1
.loop@1_start:
   DEC   __local_f0__i1
   BNE   .if_end@0
   LDA   #$00
   SEC
   SBC   g1
   JMP   h0
.if_end@0:
   LDA   w1
   STA   w0
   LDA   w1+1
   CLC
   ADC   #$02
   STA   w0+1
   LDA   __local_f0__i1
   AND   #$1F
   TAX
   LDA   __local_f0__i1
   STA   buf,X
   JMP   .loop@1_start

f1:
   SUBROUTINE

   STA   __local_f1__a
   AND   #$07
   TAX
   INX
   JMP   .loop@11_start
.f1@rot@6:
   STX   buf+7
   DEX
.loop@11_start:
   CPX   #$01
   BNE   .f1@rot@6
   LDY   #$03
   LDA   __local_f1__a
   STA   m1
   LDA   #$05
   STA   g0
   LDA   #$00
   STA   m0
   LDA   #$02
   STA   g2
.loop@12_start:
   DEY
   BNE   .loop@12_start
   LDA   #$08
   STA   __local_f1__i6
.f1@rot@7:
   LDA   __local_f1__a
   AND   #$1F
   TAX
   TYA
   STA   buf,X
   DEC   __local_f1__i6
   BNE   .f1@rot@7
   LDA   __local_f1__a
   BNE   .if_end@12
   CPY   buf
   BCC   .if_end@13
   LDA   w1
   STA   w0
   LDA   w1+1
   EOR   #$04
   STA   w0+1
.if_end@13:
.if_end@12:

h1:
   SUBROUTINE

   LDA   g0
   EOR   g2
   EOR   m1
   RTS

f2:
   SUBROUTINE

   STX   __local_f2__b
   STY   __local_f2__c
   LDX   #$02
   LDA   m0
.f2@rot@8:
   STA   __local_f2__i7
   DEX
   BNE   .f2@rot@8
   LDA   __local_f2__b
   STA   m0
   CPY   #$20
   BEQ   .if_end@14
   LDY   #$02
   BNE   .loop@15_start
.f2@rot@9:
   SEC
   SBC   __local_f2__i7
   PHA
   LDA   __local_f2__c
   AND   #$07
   TAX
   PLA
   STA   buf,X
   DEY
   BEQ   .loop@15_break
   LDA   #$78
   STA   __local_f2__i7
.loop@15_start:
   LDA   __local_f2__c
   BPL   .f2@rot@9
.loop@15_break:
.if_end@14:
   JSR   h1
   BEQ   .cmp_end@0
   SEC
   RTS
.cmp_end@0:
   CLC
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

   JSR   f0
   JSR   mix
   JSR   f0
   BEQ   .if_end@16
   LDA   #$01
   JSR   mix
.if_end@16:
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
   LDX   #$AE
   LDA   #$FF
   JSR   f1
   JSR   mix
   LDX   #$AE
   LDA   #$FF
   JSR   f1
   BEQ   .if_end@17
   LDA   #$01
   JSR   mix
.if_end@17:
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
   LDX   #$3F
   LDY   #$09
   LDA   #$80
   JSR   f2
   LDA   #$00
   ROL
   JSR   mix
   LDX   #$3F
   LDY   #$09
   LDA   #$80
   JSR   f2
   BCC   .if_end@18
   LDA   #$01
   JSR   mix
.if_end@18:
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
   JSR   mix
   JSR   f0
   BEQ   .if_end@19
   LDA   #$01
   JSR   mix
.if_end@19:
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
   LDX   #$03
   LDA   #$09
   JSR   f1
   JSR   mix
   LDX   #$03
   LDA   #$09
   JSR   f1
   BEQ   .if_end@20
   LDA   #$01
   JSR   mix
.if_end@20:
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
   LDX   #$C4
   LDY   #$4D
   LDA   #$20
   JSR   f2
   LDA   #$00
   ROL
   JSR   mix
   LDX   #$C4
   LDY   #$4D
   LDA   #$20
   JSR   f2
   BCC   .if_end@21
   LDA   #$01
   JSR   mix
.if_end@21:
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
.main@rot@10:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$28
   BCC   .main@rot@10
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
