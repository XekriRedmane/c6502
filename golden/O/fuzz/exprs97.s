SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v3_0	EQU	$80
__zpabi_ckd__v3_0	EQU	$80
__zpabi_check__v3_1	EQU	$81
__zpabi_ckd__v3_1	EQU	$81
__zpabi_check__v4_0	EQU	$82
__zpabi_ckd__v5	EQU	$82
__zpabi_check__v4_1	EQU	$83
__zpabi_ckd10__v4_0	EQU	$83
__zpabi_ckd8__v4_0	EQU	$83
__zpabi_ckd9__v4_0	EQU	$83
__zpabi_ckd__v4_0	EQU	$83
__zpabi_check__v4_2	EQU	$84
__zpabi_ckd10__v4_1	EQU	$84
__zpabi_ckd8__v4_1	EQU	$84
__zpabi_ckd9__v4_1	EQU	$84
__zpabi_ckd__v4_1	EQU	$84
__zpabi_check__v4_3	EQU	$85
__zpabi_ckd10__v4_2	EQU	$85
__zpabi_ckd8__v4_2	EQU	$85
__zpabi_ckd9__v4_2	EQU	$85
__zpabi_ckd__v4_2	EQU	$85
__zpabi_check__v5	EQU	$86
__zpabi_ckd10__v4_3	EQU	$86
__zpabi_ckd8__v4_3	EQU	$86
__zpabi_ckd9__v4_3	EQU	$86
__zpabi_ckd__v4_3	EQU	$86
__local_main__2	EQU	$89
__local_main__3	EQU	$8A
__local_check__fail	EQU	$8B
__local_ckd__fail_1	EQU	$8B
__local_check__1	EQU	$8D
__local_ckd__0	EQU	$8D
__local_check__v1	EQU	$8E
__local_check__v0	EQU	$8F
__local_ckd__v2	EQU	$8F
__local_ckd10__0	EQU	$90
__local_ckd11__0	EQU	$90
__local_ckd11__1	EQU	$91
__local_ckd9__1	EQU	$91
__local_ckd10__1	EQU	$92
__local_ckd11__2	EQU	$92
__local_ckd8__1	EQU	$92
__local_ckd9__2	EQU	$92
__local_ckd11__v5	EQU	$93
__local_ckd8__2	EQU	$93
__local_ckd8__r	EQU	$94
__local_ckd10__r	EQU	$95
__local_ckd9__r	EQU	$95
__local_ckd11__r	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__v1,__local_check__v0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3_0,__zpabi_ckd__v3_1,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3,__zpabi_ckd__v5 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__0,__local_ckd__1,__local_ckd__v2 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,
; def ckd10 params=__zpabi_ckd10__v2,__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 locals=__local_ckd10__0,__local_ckd10__v2,__local_ckd10__1,__local_ckd10__2,__local_ckd10__3,__local_ckd10__r,__local_ckd10__5,__local_ckd10__6,__local_ckd10__7,__local_ckd10__8,__local_ckd10__9,__local_ckd10__10,__local_ckd10__11 indirect=false in_cycle=false param_regs=A,,,,
; def ckd11 params=__zpabi_ckd11__v5 locals=__local_ckd11__0,__local_ckd11__1,__local_ckd11__2,__local_ckd11__v5,__local_ckd11__3,__local_ckd11__4,__local_ckd11__r,__local_ckd11__6,__local_ckd11__7,__local_ckd11__8 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v0,__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 locals=__local_ckd8__0,__local_ckd8__v0,__local_ckd8__1,__local_ckd8__2,__local_ckd8__r,__local_ckd8__4 indirect=false in_cycle=false param_regs=A,,,,
; def ckd9 params=__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 locals=__local_ckd9__0,__local_ckd9__1,__local_ckd9__2,__local_ckd9__3,__local_ckd9__4,__local_ckd9__r,__local_ckd9__6 indirect=false in_cycle=false
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; share member=ckd:__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v4_2,__zpabi_ckd__v4_3 member=ckd10:__zpabi_ckd10__v4_0,__zpabi_ckd10__v4_1,__zpabi_ckd10__v4_2,__zpabi_ckd10__v4_3 member=ckd8:__zpabi_ckd8__v4_0,__zpabi_ckd8__v4_1,__zpabi_ckd8__v4_2,__zpabi_ckd8__v4_3 member=ckd9:__zpabi_ckd9__v4_0,__zpabi_ckd9__v4_1,__zpabi_ckd9__v4_2,__zpabi_ckd9__v4_3 live=ckd:ckd8,ckd9 forward=ckd>ckd10 forward=ckd>ckd8 forward=ckd>ckd9
; item ckd8 section=.text local=false zero=false into=ckd8@tail0
; item ckd8@tail0 section=.text local=true zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd10@run0 section=.text local=true zero=false
; item ckd11 section=.text local=false zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=4
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   TAY
   LDA   #<__local_ckd8__r
   STA   __local_ckd8__1
   LDA   #>__local_ckd8__r
   STA   __local_ckd8__2
   LDA   __zpabi_ckd8__v4_0
   CMP   #$01
   LDA   __zpabi_ckd8__v4_1
   SBC   #$00
   LDA   __zpabi_ckd8__v4_2
   SBC   #$00
   LDA   __zpabi_ckd8__v4_3
   SBC   #$00
   LDA   #$12
   ADC   #$00
   STA   HARGS
   TYA
   JSR   umul8x8
   LDY   #$01
   STA   (__local_ckd8__1),Y
   LDA   HARGS+1
   DEY
   STA   (__local_ckd8__1),Y
   LDA   __local_ckd8__r+1
   CMP   #$09
   BNE   .or_true@0
   LDA   __local_ckd8__r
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

   LDA   __zpabi_ckd9__v4_0
   CMP   #$11
   LDA   __zpabi_ckd9__v4_1
   SBC   #$00
   LDA   __zpabi_ckd9__v4_2
   SBC   #$00
   LDA   __zpabi_ckd9__v4_3
   SBC   #$00
   LDA   #$0A
   ADC   #$00
   CLC
   ADC   __zpabi_ckd9__v4_0
   STA   __local_ckd9__2
   LDA   __zpabi_ckd9__v4_1
   ADC   #$00
   STA   __local_ckd9__1
   LDA   #$00
   BVC   .ckd_novf@0
   LDA   #$01
