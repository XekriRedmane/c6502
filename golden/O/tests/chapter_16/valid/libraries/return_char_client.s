SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; ext return_char params= nz=true
; ext return_schar params= nz=true
; ext return_uchar params= nz=true
; call main -> return_char
; call main -> return_schar
; call main -> return_uchar
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   JSR   return_char
   JSR   return_schar
   JSR   return_uchar
   LDX   #$00
   LDA   #$01
   RTS
