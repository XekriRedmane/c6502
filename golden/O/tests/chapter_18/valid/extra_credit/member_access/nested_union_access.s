SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
@16.outer_ptr	EQU	$26
__local_test_static_arrow__0	EQU	$80
__zpabi_calloc__nmemb_0	EQU	$80
__zpabi_malloc__size_0	EQU	$80
__local_test_auto_arrow__1	EQU	$81
__local_test_static_arrow__1	EQU	$81
__zpabi_calloc__nmemb_1	EQU	$81
__zpabi_malloc__size_1	EQU	$81
__local_test_auto_arrow__outer_0	EQU	$82
__local_test_static_arrow__2	EQU	$82
__zpabi_calloc__nmemb_2	EQU	$82
__zpabi_malloc__size_2	EQU	$82
__local_test_auto_arrow__outer_1	EQU	$83
__local_test_static_arrow__3	EQU	$83
__zpabi_calloc__nmemb_3	EQU	$83
__zpabi_malloc__size_3	EQU	$83
__local_test_auto_arrow__inner	EQU	$84
__zpabi_calloc__size_0	EQU	$84
__zpabi_calloc__size_1	EQU	$85
__zpabi_calloc__size_2	EQU	$86
__zpabi_calloc__size_3	EQU	$87
__local_main__0	EQU	$88
__local_test_array_of_union_pointers__0	EQU	$8A
__local_test_array_of_union_pointers__1	EQU	$8B
__local_test_array_of_union_pointers__2	EQU	$8C
__local_test_array_of_union_pointers__3	EQU	$8D
__local_test_array_of_union_pointers__4	EQU	$8E
__local_test_array_of_union_pointers__5	EQU	$8F
__local_test_array_of_union_pointers__6	EQU	$90
__local_test_array_of_union_pointers__i	EQU	$91
__local_test_array_of_union_pointers__ptr_arr	EQU	$92

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def test_array_of_union_pointers params= locals=__local_test_array_of_union_pointers__0,__local_test_array_of_union_pointers__1,__local_test_array_of_union_pointers__2,__local_test_array_of_union_pointers__3,__local_test_array_of_union_pointers__4,__local_test_array_of_union_pointers__5,__local_test_array_of_union_pointers__6,__local_test_array_of_union_pointers__i,__local_test_array_of_union_pointers__ptr_arr,__local_test_array_of_union_pointers__8,__local_test_array_of_union_pointers__9,__local_test_array_of_union_pointers__10,__local_test_array_of_union_pointers__11,__local_test_array_of_union_pointers__12 indirect=false in_cycle=false
; def test_array_of_unions params= locals= indirect=false in_cycle=false
; def test_auto_arrow params= locals=__local_test_auto_arrow__0,__local_test_auto_arrow__1,__local_test_auto_arrow__outer_0,__local_test_auto_arrow__outer_1,__local_test_auto_arrow__inner,__local_test_auto_arrow__3,__local_test_auto_arrow__4,__local_test_auto_arrow__5 indirect=false in_cycle=false
; def test_auto_dot params= locals= indirect=false in_cycle=false
; def test_static_arrow params= locals=__local_test_static_arrow__0,__local_test_static_arrow__1,__local_test_static_arrow__2,__local_test_static_arrow__3 indirect=false in_cycle=false
; def test_static_dot params= locals= indirect=false in_cycle=false
; ext calloc params=__zpabi_calloc__nmemb_0,__zpabi_calloc__nmemb_1,__zpabi_calloc__nmemb_2,__zpabi_calloc__nmemb_3,__zpabi_calloc__size_0,__zpabi_calloc__size_1,__zpabi_calloc__size_2,__zpabi_calloc__size_3
; ext malloc params=__zpabi_malloc__size_0,__zpabi_malloc__size_1,__zpabi_malloc__size_2,__zpabi_malloc__size_3
; call main -> test_array_of_union_pointers
; call main -> test_array_of_unions
; call main -> test_auto_arrow
; call main -> test_auto_dot
; call main -> test_static_arrow
; call main -> test_static_dot
; call test_array_of_union_pointers -> calloc
; item test_auto_dot section=.text local=false zero=false
; item test_static_dot section=.text local=false zero=false
; item test_auto_arrow section=.text local=false zero=false
; item test_auto_arrow@run0 section=.text local=true zero=false
; item test_auto_arrow@tail0 section=.text local=true zero=false
; item test_static_arrow section=.text local=false zero=false
; item test_array_of_unions section=.text local=false zero=false
; item test_array_of_union_pointers section=.text local=false zero=false
; item test_array_of_union_pointers@run1 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item @8.x section=.bss local=true zero=true
; item @14.inner section=.data local=true zero=false
; item @15.outer section=.bss local=true zero=true
; item __zp_init section=.text local=false zero=false
; zp @16.outer_ptr size=2 at=auto def=true init=$00,$00 weight=82 local=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

