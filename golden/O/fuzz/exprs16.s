SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v3	EQU	$26
v1	EQU	$28
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r_3	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd9__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd9__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd11__r	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd10__r	EQU	$93
__local_ckd9__r	EQU	$93

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12,__local_ckd10__13,__local_ckd10__14,__local_ckd10__15,__local_ckd10__16,__local_ckd10__17,__local_ckd10__18 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__10,__local_ckd9__r,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17,__local_ckd9__18 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd9@run0 section=.text local=true zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v2 section=.bss local=false zero=true
; item v4 section=.data local=false zero=false
; item v5 section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp v3 size=2 at=auto def=true init=$0A,$00 weight=9
; zp v1 size=2 at=auto def=true init=$05,$3A weight=6
; runtime hargs_size=32 hargs_need=11
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v4
   SEC
   SBC   #$01
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0D
   SEC
   SBC   v1
   BCC   .or_true@0
   CMP   #$08
   BNE   .or_true@0
   LDA   #$00
   TAX
   RTS
.or_true@0:

ckd8@tail0:
   SUBROUTINE

   LDA   #$01
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   LDA   v3
   CMP   #$13
   LDA   v3+1
   SBC   #$00
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$12
   CLC
   ADC   v3
   STA   __local_ckd9__7
   LDA   v3+1
   ADC   #$00
   TAY
   JSR   ckd9@run0
   TAX
   JSR   ckd9@run0
   PHA
   JSR   ckd9@run0
   STA   __local_ckd9__4
   JSR   ckd9@run0
   STA   __local_ckd9__3
   JSR   ckd9@run0
   STA   __local_ckd9__2
   JSR   ckd9@run0
   STA   __local_ckd9__1
   TYA
   STA   __local_ckd9__r+1
   TXA
   STA   __local_ckd9__r+2
   PLA
   STA   __local_ckd9__r+3
   LDA   __local_ckd9__4
   STA   __local_ckd9__r+4
   LDA   __local_ckd9__3
   STA   __local_ckd9__r+5
   LDA   __local_ckd9__2
   STA   __local_ckd9__r+6
   LDA   __local_ckd9__1
   BCS   .or_true@2
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__7
   CMP   #$1C
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd9@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd10:
   SUBROUTINE

   LDA   v5
   CLC
   ADC   v5
   STA   __local_ckd10__8
   LDA   v5+1
   ADC   v5+1
   STA   __local_ckd10__7
   LDA   #$00
   ADC   v5+2
   STA   __local_ckd10__6
   LDA   #$00
   ADC   v5+3
   STA   __local_ckd10__5
   JSR   ckd9@run0
   STA   __local_ckd10__4
   JSR   ckd9@run0
   STA   __local_ckd10__3
   JSR   ckd9@run0
   STA   __local_ckd10__2
   JSR   ckd9@run0
   STA   __local_ckd10__1
   LDA   #$00
   BVC   .ckd_novf@2
   LDA   #$01
.ckd_novf@2:
   TAY
   LDA   __local_ckd10__7
   STA   __local_ckd10__r+1
   LDA   __local_ckd10__6
   STA   __local_ckd10__r+2
   LDA   __local_ckd10__5
   STA   __local_ckd10__r+3
   LDA   __local_ckd10__4
   STA   __local_ckd10__r+4
   LDA   __local_ckd10__3
   STA   __local_ckd10__r+5
   LDA   __local_ckd10__2
   STA   __local_ckd10__r+6
   LDA   __local_ckd10__1
   STA   __local_ckd10__r+7
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__8
   ORA   __local_ckd10__r+1
   ORA   __local_ckd10__r+2
   ORA   __local_ckd10__r+3
   ORA   __local_ckd10__r+4
   ORA   __local_ckd10__r+5
   ORA   __local_ckd10__r+6
   ORA   __local_ckd10__r+7
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v5
   CMP   #$06
   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   LDA   #$03
   ADC   #$00
   EOR   #$FF
   SEC
   ADC   v1
   STA   __local_ckd11__1
   LDA   v1+1
   SBC   #$00
   TAY
   LDA   #$00
   ROL
   EOR   #$01
   TAX
   TYA
   STA   __local_ckd11__r+1
   TXA
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$3A
   BNE   .or_true@6
   LDA   __local_ckd11__1
   CMP   #$02
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   JSR   ckd9
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   JSR   ckd11
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@11
   LDA   __local_ckd__fail_1
   ORA   #$08
   STA   __local_ckd__fail_1
