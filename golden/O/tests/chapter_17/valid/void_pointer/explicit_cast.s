SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_malloc__size_0	EQU	$80
__zpabi_memcpy__s2_0	EQU	$80
__zpabi_malloc__size_1	EQU	$81
__zpabi_memcpy__s2_1	EQU	$81
__zpabi_malloc__size_2	EQU	$82
__zpabi_memcpy__n_0	EQU	$82
__zpabi_malloc__size_3	EQU	$83
__zpabi_memcpy__n_1	EQU	$83
__zpabi_memcpy__n_2	EQU	$84
__zpabi_memcpy__n_3	EQU	$85
__local_main__8	EQU	$8C
__local_main__9	EQU	$8D

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9 indirect=false in_cycle=false
; ext free params=__zpabi_free__ptr_0,__zpabi_free__ptr_1 param_regs=A,X
; ext malloc params=__zpabi_malloc__size_0,__zpabi_malloc__size_1,__zpabi_malloc__size_2,__zpabi_malloc__size_3
; ext memcpy params=__zpabi_memcpy__s1_0,__zpabi_memcpy__s1_1,__zpabi_memcpy__s2_0,__zpabi_memcpy__s2_1,__zpabi_memcpy__n_0,__zpabi_memcpy__n_1,__zpabi_memcpy__n_2,__zpabi_memcpy__n_3 param_regs=A,X,,,,,,
; call main -> free
; call main -> malloc
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$20
   STA   __zpabi_malloc__size_0
   LDA   #$00
   STA   __zpabi_malloc__size_1
   STA   __zpabi_malloc__size_2
   STA   __zpabi_malloc__size_3
   JSR   malloc
   STA   __local_main__8
   STX   __local_main__9
   LDA   #$00
   LDY   #$10
   STA   (__local_main__8),Y
   INY
   STA   (__local_main__8),Y
   INY
   STA   (__local_main__8),Y
   INY
   STA   (__local_main__8),Y
   INY
   STA   (__local_main__8),Y
   INY
   STA   (__local_main__8),Y
   LDA   #$24
   INY
   STA   (__local_main__8),Y
   LDA   #$40
   INY
   STA   (__local_main__8),Y
   CPX   __local_main__9
   BNE   .jcmp_skip@0
   LDA   __local_main__8
   CMP   __local_main__8
   BEQ   .vthread@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.vthread@0:
   AND   #$07
   BEQ   .if_end@2
   LDX   #$00
   LDA   #$03
   RTS
.if_end@2:
   LDA   __local_main__8
   JSR   free
   LDA   #$00
.if_end@4:
   TAX
   RTS
