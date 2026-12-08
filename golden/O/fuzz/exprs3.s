SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v2	EQU	$26
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__r_3	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r_2	EQU	$86
__local_ckd__0	EQU	$86
__local_check__r_1	EQU	$87
__local_check__r_0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__0	EQU	$89
__local_ckd9__1	EQU	$89
__local_ckd9__2	EQU	$8A
__local_ckd9__3	EQU	$8B
__local_check__3	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd9__4	EQU	$8C
__local_ckd9__5	EQU	$8D
__local_ckd9__6	EQU	$8E
__local_ckd8__r	EQU	$8F
__local_ckd9__8	EQU	$90
__local_ckd9__9	EQU	$91
__local_ckd9__r	EQU	$92

; @zp-link-meta-begin
; def check params= locals=__local_check__fail,__local_check__r_3,__local_check__r_2,__local_check__r_1,__local_check__r_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__r,__local_ckd11__3 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13,__local_ckd9__14,__local_ckd9__15,__local_ckd9__16,__local_ckd9__17 indirect=false in_cycle=false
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
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v2 size=1 at=auto def=true init=$FF weight=6
; runtime hargs_size=32 hargs_need=24
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v2
   CMP   #$11
   LDA   #$11
   ADC   #$00
   CLC
   ADC   v0
   STA   __local_ckd8__4
   LDA   #$00
   ADC   v0+1
   TAY
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   TYA
   STA   __local_ckd8__r+1
   TXA
   STA   __local_ckd8__r+2
   PLA
   BCS   .or_true@0
   BNE   .or_true@0
   LDA   __local_ckd8__r+2
   BNE   .or_true@0
   LDA   __local_ckd8__r+1
   BNE   .or_true@0
   LDA   __local_ckd8__4
   CMP   #$1A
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

   LDA   #<__local_ckd9__r
   STA   __local_ckd9__8
   LDA   #>__local_ckd9__r
   STA   __local_ckd9__9
   LDA   v1+3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   LDA   v2
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+4
   STY   HARGS+5
   STY   HARGS+6
   STA   HARGS+7
   LDX   #$03
.ckd9@reroll@0:
   LDA   v1,X
   STA   HARGS+8,X
   DEX
   BPL   .ckd9@reroll@0
   JSR   mul64
   LDA   HARGS+17
   STA   __local_ckd9__6
   LDA   HARGS+18
   STA   __local_ckd9__5
   LDA   HARGS+19
   STA   __local_ckd9__4
   LDA   HARGS+20
   STA   __local_ckd9__3
   LDA   HARGS+21
   STA   __local_ckd9__2
   LDA   HARGS+22
   STA   __local_ckd9__1
   LDA   HARGS+23
   STA   __local_ckd9__0
   LDA   HARGS+16
   LDY   #$00
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__6
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__5
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__4
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__3
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__2
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__1
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__0
   INY
   STA   (__local_ckd9__8),Y
   LDA   __local_ckd9__r+7
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+6
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+5
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+4
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+3
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__r
   CMP   #$01
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v0
   CMP   #$80
   LDA   v0+1
   SBC   #$00
   BCS   .or_true@4
   LDA   v0
   CMP   #$08
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #$06
   CMP   #$06
   BNE   .or_true@6
   LDA   #$CF
   CMP   #$CF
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
   BNE   .ckd@ssa_block@1
   STA   __local_ckd__fail_0
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$00
   STA   __local_ckd__fail_0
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
   LDA   __local_ckd__fail_0
   RTS

check:
   SUBROUTINE

   LDA   v4+3
   BNE   .jcmp_skip@2
   LDA   v4+2
   BNE   .jcmp_skip@2
   LDA   v4+1
   BNE   .jcmp_skip@2
   LDA   v4
   LDX   #$00
   CMP   #$01
   BEQ   .if_end@12
.jcmp_skip@2:
   LDX   #$01