.ckd_novf@0:
   TAY
   LDA   __local_ckd9__1
   STA   __local_ckd9__r+1
   TYA
   BNE   .or_true@2
   LDA   __local_ckd9__r+1
   BNE   .or_true@2
   LDA   __local_ckd9__2
   CMP   #$0A
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   JMP   ckd8@tail0

ckd10:
   SUBROUTINE

   TAY
   LDA   __zpabi_ckd10__v4_0
   CMP   #$04
   LDA   __zpabi_ckd10__v4_1
   SBC   #$00
   LDA   __zpabi_ckd10__v4_2
   SBC   #$00
   LDA   __zpabi_ckd10__v4_3
   SBC   #$00
   LDA   #$03
   ADC   #$00
   STA   __local_ckd10__1
   TYA
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$01
   STA   __local_ckd10__0
   LDA   __local_ckd10__1
   CMP   __local_ckd10__0
   JSR   ckd10@run0
   SBC   #$00
   JSR   ckd10@run0
   ROL
   EOR   #$01
   TAX
   LDA   __local_ckd10__1
   SEC
   SBC   __local_ckd10__0
   STA   __local_ckd10__r
   LDY   #$00
   TXA
   BNE   .or_true@4
   TYA
   BNE   .or_true@4
   LDA   __local_ckd10__r
   CMP   #$01
   BNE   .or_true@4
   TYA
   LDX   #$00
   RTS
.or_true@4:
   JMP   ckd8@tail0

ckd10@run0:
   SUBROUTINE

   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   #$00
   LDA   #$00
   RTS

