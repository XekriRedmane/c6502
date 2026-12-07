SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80

; @zp-link-meta-begin
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item @0.chars section=.data local=true zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   @0.chars
   STA   __local_main__0
   CLC
   ADC   #$01
   STA   @0.chars
   LDA   __local_main__0
   CMP   #$7B
   BEQ   .if_end@0
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDA   @0.chars+1
   STA   __local_main__0
   SEC
   SBC   #$01
   STA   @0.chars+1
   LDA   __local_main__0
   CMP   #$7C
   BEQ   .if_end@1
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   INC   @0.chars+2
   LDA   @0.chars+2
   CMP   #$7E
   BEQ   .if_end@2
   LDX   #$00
   LDA   #$03
   RTS
.if_end@2:
   DEC   @0.chars+3
   LDA   @0.chars+3
   CMP   #$7D
   BEQ   .if_end@3
   LDX   #$00
   LDA   #$04
   RTS
.if_end@3:
   INC   @0.chars+4
   LDX   #$00
   LDA   #$05
   RTS

@0.chars:
   DC.B  $7B, $7C, $7D, $7E, $7F
