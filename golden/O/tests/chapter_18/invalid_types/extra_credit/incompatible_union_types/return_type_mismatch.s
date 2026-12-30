SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def return_union params= locals=__local_return_union__result indirect=false in_cycle=false
; item return_union section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

return_union:
   SUBROUTINE

   LDA   #$0A
   LDX   #$00
   RTS
