SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
__local_sfwd__k	EQU	$80
__zpabi_f0__p1_0	EQU	$80
__zpabi_f2__p0_0	EQU	$80
__local_ssum__t_1	EQU	$81
__zpabi_f0__p1_1	EQU	$81
__zpabi_f2__p0_1	EQU	$81
__local_ssum__t_0	EQU	$82
__zpabi_f0__p1_2	EQU	$82
__zpabi_f2__p0_2	EQU	$82
__local_ssum__0	EQU	$83
__zpabi_f0__p1_3	EQU	$83
__zpabi_f2__p0_3	EQU	$83
__local_ssum__1	EQU	$84
__zpabi_f0__p3	EQU	$84
__zpabi_f2__p1_0	EQU	$84
__local_main__0	EQU	$85
__local_ssum__2	EQU	$85
__zpabi_f2__p1_1	EQU	$85
__local_main__1	EQU	$86
__local_ssum__s	EQU	$86
__local_main__2	EQU	$87
__local_ssum__3	EQU	$87
__local_main__3	EQU	$88
__local_main__5	EQU	$8A
__local_main__6	EQU	$8B
__local_f0__p2	EQU	$8E
__local_f0__0	EQU	$8F

; @zp-link-meta-begin
; def f0 params=__zpabi_f0__p0,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p1_2,__zpabi_f0__p1_3,__zpabi_f0__p2,__zpabi_f0__p3 locals=__local_f0__p2,__local_f0__0 indirect=false in_cycle=false param_regs=A,,,,,Y, carry=true
; def f2 params=__zpabi_f2__p0_0,__zpabi_f2__p0_1,__zpabi_f2__p0_2,__zpabi_f2__p0_3,__zpabi_f2__p1_0,__zpabi_f2__p1_1,__zpabi_f2__p2 locals=__local_f2__0 indirect=false in_cycle=false param_regs=,,,,,,Y
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8 indirect=false in_cycle=false
; def sfwd params=__zpabi_sfwd__k,__zpabi_sfwd__s_0,__zpabi_sfwd__s_1 locals=__local_sfwd__k indirect=false in_cycle=false param_regs=A,S,S
; def ssum params=__zpabi_ssum__s_0,__zpabi_ssum__s_1,__zpabi_ssum__k locals=__local_ssum__t_1,__local_ssum__t_0,__local_ssum__0,__local_ssum__1,__local_ssum__2,__local_ssum__s,__local_ssum__3 indirect=false in_cycle=false param_regs=S,S,A
; call main -> f0
; call sfwd -> ssum
; item ssum section=.text local=false zero=false
; item sfwd section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item g1 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=1 at=auto def=true init=$C3 weight=6
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

ssum:
   SUBROUTINE

   STA   __local_ssum__t_0
   PLA
   STA   __local_ssum__s
   PLA
   STA   __local_ssum__3
   INC   __local_ssum__s
   BNE   .pull@0
   INC   __local_ssum__3
.pull@0:
   LDA   #$00
   STA   __local_ssum__t_1
   LDY   #$00
   BEQ   .loop@0_continue
.ssum@rot@0:
   LDA   __local_ssum__t_0
   ASL
   STA   __local_ssum__0
   LDA   __local_ssum__t_1
   ROL
   STA   __local_ssum__1
   LDA   __local_ssum__0
   CLC
   ADC   __local_ssum__t_0
   STA   __local_ssum__t_0
   LDA   __local_ssum__1
   ADC   __local_ssum__t_1
   STA   __local_ssum__t_1
   INC   __local_ssum__s
   BNE   .inc_done@0
   INC   __local_ssum__3
.inc_done@0:
   LDA   __local_ssum__t_0
   CLC
   ADC   __local_ssum__2
   STA   __local_ssum__t_0
   BCC   .loop@0_continue
   INC   __local_ssum__t_1
.loop@0_continue:
   LDA   (__local_ssum__s),Y
   STA   __local_ssum__2
   BNE   .ssum@rot@0
   LDA   __local_ssum__3
   PHA
   LDA   __local_ssum__s
   PHA
   LDX   __local_ssum__t_1
   LDA   __local_ssum__t_0
   RTS

sfwd:
   SUBROUTINE

   STA   __local_sfwd__k
   CLC
   ADC   g0
   STA   g0
   LDA   __local_sfwd__k
   JMP   ssum

f2:
   SUBROUTINE

   LDA   g1
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

f0:
   SUBROUTINE

   STY   __local_f0__p2
   SEC
   LDA   #$00
   SBC   __local_f0__p2
   STA   __local_f0__0
   LDA   #$00
   SBC   #$00
   STA   __local_f0__p2
   LDA   __local_f0__0
   EOR   #$FF
   STA   __local_f0__0
   LDA   __local_f0__p2
   EOR   #$FF
   ORA   __local_f0__0
   BEQ   .cmp_end@1
   SEC
   RTS
.cmp_end@1:
   CMP   #$01
   RTS

main:
   SUBROUTINE

   LDA   #$68
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p1_2
   STA   __zpabi_f0__p1_3
   LDA   #$9D
   STA   __zpabi_f0__p3
   LDY   #$D9
   JSR   f0
   LDA   #$00
   ROL
   STA   __local_main__6
   LDA   g0
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_main__2
   STA   __local_main__5
   LDA   g0
   EOR   g1
   STA   __local_main__3
   LDA   __local_main__2
   EOR   g1+1
   STA   __local_main__2
   LDA   __local_main__5
   STA   __local_main__1
   STA   __local_main__0
   LDA   __local_main__6
   EOR   __local_main__3
   STA   __local_main__3
   LDA   #$00
   EOR   __local_main__2
   STA   __local_main__2
   LDA   #$00
   EOR   __local_main__1
   STA   HARGS+2
   LDA   #$00
   EOR   __local_main__0
   STA   HARGS+3
   LDA   __local_main__3
   STA   HARGS
   LDA   __local_main__2
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   __local_main__3
   EOR   HARGS+5
   STA   __local_main__0
   LDA   __local_main__2
   EOR   HARGS+6
   TAX
   LDA   __local_main__0
   RTS

g1:
   DC.W  $0024

__zp_init:
   SUBROUTINE

   LDA   #$C3
   STA   g0
   RTS
