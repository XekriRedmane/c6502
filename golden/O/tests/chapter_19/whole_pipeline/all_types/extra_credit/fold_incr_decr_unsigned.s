SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; def target params= locals= indirect=false in_cycle=false
; call main -> target
; item main section=.text local=false zero=false into=target
; item target section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

main:
   SUBROUTINE

target:
   SUBROUTINE

   LDA   #$01
   STA   HARGS+16
   LDA   #$00
   STA   HARGS+17
   STA   HARGS+18
   STA   HARGS+19
   STA   HARGS+20
   STA   HARGS+21
   STA   HARGS+22
   STA   HARGS+23
   RTS
