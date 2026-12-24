SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_fill_reversed__1	EQU	$82

; @zp-link-meta-begin
; def fill_reversed params= locals=__local_fill_reversed__0,__local_fill_reversed__1 indirect=false in_cycle=false
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; def reverse_bits params=__zpabi_reverse_bits__b locals=__local_reverse_bits__0 indirect=false in_cycle=false param_regs=A nz=true
; call main -> fill_reversed
; call main -> reverse_bits
; item fill_reversed section=.text local=false zero=false
; item reverse_bits section=.text local=false zero=false
; item main section=.text local=false zero=false
; item reversed section=.bss local=true zero=true align=256
; branches fill_reversed count=2 weights=1:2
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

fill_reversed:
   SUBROUTINE

   LDY   #$01
   BNE   .loop@0_start
.fill_reversed@rot@0:
   LSR
   TAX
   LDA   reversed,X
   LSR
   STA   __local_fill_reversed__1
   TYA
   AND   #$01
   LSR
   LDA   #$00
   ROR
   ORA   __local_fill_reversed__1
   STA   reversed,Y
   INY
.loop@0_start:
   TYA
   BNE   .fill_reversed@rot@0
   RTS

reverse_bits:
   SUBROUTINE

   TAX
   LDA   reversed,X
   RTS

main:
   SUBROUTINE

   JSR   fill_reversed
   LDA   #$01
   JSR   reverse_bits
   CMP   #$80
   BNE   .main@jthread@2
   LDA   #$F0
   JSR   reverse_bits
   CMP   #$0F
   BNE   .main@jthread@2
   LDA   #$12
   JSR   reverse_bits
   CMP   #$48
   BNE   .main@jthread@2
   LDA   #$A5
   JSR   reverse_bits
   CMP   #$A5
   BEQ   .if_end@6
.main@jthread@2:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@6:
   LDA   #<reversed
   LDX   #$00
   RTS

reversed:
   DS.B  256
