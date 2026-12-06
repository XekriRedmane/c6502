SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80
__local_main__1	EQU	$81
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_main__4	EQU	$84
__local_main__5	EQU	$85
__local_main__6	EQU	$86
__local_main__7	EQU	$87
__local_target_ge_false__0	EQU	$90
__local_target_lt_true__0	EQU	$90

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9,__local_main__10,__local_main__11,__local_main__12,__local_main__13,__local_main__14,__local_main__15 indirect=false in_cycle=false
; def target_add params= locals= indirect=false in_cycle=false
; def target_div params= locals= indirect=false in_cycle=false
; def target_eq_false params= locals= indirect=false in_cycle=false
; def target_eq_true params= locals= indirect=false in_cycle=false
; def target_ge_false params= locals=__local_target_ge_false__0 indirect=false in_cycle=false
; def target_ge_true params= locals= indirect=false in_cycle=false
; def target_gt_false params= locals= indirect=false in_cycle=false
; def target_gt_true params= locals= indirect=false in_cycle=false
; def target_le_false params= locals= indirect=false in_cycle=false
; def target_le_true params= locals= indirect=false in_cycle=false
; def target_lt_false params= locals= indirect=false in_cycle=false
; def target_lt_true params= locals=__local_target_lt_true__0 indirect=false in_cycle=false
; def target_mult params= locals= indirect=false in_cycle=false
; def target_neq_false params= locals= indirect=false in_cycle=false
; def target_neq_true params= locals= indirect=false in_cycle=false
; def target_rem params= locals= indirect=false in_cycle=false
; def target_sub params= locals= indirect=false in_cycle=false
; call main -> target_add
; call main -> target_div
; call main -> target_eq_false
; call main -> target_eq_true
; call main -> target_ge_false
; call main -> target_ge_true
; call main -> target_gt_false
; call main -> target_gt_true
; call main -> target_le_false
; call main -> target_le_true
; call main -> target_lt_false
; call main -> target_lt_true
; call main -> target_mult
; call main -> target_neq_false
; call main -> target_neq_true
; call main -> target_rem
; call main -> target_sub
; item target_add section=.text local=false zero=false
; item target_add@tail3 section=.text local=true zero=false
; item target_add@tail3@tail5 section=.text local=true zero=false
; item target_add@tail3@tail4 section=.text local=true zero=false
; item target_sub section=.text local=false zero=false
; item target_sub@run1 section=.text local=true zero=false
; item target_mult section=.text local=false zero=false
; item target_div section=.text local=false zero=false
; item target_rem section=.text local=false zero=false
; item target_rem@tail1 section=.text local=true zero=false
; item target_rem@tail0 section=.text local=true zero=false
; item target_eq_true section=.text local=false zero=false
; item target_eq_false section=.text local=false zero=false
; item target_eq_false@tail2 section=.text local=true zero=false
; item target_eq_false@tail2@run3 section=.text local=true zero=false
; item target_neq_true section=.text local=false zero=false
; item target_neq_false section=.text local=false zero=false
; item target_gt_true section=.text local=false zero=false
; item target_gt_false section=.text local=false zero=false
; item target_ge_true section=.text local=false zero=false
; item target_ge_false section=.text local=false zero=false
; item target_ge_false@run2 section=.text local=true zero=false
; item target_ge_false@tail6 section=.text local=true zero=false
; item target_lt_true section=.text local=false zero=false
; item target_lt_false section=.text local=false zero=false
; item target_le_true section=.text local=false zero=false
; item target_le_false section=.text local=false zero=false
; item main section=.text local=false zero=false
; item main@run0 section=.text local=true zero=false
; item val_to_negate section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

target_add:
   SUBROUTINE

   LDA   #$2C
   JMP   target_add@tail3

target_add@tail3:
   SUBROUTINE

   STA   HARGS+16
   LDA   #$01
   STA   HARGS+17
   LDA   #$00
   STA   HARGS+18
   LDY   #$00
   STY   HARGS+19
   JMP   target_add@tail3@tail5

target_add@tail3@tail5:
   SUBROUTINE

   STY   HARGS+20
   JMP   target_add@tail3@tail4

target_add@tail3@tail4:
   SUBROUTINE

   STY   HARGS+21
   STY   HARGS+22
   STA   HARGS+23
   RTS

target_sub:
   SUBROUTINE

   LDA   #$03
   JSR   target_sub@run1
   STA   HARGS+18
   LDA   #$80
   STA   HARGS+19
   LDA   #$FF
   STA   HARGS+20
   LDY   #$FF
   JMP   target_add@tail3@tail4

target_sub@run1:
   SUBROUTINE

   STA   HARGS+16
   LDA   #$00
   STA   HARGS+17
   RTS

target_mult:
   SUBROUTINE

   LDA   #$40
   STA   HARGS+16
   LDA   #$42
   STA   HARGS+17
   LDA   #$0F
   STA   HARGS+18
   LDA   #$00
   STA   HARGS+19
   LDY   #$00
   JMP   target_add@tail3@tail5