ckd11:
   SUBROUTINE

   STA   __local_ckd11__v5
   ORA   #$00
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_ckd11__2
   STA   __local_ckd11__1
   STA   __local_ckd11__0
   LDA   #$CB
   CLC
   ADC   __local_ckd11__v5
   STA   __local_ckd11__v5
   LDA   #$79
   ADC   __local_ckd11__2
   STA   __local_ckd11__2
   LDA   #$3F
   ADC   __local_ckd11__1
   STA   __local_ckd11__1
   LDA   #$AA
   ADC   __local_ckd11__0
   STA   __local_ckd11__0
   LDA   __local_ckd11__2
   STA   __local_ckd11__r+1
   LDA   __local_ckd11__1
   STA   __local_ckd11__r+2
   LDA   __local_ckd11__0
   STA   __local_ckd11__r+3
   LDA   __local_ckd11__v5
   CLC
   SBC   #$FF
   LDA   __local_ckd11__2
   SBC   #$FF
   LDA   __local_ckd11__1
   SBC   #$FF
   LDA   __local_ckd11__0
   SBC   #$7F
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .or_true@6
   LDA   __local_ckd11__r+3
   CMP   #$AA
   BNE   .or_true@6
   LDA   __local_ckd11__r+2
   CMP   #$3F
   BNE   .or_true@6
   LDA   __local_ckd11__r+1
   CMP   #$79
   BNE   .or_true@6
   LDA   __local_ckd11__v5
   CMP   #$D0
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   JMP   ckd8@tail0

ckd:
   SUBROUTINE

   STY   __local_ckd__v2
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
   LDA   __local_ckd__v2
   JSR   ckd10
   STX   __local_ckd__0
   ORA   __local_ckd__0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v5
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

   STA   __local_check__v0
   TXA
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   TAY
   PHA
   CPX   __zpabi_check__v4_0
   SBC   __zpabi_check__v4_1
   TYA
   SBC   __zpabi_check__v4_2
   PLA
   SBC   __zpabi_check__v4_3
   LDA   #$00
   ROL
   STA   __local_check__fail
   LDA   __zpabi_check__v3_0
   CMP   __local_check__v0
   LDA   __zpabi_check__v3_1
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   STA   HARGS
   LDA   __local_check__fail
   STA   HARGS+1
   JSR   udivmod8
   LDA   HARGS+3
   BEQ   .if_end@19
.check@ssa_block@8:
   LDA   #$08
.if_end@19:
   STA   __local_check__fail
   LDX   #$00
   LDA   __local_check__v0
   CMP   #$80
   BEQ   .if_end@20
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@20:
   LDA   __zpabi_check__v5
   BMI   .sx_neg@6
   TXA
   JMP   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__v1
   SEC
   TXA
   SBC   __zpabi_check__v5
   TAY
   TXA
   SBC   __local_check__v1
   PHA
   TYA
   CLC
   ADC   __zpabi_check__v3_0
   STA   __local_check__1
   PLA
   ADC   __zpabi_check__v3_1
   CMP   #$5E
   BNE   .jcmp_skip@8
   LDA   __local_check__1
   CMP   #$38
   BEQ   .if_end@21
.jcmp_skip@8:
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@21:
   LDA   __zpabi_check__v3_0
   CMP   #$45
   LDA   __zpabi_check__v3_1
   SBC   #$23
   TXA
   ROL
   CMP   #$01
   BNE   .cmp_true@9
   TXA
   JMP   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   AND   __zpabi_check__v5
   BEQ   .if_end@22
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@22:
   LDA   __zpabi_check__v3_1
   CMP   #$5E
   BNE   .jcmp_skip@11
   LDA   __zpabi_check__v3_0
   CMP   #$3D
   BEQ   .if_end@23
.jcmp_skip@11:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@23:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$3D
   STA   __zpabi_check__v3_0
   LDA   #$5E
   STA   __zpabi_check__v3_1
   LDA   #$00
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDA   #$05
   STA   __zpabi_check__v5
   LDX   #$01
   LDY   #$00
   LDA   #$80
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$3D
   STA   __zpabi_ckd__v3_0
   LDA   #$5E
   STA   __zpabi_ckd__v3_1
   LDA   #$00
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v4_2
   STA   __zpabi_ckd__v4_3
   LDA   #$05
   STA   __zpabi_ckd__v5
   LDX   #$01
   LDY   #$00
   LDA   #$80
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
