SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
m0	EQU	$27
g1	EQU	$28
g2	EQU	$29
m1	EQU	$2A
w0	EQU	$2B
__local_main__i	EQU	$81
__local_f0__0	EQU	$82
__local_f1__b	EQU	$83
__local_mix__1	EQU	$83
__local_f0__a	EQU	$84
__local_f1__a	EQU	$84
__local_mix__2	EQU	$84
__local_mix__3	EQU	$85
__local_h0__i	EQU	$86
__local_mix__v	EQU	$86
__local_h0__s	EQU	$87

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__a locals=__local_f0__0,__local_f0__t0,__local_f0__a indirect=false in_cycle=false param_regs=A nz=true preserves=X,Y
; def f1 params=__zpabi_f1__a,__zpabi_f1__b,__zpabi_f1__c locals=__local_f1__c,__local_f1__b,__local_f1__a indirect=false in_cycle=false param_regs=A,X,Y nz=true
; def h0 params=__zpabi_h0__q locals=__local_h0__q,__local_h0__i,__local_h0__s indirect=false in_cycle=false param_regs=A nz=true
; def h1 params= locals=__local_h1__0 indirect=false in_cycle=false nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v indirect=false in_cycle=false param_regs=A
; call f1 -> h0
; call main -> f0
; call main -> f1
; call main -> mix
; item h1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item f1 section=.text local=true zero=false into=h0
; item h0 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item buf section=.bss local=false zero=true
; item w1 section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f0 count=6 weights=1:1,3:2,5:2
; branches f1 count=2 weights=1:2
; branches h0 count=1 weights=0:2
; branches main count=5 weights=4:2
; zp g0 size=1 at=auto def=true init=$01 weight=46
; zp m0 size=1 at=auto def=true init=$03 weight=37 local=true
; zp g1 size=1 at=auto def=true init=$07 weight=15
; zp g2 size=1 at=auto def=true init=$00 weight=13
; zp m1 size=1 at=auto def=true init=$00 weight=13 local=true
; zp w0 size=2 at=auto def=true init=$00,$00 weight=8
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

   STA   DPTR
   TXA
   PHA
   TYA
   PHA
   LDA   DPTR
   STA   __local_f0__a
   LDA   m0
   BNE   .if_end@0
   LDA   __local_f0__a
   AND   #$07
   TAX
   LDA   g0
   STA   buf,X
.if_end@0:
   LDY   #$00
.loop@1_start:
   TYA
   AND   #$1F
   TAX
   LDA   buf,X
   STA   buf,Y
   LDA   g1
   CMP   #$7F
   BCS   .if_end@1
   AND   #$07
   TAX
   LDA   buf,X
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS
.if_end@1:
   LDA   m1
   CMP   #$8D
   BNE   .loop@1_break
   INY
   CPY   #$02
   BCC   .loop@1_start
.loop@1_break:
   LDA   g1
   AND   #$07
   STA   __local_f0__0
   INC   __local_f0__0
   JMP   .f0@mid2
.loop@2_start:
   LDA   g0
   CMP   #$09
   LDA   __local_f0__0
   STA   m0
   JMP   .f0@out
.f0@mid2:
   LDA   g1
   STA   g2
   DEC   __local_f0__0
   BNE   .loop@2_start
   LDX   #$02
   LDA   #$7F
.f0@rot@0:
   STA   buf,X
   DEX
   BNE   .f0@rot@0
.f0@out:
   LDA   #$01
   STA   DPTR
   PLA
   TAY
   PLA
   TAX
   LDA   DPTR
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__a
   STX   __local_f1__b
   TYA
   CMP   #$03
   BCS   .if_end@7
   STA   g1
   LDA   __local_f1__a
   AND   #$1F
   TAX
   LDA   __local_f1__b
   STA   buf,X
.if_end@7:
   LDX   #$00
   LDA   #$00
   STA   g0
.loop@4_start:
   INX
   CPX   #$09
   BCC   .loop@4_start
   LDA   __local_f1__a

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

   LDA   #$03
   JSR   f0
   JSR   mix
   LDA   #$03
   JSR   f0
   BEQ   .if_end@10
   LDA   #$01
   JSR   mix
.if_end@10:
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
   LDX   #$05
   LDY   #$00
   LDA   #$7F
   JSR   f1
   JSR   mix
   LDX   #$05
   LDY   #$00
   LDA   #$7F
   JSR   f1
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDA   #$03
   JSR   f0
   JSR   mix
   LDA   #$03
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDX   #$00
   LDY   #$02
   LDA   #$FF
   JSR   f1
   JSR   mix
   LDX   #$00
   LDY   #$02
   LDA   #$FF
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
   LDA   w0
   JSR   mix
   LDA   w0+1
   JSR   mix
   LDA   w1
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@1:
   LDX   __local_main__i
   LDA   buf,X
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$28
   BCC   .main@rot@1
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

buf:
   DS.B  40

w1:
   DC.W  $1234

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
   RTS