target_div:
   SUBROUTINE

   LDA   #$15
   JMP   target_add@tail3

target_rem:
   SUBROUTINE

   JMP   target_rem@tail1

target_rem@tail1:
   SUBROUTINE

   LDA   #$01
   JSR   target_sub@run1
   LDY   #$00
   JMP   target_rem@tail0

target_rem@tail0:
   SUBROUTINE

   STY   HARGS+18
   STY   HARGS+19
   JMP   target_add@tail3@tail5

target_eq_true:
   SUBROUTINE

   JMP   target_rem@tail1

target_eq_false:
   SUBROUTINE

   JMP   target_eq_false@tail2

target_eq_false@tail2:
   SUBROUTINE

   JSR   target_eq_false@tail2@run3
   JMP   target_rem@tail0

target_eq_false@tail2@run3:
   SUBROUTINE

   LDA   #$00
   STA   HARGS+16
   LDY   #$00
   STY   HARGS+17
   RTS

target_neq_true:
   SUBROUTINE

   JMP   target_rem@tail1

target_neq_false:
   SUBROUTINE

   JMP   target_eq_false@tail2

target_gt_true:
   SUBROUTINE

   JMP   target_rem@tail1

target_gt_false:
   SUBROUTINE

   JMP   target_eq_false@tail2

target_ge_true:
   SUBROUTINE

   JMP   target_rem@tail1

target_ge_false:
   SUBROUTINE

   LDA   #$63
   SEC
   SBC   #$40
   LDA   #$08
   SBC   #$E2
   LDA   #$00
   SBC   #$01
   LDA   #$00
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_target_ge_false__0
   LDA   #$00
   BPL   .sx_done@1
   LDA   #$FF
.sx_done@1:
   JSR   target_ge_false@run2
   LDA   __local_target_ge_false__0
   JMP   target_ge_false@tail6

target_ge_false@run2:
   SUBROUTINE

   STA   HARGS+18
   STA   HARGS+19
   STA   HARGS+20
   STA   HARGS+21
   STA   HARGS+22
   STA   HARGS+23
   RTS

target_ge_false@tail6:
   SUBROUTINE

   JSR   target_sub@run1
   RTS

target_lt_true:
   SUBROUTINE

   LDA   #$00
   CLC
   SBC   #$00
   LDA   #$01
   SBC   #$01
   LDA   #$00
   SBC   #$00
   LDA   #$40
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_target_lt_true__0
   LDA   #$00
   BPL   .sx_done@3
   LDA   #$FF
.sx_done@3:
   JSR   target_ge_false@run2
   LDA   __local_target_lt_true__0
   JMP   target_ge_false@tail6

target_lt_false:
   SUBROUTINE

   JMP   target_eq_false@tail2

target_le_true:
   SUBROUTINE

   JMP   target_rem@tail1

target_le_false:
   SUBROUTINE

   JMP   target_eq_false@tail2

main:
   SUBROUTINE

   JSR   target_add
   LDA   HARGS+23
   BNE   .jcmp_skip@4
   LDA   HARGS+22
   BNE   .jcmp_skip@4
   LDA   HARGS+21
   BNE   .jcmp_skip@4
   LDA   HARGS+20
   BNE   .jcmp_skip@4
   LDA   HARGS+19
   BNE   .jcmp_skip@4
   LDA   HARGS+18
   BNE   .jcmp_skip@4
   LDA   HARGS+17
   CMP   #$01
   BNE   .jcmp_skip@4
   LDA   HARGS+16
   CMP   #$2C
   BEQ   .if_end@0
.jcmp_skip@4:
   LDA   #$01
.xjump@0:
   JSR   target_sub@run1
   LDY   #$00
.xjump@1:
   JMP   target_rem@tail0
.if_end@0:
   JSR   target_sub
   SEC
   LDA   #$00
   SBC   val_to_negate
   STA   __local_main__7
   LDA   #$00
   SBC   val_to_negate+1
   STA   __local_main__6
   LDA   #$00
   SBC   val_to_negate+2
   STA   __local_main__5
   LDA   #$00
   SBC   val_to_negate+3
   STA   __local_main__4
   LDA   #$00
   SBC   val_to_negate+4
   STA   __local_main__3
   LDA   #$00
   SBC   val_to_negate+5
   STA   __local_main__2
   LDA   #$00
   SBC   val_to_negate+6
   STA   __local_main__1
   LDA   #$00
   SBC   val_to_negate+7
   STA   __local_main__0
   LDA   HARGS+23
   CMP   __local_main__0
   BNE   .jcmp_skip@5
   LDA   HARGS+22
   CMP   __local_main__1
   BNE   .jcmp_skip@5
   LDA   HARGS+21
   CMP   __local_main__2
   BNE   .jcmp_skip@5
   LDA   HARGS+20
   CMP   __local_main__3
   BNE   .jcmp_skip@5
   LDA   HARGS+19
   CMP   __local_main__4
   BNE   .jcmp_skip@5
   LDA   HARGS+18
   CMP   __local_main__5
   BNE   .jcmp_skip@5
   LDA   HARGS+17
   CMP   __local_main__6
   BNE   .jcmp_skip@5
   LDA   HARGS+16
   CMP   __local_main__7
   BEQ   .if_end@1
