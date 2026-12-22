SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
g0	EQU	$27
g1	EQU	$28
w0	EQU	$29
__local_mix__0	EQU	$80
__zpabi_f1__p2_0	EQU	$80
__zpabi_f2__p1_0	EQU	$80
__zpabi_f4__p1_0	EQU	$80
__zpabi_f1__p2_1	EQU	$81
__zpabi_f2__p1_1	EQU	$81
__zpabi_f4__p1_1	EQU	$81
__local_mix__2	EQU	$82
__zpabi_f0__p1_0	EQU	$82
__zpabi_f1__p1_0	EQU	$82
__zpabi_f2__p2_0	EQU	$82
__local_mix__3	EQU	$83
__zpabi_f0__p1_1	EQU	$83
__zpabi_f1__p1_1	EQU	$83
__zpabi_f2__p2_1	EQU	$83
__zpabi_f0__p1_2	EQU	$84
__zpabi_f1__p1_2	EQU	$84
__zpabi_f2__p4	EQU	$84
__local_mix__v_0	EQU	$85
__zpabi_f0__p1_3	EQU	$85
__zpabi_f1__p1_3	EQU	$85
__local_main__i	EQU	$87
__local_main__1	EQU	$88
__local_f1__p0	EQU	$8B
__local_f0__v1	EQU	$8C
__local_f0__0	EQU	$8D

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3 locals=__local_f0__v1,__local_f0__0,__local_f0__1 indirect=false in_cycle=false param_regs=A,,,,
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3,__zpabi_f1__p2_0,__zpabi_f1__p2_1 locals=__local_f1__0,__local_f1__p0 indirect=false in_cycle=false param_regs=A,,,,,, nz=true
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2_0,__zpabi_f2__p2_1,__zpabi_f2__p3,__zpabi_f2__p4 locals=__local_f2__v0 indirect=false in_cycle=false param_regs=A,X,,,,,Y,
; def f4 params=__zpabi_f4__p0,__zpabi_f4__p1_0,__zpabi_f4__p1_1 locals= indirect=false in_cycle=false param_regs=A,, preserves=Y
; def f5 params=__zpabi_f5__p0 locals=__local_f5__p0 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__i,__local_main__1,__local_main__2 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; call f1 -> f0
; call f5 -> f0
; call main -> f0
; call main -> f1
; call main -> f2
; call main -> f5
; call main -> mix
; share member=f0:__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3 member=f1:__zpabi_f1__p1_0,__zpabi_f1__p1_1,__zpabi_f1__p1_2,__zpabi_f1__p1_3 forward=f1>f0
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f5 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item t section=.bss local=false zero=true
; item ptr section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=1 weights=0:2
; zp z0 size=1 at=auto def=true init=$03 weight=13
; zp g0 size=1 at=auto def=true init=$01 weight=10
; zp g1 size=1 at=auto def=true init=$07 weight=10
; zp w0 size=2 at=auto def=true init=$2C,$01 weight=8
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   STA   __local_f0__0
   LDA   #$01
   CLC
   ADC   g1
   EOR   #$FF
   SEC
   ADC   t+15
   STA   __local_f0__v1
   BMI   .jcmp_neg@0
   BNE   .if_end@0
.jcmp_neg@0:
   LDA   __local_f0__0
   CMP   #$FF
   BEQ   .f0@ssa_block@3
   LDA   g1
   EOR   z0
   STA   g1
   LDA   __local_f0__0
   CMP   #$FF
   JMP   .if_else@3
.f0@ssa_block@3:
   AND   #$0F
   TAX
   INC   t,X
   LDA   __local_f0__v1
.if_else@3:
   STA   __local_f0__v1
.if_end@0:
   LDA   g0
   EOR   __local_f0__v1
   STA   g0
   RTS

f1:
   SUBROUTINE

   STA   __local_f1__p0
   LDA   #$FF
   JSR   f0
   LDA   __local_f1__p0
   AND   #$0F
   TAX
   LDA   __local_f1__p0
   AND   t,X
   RTS

f2:
   SUBROUTINE

   LDA   z0
   AND   #$0F
   TAX
   INC   t,X
   RTS

f4:
   SUBROUTINE

   RTS

f5:
   SUBROUTINE

   LDX   #$04
   STX   __zpabi_f0__p1_0
   LDX   #$03
   STX   __zpabi_f0__p1_1
   LDX   #$02
   STX   __zpabi_f0__p1_2
   LDX   #$01
   STX   __zpabi_f0__p1_3
   JSR   f0
   LDX   #$01
   LDA   #$00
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

   LDA   g1
   ORA   z0
   ORA   z0
   JSR   f5
   STA   __local_main__1
   STX   __local_main__i
   LDA   #$03
   SEC
   SBC   __local_main__i
   TAY
   LDA   #$01
   ORA   __local_main__1
   STA   __zpabi_f1__p2_0
   STX   __zpabi_f1__p2_1
   LDA   #$01
   STA   __zpabi_f1__p1_0
   LDA   #$00
   STA   __zpabi_f1__p1_1
   STA   __zpabi_f1__p1_2
   STA   __zpabi_f1__p1_3
   TYA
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
   LDA   z0
   AND   #$0F
   TAX
   LDA   #$01
   STA   __zpabi_f0__p1_2
   LDA   #$00
   STA   __zpabi_f0__p1_0
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_3
   LDA   t,X
   JSR   f0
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
   JSR   f2
   JSR   main@run0
   JSR   f2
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
   LDA   #$07
   AND   g0
   TAY
   LDA   w0
   STA   __zpabi_f2__p1_0
   LDA   w0+1
   STA   __zpabi_f2__p1_1
   LDA   #$03
   STA   __zpabi_f2__p2_0
   STA   __zpabi_f2__p2_1
   LDA   #$FF
   STA   __zpabi_f2__p4
   LDX   #$00
   TXA
   JSR   f2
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

main@run0:
   SUBROUTINE

   LDA   #$01
   SEC
   SBC   w0
   STA   __zpabi_f2__p1_0
   LDA   #$00
   SBC   w0+1
   STA   __zpabi_f2__p1_1
   LDA   #$01
   STA   __zpabi_f2__p2_0
   LDA   #$00
   STA   __zpabi_f2__p2_1
   LDA   #$02
   STA   __zpabi_f2__p4
   LDX   #$03
   LDY   g0
   TXA
   RTS

t:
   DS.B  16

ptr:
   DC.W  t

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$01
   STA   g0
   STA   w0+1
   LDA   #$07
   STA   g1
   LDA   #$2C
   STA   w0
   LDA   #$03
   STA   z0
   RTS
