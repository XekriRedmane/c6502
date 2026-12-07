SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
union_ptr	EQU	$26

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7 indirect=false in_cycle=false
; item main section=.text local=false zero=false
; item my_union section=.data local=true zero=false
; item __zp_init section=.text local=false zero=false
; zp union_ptr size=2 at=auto def=true init=$00,$00 weight=37 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #<my_union
   STA   union_ptr
   LDA   #>my_union
   STA   union_ptr+1
   LDA   my_union+7
   BNE   .jcmp_skip@0
   LDA   my_union+6
   BNE   .jcmp_skip@0
   LDA   my_union+5
   BNE   .jcmp_skip@0
   LDA   my_union+4
   BNE   .jcmp_skip@0
   LDA   my_union+3
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union+2
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union+1
   CMP   #$FF
   BNE   .jcmp_skip@0
   LDA   my_union
   CMP   #$FF
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDX   #$00
   LDA   #$02
   RTS

my_union:
   DC.L  $FFFFFFFF
   DC.L  $00000000

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   union_ptr
   STA   union_ptr+1
   RTS
