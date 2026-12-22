SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__i_1	EQU	$80
__local_main__i_0	EQU	$81

; @zp-link-meta-begin
; def main params= locals=__local_main__i_1,__local_main__i_0 indirect=false in_cycle=false
; ext exit_wrapper params=__zpabi_exit_wrapper__status_0,__zpabi_exit_wrapper__status_1 param_regs=A,X
; call main -> exit_wrapper
; item main section=.text local=false zero=false
; branches main count=3 weights=0:1,1:1,2:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   __local_main__i_0
   STA   __local_main__i_1
.loop@0_start:
   INC   __local_main__i_0
   BNE   .inc_done@0
   INC   __local_main__i_1
.inc_done@0:
   LDA   #$0A
   CMP   __local_main__i_0
   LDA   #$00
   SBC   __local_main__i_1
   BVC   .jcmp_novf@0
   EOR   #$80
.jcmp_novf@0:
   BPL   .loop@0_start
   LDX   __local_main__i_1
   LDA   __local_main__i_0
   JSR   exit_wrapper
   JMP   .loop@0_start
