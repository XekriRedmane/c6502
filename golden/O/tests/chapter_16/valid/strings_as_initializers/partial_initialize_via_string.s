SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__0	EQU	$80
__local_test_automatic_nested__expected	EQU	$82
__local_test_static_nested__expected	EQU	$82
__local_test_automatic_nested__0	EQU	$83
__local_test_automatic_nested__k_1	EQU	$84
__local_test_static_nested__j_1	EQU	$84
__local_test_automatic_nested__1	EQU	$85
__local_test_static_nested__j_0	EQU	$85
__local_test_automatic_nested__2	EQU	$86
__local_test_static_nested__1	EQU	$86
__local_test_automatic_nested__j_1	EQU	$87
__local_test_static_nested__i	EQU	$87
__local_test_automatic_nested__j_0	EQU	$88
__local_test_automatic_nested__3	EQU	$89
__local_test_automatic_nested__5	EQU	$8B
__local_test_automatic_nested__i_1	EQU	$8C
__local_test_automatic_nested__i_0	EQU	$8D
__local_test_automatic_nested__nested_auto	EQU	$8E

; @zp-link-meta-begin
; def main params= locals=__local_main__0,__local_main__1 indirect=false in_cycle=false
; def test_automatic params= locals=__local_test_automatic__aut_3,__local_test_automatic__aut_2,__local_test_automatic__aut_1,__local_test_automatic__aut_0 indirect=false in_cycle=false
; def test_automatic_nested params= locals=__local_test_automatic_nested__expected,__local_test_automatic_nested__0,__local_test_automatic_nested__k_1,__local_test_automatic_nested__1,__local_test_automatic_nested__2,__local_test_automatic_nested__j_1,__local_test_automatic_nested__j_0,__local_test_automatic_nested__3,__local_test_automatic_nested__4,__local_test_automatic_nested__5,__local_test_automatic_nested__i_1,__local_test_automatic_nested__i_0,__local_test_automatic_nested__nested_auto,__local_test_automatic_nested__7,__local_test_automatic_nested__8,__local_test_automatic_nested__9,__local_test_automatic_nested__10,__local_test_automatic_nested__11,__local_test_automatic_nested__12,__local_test_automatic_nested__13,__local_test_automatic_nested__14,__local_test_automatic_nested__15,__local_test_automatic_nested__16,__local_test_automatic_nested__17,__local_test_automatic_nested__18,__local_test_automatic_nested__19,__local_test_automatic_nested__20,__local_test_automatic_nested__21 indirect=false in_cycle=false
; def test_static params= locals=__local_test_static__0 indirect=false in_cycle=false
; def test_static_nested params= locals=__local_test_static_nested__expected,__local_test_static_nested__0,__local_test_static_nested__j_1,__local_test_static_nested__j_0,__local_test_static_nested__1,__local_test_static_nested__i indirect=false in_cycle=false
; call main -> test_automatic
; call main -> test_automatic_nested
; call main -> test_static
; call main -> test_static_nested
; item test_static section=.text local=false zero=false
; item test_static_nested section=.text local=false zero=false
; item test_automatic section=.text local=false zero=false
; item test_automatic_nested section=.text local=false zero=false
; item main section=.text local=false zero=false
; item static_arr section=.data local=true zero=false
; item nested_static_arr section=.data local=true zero=false
; branches test_static_nested count=13 weights=1:8,2:8,3:8,4:8,5:8,6:8,7:8,8:8,9:8,10:16,11:2,12:2
; branches test_automatic_nested count=31 weights=1:1,2:1,3:64,4:16,5:16,6:2,7:2,8:64,9:64,10:64,11:64,12:64,13:64,14:64,15:64,16:64,17:64,18:64,19:64,20:64,21:128,22:128,23:128,24:64,25:128,26:64,27:64,28:64,29:128,30:128
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

test_static:
   SUBROUTINE

   LDA   static_arr
   CMP   #$68
   BNE   .and_false@0
   LDA   static_arr+1
   CMP   #$69
   BNE   .and_false@0
   LDA   static_arr+2
   BNE   .and_false@0
   LDA   static_arr+3
   BNE   .and_false@0
   LDA   static_arr+4
   BNE   .and_false@0
   LDA   #$01
   LDX   #$00
   RTS
.and_false@0:
   LDA   #$00
   TAX
   RTS

test_static_nested:
   SUBROUTINE

   LDA   #$00
   STA   __local_test_static_nested__i
   LDY   #$00
