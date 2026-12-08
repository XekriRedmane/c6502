SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v1	EQU	$26
v2	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_ckd10__0	EQU	$88
__local_ckd11__0	EQU	$88
__local_ckd8__0	EQU	$88
__local_ckd9__0	EQU	$88
__local_check__2	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd8__1	EQU	$89
__local_ckd9__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd8__2	EQU	$8A
__local_check__4	EQU	$8B
__local_ckd10__3	EQU	$8B
__local_ckd8__3	EQU	$8B
__local_check__5	EQU	$8C
__local_ckd10__4	EQU	$8C
__local_ckd11__4	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd11__5	EQU	$8D
__local_ckd8__5	EQU	$8D
__local_ckd9__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd11__6	EQU	$8E
__local_ckd8__6	EQU	$8E
__local_ckd9__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd11__7	EQU	$8F
__local_ckd8__7	EQU	$8F
__local_ckd9__7	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd8__8	EQU	$90
__local_ckd9__r	EQU	$92
__local_ckd10__r	EQU	$93
__local_ckd8__r	EQU	$93
__local_ckd11__r	EQU	$94

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__r,__local_ckd10__12 indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8,__local_ckd11__9,__local_ckd11__10,__local_ckd11__11,__local_ckd11__r,__local_ckd11__13,__local_ckd11__14,__local_ckd11__15 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__7,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10,__local_ckd8__r indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9,__local_ckd9__r,__local_ckd9__11,__local_ckd9__12,__local_ckd9__13 indirect=false in_cycle=false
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
; item v3 section=.data local=false zero=false
; item v4 section=.bss local=false zero=true
; item v5 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v1 size=1 at=auto def=true init=$00 weight=3
; zp v2 size=1 at=auto def=true init=$FF weight=3
; runtime hargs_size=32 hargs_need=10
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v1
   CMP   #$14
   LDA   #$07
   ADC   #$00
   STA   __local_ckd8__8
   LDA   v2
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_ckd8__6
   STA   __local_ckd8__5
   STA   __local_ckd8__4
   STA   __local_ckd8__3
   STA   __local_ckd8__2
   STA   __local_ckd8__1
   STA   __local_ckd8__0
   LDA   __local_ckd8__8
   CLC
   ADC   v2
   STA   __local_ckd8__8
   LDA   #$00
   ADC   __local_ckd8__6
   STA   __local_ckd8__7
   LDA   #$00
   ADC   __local_ckd8__5
   STA   __local_ckd8__6
   LDA   #$00
   ADC   __local_ckd8__4
   STA   __local_ckd8__5
   LDA   #$00
   ADC   __local_ckd8__3
   STA   __local_ckd8__4
   LDA   #$00
   ADC   __local_ckd8__2
   STA   __local_ckd8__3
   LDA   #$00
   ADC   __local_ckd8__1
   STA   __local_ckd8__2
   LDA   #$00
   ADC   __local_ckd8__0
   STA   __local_ckd8__1
   LDA   #$00
   ROL
   TAY
   LDA   __local_ckd8__8
   STA   __local_ckd8__r
   LDA   #$FF
   CMP   __local_ckd8__8
   LDA   #$00
   SBC   __local_ckd8__7
   LDA   #$00
   SBC   __local_ckd8__6
   LDA   #$00
   SBC   __local_ckd8__5
   LDA   #$00
   SBC   __local_ckd8__4
   LDA   #$00
   SBC   __local_ckd8__3
   LDA   #$00
   SBC   __local_ckd8__2
   LDA   #$00
   SBC   __local_ckd8__1
   LDA   #$00
   ROL
   STA   __local_ckd8__1
   TYA
   BEQ   .cmp_true@3
   LDA   #$00
   BEQ   .cmp_end@2
.cmp_true@3:
   LDA   #$01
