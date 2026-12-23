SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
g1	EQU	$27
g0	EQU	$28
ptr	EQU	$29
__local_mix__0	EQU	$80
__zpabi_f1__p1_0	EQU	$80
__zpabi_f5__p2	EQU	$80
__local_f6__p0	EQU	$81
__zpabi_f1__p1_1	EQU	$81
__zpabi_f5__p3	EQU	$81
__local_mix__2	EQU	$82
__zpabi_f1__p1_2	EQU	$82
__local_mix__3	EQU	$83
__zpabi_f1__p1_3	EQU	$83
__local_f5__v1	EQU	$84
__zpabi_f1__p3_0	EQU	$84
__local_mix__v_0	EQU	$85
__zpabi_f1__p3_1	EQU	$85
__zpabi_f1__p3_2	EQU	$86
__zpabi_f1__p3_3	EQU	$87
__zpabi_f1__p4	EQU	$88
__zpabi_f1__p5	EQU	$89
__local_main__i	EQU	$8B

; @zp-link-meta-begin
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3,__zpabi_f1__p2,__zpabi_f1__p3_0,__zpabi_f1__p3_1,__zpabi_f1__p3_2,__zpabi_f1__p3_3,__zpabi_f1__p4,__zpabi_f1__p5 locals=__local_f1__p0,__local_f1__0 indirect=false in_cycle=false param_regs=A,,,,,Y,,,,,, nz=true
; def f3 params=__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p1 locals=__local_f3__p1,__local_f3__p0,__local_f3__c1,__local_f3__0 indirect=false in_cycle=false param_regs=A,X,Y carry=true preserves=X
; def f5 params=__zpabi_f5__p0_0,__zpabi_f5__p0_1,__zpabi_f5__p1,__zpabi_f5__p2,__zpabi_f5__p3 locals=__local_f5__0,__local_f5__c1,__local_f5__v1 indirect=false in_cycle=false param_regs=A,X,Y,,
; def f6 params=__zpabi_f6__p0,__zpabi_f6__p1 locals=__local_f6__0,__local_f6__p0 indirect=false in_cycle=false param_regs=A,X nz=true
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; call main -> f1
; call main -> f3
; call main -> f5
; call main -> mix
; item f1 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f5 section=.text local=true zero=false
; item f6 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; item t section=.bss local=false zero=true
; item w0 section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches f3 count=1 weights=0:2
; branches main count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$03
; zp g1 size=1 at=auto def=true init=$07 weight=150
; zp g0 size=1 at=auto def=true init=$01 weight=13
; zp ptr size=2 at=auto def=true init=<t,>t weight=18
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f1:
   SUBROUTINE

   EOR   #$FF
   SEC
   ADC   __zpabi_f1__p5
   EOR   t+1
   RTS

f3:
   SUBROUTINE

   TYA
   AND   #$07
   TAY
   INY
.loop@2_start:
   DEY
   BNE   .loop@2_start
   LDA   g1
   EOR   #$07
   STA   g1
   CLC
   RTS

f5:
   SUBROUTINE

   STY   __local_f5__v1
   LDA   __zpabi_f5__p3
   AND   #$0F
   TAX
   LDY   t,X
   LDA   __zpabi_f5__p2
   SEC
   SBC   __zpabi_f5__p2
   CMP   #$01
   BEQ   .if_else@6
   LDA   g1
   EOR   __local_f5__v1
   STA   g1
.if_else@6:
   DEY
   LDA   __zpabi_f5__p3
   RTS

f6:
   SUBROUTINE

   STA   __local_f6__p0
   CMP   g1
   BNE   .if_else@8
   DEC   __local_f6__p0
   JMP   .if_end@7
.if_else@8:
   CLC
   LDY   #$00
   ADC   (ptr),Y
   STA   (ptr),Y
.if_end@7:
   LDA   t+3
   EOR   __local_f6__p0
   EOR   g0
   STA   g0
   LDA   __local_f6__p0
   SEC
   SBC   __local_f6__p0
   ORA   __local_f6__p0
   RTS

mix:
   SUBROUTINE

   STA   __local_mix__v_0
   LDA   acc
   ASL
   STA   __local_mix__2
   LDA   acc+1
   ROL
   ASL   __local_mix__2
   ROL
   TAY
   LDA   __local_mix__2
   CLC
   ADC   acc
   PHA
   TYA
   ADC   acc+1
   STA   __local_mix__0
   PLA
   CLC
   ADC   __local_mix__v_0
   STA   __local_mix__3
   TXA
   ADC   __local_mix__0
   TAY
   LDA   acc+1
   LSR
   CLC
   ADC   __local_mix__3
   STA   acc
   TYA
   ADC   #$00
   STA   acc+1
   RTS

main:
   SUBROUTINE

   JSR   main@run1
   JSR   f3
   LDA   #$00
   ROL
   LDX   #$00
   JSR   mix
   JSR   main@run1
   JSR   f3
   LDA   #$00
   ROL
   LDX   #$00
   JSR   mix
   LDA   g0
   LDX   #$00
   JSR   mix
   LDA   g1
   LDX   #$00
   JSR   mix
   LDA   z0
   LDX   #$00
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mix
   JSR   main@run0
   JSR   f5
   LDX   #$00
   JSR   mix
   JSR   main@run0
   JSR   f5
   LDX   #$00
   JSR   mix
   JSR   main@run2
   LDA   #$01
   STA   __zpabi_f1__p1_2
   STA   __zpabi_f1__p3_3
   LDA   #$04
   STA   __zpabi_f1__p3_0
   LDA   #$03
   STA   __zpabi_f1__p3_1
   LDA   #$02
   STA   __zpabi_f1__p3_2
   LDA   g0
   STA   __zpabi_f1__p4
   LDA   #$07
   STA   __zpabi_f1__p5
   LDY   #$FF
   LDA   #$03
   JSR   f1
   LDX   #$00
   JSR   mix
   JSR   main@run2
   LDA   #$03
   STA   __zpabi_f1__p3_1
   LDA   #$01
   STA   __zpabi_f1__p1_2
   LDA   #$07
   STA   __zpabi_f1__p5
   LDY   #$FF
   LDA   #$03
   JSR   f1
   LDX   #$00
   JSR   mix
   LDA   g0
   LDX   #$00
   JSR   mix
   LDA   g1
   LDX   #$00
   JSR   mix
   LDA   z0
   LDX   #$00
   JSR   mix
   LDX   w0+1
   LDA   w0
   JSR   mix
   LDA   g0
   LDX   #$00
   JSR   mix
   LDA   g1
   LDX   #$00
   JSR   mix
   LDA   z0
   LDX   #$00
   JSR   mix
   LDA   #$00
   STA   __local_main__i
.main@rot@0:
   LDX   __local_main__i
   LDA   t,X
   LDX   #$00
   JSR   mix
   INC   __local_main__i
   LDA   __local_main__i
   CMP   #$10
   BCC   .main@rot@0
   LDA   acc+1
   AND   #$7F
   TAX
   LDA   acc
   RTS

main@run2:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_f1__p1_0
   STA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p1_3
   RTS

main@run1:
   SUBROUTINE

   LDA   w0
   LDX   w0+1
   LDY   #$03
   RTS

main@run0:
   SUBROUTINE

   LDA   g0
   LDY   #$FF
   STY   __zpabi_f5__p2
   STA   __zpabi_f5__p3
   LDX   #$00
   TAY
   RTS

t:
   DS.B  16

w0:
   DC.W  $012C

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #<t
   STA   ptr
   LDA   #>t
   STA   ptr+1
   LDA   #$03
   STA   z0
   RTS