test_auto_dot:
   SUBROUTINE

   LDA   #$00
   LDX   #$00
   RTS

test_static_dot:
   SUBROUTINE

   LDA   #$40
   STA   @8.x
   LDA   #$0D
   STA   @8.x+1
   LDA   #$03
   STA   @8.x+2
   LDA   #$00
   STA   @8.x+3
   LDX   #$00
   RTS

test_auto_arrow:
   SUBROUTINE

   LDA   #$64
   STA   __local_test_auto_arrow__inner
   LDA   #$00
   STA   __local_test_auto_arrow__inner+1
   LDA   #<__local_test_auto_arrow__inner
   STA   __local_test_auto_arrow__outer_0
   LDY   #>__local_test_auto_arrow__inner
   STY   __local_test_auto_arrow__outer_1
   STA   DPTR
   STY   DPTR+1
   LDY   #$00
   LDA   (__local_test_auto_arrow__outer_0),Y
   STA   __local_test_auto_arrow__1
   INY
   LDA   (__local_test_auto_arrow__outer_0),Y
   BNE   .tail@0
   LDA   __local_test_auto_arrow__1
   CMP   #$64
   BNE   .tail@0
   LDA   #$F6
   DEY
   STA   (__local_test_auto_arrow__outer_0),Y
   LDA   #$FF
   JSR   test_auto_arrow@run0
.tail@0:
   JMP   test_auto_arrow@tail0

test_auto_arrow@run0:
   SUBROUTINE

   LDY   #$01
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   RTS

test_auto_arrow@tail0:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

test_static_arrow:
   SUBROUTINE

   LDA   #<@15.outer
   STA   @16.outer_ptr
   LDA   #>@15.outer
   STA   @16.outer_ptr+1
   LDA   #<@14.inner
   STA   @15.outer
   LDY   #>@14.inner
   STY   @15.outer+1
   STA   __local_test_static_arrow__2
   STY   __local_test_static_arrow__3
   LDY   #$00
   LDA   (__local_test_static_arrow__2),Y
   STA   __local_test_static_arrow__1
   INY
   LDA   (__local_test_static_arrow__2),Y
   BNE   .tail@1
   LDA   __local_test_static_arrow__1
   CMP   #$64
   BNE   .tail@1
   LDA   @15.outer
   STA   __local_test_static_arrow__0
   STA   DPTR
   LDA   @15.outer+1
   STA   __local_test_static_arrow__1
   STA   DPTR+1
   LDA   #$F6
   DEY
   STA   (__local_test_static_arrow__0),Y
   LDA   #$FF
   JSR   test_auto_arrow@run0
.tail@1:
   JMP   test_auto_arrow@tail0

test_array_of_unions:
   SUBROUTINE

   JMP   test_auto_arrow@tail0

test_array_of_union_pointers:
   SUBROUTINE

   LDA   #$00
   STA   __local_test_array_of_union_pointers__i
.loop@0_start:
   LDA   #$01
   STA   __zpabi_calloc__nmemb_0
   LDA   #$08
   JSR   test_array_of_union_pointers@run1
   STA   __local_test_array_of_union_pointers__5
   LDA   __local_test_array_of_union_pointers__i
   ASL
   STA   __local_test_array_of_union_pointers__6
   CLC
   ADC   #<__local_test_array_of_union_pointers__ptr_arr
   STA   __local_test_array_of_union_pointers__0
   LDA   #>__local_test_array_of_union_pointers__ptr_arr
   ADC   #$00
   STA   __local_test_array_of_union_pointers__1
   LDA   __local_test_array_of_union_pointers__5
   LDY   #$00
   STA   (__local_test_array_of_union_pointers__0),Y
   TXA
   INY
   STA   (__local_test_array_of_union_pointers__0),Y
   LDA   #$01
   STA   __zpabi_calloc__nmemb_0
   LDA   #$04
   JSR   test_array_of_union_pointers@run1
   STA   __local_test_array_of_union_pointers__5
   LDA   #<__local_test_array_of_union_pointers__ptr_arr
   CLC
   ADC   __local_test_array_of_union_pointers__6
   STA   __local_test_array_of_union_pointers__2
   LDA   #>__local_test_array_of_union_pointers__ptr_arr
   ADC   #$00
   STA   __local_test_array_of_union_pointers__3
   LDY   #$00
   LDA   (__local_test_array_of_union_pointers__2),Y
   STA   __local_test_array_of_union_pointers__0
   STA   DPTR
   INY
   LDA   (__local_test_array_of_union_pointers__2),Y
   STA   __local_test_array_of_union_pointers__1
   STA   DPTR+1
   LDA   __local_test_array_of_union_pointers__5
   DEY
   STA   (__local_test_array_of_union_pointers__0),Y
   TXA
   INY
   STA   (DPTR),Y
   LDA   #<__local_test_array_of_union_pointers__ptr_arr
   CLC
   ADC   __local_test_array_of_union_pointers__6
   STA   __local_test_array_of_union_pointers__0
   LDA   #>__local_test_array_of_union_pointers__ptr_arr
   ADC   #$00
   STA   __local_test_array_of_union_pointers__1
   DEY
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__2
   INY
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__3
   DEY
   LDA   (__local_test_array_of_union_pointers__2),Y
   STA   __local_test_array_of_union_pointers__0
   STA   DPTR
   INY
   LDA   (__local_test_array_of_union_pointers__2),Y
   STA   __local_test_array_of_union_pointers__1
   STA   DPTR+1
   LDA   __local_test_array_of_union_pointers__i
   DEY
   STA   (__local_test_array_of_union_pointers__0),Y
   LDA   #$00
   JSR   test_auto_arrow@run0
   INC   __local_test_array_of_union_pointers__i
   LDA   __local_test_array_of_union_pointers__i
   CMP   #$03
   BEQ   .lb_skip@1
   JMP   .loop@0_start