.loop@0_start:
   LDA   __local_test_static_nested__i
   CMP   #$03
   TYA
   EOR   #$80
   SBC   #$80
   BCS   .loop@0_break
   LDA   __local_test_static_nested__i
   ASL
   ASL
   STA   __local_test_static_nested__1
   LDA   #$00
   STA   __local_test_static_nested__j_0
   STA   __local_test_static_nested__j_1
   CLC
.test_static_nested@rot@0:
   LDA   __local_test_static_nested__j_0
   ADC   __local_test_static_nested__1
   TAX
   CPY   #$00
   BNE   .and_false@12
   LDA   __local_test_static_nested__i
   CMP   #$01
   BNE   .and_false@12
   LDA   __local_test_static_nested__j_0
   ORA   __local_test_static_nested__j_1
   BNE   .test_static_nested@cthread@0
   LDA   #$62
   BNE   .if_end@10
.test_static_nested@cthread@0:
   LDA   __local_test_static_nested__j_1
   BNE   .and_false@12
   LDA   __local_test_static_nested__j_0
   CMP   #$01
   BEQ   .test_static_nested@ssa_block@8
.and_false@12:
   LDA   #$00
   BEQ   .if_end@14
.test_static_nested@ssa_block@8:
   LDA   #$63
.if_end@14:
.if_end@10:
   STA   __local_test_static_nested__expected
   LDA   nested_static_arr,X
   CMP   __local_test_static_nested__expected
   BEQ   .if_end@15
   LDX   #$00
   TXA
   RTS
.if_end@15:
   INC   __local_test_static_nested__j_0
   BNE   .loop@1_start
   INC   __local_test_static_nested__j_1
.loop@1_start:
   LDA   __local_test_static_nested__j_0
   CMP   #$04
   LDA   __local_test_static_nested__j_1
   EOR   #$80
   SBC   #$80
   BCC   .test_static_nested@rot@0
   INC   __local_test_static_nested__i
   BNE   .loop@0_start
   INY
   BCS   .loop@0_start
.loop@0_break:
   LDX   #$00
   LDA   #$01
   RTS

test_automatic:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

test_automatic_nested:
   SUBROUTINE

   LDA   #$66
   STA   __local_test_automatic_nested__nested_auto
   LDA   #$6F
   STA   __local_test_automatic_nested__nested_auto+1
   STA   __local_test_automatic_nested__nested_auto+2
   LDA   #$78
   STA   __local_test_automatic_nested__nested_auto+8
   LDA   #$79
   STA   __local_test_automatic_nested__nested_auto+12
   LDA   #$7A
   STA   __local_test_automatic_nested__nested_auto+13
   LDA   #$00
   STA   __local_test_automatic_nested__nested_auto+3
   STA   __local_test_automatic_nested__nested_auto+4
   STA   __local_test_automatic_nested__nested_auto+5
   STA   __local_test_automatic_nested__nested_auto+6
   STA   __local_test_automatic_nested__nested_auto+7
   STA   __local_test_automatic_nested__nested_auto+9
   STA   __local_test_automatic_nested__nested_auto+10
   STA   __local_test_automatic_nested__nested_auto+11
   STA   __local_test_automatic_nested__nested_auto+14
   STA   __local_test_automatic_nested__nested_auto+15
   STA   __local_test_automatic_nested__i_0
   STA   __local_test_automatic_nested__i_1
.loop@2_start:
   LDA   __local_test_automatic_nested__i_0
   CMP   #$02
   LDA   __local_test_automatic_nested__i_1
   EOR   #$80
   SBC   #$80
   BCS   .loop@2_break
   LDA   #>__local_test_automatic_nested__nested_auto
   STA   __local_test_automatic_nested__5
   LDA   __local_test_automatic_nested__i_0
   ASL
   ASL
   ASL
   CLC
   ADC   #<__local_test_automatic_nested__nested_auto
   STA   __local_test_automatic_nested__3
   BCC   .carry_inc@0
   INC   __local_test_automatic_nested__5
.carry_inc@0:
   LDA   #$00
   STA   __local_test_automatic_nested__j_0
   STA   __local_test_automatic_nested__j_1
.loop@3_start:
   LDA   __local_test_automatic_nested__j_0
   CMP   #$02
   LDA   __local_test_automatic_nested__j_1
   EOR   #$80
   SBC   #$80
   BCS   .loop@3_break
   LDA   __local_test_automatic_nested__j_0
   ASL
   ASL
   CLC
   ADC   __local_test_automatic_nested__3
   STA   __local_test_automatic_nested__1
   LDA   __local_test_automatic_nested__5
   ADC   #$00
   STA   __local_test_automatic_nested__2
   LDY   #$00
   LDA   #$00
   STA   __local_test_automatic_nested__k_1