.if_end@12:
   STX   __local_check__fail
   LDY   #$00
   LDA   v5+3
   BNE   .jcmp_skip@3
   LDA   v5+2
   BNE   .jcmp_skip@3
   LDA   v5+1
   BNE   .jcmp_skip@3
   LDA   v5
   CMP   #$0A
   BEQ   .if_end@14
.jcmp_skip@3:
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@14:
   LDA   v3+3
   BMI   .sx_neg@4
   TYA
   JMP   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   TAX
   LDA   v3
   CMP   v0
   LDA   v3+1
   SBC   v0+1
   LDA   v3+2
   SBC   #$00
   LDA   v3+3
   SBC   #$00
   TXA
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   TYA
   ROL
   STA   __local_check__r_3
   TYA
   BNE   .jcmp_skip@7
   LDA   __local_check__r_3
   CMP   #$01
   BEQ   .if_end@15
.jcmp_skip@7:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@15:
   LDA   v5
   CMP   v2
   LDA   v5+1
   SBC   #$00
   LDA   v5+2
   SBC   #$00
   LDA   v5+3
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   TYA
   ROL
   EOR   #$FF
   CLC
   ADC   v0
   LDA   v0+1
   SBC   #$00
   TYA
   ROL
   STA   __local_check__r_1
   LDA   v5
   ORA   v5+1
   ORA   v5+2
   ORA   v5+3
   BEQ   .and_false@16
   LDA   #$01
.and_false@16:
.and_end@17:
   STA   __local_check__r_2
   LDA   #$7F
   CMP   v4
   TYA
   SBC   v4+1
   TYA
   SBC   v4+2
   TYA
   SBC   v4+3
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   __local_check__r_2
   ADC   #$00
   STA   __local_check__r_3
   LDA   __local_check__r_1
   CMP   __local_check__r_3
   TYA
   ROL
   CMP   #$01
   BEQ   .if_end@18
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@18:
   LDA   v5
   CLC
   ADC   v3
   STA   __local_check__r_0
   LDA   v5+1
   ADC   v3+1
   STA   __local_check__r_1
   LDA   v5+2
   ADC   v3+2
   STA   __local_check__r_2
   LDA   v5+3
   ADC   v3+3
   STA   __local_check__r_3
   LDA   v2
   SEC
   SBC   __local_check__r_0
   STA   __local_check__3
   TYA
   SBC   __local_check__r_1
   TAX
   TYA
   SBC   __local_check__r_2
   PHA
   TYA
   SBC   __local_check__r_3
   STA   __local_check__0
   LDA   v4
   AND   v2
   EOR   #$FF
   CLC
   ADC   __local_check__3
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   TYA
   ROL
   CMP   #$01
   BEQ   .if_end@19
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@19:
   LDA   v3+3
   BNE   .jcmp_skip@10
   LDA   v3+2
   BNE   .jcmp_skip@10
   LDA   v3+1
   BNE   .jcmp_skip@10
   LDA   v3
   CMP   #$03
   BEQ   .if_end@20
.jcmp_skip@10:
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@20:
   LDA   v1
   AND   v4
   TAX
   LDA   #$00
   STA   __local_check__r_1
   STA   __local_check__r_0
   CPX   #$00
   BEQ   .shift_done@12
.shift_loop@11:
   ASL   __local_check__r_1
   ROL   __local_check__r_0
   DEX
   BNE   .shift_loop@11
.shift_done@12:
   LDA   __local_check__r_0
   BMI   .sx_neg@13
   TYA
   JMP   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__r_2
   STA   __local_check__r_3
   LDA   __local_check__r_1
   ORA   __local_check__r_0
   ORA   __local_check__r_2
   ORA   __local_check__r_3
   BEQ   .if_end@21
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@21:
   TYA
   TAX
   LDA   __local_check__fail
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
   DC.W  $0008

v1:
   DC.L  $FFFFFFFF

v3:
   DC.L  $00000003

v4:
   DC.L  $00000001

v5:
   DC.L  $0000000A

__zp_init:
   SUBROUTINE

   LDA   #$FF
   STA   v2
   RTS