.if_end@11:
   LDX   __local_ckd__fail_1
   LDA   #$00
   RTS

check:
   SUBROUTINE

   LDA   v0
   BNE   .check@ssa_block@1
   STA   __local_check__fail_0
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v3
   STA   HARGS
   STA   HARGS+2
   LDA   v3+1
   STA   HARGS+1
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   EOR   #$FF
   STA   HARGS+2
   LDA   HARGS+5
   EOR   #$FF
   STA   HARGS+3
   LDA   v3
   STA   HARGS
   LDA   v3+1
   STA   HARGS+1
   JSR   mul16
   LDA   HARGS+5
   CMP   #$FF
   BNE   .jcmp_skip@3
   LDA   HARGS+4
   CMP   #$EC
   BEQ   .if_end@13
.jcmp_skip@3:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@13:
   LDA   v3+1
   BNE   .jcmp_skip@4
   LDA   v3
   CMP   #$0A
   BEQ   .if_end@14
.jcmp_skip@4:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v5
   ORA   v5+1
   ORA   v5+2
   ORA   v5+3
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   #$7F
   ORA   v0
   STA   __local_check__r_3
   LDA   v3
   CMP   __local_check__r_3
   LDA   v3+1
   SBC   v0+1
   LDA   #$00
   ROL
   TAX
   LDA   v1
   STA   __local_check__r_3
   LDA   v1+1
   STA   __local_check__r_2
   CPX   #$00
   BEQ   .shift_done@6
.shift_loop@5:
   ASL   __local_check__r_3
   ROL   __local_check__r_2
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   __local_check__r_2
   CMP   #$3A
   BNE   .jcmp_skip@7
   LDA   __local_check__r_3
   CMP   #$05
   BEQ   .if_end@16
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   SEC
   LDA   #$00
   SBC   v1
   TAY
   LDA   #$00
   SBC   v1+1
   TAX
   LDA   v1
   AND   v3
   STA   __local_check__r_2
   LDA   v1+1
   AND   v3+1
   STA   __local_check__r_3
   TYA
   CMP   __local_check__r_2
   TXA
   SBC   __local_check__r_3
   LDA   #$00
   ROL
   ORA   v3
   STA   __local_check__r_2
   LDA   v3+1
   BNE   .jcmp_skip@8
   LDA   __local_check__r_2
   CMP   #$0B
   BEQ   .if_end@17
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@17:
   LDA   #$00
   CMP   v5+3
   BNE   .cmp_true@9
   CMP   v5+2
   BNE   .cmp_true@9
   LDA   #$01
   CMP   v5+1
   BNE   .cmp_end@10
   LDA   #$00
   CMP   v5
   BEQ   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   STA   __local_check__r_3
   LDA   #$00
   CMP   v1+1
   BNE   .cmp_true@12
   LDA   __local_check__r_3
   LDX   #$00
   CMP   v1
   BEQ   .cmp_end@13
.cmp_true@12:
   LDX   #$01
.cmp_end@13:
   STX   __local_check__r_1
   LDA   v0
   ORA   v0+1
   BEQ   .and_false@18
   LDA   v0
   ORA   v0+1
   BEQ   .and_false@18
   LDA   #$01
.and_false@18:
.and_end@19:
   STA   __local_check__r_3
   LDA   __local_check__r_1
   CMP   __local_check__r_3
   BCS   .if_end@20
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v2
   AND   v5
   STA   HARGS
   LDA   v2+1
   AND   v5+1
   STA   HARGS+1
   LDA   #$00
   AND   v5+2
   STA   HARGS+2
   LDA   #$00
   AND   v5+3
   STA   HARGS+3
   LDA   v2
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   ORA   HARGS+6
   ORA   HARGS+7
   ORA   HARGS+8
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@21:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS

v0:
   DC.W  $8000

v2:
   DS.B  2

v4:
   DC.B  $80

v5:
   DS.B  4

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v3+1
   LDA   #$05
   STA   v1
   LDA   #$3A
   STA   v1+1
   LDA   #$0A
   STA   v3
   RTS
