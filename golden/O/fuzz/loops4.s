SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
m0	EQU	$27
g1	EQU	$28
m1	EQU	$29
g2	EQU	$2A
__local_main__0	EQU	$80
__local_main__i_0	EQU	$81
__local_main__i_1	EQU	$82
__local_f0__t0	EQU	$84
__local_mix__1	EQU	$84
__local_mix__2	EQU	$85
__local_h0__1	EQU	$86
__local_mix__3	EQU	$86
__local_h0__2	EQU	$87
__local_mix__v	EQU	$87
__local_h0__i	EQU	$88
__local_h0__s	EQU	$89
__local_h0__q	EQU	$8A

; @zp-link-meta-begin
; def f0 params= locals=__local_f0__0,__local_f0__t0 indirect=false in_cycle=false
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h0
; call main -> f0
; call main -> mix
; item h1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false into=h0
; item h0 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=15 weights=3:1,4:1,5:2,9:2
; branches h0 count=1 weights=0:2
; branches main count=4 weights=0:16,1:2,2:2,3:2
; zp g0 size=1 at=auto def=true init=$01
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=40
; zp m1 size=1 at=auto def=true init=$00 weight=21 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=5
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

h1:
   SUBROUTINE

   LDA   g0
   EOR   g2
   EOR   m1
   RTS

f0:
   SUBROUTINE

   LDA   g1
   CMP   #$80
   BEQ   .if_else@1
   LDY   #$FF
   STY   g2
   ORA   #$00
   BNE   .if_end@2
   LDA   #$08
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   #$07
   INY
   STA   (DPTR),Y
.if_end@2:
   LDA   #$07
   STA   __local_f0__t0
   BNE   .if_end@0
.if_else@1:
   LDA   g2
   STA   __local_f0__t0
   CLC
   ADC   m1
   TAY
   LDA   g2
   AND   #$07
   TAX
   TYA
   STA   $5001,X
.if_end@0:
   LDX   #$00
.f0@rot@0:
   TXA
   BEQ   .if_else@6
   LDA   g1
   BEQ   .if_end@8
   LDA   g0
   JMP   h0
.if_end@8:
.if_else@6:
   INX
   CPX   #$04
   BCC   .f0@rot@0
   LDA   __local_f0__t0
   BEQ   .if_end@11
   AND   #$07
   TAX
   LDY   #$00
   LDA   $5001,X
   BEQ   .f0@out
   LDA   #$01
   STA   g1
   LDA   #$03
   STA   m1
   LDA   __local_f0__t0
   CMP   #$01
   BEQ   .if_else@15
.vthread@0:
   INY
   CPY   #$04
   BCC   .vthread@0
.if_end@11:
   LDA   m1
   BNE   .if_else@15
   LDX   #$08
   LDY   #$00
   BEQ   .f0@mid3
.f0@rot@1:
   RTS
.f0@mid3:
   STX   g0
   DEX
   STX   g1
   LDA   #$30
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   __local_f0__t0
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
   STA   (DPTR),Y
   LDA   g0
   CMP   #$00
   BCS   .f0@rot@1
   BCC   .f0@out
.if_else@15:
   DEC   m0
   LDA   g1
   CMP   #$7F
   BCC   .if_end@20
   LDA   __local_f0__t0
   AND   #$07
   TAX
   LDA   #$01
   STA   $5000,X
.if_end@20:
.f0@out:
   LDA   g1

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
.loop@4_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@4_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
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
   LDA   #$00
   STA   __local_main__i_0
.main@rot@2:
   LDX   __local_main__i_0
   LDA   $5000,X
   JSR   mix
   INC   __local_main__i_0
   LDA   __local_main__i_0
   CMP   #$28
   BCC   .main@rot@2
   LDA   #$00
   STA   __local_main__i_1
   CLC
.main@rot@3:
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
   BCC   .main@rot@3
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
