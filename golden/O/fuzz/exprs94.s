SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__0	EQU	$86
__local_check__r_2	EQU	$87
__local_check__r_1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_check__r_0	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd11__r	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd8__r	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd10__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__r,__local_ckd8__7 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r indirect=false in_cycle=false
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
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v1 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   #<__local_ckd8__r
   STA   __local_ckd8__4
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__5
   LDA   v3
   STA   HARGS
   STA   HARGS+4
   LDA   v3+1
   STA   HARGS+1
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+6
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   STA   __local_ckd8__3
   LDA   HARGS+9
   STA   __local_ckd8__2
   LDA   HARGS+10
   STA   __local_ckd8__1
   LDA   HARGS+11
   STA   __local_ckd8__0
   LDA   HARGS+8
   LDY   #$00
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__2
   INY
   STA   (__local_ckd8__4),Y
   LDA   __local_ckd8__3
   CLC
   SBC   #$FF
   LDA   __local_ckd8__2
   SBC   #$FF
   LDA   __local_ckd8__1
   SBC   #$00
   LDA   __local_ckd8__0
   SBC   #$00
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@0
   LDA   __local_ckd8__r
   ORA   __local_ckd8__r+1
   BNE   .or_true@0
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

   LDA   #$1A
   CMP   #$1A
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v1
   CMP   #$12
   LDA   v1+1
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$01
   EOR   #$FF
   SEC
   ADC   v4
   STA   __local_ckd10__4
   LDA   v4+1
   SBC   #$00
   STA   __local_ckd10__7
   LDA   v4+2
   SBC   #$00
   STA   __local_ckd10__6
   LDA   v4+3
   SBC   #$00
   STA   __local_ckd10__5
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__3
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__2
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__0
   LDA   __local_ckd10__4
   STA   __local_ckd10__r
   LDA   #$7F
   CMP   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
   LDA   #$00
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__1
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$3E
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v4
   CMP   #$06
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$11
   ASL
   STA   __local_ckd11__0
   ROR
   ROR
   ROR
   AND   #$C0
   STA   __local_ckd11__1
   LDA   #$00
   SEC
   SBC   __local_ckd11__0
   BCS   .carry_inc@0
   DEC   __local_ckd11__1
.carry_inc@0:
   STA   __local_ckd11__r
   LDA   __local_ckd11__1
   CMP   #$FF
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$DC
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

   LDA   v0+3
   CMP   v2+3
   BNE   .cmp_true@3
   LDA   v0+2
   CMP   v2+2
   BNE   .cmp_true@3
   LDA   v0+1
   CMP   v2+1
   BNE   .cmp_true@3
   LDA   v0
   LDX   #$00
   CMP   v2
   BEQ   .cmp_end@4
.cmp_true@3:
   LDX   #$01
.cmp_end@4:
   STX   __local_check__fail_0
   LDA   v2
   CLC
   SBC   v5
   LDA   v2+1
   SBC   v5+1
   LDA   v2+2
   SBC   v5+2
   LDA   v2+3
   SBC   v5+3
   LDA   #$00
   ROL
   EOR   #$FF
   SEC
   ADC   __local_check__fail_0
   TAY
   LDA   #$00
   SBC   #$00
   STA   __local_check__fail_1
   TYA
   ORA   #$01
   STA   __local_check__fail_0
   LDA   __local_check__fail_1
   BNE   .jcmp_skip@6
   LDA   __local_check__fail_0
   CMP   #$01
   BNE   .jcmp_skip@6
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@6:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@12:
   SEC
   SBC   v5
   ORA   #$BB
   CMP   #$BB
   BEQ   .if_end@13
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@13:
   LDA   v4+3
   CMP   #$05
   BNE   .jcmp_skip@7
   LDA   v4+2
   CMP   #$39
   BNE   .jcmp_skip@7
   LDA   v4+1
   CMP   #$22
   BNE   .jcmp_skip@7
   LDA   v4
   CMP   #$40
   BEQ   .if_end@14
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   v1+1
   CMP   #$6E
   BNE   .jcmp_skip@8
   LDA   v1
   CMP   #$42
   BEQ   .if_end@18
.jcmp_skip@8:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v5+3
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   v5+2
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   v5+1
   CMP   #$FF
   BNE   .jcmp_skip@9
   LDA   v5
   CMP   #$FF
   BEQ   .if_end@19
.jcmp_skip@9:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@19:
   LDA   v3
   STA   HARGS
   LDA   v3+1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   LDX   #$03
.check@reroll@0:
   LDA   v4,X
   STA   HARGS+4,X
   DEX
   BPL   .check@reroll@0
   JSR   sdivmod32
   LDA   HARGS+12
   EOR   #$FF
   STA   __local_check__r_0
   LDA   HARGS+13
   EOR   #$FF
   STA   __local_check__r_1
   LDA   HARGS+14
   EOR   #$FF
   STA   __local_check__r_2
   LDA   HARGS+15
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_2
   CMP   #$FF
   BNE   .jcmp_skip@10
   LDA   __local_check__r_1
   CMP   #$7F
   BNE   .jcmp_skip@10
   LDA   __local_check__r_0
   CMP   #$FF
   BEQ   .if_end@20
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@20:
   LDA   v0+3
   CMP   #$80
   BNE   .jcmp_skip@11
   LDA   v0+2
   BNE   .jcmp_skip@11
   LDA   v0+1
   BNE   .jcmp_skip@11
   LDA   v0
   BEQ   .if_end@21
.jcmp_skip@11:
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
   DC.L  $80000000

v1:
   DC.W  $6E42

v2:
   DC.L  $80000000

v3:
   DC.W  $8000

v4:
   DC.L  $05392240

v5:
   DC.L  $FFFFFFFF
