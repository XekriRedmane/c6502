SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
v5	EQU	$26
v1	EQU	$27
__local_main__2	EQU	$82
__local_main__3	EQU	$83
__local_check__fail_1	EQU	$84
__local_ckd__fail_1	EQU	$84
__local_check__fail_0	EQU	$85
__local_ckd__fail_0	EQU	$85
__local_check__r	EQU	$86
__local_ckd__0	EQU	$86
__local_check__0	EQU	$87
__local_check__1	EQU	$88
__local_check__2	EQU	$89
__local_ckd10__1	EQU	$89
__local_ckd11__1	EQU	$89
__local_check__3	EQU	$8A
__local_ckd10__2	EQU	$8A
__local_ckd11__2	EQU	$8A
__local_ckd10__3	EQU	$8B
__local_ckd11__3	EQU	$8B
__local_ckd10__4	EQU	$8C
__local_ckd11__r	EQU	$8C
__local_ckd8__4	EQU	$8C
__local_ckd10__5	EQU	$8D
__local_ckd10__6	EQU	$8E
__local_ckd10__7	EQU	$8F
__local_ckd8__r	EQU	$8F
__local_ckd10__8	EQU	$90
__local_ckd10__9	EQU	$91
__local_ckd10__10	EQU	$92
__local_ckd10__11	EQU	$93
__local_ckd10__12	EQU	$94
__local_ckd10__r	EQU	$95

; @zp-link-meta-begin
; def check params= locals=__local_check__fail_1,__local_check__fail_0,__local_check__r,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6 indirect=false in_cycle=false
; def ckd params= locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false
; def ckd10 params= locals=__local_ckd10__0,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__4,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11,__local_ckd10__12,__local_ckd10__r indirect=false in_cycle=false
; def ckd11 params= locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__r,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7 indirect=false in_cycle=false
; def ckd8 params= locals=__local_ckd8__0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__3,__local_ckd8__4,__local_ckd8__5,__local_ckd8__6,__local_ckd8__r,__local_ckd8__8,__local_ckd8__9,__local_ckd8__10 indirect=false in_cycle=false
; def ckd9 params= locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__r,__local_ckd9__3,__local_ckd9__4,__local_ckd9__5,__local_ckd9__6,__local_ckd9__7,__local_ckd9__8,__local_ckd9__9 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd8@run0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run1 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; item v0 section=.data local=false zero=false
; item v2 section=.data local=false zero=false
; item v3 section=.data local=false zero=false
; item v4 section=.data local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp v5 size=1 at=auto def=true init=$00 weight=5
; zp v1 size=1 at=auto def=true init=$4D weight=4
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   LDA   v0
   CMP   #$0D
   LDA   v0+1
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   JSR   ckd8@run0
   CLC
   ADC   #$04
   CLC
   ADC   v4
   STA   __local_ckd8__4
   LDA   #$00
   ADC   #$00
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
   CMP   #$05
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

ckd8@run0:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

ckd9:
   SUBROUTINE

   LDY   #$00
   BNE   .or_true@2
   LDA   #$01
   CMP   #$01
   BNE   .or_true@2
   TYA
   LDX   #$00
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   LDA   v1
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   TAY
   TAX
   PHA
   STA   __local_ckd10__9
   STA   __local_ckd10__8
   STA   __local_ckd10__7
   STA   __local_ckd10__6
   LDA   v1
   SEC
   SBC   v1
   STA   __local_ckd10__5
   TYA
   SBC   #$00
   STA   __local_ckd10__12
   TXA
   SBC   #$00
   STA   __local_ckd10__11
   PLA
   SBC   #$00
   STA   __local_ckd10__10
   LDA   __local_ckd10__9
   SBC   #$00
   STA   __local_ckd10__9
   LDA   __local_ckd10__8
   SBC   #$00
   STA   __local_ckd10__8
   LDA   __local_ckd10__7
   SBC   #$00
   STA   __local_ckd10__7
   LDA   __local_ckd10__6
   SBC   #$00
   STA   __local_ckd10__6
   LDA   __local_ckd10__5
   STA   __local_ckd10__r
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__4
   LDA   #$00
   SBC   #$00
   STA   __local_ckd10__3
   LDA   #$7F
   CMP   __local_ckd10__5
   LDA   #$00
   SBC   __local_ckd10__12
   LDA   #$00
   SBC   __local_ckd10__11
   LDA   #$00
   SBC   __local_ckd10__10
   LDA   #$00
   SBC   __local_ckd10__9
   LDA   #$00
   SBC   __local_ckd10__8
   LDA   #$00
   SBC   __local_ckd10__7
   LDA   #$00
   SBC   __local_ckd10__6
   LDA   #$00
   ROL
   STA   __local_ckd10__1
   LDA   __local_ckd10__3
   ORA   __local_ckd10__4
   BEQ   .cmp_true@4
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@4:
   LDA   #$01
