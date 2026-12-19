SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__x	EQU	$82

; @zp-link-meta-begin
; def main params= locals=__local_main__i,__local_main__0,__local_main__x,__local_main__2 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$0A
   STA   __local_main__x
   LDA   #<__local_main__x
   ORA   #>__local_main__x
   BEQ   .loop@0_break
   LDA   #$05
   STA   __local_main__x
.loop@0_break:
   LDX   #$00
   LDA   __local_main__x
   RTS
