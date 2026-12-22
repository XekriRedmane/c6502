SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
g0	EQU	$27
m1	EQU	$28
m0	EQU	$29
g1	EQU	$2A
__local_main__0	EQU	$80
__local_h0__1	EQU	$81
__local_main__i_0	EQU	$81
__local_h0__2	EQU	$82
__local_main__i_1	EQU	$82
__local_f0__0	EQU	$83
__local_f1__i5	EQU	$83
__local_h0__i	EQU	$83
__local_f0__i3	EQU	$84
__local_h0__s	EQU	$84
__local_mix__1	EQU	$84
__local_f0__1	EQU	$85
__local_h0__q	EQU	$85
__local_mix__2	EQU	$85
__local_f0__i2	EQU	$86
__local_mix__3	EQU	$86
__local_mix__v	EQU	$87
__local_f0__t0	EQU	$88
__local_f0__r	EQU	$89
__local_f0__2	EQU	$8A

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__i3,__local_f0__1,__local_f0__i2,__local_f0__t1,__local_f0__t0,__local_f0__r,__local_f0__2 indirect=false in_cycle=false nz=true preserves=Y
; def f1 params= locals=__local_f1__i5,__local_f1__r indirect=false in_cycle=false nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h1
; call f1 -> h1
; call main -> f0
; call main -> f1
; call main -> mix
; item h0 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false into=h1
; item h1 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=5 weights=0:8,1:8,2:16,3:2
; branches f1 count=6 weights=2:2,3:1,4:1,5:2
; branches main count=8 weights=0:16,1:2,6:2,7:2
; zp g2 size=1 at=auto def=true init=$00 weight=143
; zp g0 size=1 at=auto def=true init=$01 weight=37
; zp m1 size=1 at=auto def=true init=$00 weight=31 local=true
; zp m0 size=1 at=auto def=true init=$03 weight=29 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=18
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h0:
   SUBROUTINE

   STA   __local_h0__q
   LDA   #$00
   STA   __local_h0__s
   LDA   #$04
   STA   __local_h0__i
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
   LDA   #$50
   STA   __local_h0__2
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

f0:
   SUBROUTINE

   TYA
   PHA
   LDA   #$30
   STA   __local_f0__r
   LDA   #$50
   STA   __local_f0__2
   LDY   #$00
   LDA   m1
   CLC
   ADC   #$01
   STA   $5000,Y
   INY
   LDA   #$07
   STA   __local_f0__t0
   LDA   #$00
   STA   __local_f0__i2
.f0@rot@1:
   DEC   __local_f0__t0
   AND   __local_f0__i2
   LDX   __local_f0__i2
   STA   $5000,X
   TXA
   AND   #$07
   STA   __local_f0__1
   LDA   #$00
   STA   __local_f0__i3
.f0@rot@0:
   CPY   __local_f0__i3
   BEQ   .if_end@6
   LDX   __local_f0__1
   LDA   $5000,X
   BEQ   .if_else@9
   JSR   h1
   TAX
   PLA
   TAY
   TXA
   RTS
.if_else@9:
   LDA   __local_f0__i3
   AND   #$07
   TAX
   LDA   #$FF
   STA   $5000,X
.if_end@6:
   LDX   __local_f0__i2
   LDA   __local_f0__i3
   STA   $5000,X
   INC   __local_f0__i3
   LDA   __local_f0__i3
   CMP   #$06
   BCC   .f0@rot@0
   LDA   g0
   CLC
   ADC   g2
   LDX   #$05
   STA   $5000,X
   INC   __local_f0__i2
   LDA   __local_f0__i2
   CMP   #$06
   BCC   .f0@rot@1
   LDA   __local_f0__t0
   CMP   #$09
   BNE   .if_end@10
   LDA   #$30
   STA   __local_f0__0
   LDA   #$52
   STA   __local_f0__i3
   LDA   #$09
   LDY   #$00
   STA   (__local_f0__r),Y
   LDA   g1
   STA   (__local_f0__0),Y
.if_end@10:
   LDA   #$00
   TAX
   PLA
   TAY
   TXA
   RTS

f1:
   SUBROUTINE

   LDA   g1
   BEQ   .if_end@11
   LDA   m0
   CMP   g1
   BEQ   .f1@cthread@0
   DEC   m1
.f1@cthread@0:
   DEC   g2
.if_end@11:
   LDX   #$00
   LDA   #$7F
.loop@4_start:
   STA   $5000,X
   INX
   CPX   #$06
   BCC   .loop@4_start
   LDY   #$50
   LDA   #$00
   STA   __local_f1__i5
.f1@rot@2:
   LDA   #$00
   STA   g1
   TXA
   BNE   .if_end@14
   LDA   __local_f1__i5
   STA   m1
.if_end@14:
   LDA   #$00
   STA   g0
   SEC
   TYA
   SBC   #$57
   BCS   .if_end@15
   INY
.if_end@15:
   INC   __local_f1__i5
   LDA   __local_f1__i5
   CMP   #$02
   BCC   .f1@rot@2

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

   LDA   #$00
   STA   __local_main__0
   LDA   #$50
   STA   __local_main__i_0
   LDY   #$00
   LDX   #$0A
   TYA
.main@pageloop@1:
.loop@6_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@6_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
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
   JSR   f1
   JSR   mix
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
   JSR   f0
   JSR   mix
   JSR   f0
   BEQ   .if_end@18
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
   JSR   f1
   JSR   mix
   JSR   f1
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
   LDA   #$00
   STA   __local_main__i_0
.main@rot@3:
   LDX   __local_main__i_0
   LDA   $5000,X
   JSR   mix
   INC   __local_main__i_0
   LDA   __local_main__i_0
   CMP   #$28
   BCC   .main@rot@3
   LDA   #$00
   STA   __local_main__i_1
   CLC
.main@rot@4:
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
   BCC   .main@rot@4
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