.lb_skip@1:
   LDA   __local_test_array_of_union_pointers__ptr_arr
   STA   __local_test_array_of_union_pointers__0
   LDA   __local_test_array_of_union_pointers__ptr_arr+1
   STA   __local_test_array_of_union_pointers__1
   LDY   #$00
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__4
   INY
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__5
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__2
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__1
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__0
   LDY   #$00
   LDA   (__local_test_array_of_union_pointers__4),Y
   ORA   __local_test_array_of_union_pointers__2
   ORA   __local_test_array_of_union_pointers__1
   ORA   __local_test_array_of_union_pointers__0
   BEQ   .lb_skip@0
   JMP   .test_array_of_union_pointers@jthread@1
.lb_skip@0:
   LDA   __local_test_array_of_union_pointers__ptr_arr+2
   STA   __local_test_array_of_union_pointers__0
   LDA   __local_test_array_of_union_pointers__ptr_arr+3
   STA   __local_test_array_of_union_pointers__1
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__4
   INY
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__5
   DEY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__3
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__2
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__1
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__1
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__2
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__3
   CMP   #$01
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__ptr_arr+4
   STA   __local_test_array_of_union_pointers__0
   LDA   __local_test_array_of_union_pointers__ptr_arr+5
   STA   __local_test_array_of_union_pointers__1
   LDY   #$00
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__4
   INY
   LDA   (__local_test_array_of_union_pointers__0),Y
   STA   __local_test_array_of_union_pointers__5
   DEY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__3
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__2
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   STA   __local_test_array_of_union_pointers__1
   INY
   LDA   (__local_test_array_of_union_pointers__4),Y
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__1
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__2
   BNE   .test_array_of_union_pointers@jthread@1
   LDA   __local_test_array_of_union_pointers__3
   CMP   #$02
   BEQ   .if_end@42
.test_array_of_union_pointers@jthread@1:
   JMP   test_auto_arrow@tail0
.if_end@42:
   LDX   #$00
   LDA   #$01
   RTS

test_array_of_union_pointers@run1:
   SUBROUTINE

   STA   __zpabi_calloc__size_0
   LDA   #$00
   STA   __zpabi_calloc__nmemb_1
   STA   __zpabi_calloc__nmemb_2
   STA   __zpabi_calloc__nmemb_3
   STA   __zpabi_calloc__size_1
   STA   __zpabi_calloc__size_2
   STA   __zpabi_calloc__size_3
   JMP   calloc

main:
   SUBROUTINE

   JSR   test_auto_dot
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@43
   LDX   #$00
   LDA   #$01
   RTS
.if_end@43:
   JSR   test_static_dot
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@44
   LDX   #$00
   LDA   #$02
   RTS
.if_end@44:
   JSR   test_auto_arrow
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@45
   LDX   #$00
   LDA   #$03
   RTS
.if_end@45:
   JSR   test_static_arrow
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@46
   LDX   #$00
   LDA   #$04
   RTS
.if_end@46:
   JSR   test_array_of_unions
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@47
   LDX   #$00
   LDA   #$05
   RTS
.if_end@47:
   JSR   test_array_of_union_pointers
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@48
   LDX   #$00
   LDA   #$06
   RTS
.if_end@48:
   JMP   test_auto_arrow@tail0

@8.x:
   DS.B  8

@14.inner:
   DC.W  $0064
   DS.B  2

@15.outer:
   DS.B  8

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   @16.outer_ptr
   STA   @16.outer_ptr+1
   RTS
