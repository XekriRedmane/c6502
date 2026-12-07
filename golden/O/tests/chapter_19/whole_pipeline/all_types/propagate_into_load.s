SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
glob	EQU	$26
__local_main__1	EQU	$81

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def target params= locals=__local_target__0 indirect=false in_cycle=false
; call main -> target
; item target section=.text local=false zero=false
; item main section=.text local=false zero=false
; item i section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp glob size=2 at=auto def=true init=$00,$00 weight=19
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

target:
   SUBROUTINE

   LDA   #<i
   STA   glob
   LDA   #>i
   STA   glob+1
   LDX   i+1
   LDA   i
   RTS

main:
   SUBROUTINE

   JSR   target
   STA   __local_main__1
   TXA
   BNE   .jcmp_skip@0
   LDA   __local_main__1
   CMP   #$0A
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDY   #$00
   LDA   (glob),Y
   STA   __local_main__1
   INY
   LDA   (glob),Y
   BNE   .jcmp_skip@1
   LDA   __local_main__1
   CMP   #$0A
   BEQ   .if_end@1
.jcmp_skip@1:
   LDX   #$00
   LDA   #$02
   RTS
.if_end@1:
   LDX   #$00
   TXA
   RTS

i:
   DC.W  $000A

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   glob
   STA   glob+1
   RTS
