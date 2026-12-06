SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_return_in_mem__0	EQU	$8C
__local_return_in_mem__1	EQU	$8D

; @zp-link-meta-begin
; def return_in_mem params=__zpabi_return_in_mem__0_0,__zpabi_return_in_mem__0_1 locals=__local_return_in_mem__result_11,__local_return_in_mem__result_10,__local_return_in_mem__result_9,__local_return_in_mem__result_8,__local_return_in_mem__result_7,__local_return_in_mem__result_6,__local_return_in_mem__result_5,__local_return_in_mem__result_4,__local_return_in_mem__result_3,__local_return_in_mem__result_2,__local_return_in_mem__result_1,__local_return_in_mem__result_0,__local_return_in_mem__0,__local_return_in_mem__1 indirect=false in_cycle=false param_regs=A,X
; item return_in_mem section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

return_in_mem:
   SUBROUTINE

   STA   __local_return_in_mem__0
   STX   __local_return_in_mem__1
   LDA   #$01
   LDY   #$00
   STA   (__local_return_in_mem__0),Y
   LDA   #$00
   INY
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   LDY   #$05
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   LDY   #$09
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   INY
   STA   (__local_return_in_mem__0),Y
   LDA   #$02
   LDY   #$04
   STA   (__local_return_in_mem__0),Y
   LDA   #$03
   LDY   #$08
   STA   (__local_return_in_mem__0),Y
   RTS
