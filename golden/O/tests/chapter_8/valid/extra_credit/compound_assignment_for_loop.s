SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; branches main count=5 weights=0:1,1:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDY   #$FF
   LDX   #$FF
   SEC
.main@rot@0:
   TYA
   SBC   #$03
   TAY
   BCS   .loop@0_start
   DEX
.loop@0_start:
   CPY   #$9C
   TXA
   EOR   #$80
   SBC   #$7F
   BCS   .main@rot@0
   CPX   #$FF
   BNE   .thread@0
   CPY   #$99
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDX   #$00
   RTS
