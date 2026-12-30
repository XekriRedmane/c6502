SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_return_struct__0	EQU	$84
__local_return_struct__1	EQU	$85

; @zp-link-meta-begin
; def return_struct params=__zpabi_return_struct__0_0,__zpabi_return_struct__0_1 locals=__local_return_struct__result_3,__local_return_struct__result_2,__local_return_struct__result_1,__local_return_struct__result_0,__local_return_struct__0,__local_return_struct__1 indirect=false in_cycle=false param_regs=A,X
; item return_struct section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

return_struct:
   SUBROUTINE

   STA   __local_return_struct__0
   STX   __local_return_struct__1
   LDA   #$01
   LDY   #$00
   STA   (__local_return_struct__0),Y
   LDA   #$00
   INY
   STA   (__local_return_struct__0),Y
   LDY   #$03
   STA   (__local_return_struct__0),Y
   LDA   #$02
   DEY
   STA   (__local_return_struct__0),Y
   RTS
