SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; def target_add params= locals= indirect=false in_cycle=false
; def target_complement params= locals= indirect=false in_cycle=false
; def target_div params= locals= indirect=false in_cycle=false
; def target_eq params= locals= indirect=false in_cycle=false
; def target_ge params= locals= indirect=false in_cycle=false
; def target_gt params= locals= indirect=false in_cycle=false
; def target_le params= locals= indirect=false in_cycle=false
; def target_le2 params= locals= indirect=false in_cycle=false
; def target_lt params= locals= indirect=false in_cycle=false
; def target_mult params= locals= indirect=false in_cycle=false
; def target_neg params= locals= indirect=false in_cycle=false
; def target_neq params= locals= indirect=false in_cycle=false
; def target_not params= locals= indirect=false in_cycle=false
; def target_rem params= locals= indirect=false in_cycle=false
; def target_sub params= locals= indirect=false in_cycle=false
; call main -> target_add
; call main -> target_sub
; item target_add section=.text local=false zero=false into=target_add@tail3
; item target_add@tail3 section=.text local=true zero=false into=target_add@tail0
; item target_add@tail0 section=.text local=true zero=false
; item target_sub section=.text local=false zero=false into=target_sub@tail2
; item target_sub@tail2 section=.text local=true zero=false
; item target_mult section=.text local=false zero=false into=target_mult@tail4
; item target_mult@tail4 section=.text local=true zero=false
; item target_div section=.text local=false zero=false
; item target_rem section=.text local=false zero=false
; item target_complement section=.text local=false zero=false
; item target_neg section=.text local=false zero=false
; item target_not section=.text local=false zero=false
; item target_eq section=.text local=false zero=false into=target_eq@tail1
; item target_eq@tail1 section=.text local=true zero=false
; item target_neq section=.text local=false zero=false
; item target_gt section=.text local=false zero=false
; item target_ge section=.text local=false zero=false
; item target_lt section=.text local=false zero=false
; item target_le section=.text local=false zero=false
; item target_le2 section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=12
; @zp-link-meta-end

target_add:
   SUBROUTINE

   LDA   #$09

target_add@tail3:
   SUBROUTINE

   STA   HARGS+8
   LDA   #$00

target_add@tail0:
   SUBROUTINE

   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   RTS

target_sub:
   SUBROUTINE

   LDA   #$FE

target_sub@tail2:
   SUBROUTINE

   STA   HARGS+8
   LDA   #$FF
   JMP   target_add@tail0

target_mult:
   SUBROUTINE

   LDA   #$00
   STA   HARGS+8
   LDY   #$00

target_mult@tail4:
   SUBROUTINE

   STY   HARGS+9
   STY   HARGS+10
   STA   HARGS+11
   RTS

target_div:
   SUBROUTINE

   LDA   #$99
   STA   HARGS+8
   LDY   #$99
   JMP   target_mult@tail4

target_rem:
   SUBROUTINE

   LDA   #$04
   JMP   target_add@tail3

target_complement:
   SUBROUTINE

   LDA   #$FE
   JMP   target_sub@tail2

target_neg:
   SUBROUTINE

   LDA   #$A4
   JMP   target_sub@tail2

target_not:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

target_eq:
   SUBROUTINE

target_eq@tail1:
   SUBROUTINE

   LDX   #$00
   LDA   #$01
   RTS

target_neq:
   SUBROUTINE

   JMP   target_eq@tail1

target_gt:
   SUBROUTINE

   JMP   target_eq@tail1

target_ge:
   SUBROUTINE

   JMP   target_eq@tail1

target_lt:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

target_le:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

target_le2:
   SUBROUTINE

   JMP   target_eq@tail1

main:
   SUBROUTINE

   JSR   target_add
   LDA   HARGS+11
   BNE   .jcmp_skip@0
   LDA   HARGS+10
   BNE   .jcmp_skip@0
   LDA   HARGS+9
   BNE   .jcmp_skip@0
   LDA   HARGS+8
   CMP   #$09
   BEQ   .if_end@0
.jcmp_skip@0:
   JMP   target_eq@tail1
.if_end@0:
   JSR   target_sub
   LDX   #$00
   LDA   #$02
   RTS
