SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def implicit params= locals= indirect=false in_cycle=false
; def int_to_uint params= locals= indirect=false in_cycle=false
; def long_to_ulong params= locals= indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def target_int_to_long params= locals= indirect=false in_cycle=false
; def target_int_to_ulong params= locals= indirect=false in_cycle=false
; def uint_to_int params= locals= indirect=false in_cycle=false
; def uint_to_long params= locals= indirect=false in_cycle=false
; def uint_to_ulong params= locals= indirect=false in_cycle=false
; def ulong_to_long params= locals= indirect=false in_cycle=false
; call main -> uint_to_long
; item uint_to_long section=.text local=false zero=false
; item uint_to_long@tail0 section=.text local=true zero=false
; item uint_to_long@tail0@run0 section=.text local=true zero=false
; item uint_to_ulong section=.text local=false zero=false
; item target_int_to_ulong section=.text local=false zero=false
; item target_int_to_long section=.text local=false zero=false
; item uint_to_int section=.text local=false zero=false
; item int_to_uint section=.text local=false zero=false
; item ulong_to_long section=.text local=false zero=false
; item long_to_ulong section=.text local=false zero=false
; item implicit section=.text local=false zero=false
; item main section=.text local=false zero=false
; item one section=.data local=false zero=false
; item ninety_six section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

uint_to_long:
   SUBROUTINE

   JMP   uint_to_long@tail0

uint_to_long@tail0:
   SUBROUTINE

   JSR   uint_to_long@tail0@run0
   STY   HARGS+10
   STA   HARGS+11
   RTS

uint_to_long@tail0@run0:
   SUBROUTINE

   LDA   #$FF
   STA   HARGS+8
   LDY   #$FF
   STY   HARGS+9
   RTS

uint_to_ulong:
   SUBROUTINE

   JMP   uint_to_long@tail0

target_int_to_ulong:
   SUBROUTINE

   JSR   uint_to_long@tail0@run0
   STA   HARGS+10
   LDA   #$7F
   STA   HARGS+11
   RTS

target_int_to_long:
   SUBROUTINE

   LDA   #$01
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDY   #$00
   STY   HARGS+10
   STA   HARGS+11
   RTS

uint_to_int:
   SUBROUTINE

   LDX   #$FF
   LDA   #$A0
   RTS

int_to_uint:
   SUBROUTINE

   LDX   #$F1
   LDA   #$C0
   RTS

ulong_to_long:
   SUBROUTINE

   JMP   uint_to_long@tail0

long_to_ulong:
   SUBROUTINE

   LDA   #$02
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   STA   HARGS+10
   LDA   #$80
   STA   HARGS+11
   RTS

implicit:
   SUBROUTINE

   JMP   uint_to_long@tail0

main:
   SUBROUTINE

   JSR   uint_to_long
   LDX   #$00
   LDA   #$01
   RTS

one:
   DC.L  $00000001

ninety_six:
   DC.L  $00000060
