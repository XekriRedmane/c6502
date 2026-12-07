SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; def target_to_char params= locals= indirect=false in_cycle=false nz=true
; def target_to_int params= locals= indirect=false in_cycle=false
; def target_to_long params= locals= indirect=false in_cycle=false
; call main -> target_to_char
; item target_to_char section=.text local=false zero=false
; item target_to_int section=.text local=false zero=false
; item target_to_long section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

target_to_char:
   SUBROUTINE

   LDA   #$82
   RTS

target_to_int:
   SUBROUTINE

   LDX   #$FF
   LDA   #$FB
   RTS

target_to_long:
   SUBROUTINE

   LDA   #$00
   STA   HARGS+8
   LDY   #$04
   STY   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

main:
   SUBROUTINE

   JSR   target_to_char
   LDX   #$00
   LDA   #$01
   RTS
