SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
@3.sc	EQU	$26
@2.uc	EQU	$27
@0.c	EQU	$28

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp @3.sc size=1 at=auto def=true init= weight=7
; zp @2.uc size=1 at=auto def=true init= weight=6
; zp @0.c size=1 at=auto def=true init=$64 weight=5 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   @0.c
   CLC
   ADC   #$64
   STA   @0.c
   LDX   #$00
   LDA   #$01
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$64
   STA   @0.c
   RTS
