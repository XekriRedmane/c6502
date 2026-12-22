SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
m0	EQU	$26
m1	EQU	$27
g0	EQU	$28
w1	EQU	$29
g1	EQU	$2B
g2	EQU	$2C
w0	EQU	$2D
__local_h0__i	EQU	$81
__local_main__i	EQU	$81
__local_f0__i1	EQU	$82
__local_f1__i3	EQU	$82
__local_h0__s	EQU	$82
__local_f0__b	EQU	$83
__local_f1__c	EQU	$83
__local_mix__1	EQU	$83
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_mix__v	EQU	$86

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a,__zpabi_f0__b,__zpabi_f0__c locals=__local_f0__i1,__local_f0__b,__local_f0__0,__local_f0__1,__local_f0__t0 indirect=false in_cycle=false param_regs=A,X,Y carry=true preserves=X
; def f1 params=__zpabi_f1__a,__zpabi_f1__b,__zpabi_f1__c locals=__local_f1__i3,__local_f1__c,__local_f1__b indirect=false in_cycle=false param_regs=A,X,Y nz=true preserves=X
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call main -> f0
; call main -> f1
; call main -> mix
; item h0 section=.text local=false zero=false
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches h0 count=1 weights=0:2
; branches f0 count=5 weights=4:2
; branches f1 count=2 weights=0:1,1:2
; branches main count=5 weights=4:2
; zp m0 size=1 at=auto def=true init=$03 local=true
; zp m1 size=1 at=auto def=true init=$00 weight=95 local=true
; zp g0 size=1 at=auto def=true init=$01 weight=87
; zp w1 size=2 at=auto def=true init=$34,$12 weight=22
; zp g1 size=1 at=auto def=true init=$07 weight=7
; zp g2 size=1 at=auto def=true init=$00 weight=5
; zp w0 size=2 at=auto def=true init=$00,$00 weight=8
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

   TAY
   TXA
   PHA
   TYA
   STA   __local_f0__i1
   STX   __local_f0__b
   LDA   g0
   CMP   __local_f0__b
   BNE   .if_end@0
   LDA   g1
   CMP   #$05
   BNE   .if_end@1
   INC   w1
   BNE   .inc_done@0
   INC   w1+1
.inc_done@0:
   LDA   __local_f0__i1
   STA   g0
.if_end@1:
   INC   m1
.if_end@0:
   LDA   __local_f0__i1
   AND   #$07
   STA   __local_f0__i1
   INC   __local_f0__i1
   LDA   #$07
   BNE   .f0@mid1
.f0@asm_ssa_split@0:
   LDX   #$02
   DEC   __local_f0__b
   DEX
   STA   g0
.f0@mid1:
   DEC   m1
   DEC   __local_f0__i1
   BNE   .f0@asm_ssa_split@0
   SEC
   PLA
   TAX
   RTS

f1:
   SUBROUTINE

   STY   __local_f1__c
   AND   #$07
   STA   __local_f1__i3
   INC   __local_f1__i3
   JMP   .loop@3_continue
.f1@rot@1:
   DEC   __local_f1__i3
   LDA   #$03
   STA   m0
   LDA   #$00
   STA   m1
   LDA   w1
   CLC
   ADC   __local_f1__i3
   STA   w1
   BCC   .loop@3_continue
   INC   w1+1
.loop@3_continue:
   LDA   __local_f1__i3
   BNE   .f1@rot@1
   TXA
   CLC
   ADC   __local_f1__c
   STA   __local_f1__i3
   TXA
   SEC
   SBC   __local_f1__i3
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

   LDX   #$00
   LDY   #$05
   LDA   #$09
   JSR   f0
   TXA
   ROL
   JSR   mix
   LDX   #$00
   LDY   #$05
   LDA   #$09
   JSR   f0
   TXA
   ROL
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
   LDX   #$80
   LDY   #$80
   LDA   #$20
   JSR   f1
   JSR   mix
   LDX   #$80
   LDY   #$80
   LDA   #$20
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
   LDX   #$09
   LDY   #$03
   LDA   #$20
   JSR   f0
   LDA   #$00
   ROL
   JSR   mix
   LDX   #$09
   LDY   #$03
   LDA   #$20
   JSR   f0
   BCC   .if_end@8
   LDA   #$01
   JSR   mix
.if_end@8:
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
   LDX   #$01
   LDY   #$09
   LDA   #$20
   JSR   f1
   JSR   mix
   LDX   #$01
   LDY   #$09
   LDA   #$20
   JSR   f1
   BEQ   .if_end@9
   TXA
   JSR   mix
.if_end@9:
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
.main@rot@2:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$28
   BCC   .main@rot@2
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
