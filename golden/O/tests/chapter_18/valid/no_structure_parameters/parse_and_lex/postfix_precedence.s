SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__array_21,__local_main__array_20 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   CLC
   LDA   #$00
   SBC   #$00
   SEC
   LDA   #$F5
   SEC
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDX   #$00
   RTS
