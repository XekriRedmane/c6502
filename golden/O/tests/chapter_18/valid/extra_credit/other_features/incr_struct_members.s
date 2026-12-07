SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_calloc__nmemb_0	EQU	$80
__zpabi_calloc__nmemb_1	EQU	$81
__zpabi_calloc__nmemb_2	EQU	$82
__zpabi_calloc__nmemb_3	EQU	$83
__zpabi_calloc__size_0	EQU	$84
__zpabi_calloc__size_1	EQU	$85
__zpabi_calloc__size_2	EQU	$86
__zpabi_calloc__size_3	EQU	$87
__local_main__my_struct_0	EQU	$88
__local_main__my_struct_3	EQU	$89
__local_main__my_struct_4	EQU	$8A
__local_main__my_struct_5	EQU	$8B
__local_main__my_struct_2	EQU	$8C
__local_main__my_struct_1	EQU	$8D

; @zp-link-meta-begin
; def main params= locals=__local_main__my_struct_0,__local_main__my_struct_3,__local_main__my_struct_4,__local_main__my_struct_5,__local_main__my_struct_2,__local_main__my_struct_1,__local_main__0,__local_main__1 indirect=false in_cycle=false
; ext calloc params=__zpabi_calloc__nmemb_0,__zpabi_calloc__nmemb_1,__zpabi_calloc__nmemb_2,__zpabi_calloc__nmemb_3,__zpabi_calloc__size_0,__zpabi_calloc__size_1,__zpabi_calloc__size_2,__zpabi_calloc__size_3
; call main -> calloc
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$5C
   STA   __local_main__my_struct_0
   LDA   #$00
   STA   __local_main__my_struct_1
   STA   __local_main__my_struct_2
   LDA   #$80
   STA   __local_main__my_struct_3
   LDA   #$03
   STA   __zpabi_calloc__nmemb_0
   STA   __zpabi_calloc__size_0
   LDA   #$00
   STA   __zpabi_calloc__nmemb_1
   STA   __zpabi_calloc__nmemb_2
   STA   __zpabi_calloc__nmemb_3
   STA   __zpabi_calloc__size_1
   STA   __zpabi_calloc__size_2
   STA   __zpabi_calloc__size_3
   JSR   calloc
   STA   __local_main__my_struct_4
   STX   __local_main__my_struct_5
   INC   __local_main__my_struct_0
   BNE   .inc_done@0
   INC   __local_main__my_struct_1
   BNE   .inc_done@0
   INC   __local_main__my_struct_2
   BNE   .inc_done@0
   INC   __local_main__my_struct_3
.inc_done@0:
   LDA   __local_main__my_struct_3
   CMP   #$80
   BNE   .jcmp_skip@0
   LDA   __local_main__my_struct_2
   BNE   .jcmp_skip@0
   LDA   __local_main__my_struct_1
   BNE   .jcmp_skip@0
   LDA   __local_main__my_struct_0
   CMP   #$5D
   BEQ   .if_end@0
.jcmp_skip@0:
   LDX   #$00
   LDA   #$01
   RTS
.if_end@0:
   LDY   #$01
   LDA   (__local_main__my_struct_4),Y
   STA   __local_main__my_struct_0
   INY
   LDA   (__local_main__my_struct_4),Y
   STA   __local_main__my_struct_3
   LDA   __local_main__my_struct_0
   BNE   .carry_inc@0
   DEC   __local_main__my_struct_3
.carry_inc@0:
   DEC   __local_main__my_struct_0
   LDA   __local_main__my_struct_0
   DEY
   STA   (__local_main__my_struct_4),Y
   LDA   __local_main__my_struct_3
   INY
   STA   (__local_main__my_struct_4),Y
   LDX   #$00
   LDA   #$02
   RTS