.cmp_end@2:
   AND   __local_ckd8__1
   BNE   .or_true@0
   LDA   __local_ckd8__r
   CMP   #$06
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
   CLC
   ADC   v5
   STA   __local_ckd9__5
   LDA   v3+1
   ADC   v5+1
   TAY
   LDA   v3+2
   ADC   #$00
   STA   __local_ckd9__7
   LDA   v3+3
   ADC   #$00
   STA   __local_ckd9__6
   LDA   #$00
   ADC   #$00
   TAX
   LDA   #$00
   ADC   #$00
   PHA
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   ADC   #$00
   STA   __local_ckd9__0
   TYA
   STA   __local_ckd9__r+1
   LDA   __local_ckd9__7
   STA   __local_ckd9__r+2
   LDA   __local_ckd9__6
   STA   __local_ckd9__r+3
   SEC
   LDA   __local_ckd9__7
   LDA   __local_ckd9__6
   SBC   #$80
   TXA
   SBC   #$00
   PLA
   SBC   #$00
   LDA   __local_ckd9__1
   SBC   #$00
   LDA   __local_ckd9__0
   SBC   #$00
   BCS   .or_true@2
   LDA   __local_ckd9__r+3
   BNE   .or_true@2
   LDA   __local_ckd9__r+2
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__5
   BNE   .or_true@2
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v4
   CMP   #$0B
   LDA   v4+1
   SBC   #$00
   LDA   v4+2
   SBC   #$00
   LDA   v4+3
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$02
   STA   __local_ckd10__8
   LDA   v3+3
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_ckd10__3
   STA   __local_ckd10__2
   STA   __local_ckd10__1
   STA   __local_ckd10__0
   LDA   __local_ckd10__8
   SEC
   SBC   v3
   STA   __local_ckd10__8
   LDA   #$00
   SBC   v3+1
   STA   __local_ckd10__7
   LDA   #$00
   SBC   v3+2
   STA   __local_ckd10__6
   LDA   #$00
   SBC   v3+3
   STA   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__3
   STA   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__2
   STA   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   STA   __local_ckd10__0
   LDA   __local_ckd10__8
   STA   __local_ckd10__r
   LDA   __local_ckd10__7
   STA   __local_ckd10__r+1
   CMP   #$80
   LDA   __local_ckd10__6
   SBC   #$FF
   LDA   __local_ckd10__5
   SBC   #$FF
   LDA   __local_ckd10__4
   SBC   #$FF
   LDA   __local_ckd10__3
   SBC   #$FF
   LDA   __local_ckd10__2
   SBC   #$FF
   LDA   __local_ckd10__0
   SBC   #$FF
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   #$FF
   CMP   __local_ckd10__8
   LDA   #$7F
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
   LDA   #$00
   SBC   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__4
   LDA   #$00
   SBC   __local_ckd10__3
   LDA   #$00
   SBC   __local_ckd10__2
   LDA   #$00
   SBC   __local_ckd10__0
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   ORA   __local_ckd10__1
   BNE   .or_true@4
   LDA   __local_ckd10__r+1
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$01
   BNE   .or_true@4
   LDA   #$00
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   v3+3
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_ckd11__7
   STA   __local_ckd11__6
   STA   __local_ckd11__5
   STA   __local_ckd11__0
   LDA   v5
   CLC
   ADC   v3
   STA   __local_ckd11__4
   LDA   v5+1
   ADC   v3+1
   TAY
   LDA   #$00
   ADC   v3+2
   TAX
   LDA   #$00
   ADC   v3+3
   PHA
   LDA   #$00
   ADC   __local_ckd11__7
   LDA   #$00
   ADC   __local_ckd11__6
   LDA   #$00
   ADC   __local_ckd11__5
   LDA   #$00
   ADC   __local_ckd11__0
   STA   __local_ckd11__0
   TYA
   STA   __local_ckd11__r+1
   TXA
   STA   __local_ckd11__r+2
   PLA
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__0
   BMI   .or_true@6
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__4
   BNE   .or_true@6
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

   LDA   v5
   EOR   #$FF
   STA   __local_check__fail_0
   LDA   v5+1
   EOR   #$FF
   STA   __local_check__0
   LDA   v2
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__r
   LDA   v2
   SEC
   SBC   #$80
   STA   __local_check__fail_1
   BCS   .carry_inc@0
   DEC   __local_check__r
.carry_inc@0:
   LDA   __local_check__fail_0
   ORA   __local_check__fail_1
   STA   __local_check__fail_0
   LDA   __local_check__0
   ORA   __local_check__r
   STA   __local_check__fail_1
   LDA   v1
   CLC
   ADC   __local_check__fail_0
   STA   __local_check__fail_0
   LDA   #$00
   ADC   __local_check__fail_1
   CMP   #$FF
   BNE   .jcmp_skip@15
   LDA   __local_check__fail_0
   CMP   #$7F
   BNE   .jcmp_skip@15
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@12
.jcmp_skip@15:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@12:
   STA   __local_check__fail_1
   LDA   v0
   STA   HARGS
   LDA   v0+1
   STA   HARGS+1
   LDA   v5
   STA   HARGS+2
   LDA   v5+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   ORA   HARGS+5
   BNE   .if_end@14
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@14:
   LDA   #$6F
   CLC
   SBC   v5
   LDA   #$00
   SBC   v5+1
   LDA   #$00
   ROL
   STA   __local_check__5
   LDA   #$DD
   ORA   v3
   STA   __local_check__4
   LDA   #$FF
   ORA   v3+1
   STA   __local_check__3
   LDA   #$FF
   ORA   v3+2
   STA   __local_check__2
   LDA   #$FF
   ORA   v3+3
   STA   __local_check__1
   LDA   v0
   CMP   v4
   LDA   v0+1
   SBC   v4+1
   LDA   #$00
   SBC   v4+2
   LDA   #$00
   SBC   v4+3
   BVC   .cmp_novf@16
   EOR   #$80
.cmp_novf@16:
   ASL
   LDA   __local_check__4
   ADC   #$00
   STA   __local_check__r
   BCC   .carry_inc@1
   INC   __local_check__3
   BNE   .carry_inc@1
   INC   __local_check__2
   BNE   .carry_inc@1
   INC   __local_check__1
.carry_inc@1:
   LDA   __local_check__5
   CMP   __local_check__r
   LDA   #$00
   SBC   __local_check__3
   LDA   #$00
   SBC   __local_check__2
   LDA   #$00
   SBC   __local_check__1
   BVC   .cmp_novf@17
   EOR   #$80
.cmp_novf@17:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   BEQ   .if_end@15
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@15:
   LDA   v2
   CMP   #$FF
   BEQ   .if_end@16
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@16:
   LDA   v3+1
   BNE   .jcmp_skip@18
   LDA   v3
   CMP   #$01
   BEQ   .if_end@18
.jcmp_skip@18:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   LDA   v4
   EOR   #$FF
   TAY
   LDA   v4+1
   EOR   #$FF
   STA   __local_check__1
   LDA   v4+2
   EOR   #$FF
   STA   __local_check__0
   LDA   v4+3
   EOR   #$FF
   STA   __local_check__r
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r
   BEQ   .check@ssa_block@10
   LDA   v1
   BEQ   .if_end@21
.check@ssa_block@10:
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

v3:
   DC.L  $00000001

v4:
   DS.B  4

v5:
   DC.W  $FFFF

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v1
   LDA   #$FF
   STA   v2
   RTS
