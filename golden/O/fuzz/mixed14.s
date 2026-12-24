SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
z0	EQU	$28
w0	EQU	$29
__zpabi_f0__p1_0	EQU	$80
__zpabi_f1__p1_0	EQU	$80
__zpabi_f0__p1_1	EQU	$81
__zpabi_f1__p1_1	EQU	$81
__local_main__0	EQU	$82
__zpabi_f0__p2_0	EQU	$82
__local_main__i	EQU	$83
__zpabi_f0__p2_1	EQU	$83
__local_mix__0	EQU	$85
__local_mix__2	EQU	$87
__local_mix__3	EQU	$88
__local_mix__v_0	EQU	$8A

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2_0,__zpabi_f0__p2_1 locals= indirect=false in_cycle=false param_regs=A,X,,,, nz=true preserves=X
; def f1 params=__zpabi_f1__p0,__zpabi_f1__p1_0,__zpabi_f1__p1_1 locals=__local_f1__p0 indirect=false in_cycle=false param_regs=A,, nz=true preserves=X
; def main params= locals=__local_main__0,__local_main__i,__local_main__1 indirect=false in_cycle=false
; def mix params=__zpabi_mix__v_0,__zpabi_mix__v_1 locals=__local_mix__0,__local_mix__1,__local_mix__2,__local_mix__3,__local_mix__v_1,__local_mix__v_0 indirect=false in_cycle=false param_regs=A,X
; call main -> f1
; call main -> mix
; item f0 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item mix section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item t section=.bss local=false zero=true
; item ptr section=.data local=false zero=false
; item acc section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; branches main count=7 weights=6:2
; zp g1 size=1 at=auto def=true init=$07 weight=9
; zp g0 size=1 at=auto def=true init=$01 weight=6
; zp z0 size=1 at=auto def=true init=$03 weight=6
; zp w0 size=2 at=auto def=true init=$2C,$01 weight=7
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

f0:
   SUBROUTINE

   LDA   #$00
   RTS

f1:
   SUBROUTINE

   TAY
   CLC
   ADC   g1
   STA   g1
   INC   t+1
   TYA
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

   LDA   #$00
   EOR   w0
   STA   __local_main__i
   LDA   #$01
   EOR   w0+1
   STA   __local_main__0
   LDA   w0
   EOR   __local_main__i
   STA   __local_main__i
   LDA   w0+1
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__i
   CLC
   ADC   __local_main__i
   TAY
   LDA   __local_main__0
   ADC   __local_main__0
   TAX
   TYA
   CLC
   ADC   #$03
   STA   __local_main__i
   TXA
   ADC   #$02
   CMP   #$01
   BNE   .thread@0
   LDA   #$00
   CMP   __local_main__i
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDX   #$00
   JSR   mix
   LDA   #$00
   EOR   w0
   STA   __local_main__i
   LDA   #$01
   EOR   w0+1
   STA   __local_main__0
   LDA   w0
   EOR   __local_main__i
   STA   __local_main__i
   LDA   w0+1
   EOR   __local_main__0
   STA   __local_main__0
   LDA   __local_main__i
   CLC
   ADC   __local_main__i
   TAY
   LDA   __local_main__0
   ADC   __local_main__0
   TAX
   TYA
   CLC
   ADC   #$03
   STA   __local_main__i
   TXA
   ADC   #$02
   CMP   #$01
   BNE   .thread@1
   LDA   #$00
   CMP   __local_main__i
   BEQ   .cmp_true@3
.thread@1:
   LDA   #$00
   BEQ   .cmp_end@4
.cmp_true@3:
   LDA   #$01
.cmp_end@4:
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
   JSR   f1
   LDX   #$00
   JSR   mix
   JSR   main@run0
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
   LDA   #$03
   STA   __zpabi_f1__p1_0
   STA   __zpabi_f1__p1_1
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

main@run0:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_f1__p1_0
   STA   __zpabi_f1__p1_1
   LDA   g0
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