.cmp_end@3:
   AND   __local_ckd10__1
   STA   __local_ckd10__2
   LDA   __local_ckd10__5
   CMP   #$80
   LDA   __local_ckd10__12
   SBC   #$FF
   LDA   __local_ckd10__11
   SBC   #$FF
   LDA   __local_ckd10__10
   SBC   #$FF
   LDA   __local_ckd10__9
   SBC   #$FF
   LDA   __local_ckd10__8
   SBC   #$FF
   LDA   __local_ckd10__7
   SBC   #$FF
   LDA   __local_ckd10__6
   SBC   #$FF
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   JSR   ckd8@run0
   STA   __local_ckd10__1
   LDA   __local_ckd10__6
   ASL
   LDA   #$00
   ROL
   AND   __local_ckd10__1
   STA   __local_ckd10__1
   LDA   __local_ckd10__3
   CMP   #$FF
   BNE   .thread@0
   LDA   __local_ckd10__4
   CMP   #$FF
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   AND   __local_ckd10__1
   ORA   __local_ckd10__2
   BEQ   .or_true@4
   LDA   __local_ckd10__r
   BNE   .or_true@4
   TAX
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd11:
   SUBROUTINE

   LDA   #<__local_ckd11__r
   STA   __local_ckd11__2
   LDA   #>__local_ckd11__r
   STA   __local_ckd11__3
   LDA   v5
   SEC
   SBC   #$02
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   JSR   ckd8@run0
   CLC
   ADC   #$03
   STA   __local_ckd11__1
   JSR   ckd11@run1
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   JSR   ckd8@run0
   CLC
   ADC   #$03
   LDX   __local_ckd11__1
   STX   HARGS
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd11__2),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd11__2),Y
   LDA   #$00
   LDY   #$02
   STA   (__local_ckd11__2),Y
   INY
   STA   (__local_ckd11__2),Y
   LDA   __local_ckd11__r+3
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   BNE   .or_true@6
   LDA   __local_ckd11__r
   CMP   #$09
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd11@run1:
   SUBROUTINE

   LDA   v3
   CMP   #$07
   LDA   v3+1
   SBC   #$00
   RTS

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

   LDA   v2
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   TAY
   LDA   v2
   EOR   #$FF
   STA   __local_check__fail_0
   TYA
   EOR   #$FF
   CMP   #$FF
   BNE   .jcmp_skip@13
   LDA   __local_check__fail_0
   CMP   #$84
   BNE   .jcmp_skip@13
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@13
.jcmp_skip@13:
   LDA   #$02
   STA   __local_check__fail_0
   LDA   #$00
.if_end@13:
   STA   __local_check__fail_1
   JSR   ckd11@run1
   BCC   .check@ssa_block@5
   LDA   v3+1
   BMI   .sx_neg@14
   LDA   #$00
   BEQ   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v4
   SBC   v3
   TAY
   LDA   v4+1
   SBC   v3+1
   STA   __local_check__1
   LDA   v4+2
   SBC   __local_check__0
   STA   __local_check__0
   LDA   v4+3
   SBC   __local_check__r
   STA   __local_check__r
   TYA
   ORA   __local_check__1
   ORA   __local_check__0
   ORA   __local_check__r
   BNE   .if_end@16
