SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_missing_return_value__i_0	EQU	$80
__zpabi_missing_return_value__i_1	EQU	$81

; @zp-link-meta-begin
; def missing_return_value params=__zpabi_missing_return_value__0_0,__zpabi_missing_return_value__0_1,__zpabi_missing_return_value__i_0,__zpabi_missing_return_value__i_1 locals= indirect=false in_cycle=false param_regs=A,X,,
; item missing_return_value section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

missing_return_value:
   SUBROUTINE

   LDA   #$0A
   LDY   #$00
   STA   (__zpabi_missing_return_value__i_0),Y
   LDA   #$00
   INY
   STA   (__zpabi_missing_return_value__i_0),Y
   RTS
