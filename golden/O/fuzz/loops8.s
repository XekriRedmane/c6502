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
__local_f2__i5	EQU	$83
__local_f0__i1	EQU	$84
__local_f2__t0	EQU	$84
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
; def f0 params= locals=__local_f0__0,__local_f0__i1,__local_f0__t0 indirect=false in_cycle=false preserves=Y
; def f2 params=__zpabi_f2__a locals=__local_f2__i5,__local_f2__t0 indirect=false in_cycle=false param_regs=A
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f0 -> h1
; call f2 -> h0
; call main -> f0
; call main -> f2
; call main -> mix
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f2 section=.text local=true zero=false into=h0
; item h0 section=.text local=false zero=false
; item f2@run1 section=.text local=true zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=4 weights=0:1,1:16,2:2,3:2
; branches f2 count=9 weights=4:1,5:2,8:2
; branches h0 count=1 weights=0:2
; branches main count=4 weights=0:16,1:2,2:2,3:2
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp g0 size=1 at=auto def=true init=$01 weight=79
; zp g2 size=1 at=auto def=true init=$00 weight=54
; zp g1 size=1 at=auto def=true init=$07 weight=29
; zp m1 size=1 at=auto def=true init=$00 weight=28 local=true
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

   TYA
   PHA
   LDA   #$00
   STA   __local_f0__i1
.loop@1_start:
   LDA   #$30
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
   STA   (DPTR),Y
   LDA   __local_f0__i1
   AND   #$07
   TAY
   INY
   LDX   #$00
   BEQ   .loop@2_continue
.f0@rot@0:
   DEY
   TXA
   STA   $5000,X
   STY   g0
.loop@2_continue:
   TYA
   BNE   .f0@rot@0
   STA   $5000,X
   INC   __local_f0__i1
   LDA   __local_f0__i1
   CMP   #$08
   BCC   .loop@1_start
   LDX   #$08
.f0@rot@1:
   STX   m1
   INC   g2
   DEX
   CPX   #$01
   BNE   .f0@rot@1
   JSR   h1
   PLA
   TAY
   RTS

f2:
   SUBROUTINE

   TAX
   LDA   g1
   STA   __local_f2__t0
   LDA   m1
   CMP   __local_f2__t0
   BEQ   .sink@0
   CPX   #$7F
   BCS   .if_else@4
   DEC   g1
   LDA   __local_f2__t0
   CMP   #$0B
   BNE   .sink@0
   LDA   #$11
   JSR   f2@run1
   LDA   #$7F
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$11
   JSR   f2@run1
   LDA   #$FF
   BNE   .if_end@3
.if_else@4:
   LDA   #$30
   JSR   f2@run1
   LDA   __local_f2__t0
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$30
   STA   DPTR
   LDA   #$52
   STA   DPTR+1
   LDA   g1
.if_end@3:
.if_end@2:
   LDY   #$00
   STA   (DPTR),Y
.sink@0:
   LDA   #$04
   STA   __local_f2__i5
   LDY   #$00
.loop@5_start:
   LDA   #$07
   STA   DPTR
   LDA   #$50
   STA   DPTR+1
   LDA   #$7F
   STA   (DPTR),Y
   STA   g2
   LDA   m0
   CMP   __local_f2__i5
   BCC   .if_end@7
   STX   g2
.if_end@7:
   DEC   __local_f2__i5
   BNE   .loop@5_start
   LDA   g1
   CMP   #$21
   BCC   .if_end@9
   LDA   g2
   CMP   __local_f2__t0
   BEQ   .if_end@11
   LDX   #$80
.if_end@11:
   LDA   #$00
   STA   g1
.if_end@9:
   LDY   #$06
   STX   g2
.f2@rot@2:
   STA   m0
   DEY
   BNE   .f2@rot@2
   TYA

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

f2@run1:
   SUBROUTINE

   STA   DPTR
   LDA   #$50
   STA   DPTR+1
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
.loop@7_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@7_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   JSR   f0
   TYA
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
   JSR   main@run0
   JSR   mix
   JSR   main@run0
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   #$07
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   #$00
   JSR   f2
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
   JSR   main@run0
   JSR   mix
   JSR   main@run0
   JSR   mix
   LDA   g0
   JSR   mix
   LDA   g1
   JSR   mix
   LDA   g2
   JSR   mix
   LDA   #$07
   JSR   mix
   LDA   m1
   JSR   mix
   LDA   #$09
   JSR   f2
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

main@run0:
   SUBROUTINE

   LDA   #$07
   STA   m0
   LDA   #$01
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
