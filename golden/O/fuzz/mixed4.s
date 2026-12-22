SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
z0	EQU	$27
g1	EQU	$28
__zpabi_f3__p2_0	EQU	$80
__local_main__i	EQU	$81
__zpabi_f3__p2_1	EQU	$81
__local_f4__0	EQU	$82
__local_mix__0	EQU	$82
__zpabi_f1__p1_0	EQU	$82
__local_f4__p0	EQU	$83
__zpabi_f1__p1_1	EQU	$83
__local_mix__2	EQU	$84
__zpabi_f1__p3_0	EQU	$84
__local_mix__3	EQU	$85
__zpabi_f1__p3_1	EQU	$85
__local_mix__v_0	EQU	$87
__local_f3__p3	EQU	$88
__local_f3__p0	EQU	$89

; @zp-link-meta-begin
; def f1 params=__zpabi_f1__p0_0,__zpabi_f1__p0_1,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p2,__zpabi_f1__p3_0,__zpabi_f1__p3_1 locals= indirect=false in_cycle=false param_regs=A,X,,,Y,,
; def f3 params=__zpabi_f3__p0,__zpabi_f3__p1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p3 locals=__local_f3__0,__local_f3__1,__local_f3__p3,__local_f3__p0 indirect=false in_cycle=false param_regs=A,X,,,Y
; def f4 params=__zpabi_f4__p0 locals=__local_f4__0,__local_f4__p0 indirect=false in_cycle=false param_regs=A carry=true preserves=X
; def main params= locals=__local_main__0,__local_main__i indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; call f3 -> f1
; call main -> f4
; call main -> mix
; item f1 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f3@run0 section=.text local=true zero=false
; item f4 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false
; item main@run1 section=.text local=true zero=false
; item t section=.bss local=false zero=true
; item w0 section=.data local=false zero=false
; item ptr section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=1 weights=0:2
; zp g0 size=1 at=auto def=true init=$01 weight=12
; zp z0 size=1 at=auto def=true init=$03 weight=10
; zp g1 size=1 at=auto def=true init=$07 weight=6
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f1:
   SUBROUTINE

   RTS

f3:
   SUBROUTINE

   STA   __local_f3__p0
   STY   __local_f3__p3
   LDA   __zpabi_f3__p2_0
   EOR   __zpabi_f3__p2_0
   STA   __zpabi_f1__p1_0
   LDA   __zpabi_f3__p2_1
   EOR   __zpabi_f3__p2_1
   STA   __zpabi_f1__p1_1
   LDA   __zpabi_f3__p2_0
   CMP   #$01
   LDA   __zpabi_f3__p2_1
   SBC   #$01
   BCC   .if_else@1
   LDA   g1
   CLC
   ADC   __local_f3__p0
   STA   g1
   JMP   .if_end@0
.if_else@1:
   LDA   __zpabi_f1__p1_0
   STA   __zpabi_f1__p3_0
   LDA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p3_1
   LDX   #$00
   LDA   #$01
   JSR   f1
.if_end@0:
   LDA   g0
   EOR   __local_f3__p3
   STA   g0
   JSR   f3@run0
   RTS

f3@run0:
   SUBROUTINE

   LDA   t
   LDX   #$00
   RTS

f4:
   SUBROUTINE

   STA   __local_f4__p0
   CLC
   ADC   __local_f4__p0
   STA   __local_f4__0
   LDA   __local_f4__p0
   CMP   __local_f4__0
   BEQ   .cmp_true@0
   CLC
   RTS
.cmp_true@0:
   SEC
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

   JSR   f3@run0
   JSR   mix
   JSR   f3@run0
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
   JSR   main@run1
   JSR   mix
   LDA   #$03
   ORA   z0
   JSR   f4
   JSR   main@run2
   JSR   mix
   LDA   #$03
   ORA   z0
   JSR   f4
   JSR   main@run2
   JSR   mix
   JSR   f3@run0
   JSR   mix
   JSR   f3@run0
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
   JSR   main@run1
   JSR   mix
   LDA   #$03
   JSR   f4
   JSR   main@run2
   JSR   mix
   LDA   #$03
   JSR   f4
   JSR   main@run2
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
   JSR   main@run1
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
   ROL
   LDX   #$00
   RTS

main@run1:
   SUBROUTINE

   LDX   w0+1
   LDA   w0
   RTS

t:
   DS.B  16

w0:
   DC.W  $012C

ptr:
   DC.W  t

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   g0
   LDA   #$07
   STA   g1
   LDA   #$03
   STA   z0
   RTS