.check@ssa_block@5:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@16:
   LDA   v3+1
   BMI   .sx_neg@16
   LDA   #$00
   BEQ   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   STA   __local_check__3
   LDA   v5
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   __local_check__1
   BMI   .sx_neg@20
   LDA   #$00
   BEQ   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   STA   __local_check__0
   STA   __local_check__r
   LDA   __local_check__3
   CMP   __local_check__r
   BNE   .if_end@17
   CMP   __local_check__0
   BNE   .if_end@17
   LDA   v3+1
   CMP   __local_check__1
   BNE   .if_end@17
   LDA   v3
   CMP   v5
   BNE   .if_end@17
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@17:
   LDA   v5
   BMI   .sx_neg@22
   LDA   #$00
   BEQ   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   STA   __local_check__r
   LDA   v0
   CMP   v5
   LDA   v0+1
   SBC   __local_check__r
   BVC   .cmp_novf@24
   EOR   #$80
.cmp_novf@24:
   JSR   ckd8@run0
   ORA   v4
   STA   __local_check__2
   LDA   v4+3
   BNE   .jcmp_skip@25
   LDA   v4+2
   BNE   .jcmp_skip@25
   LDA   v4+1
   BNE   .jcmp_skip@25
   LDA   __local_check__2
   CMP   #$01
   BEQ   .if_end@18
.jcmp_skip@25:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@18:
   LDA   v5
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   __local_check__1
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_check__0
   STA   __local_check__r
   LDA   v4
   CMP   v5
   LDA   v4+1
   SBC   __local_check__1
   LDA   v4+2
   SBC   __local_check__0
   LDA   v4+3
   SBC   __local_check__r
   LDA   #$00
   ROL
   STA   __local_check__3
   LDA   v1
   STA   __local_check__r
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__0
   BMI   .sx_neg@32
   LDA   #$00
   BEQ   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   STA   __local_check__1
   ASL   __local_check__r
   ROL   __local_check__0
   ROL   __local_check__1
   ROL
   STA   __local_check__2
   LDA   __local_check__3
   CLC
   ADC   __local_check__r
   STA   HARGS+4
   LDA   #$00
   ADC   __local_check__0
   STA   HARGS+5
   LDA   #$00
   ADC   __local_check__1
   STA   HARGS+6
   LDA   #$00
   ADC   __local_check__2
   STA   HARGS+7
   LDA   #$00
   STA   HARGS
   LDY   #$00
   STY   HARGS+1
   STY   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+12
   ORA   HARGS+13
   ORA   HARGS+14
   ORA   HARGS+15
   BEQ   .if_end@21
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@21:
   LDA   v2
   BMI   .sx_neg@34
   LDA   #$00
   BEQ   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   TAY
   LDA   v2
   EOR   #$FF
   STA   __local_check__2
   TYA
   EOR   #$FF
   STA   __local_check__1
   LDA   v0
   ORA   v0+1
   BEQ   .or_end@23
.or_true@22:
   LDA   #$01
.or_end@23:
   STA   __local_check__0
   LDA   __local_check__2
   SEC
   SBC   __local_check__0
   STA   __local_check__2
   BCS   .carry_inc@1
   DEC   __local_check__1
.carry_inc@1:
   LDA   v5
   BMI   .sx_neg@36
   LDA   #$00
   BEQ   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   STA   __local_check__0
   LDA   v5
   CLC
   ADC   #$7F
   STA   __local_check__r
   BCC   .carry_inc@0
   INC   __local_check__0
.carry_inc@0:
   LDA   __local_check__2
   CLC
   SBC   __local_check__r
   LDA   __local_check__1
   SBC   __local_check__0
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@24
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@24:
   LDA   v1
   CMP   #$4D
   BEQ   .if_end@25
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@25:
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
   DC.B  $7B

v3:
   DC.W  $8000

v4:
   DC.L  $00000001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   v5
   LDA   #$4D
   STA   v1
   RTS