.jcmp_skip@5:
   LDA   #$02
   JMP   .xjump@0
.if_end@1:
   JSR   target_mult
   LDA   HARGS+23
   BNE   .jcmp_skip@6
   LDA   HARGS+22
   BNE   .jcmp_skip@6
   LDA   HARGS+21
   BNE   .jcmp_skip@6
   LDA   HARGS+20
   BNE   .jcmp_skip@6
   LDA   HARGS+19
   BNE   .jcmp_skip@6
   LDA   HARGS+18
   CMP   #$0F
   BNE   .jcmp_skip@6
   LDA   HARGS+17
   CMP   #$42
   BNE   .jcmp_skip@6
   LDA   HARGS+16
   CMP   #$40
   BEQ   .if_end@2
.jcmp_skip@6:
   LDA   #$03
   JMP   .xjump@0
.if_end@2:
   JSR   target_div
   LDA   HARGS+23
   BNE   .jcmp_skip@7
   LDA   HARGS+22
   BNE   .jcmp_skip@7
   LDA   HARGS+21
   BNE   .jcmp_skip@7
   LDA   HARGS+20
   BNE   .jcmp_skip@7
   LDA   HARGS+19
   BNE   .jcmp_skip@7
   LDA   HARGS+18
   BNE   .jcmp_skip@7
   LDA   HARGS+17
   CMP   #$01
   BNE   .jcmp_skip@7
   LDA   HARGS+16
   CMP   #$15
   BEQ   .if_end@3
.jcmp_skip@7:
   LDA   #$04
   JMP   .xjump@0
.if_end@3:
   JSR   target_rem
   LDA   HARGS+23
   BNE   .jcmp_skip@8
   LDA   HARGS+22
   BNE   .jcmp_skip@8
   LDA   HARGS+21
   BNE   .jcmp_skip@8
   LDA   HARGS+20
   BNE   .jcmp_skip@8
   LDA   HARGS+19
   BNE   .jcmp_skip@8
   LDA   HARGS+18
   BNE   .jcmp_skip@8
   LDA   HARGS+17
   BNE   .jcmp_skip@8
   LDA   HARGS+16
   CMP   #$01
   BEQ   .if_end@4
.jcmp_skip@8:
   LDA   #$05
   JMP   .xjump@0
.if_end@4:
   JSR   target_eq_false
   JSR   main@run0
   BEQ   .if_end@5
   LDA   #$06
   JMP   .xjump@0
.if_end@5:
   JSR   target_eq_true
   JSR   main@run0
   BNE   .if_end@6
   LDA   #$07
   JMP   .xjump@0
.if_end@6:
   JSR   target_neq_false
   JSR   main@run0
   BEQ   .if_end@7
   LDA   #$08
   JMP   .xjump@0
.if_end@7:
   JSR   target_neq_true
   JSR   main@run0
   BNE   .if_end@8
   LDA   #$09
   JMP   .xjump@0
.if_end@8:
   JSR   target_gt_false
   JSR   main@run0
   BEQ   .if_end@9
   LDA   #$0A
   JMP   .xjump@0
.if_end@9:
   JSR   target_gt_true
   JSR   main@run0
   BNE   .if_end@10
   LDA   #$0B
   JMP   .xjump@0
.if_end@10:
   JSR   target_ge_false
   JSR   main@run0
   BEQ   .if_end@11
   LDA   #$0C
   JMP   .xjump@0
.if_end@11:
   JSR   target_ge_true
   JSR   main@run0
   BNE   .if_end@12
   LDA   #$0D
   JMP   .xjump@0
.if_end@12:
   JSR   target_lt_false
   JSR   main@run0
   BEQ   .if_end@13
   LDA   #$0E
   JMP   .xjump@0
.if_end@13:
   JSR   target_lt_true
   JSR   main@run0
   BNE   .if_end@14
   LDA   #$0F
   JMP   .xjump@0
.if_end@14:
   JSR   target_le_false
   JSR   main@run0
   BEQ   .if_end@15
   LDA   #$10
   JMP   .xjump@0
.if_end@15:
   JSR   target_le_true
   JSR   main@run0
   BNE   .if_end@16
   LDA   #$11
   JMP   .xjump@0
.if_end@16:
   JSR   target_eq_false@tail2@run3
   JMP   .xjump@1

main@run0:
   SUBROUTINE

   LDA   HARGS+16
   ORA   HARGS+17
   ORA   HARGS+18
   ORA   HARGS+19
   ORA   HARGS+20
   ORA   HARGS+21
   ORA   HARGS+22
   ORA   HARGS+23
   RTS

val_to_negate:
   DC.L  $7FFFFFFD
   DC.L  $00000000
