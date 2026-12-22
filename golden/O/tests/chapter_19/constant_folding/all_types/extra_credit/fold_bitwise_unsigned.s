SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_target_shift_uint_left__0	EQU	$80
__local_target_shift_uint_left__1	EQU	$81

; @zp-link-meta-begin
; def main params= locals= indirect=false in_cycle=false
; def target_and params= locals= indirect=false in_cycle=false
; def target_or params= locals= indirect=false in_cycle=false
; def target_shift_uint_left params= locals=__local_target_shift_uint_left__0,__local_target_shift_uint_left__1 indirect=false in_cycle=false
; def target_shift_uint_right params= locals= indirect=false in_cycle=false
; def target_shift_ulong_left params= locals=__local_target_shift_ulong_left__0 indirect=false in_cycle=false
; def target_shift_ulong_right params= locals= indirect=false in_cycle=false
; def target_xor params= locals= indirect=false in_cycle=false
; call main -> target_and
; item target_and section=.text local=false zero=false
; item target_or section=.text local=false zero=false
; item target_xor section=.text local=false zero=false
; item target_shift_uint_left section=.text local=false zero=false
; item target_shift_ulong_left section=.text local=false zero=false
; item target_shift_uint_right section=.text local=false zero=false
; item target_shift_ulong_right section=.text local=false zero=false
; item main section=.text local=false zero=false
; branches target_shift_uint_left count=1 weights=0:2
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

target_and:
   SUBROUTINE

   LDX   #$F0
   LDA   #$00
   RTS

target_or:
   SUBROUTINE

   LDA   #$0F
   STA   HARGS+8
   STA   HARGS+10
   LDA   #$FF
   STA   HARGS+9
   STA   HARGS+11
   RTS

target_xor:
   SUBROUTINE

   LDX   #$FF
   LDA   #$00
   RTS

target_shift_uint_left:
   SUBROUTINE

   LDA   #$0A
   STA   __local_target_shift_uint_left__0
   LDA   #$00
   STA   __local_target_shift_uint_left__1
   LDX   #$18
.shift_loop@0:
   ASL   __local_target_shift_uint_left__0
   ROL   __local_target_shift_uint_left__1
   DEX
   BNE   .shift_loop@0
   LDX   __local_target_shift_uint_left__1
   LDA   __local_target_shift_uint_left__0
   RTS

target_shift_ulong_left:
   SUBROUTINE

   LDA   #$47
   STA   HARGS
   LDA   #$67
   STA   HARGS+1
   LDA   #$45
   STA   HARGS+2
   LDA   #$88
   STA   HARGS+3
   LDA   #$21
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+6
   STA   HARGS+9
   LDA   HARGS+7
   STA   HARGS+10
   LDA   HARGS+8
   STA   HARGS+11
   LDA   HARGS+5
   STA   HARGS+8
   RTS

target_shift_uint_right:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

target_shift_ulong_right:
   SUBROUTINE

   LDA   #$00
   STA   HARGS+8
   STA   HARGS+10
   STA   HARGS+11
   LDA   #$08
   STA   HARGS+9
   RTS

main:
   SUBROUTINE

   JSR   target_and
   LDX   #$00
   LDA   #$01
   RTS
