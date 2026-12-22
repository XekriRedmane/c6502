SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_double_isnan__d_0	EQU	$80
__zpabi_double_isnan__d_1	EQU	$81
__zpabi_double_isnan__d_2	EQU	$82
__zpabi_double_isnan__d_3	EQU	$83
__zpabi_double_isnan__d_4	EQU	$84
__zpabi_double_isnan__d_5	EQU	$85
__zpabi_double_isnan__d_6	EQU	$86
__zpabi_double_isnan__d_7	EQU	$87
__local_main__0	EQU	$88
__local_main__2	EQU	$8A
__local_main__3	EQU	$8B
__local_main__4	EQU	$8C
__local_main__5	EQU	$8D
__local_main__6	EQU	$8E
__local_main__7	EQU	$8F
__local_main__8	EQU	$90
__local_main__9	EQU	$91

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3,__local_main__4,__local_main__5,__local_main__6,__local_main__7,__local_main__8,__local_main__9 indirect=false in_cycle=false
; ext double_isnan params=__zpabi_double_isnan__d_0,__zpabi_double_isnan__d_1,__zpabi_double_isnan__d_2,__zpabi_double_isnan__d_3,__zpabi_double_isnan__d_4,__zpabi_double_isnan__d_5,__zpabi_double_isnan__d_6,__zpabi_double_isnan__d_7
; call main -> double_isnan
; item main section=.text local=false zero=false
; item main@run2 section=.text local=true zero=false into=main@run1
; item main@run1 section=.text local=true zero=false
; item main@run0 section=.text local=true zero=false
; item @1.zero section=.bss local=true zero=true
; branches main count=6 weights=0:2,1:2
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   HARGS
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDX   #$07
.main@reroll@0:
   LDA   @1.zero,X
   STA   HARGS+8,X
   DEX
   BPL   .main@reroll@0
   JSR   ddiv
   LDX   #$07
.main@reroll@1:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .main@reroll@1
   LDA   #$CD
   STA   HARGS+8
   LDA   #$CC
   JSR   main@run1
   LDA   #$58
   STA   HARGS+14
   LDA   #$40
   STA   HARGS+15
   JSR   dadd
   LDA   HARGS+16
   STA   __local_main__9
   LDA   HARGS+17
   STA   __local_main__8
   LDA   HARGS+18
   STA   __local_main__7
   LDA   HARGS+19
   STA   __local_main__6
   LDA   HARGS+20
   STA   __local_main__5
   LDA   HARGS+21
   STA   __local_main__4
   LDA   HARGS+22
   STA   __local_main__3
   LDA   HARGS+23
   STA   __local_main__2
   JSR   main@run0
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@0
   TAX
   LDA   #$01
   RTS
.if_end@0:
   LDA   __local_main__9
   STA   HARGS
   STA   HARGS+8
   LDA   __local_main__8
   STA   HARGS+1
   STA   HARGS+9
   LDA   __local_main__7
   STA   HARGS+2
   STA   HARGS+10
   LDA   __local_main__6
   STA   HARGS+3
   STA   HARGS+11
   LDA   __local_main__5
   STA   HARGS+4
   STA   HARGS+12
   LDA   __local_main__4
   STA   HARGS+5
   STA   HARGS+13
   LDA   __local_main__3
   STA   HARGS+6
   STA   HARGS+14
   LDA   __local_main__2
   STA   HARGS+7
   STA   HARGS+15
   JSR   dsub
   LDA   HARGS+16
   STA   __local_main__9
   LDA   HARGS+17
   STA   __local_main__8
   LDA   HARGS+18
   STA   __local_main__7
   LDA   HARGS+19
   STA   __local_main__6
   LDA   HARGS+20
   STA   __local_main__5
   LDA   HARGS+21
   STA   __local_main__4
   LDA   HARGS+22
   STA   __local_main__3
   LDA   HARGS+23
   STA   __local_main__2
   JSR   main@run0
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@1
   TAX
   LDA   #$02
   RTS
.if_end@1:
   LDA   __local_main__9
   STA   HARGS
   LDA   __local_main__8
   STA   HARGS+1
   LDA   __local_main__7
   STA   HARGS+2
   LDA   __local_main__6
   STA   HARGS+3
   LDA   __local_main__5
   STA   HARGS+4
   LDA   __local_main__4
   STA   HARGS+5
   LDA   __local_main__3
   STA   HARGS+6
   LDA   __local_main__2
   JSR   main@run2
   LDA   #$10
   STA   HARGS+14
   LDA   #$40
   STA   HARGS+15
   JSR   dmul
   LDA   HARGS+16
   STA   __local_main__9
   LDA   HARGS+17
   STA   __local_main__8
   LDA   HARGS+18
   STA   __local_main__7
   LDA   HARGS+19
   STA   __local_main__6
   LDA   HARGS+20
   STA   __local_main__5
   LDA   HARGS+21
   STA   __local_main__4
   LDA   HARGS+22
   STA   __local_main__3
   LDA   HARGS+23
   STA   __local_main__2
   JSR   main@run0
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@2
   TAX
   LDA   #$03
   RTS
.if_end@2:
   LDA   __local_main__9
   STA   HARGS
   LDA   __local_main__8
   STA   HARGS+1
   LDA   __local_main__7
   STA   HARGS+2
   LDA   __local_main__6
   STA   HARGS+3
   LDA   __local_main__5
   STA   HARGS+4
   LDA   __local_main__4
   STA   HARGS+5
   LDA   __local_main__3
   STA   HARGS+6
   LDA   __local_main__2
   JSR   main@run2
   STA   HARGS+14
   STA   HARGS+15
   JSR   ddiv
   JSR   main@run0
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@3
   TAX
   LDA   #$04
   RTS
.if_end@3:
   LDX   #$00
   TXA
   RTS

main@run2:
   SUBROUTINE

   STA   HARGS+7
   LDA   #$00
   STA   HARGS+8

main@run1:
   SUBROUTINE

   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   STA   HARGS+13
   RTS

main@run0:
   SUBROUTINE

   LDA   HARGS+16
   STA   __zpabi_double_isnan__d_0
   LDA   HARGS+17
   STA   __zpabi_double_isnan__d_1
   LDA   HARGS+18
   STA   __zpabi_double_isnan__d_2
   LDA   HARGS+19
   STA   __zpabi_double_isnan__d_3
   LDA   HARGS+20
   STA   __zpabi_double_isnan__d_4
   LDA   HARGS+21
   STA   __zpabi_double_isnan__d_5
   LDA   HARGS+22
   STA   __zpabi_double_isnan__d_6
   LDA   HARGS+23
   STA   __zpabi_double_isnan__d_7
   JMP   double_isnan

@1.zero:
   DS.B  8
