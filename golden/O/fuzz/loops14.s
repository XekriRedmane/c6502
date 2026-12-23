SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m0	EQU	$26
g1	EQU	$27
g0	EQU	$28
m1	EQU	$29
g2	EQU	$2A
__local_main__0	EQU	$80
__local_h0__1	EQU	$81
__local_main__i_0	EQU	$81
__local_h0__2	EQU	$82
__local_main__i_1	EQU	$82
__local_f0__t0	EQU	$83
__local_h0__i	EQU	$83
__local_f0__b	EQU	$84
__local_h0__s	EQU	$84
__local_mix__1	EQU	$84
__local_f0__a	EQU	$85
__local_h0__q	EQU	$85
__local_mix__2	EQU	$85
__local_mix__3	EQU	$86
__local_mix__v	EQU	$87

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b locals=__local_f0__t0,__local_f0__b,__local_f0__a indirect=false in_cycle=false param_regs=A,X nz=true preserves=Y
; def h0 params=__zpabi_h0__q locals=__local_h0__0,__local_h0__1,__local_h0__2,__local_h0__i,__local_h0__s,__local_h0__q indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i_0,__local_main__i_1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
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
; branches f0 count=12 weights=0:1,1:1,2:1,3:1,5:1,6:1,8:2,9:2,10:2,11:2
; branches main count=6 weights=0:16,1:2,4:2,5:2
; zp m0 size=1 at=auto def=true init=$03 weight=34 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=28
; zp g0 size=1 at=auto def=true init=$01 weight=19
; zp m1 size=1 at=auto def=true init=$00 weight=19 local=true
; zp g2 size=1 at=auto def=true init=$00 weight=11
; runtime hargs_size=32 hargs_need=0
; soft_stack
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

   STA   DPTR
   TYA
   PHA
   LDA   DPTR
   STA   __local_f0__a
   STX   __local_f0__b
   ; prologue: 0 arg bytes, 2 local bytes
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$03
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   __local_f0__a
   AND   #$07
   STA   __local_f0__t0
   LDY   #$01
.loop@1_start:
   LDA   m0
   BMI   .if_end@0
   LDA   __local_f0__a
   BNE   .loop@1_continue
   LDA   g1
   CMP   #$09
   BEQ   .if_end@2
   LDA   #$00
   PHA
   CLC
   LDA   FP
   ADC   #$04
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$03
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   TAY
   TXA
   RTS
.if_end@2:
.if_end@0:
   LDA   __local_f0__b
   STA   $5000,Y
   TYA
   BNE   .if_else@4
   LDA   g1
   CMP   #$20
   BEQ   .loop@1_break
   BNE   .if_end@3
.if_end@9:
   LDA   #$07
   STA   g0
   BNE   .if_end@7
.if_else@8:
   LDA   m1
   CMP   #$07
   BEQ   .f0@out
.if_end@7:
.if_end@3:
.loop@1_continue:
   DEY
   BPL   .loop@1_start
.loop@1_break:
   LDA   #$20
   SEC
   SBC   g1
   TAY
   LDA   #$07
   STA   __local_f0__t0
   LDX   #$04
.f0@rot@0:
   LDA   __local_f0__b
   STA   m1
   STA   m0
   TYA
   LDY   #$01
   STA   (FP),Y
   LDA   __local_f0__t0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   __local_f0__t0
   INY
   LDA   (FP),Y
   TAY
   DEX
   BNE   .f0@rot@0
.f0@out:
   LDA   #$00
   PHA
   CLC
   LDA   FP
   ADC   #$04
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$03
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   TAY
   TXA
   RTS
.if_else@4:
   LDX   __local_f0__t0
   LDA   m0
   STA   $5000,X
   LDA   __local_f0__b
   CMP   #$07
   BNE   .if_else@8
   LDA   g1
   CMP   #$04
   BCC   .if_end@9
   LDA   g2
   PHA
   CLC
   LDA   FP
   ADC   #$04
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$03
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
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
.loop@3_start:
   STA   (__local_main__0),Y
   INY
   BNE   .loop@3_start
   INC   __local_main__i_0
   DEX
   BNE   .main@pageloop@1
   JSR   f0
   JSR   mix
   LDX   #$00
   TXA
   JSR   f0
   BEQ   .if_end@11
   LDA   #$01
   JSR   mix
.if_end@11:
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
   LDX   #$09
   LDA   #$00
   JSR   f0
   JSR   mix
   LDX   #$09
   LDA   #$00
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
.main@rot@2:
   LDA   #$30
   STA   __local_main__0
   LDA   #$50
   ORA   __local_main__i_1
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
