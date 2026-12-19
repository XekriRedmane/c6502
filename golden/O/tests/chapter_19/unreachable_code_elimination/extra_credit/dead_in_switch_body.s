SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_target__x_0	EQU	$82

; @zp-link-meta-begin
; def callee params= locals= indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; def target params=__zpabi_target__x_0,__zpabi_target__x_1 locals=__local_target__retval,__local_target__x_0 indirect=false in_cycle=false param_regs=A,X
; call main -> target
; item callee section=.text local=false zero=false
; item main section=.text local=false zero=false into=target
; item target section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

callee:
   SUBROUTINE

   LDX   #$FF
   TXA
   RTS

main:
   SUBROUTINE

   LDX   #$00
   LDA   #$03

target:
   SUBROUTINE

   STA   __local_target__x_0
   TXA
   BNE   .default@4
   LDA   __local_target__x_0
   CMP   #$01
   BEQ   .tail@0
   CMP   #$02
   BEQ   .tail@0
   CMP   #$03
   BNE   .default@4
   LDA   #$0A
.tail@0:
   RTS
.default@4:
   LDX   #$FF
   TXA
   RTS
