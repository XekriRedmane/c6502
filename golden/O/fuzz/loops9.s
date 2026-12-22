SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
m0	EQU	$27
g2	EQU	$28
m1	EQU	$29
g1	EQU	$2A
__local_main__0	EQU	$80
__local_main__i_0	EQU	$81
__local_main__i_1	EQU	$82
__local_f1__b	EQU	$84
__local_mix__1	EQU	$84
__local_f1__a	EQU	$85
__local_mix__2	EQU	$85
__local_mix__3	EQU	$86
__local_h0__1	EQU	$87
__local_mix__v	EQU	$87
__local_h0__2	EQU	$88
__local_h0__i	EQU	$89
__local_h0__s	EQU	$8A
__local_h0__q	EQU	$8B

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0 indirect=false in_cycle=false nz=true
; def f1 params=__zpabi_f1__a,__zpabi_f1__b locals=__local_f1__0,__local_f1__b,__local_f1__a indirect=false in_cycle=false param_regs=A,X nz=true preserves=Y
; def f2 params= locals=__local_f2__t0 indirect=false in_cycle=false nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f1 -> h0
; call f2 -> f0
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false into=f0
; item f0 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f1 count=5 weights=4:2
; branches f2 count=1 weights=0:2
; branches main count=10 weights=0:16,1:2,8:2,9:2
; zp g0 size=1 at=auto def=true init=$01
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=25
; zp m1 size=1 at=auto def=true init=$00 weight=16 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=10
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

f1:
   SUBROUTINE

   STA   DPTR
   TYA
   PHA
   LDA   DPTR
   STA   __local_f1__a
   STX   __local_f1__b
   LDA   g1
   CMP   g2
   BEQ   .if_else@3
   LDA   #$FF
   BNE   .if_end@2
.if_else@3:
   LDA   __local_f1__a
.if_end@2:
   STA   m0
   LDX   #$07
   LDA   $5000,X
   BNE   .loop@4_break
   LDA   #$FF
   JSR   h0
   TAX
   PLA
   TAY
   TXA
   RTS
.loop@4_break:
   LDA   __local_f1__b
   AND   #$1F
   TAX
   LDA   $5000,X
   STA   g1
   LDY   #$08
   LDA   #$7F
   STA   m1
.loop@5_start:
   LDA   __local_f1__b
   STA   $5013,Y
   LDX   #$07
   LDA   #$00
   STA   $5013,X
   LDA   __local_f1__a
   BNE   .loop@5_break
   DEY
   BNE   .loop@5_start
.loop@5_break:
   LDA   __local_f1__b
   TAX
   PLA
   TAY
   TXA
   RTS

f2:
   SUBROUTINE

   LDA   g1
   AND   #$07
   TAX
   LDY   #$02
   LDA   g2
.f2@rot@0:
   STA   $5000,X
   DEY
   BNE   .f2@rot@0
   LDA   #$00
   STA   g0
   LDA   g1
   STA   g2

f0:
   SUBROUTINE

   LDA   #$07
   STA   g0
   AND   #$05
   LDX   #$07
   STA   $5000,X
   LDA   #$01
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
.loop@8_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@8_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   JSR   f0
   JSR   mix
   JSR   f0
   BEQ   .if_end@12
   LDA   #$01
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
   LDX   #$05
   LDA   #$03
   JSR   f1
   JSR   mix
   LDX   #$05
   LDA   #$03
   JSR   f1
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
   JSR   f2
   JSR   mix
   JSR   f2
   BEQ   .if_end@14
   LDA   #$01
   JSR   mix
.if_end@14:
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
   JSR   f0
   JSR   mix
   JSR   f0
   BEQ   .if_end@15
   LDA   #$01
   JSR   mix
.if_end@15:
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
   LDX   #$00
   LDA   #$02
   JSR   f1
   JSR   mix
   LDX   #$00
   LDA   #$02
   JSR   f1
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
   JSR   f2
   JSR   mix
   JSR   f2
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