.loop@4_start:
   CPY   #$04
   LDA   __local_test_automatic_nested__k_1
   EOR   #$80
   SBC   #$80
   BCC   .test_automatic_nested@reach@0
.loop@4_break:
   INC   __local_test_automatic_nested__j_0
   BNE   .loop@3_start
   INC   __local_test_automatic_nested__j_1
   BCS   .loop@3_start
.loop@3_break:
   INC   __local_test_automatic_nested__i_0
   BNE   .loop@2_start
   INC   __local_test_automatic_nested__i_1
   BCS   .loop@2_start
.loop@2_break:
   LDX   #$00
   LDA   #$01
   RTS
.if_else@25:
   LDA   __local_test_automatic_nested__i_1
   BNE   .and_false@43
   LDA   __local_test_automatic_nested__i_0
   CMP   #$01
   BNE   .and_false@43
   LDA   __local_test_automatic_nested__j_0
   ORA   __local_test_automatic_nested__j_1
   BNE   .test_automatic_nested@cthread@0
   TYA
   ORA   __local_test_automatic_nested__k_1
   BNE   .and_false@43
   LDA   #$78
   BNE   .if_end@35
.test_automatic_nested@cthread@0:
   LDA   __local_test_automatic_nested__j_1
   BNE   .and_false@43
   LDA   __local_test_automatic_nested__j_0
   CMP   #$01
   BNE   .and_false@43
   TYA
   ORA   __local_test_automatic_nested__k_1
   BNE   .test_automatic_nested@cthread@1
   LDA   #$79
   BNE   .if_end@41
.test_automatic_nested@cthread@1:
   LDA   __local_test_automatic_nested__k_1
   BNE   .and_false@43
   CPY   #$01
   BEQ   .test_automatic_nested@ssa_block@25
.and_false@43:
   LDA   #$00
   BEQ   .if_end@47
.test_automatic_nested@ssa_block@25:
   LDA   #$7A
.if_end@47:
.if_end@41:
.if_end@35:
.if_end@24:
   STA   __local_test_automatic_nested__expected
   LDA   __local_test_automatic_nested__0
   CMP   __local_test_automatic_nested__expected
   BEQ   .if_end@48
   LDX   #$00
   TXA
   RTS
.if_end@48:
   INY
   BNE   .loop@4_start
   INC   __local_test_automatic_nested__k_1
   JMP   .loop@4_start
.test_automatic_nested@reach@0:
   LDA   (__local_test_automatic_nested__1),Y
   STA   __local_test_automatic_nested__0
   LDA   __local_test_automatic_nested__i_0
   ORA   __local_test_automatic_nested__i_1
   BNE   .if_else@25
   LDA   __local_test_automatic_nested__j_0
   ORA   __local_test_automatic_nested__j_1
   BNE   .and_false@43
   TYA
   ORA   __local_test_automatic_nested__k_1
   BNE   .if_else@27
   LDA   #$66
   BNE   .if_end@24
.if_else@27:
   LDA   __local_test_automatic_nested__k_1
   BNE   .jcmp_skip@1
   CPY   #$01
   BEQ   .test_automatic_nested@ssa_block@10
   CPY   #$02
   BEQ   .test_automatic_nested@ssa_block@10
.jcmp_skip@1:
   LDA   #$00
   BEQ   .if_end@24
.test_automatic_nested@ssa_block@10:
   LDA   #$6F
   BNE   .if_end@24

main:
   SUBROUTINE

   JSR   test_static
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@49
   TAX
   LDA   #$01
   RTS
.if_end@49:
   JSR   test_static_nested
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@50
   TAX
   LDA   #$02
   RTS
.if_end@50:
   JSR   test_automatic
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@51
   TAX
   LDA   #$03
   RTS
.if_end@51:
   JSR   test_automatic_nested
   STX   __local_main__0
   ORA   __local_main__0
   BNE   .if_end@52
   TAX
   LDA   #$04
   RTS
.if_end@52:
   LDX   #$00
   TXA
   RTS

static_arr:
   DC.B  $68, $69, $00, $00, $00

nested_static_arr:
   DS.B  4
   DC.B  $62, $63, $00, $00
   DS.B  4
