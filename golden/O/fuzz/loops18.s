SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m0	EQU	$26
g0	EQU	$27
g2	EQU	$28
g1	EQU	$29
m1	EQU	$2A
__local_main__0	EQU	$80
__local_main__i_0	EQU	$81
__local_main__i_1	EQU	$82
__local_f0__i1	EQU	$83
__local_f0__0	EQU	$84
__local_mix__1	EQU	$84
__local_f0__c	EQU	$85
__local_mix__2	EQU	$85
__local_mix__3	EQU	$86
__local_h0__1	EQU	$87
__local_mix__v	EQU	$87
__local_h0__2	EQU	$88
__local_h0__i	EQU	$89
__local_h0__s	EQU	$8A
__local_h0__q	EQU	$8B

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b,__zpabi_f0__c locals=__local_f0__i1,__local_f0__0,__local_f0__c indirect=false in_cycle=false param_regs=A,X,Y nz=true preserves=X
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h0
; call main -> f0
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=4 weights=1:2,2:1,3:16
; branches main count=6 weights=0:16,1:2,4:2,5:2
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g0 size=1 at=auto def=true init=$01 weight=76
; zp g2 size=1 at=auto def=true init=$00 weight=12
; zp g1 size=1 at=auto def=true init=$07 weight=5
; zp m1 size=1 at=auto def=true init=$00 weight=4 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   STA   __local_h0__q
   LDA   #$00
   STA   __local_h0__s
   LDA   #$04
   STA   __local_h0__i
   LDA   #$50
   STA   __local_h0__2
   LDY   #$00
.loop@0_start:
   LDA   __local_h0__s
   CLC
   ADC   g0
   EOR   m0
   STA   __local_h0__s
   LDA   __local_h0__q
   CLC
   ADC   __local_h0__i
   AND   #$1F
   STA   __local_h0__1
   LDA   (__local_h0__1),Y
   CLC
   ADC   __local_h0__s
   STA   (__local_h0__1),Y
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

   TXA
   PHA
   STY   __local_f0__c
   TYA
   AND   #$07
   TAY
   CLC
   ADC   #$01
   STA   __local_f0__0
   STA   __local_f0__i1
.loop@1_start:
   DEC   __local_f0__i1
   LDA   __local_f0__i1
   AND   #$07
   TAX
   LDA   $5003,X
   STA   m0
   BEQ   .f0@out
   LDA   __local_f0__i1
   BNE   .loop@1_start
   LDA   __local_f0__c
   STA   $5003,Y
   LDX   #$08
.loop@10_start:
   BNE   .if_end@11
   LDA   g2
   JSR   h0
   TAY
   PLA
   TAX
   TYA
   RTS
.if_end@11:
   LDY   __local_f0__0
   LDA   #$02
   STA   g0
.loop@11_start:
   DEY
   BNE   .loop@11_start
   DEX
   JMP   .loop@10_start
.f0@out:
   LDA   #$20
   JSR   h0
   TAY
   PLA
   TAX
   TYA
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

   LDA   #$00
   STA   __local_main__0
   LDA   #$50
   STA   __local_main__i_0
   LDY   #$00
   LDX   #$0A
   TYA
.main@pageloop@1:
.loop@12_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@12_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   LDX   #$01
   LDA   #$02
   JSR   f0
   JSR   mix
   LDX   #$01
   LDY   #$00
   LDA   #$02
   JSR   f0
   BEQ   .if_end@12
   TXA
   JSR   mix
.if_end@12:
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
   LDX   #$7F
   LDY   #$FF
   LDA   #$00
   JSR   f0
   JSR   mix
   LDX   #$7F
   LDY   #$FF
   LDA   #$00
   JSR   f0
   BEQ   .if_end@13
   LDA   #$01
   JSR   mix
.if_end@13:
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
   LDA   #$00
   STA   __local_main__i_0
.main@rot@1:
   LDX   __local_main__i_0
   LDA   $5000,X
   JSR   mix
   INC   __local_main__i_0
   LDA   __local_main__i_0
   CMP   #$28
   BCC   .main@rot@1
   LDA   #$00
   STA   __local_main__i_1
   CLC
.main@rot@2:
   LDA   #$30
   STA   __local_main__0
   LDA   __local_main__i_1
   ADC   #$50
   STA   __local_main__i_0
   LDY   #$00
   LDA   (__local_main__0),Y
   JSR   mix
   INC   __local_main__i_1
   SEC
   LDA   __local_main__i_1
   SBC   #$0A
   BCC   .main@rot@2
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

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
