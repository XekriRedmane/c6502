SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v3	EQU	$80
__zpabi_ckd__v3	EQU	$80
__zpabi_check__v4_0	EQU	$81
__zpabi_ckd__v4_0	EQU	$81
__zpabi_check__v4_1	EQU	$82
__zpabi_ckd__v4_1	EQU	$82
__zpabi_check__v5_0	EQU	$83
__zpabi_ckd__v5_0	EQU	$83
__zpabi_check__v5_1	EQU	$84
__zpabi_ckd__v5_1	EQU	$84
__local_main__2	EQU	$87
__local_main__3	EQU	$88
__local_check__fail	EQU	$89
__local_ckd__fail_1	EQU	$89
__local_check__v2	EQU	$8A
__local_check__0	EQU	$8B
__local_ckd__v0	EQU	$8B
__local_check__2	EQU	$8D
__local_check__v1	EQU	$8E
__local_ckd8__0	EQU	$8E
__local_check__v0	EQU	$8F
__local_ckd11__v3	EQU	$8F
__local_ckd8__v2	EQU	$8F
__local_ckd9__0	EQU	$8F
__local_ckd11__1	EQU	$90
__local_ckd9__1	EQU	$90
__local_ckd11__2	EQU	$91
__local_ckd11__3	EQU	$92
__local_ckd11__4	EQU	$93
__local_ckd11__5	EQU	$94
__local_ckd11__6	EQU	$95
__local_ckd11__7	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail,__local_check__v2,__local_check__0,__local_check__1,__local_check__2,__local_check__v1,__local_check__v0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,
; def ckd params=__zpabi_ckd__v0,__zpabi_ckd__v1,__zpabi_ckd__v2,__zpabi_ckd__v3,__zpabi_ckd__v4_0,__zpabi_ckd__v4_1,__zpabi_ckd__v5_0,__zpabi_ckd__v5_1 locals=__local_ckd__fail_1,__local_ckd__fail_0,__local_ckd__v0,__local_ckd__0,__local_ckd__1 indirect=false in_cycle=false param_regs=A,X,Y,,,,,
; def ckd10 params= locals= indirect=false in_cycle=false
; def ckd11 params=__zpabi_ckd11__v3 locals=__local_ckd11__0,__local_ckd11__v3,__local_ckd11__1,__local_ckd11__2,__local_ckd11__3,__local_ckd11__4,__local_ckd11__5,__local_ckd11__6,__local_ckd11__7 indirect=false in_cycle=false param_regs=A
; def ckd8 params=__zpabi_ckd8__v2 locals=__local_ckd8__0,__local_ckd8__v2,__local_ckd8__1,__local_ckd8__2 indirect=false in_cycle=false param_regs=A
; def ckd9 params=__zpabi_ckd9__v0 locals=__local_ckd9__v0,__local_ckd9__0,__local_ckd9__1 indirect=false in_cycle=false param_regs=A
; def main params= locals=__local_main__0,__local_main__1,__local_main__2,__local_main__3 indirect=false in_cycle=false
; call ckd -> ckd10
; call ckd -> ckd11
; call ckd -> ckd8
; call ckd -> ckd9
; call main -> check
; call main -> ckd
; item ckd8 section=.text local=false zero=false
; item ckd9 section=.text local=false zero=false
; item ckd10 section=.text local=false zero=false
; item ckd11 section=.text local=false zero=false
; item ckd11@run0 section=.text local=true zero=false
; item ckd section=.text local=false zero=false
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=20
; @zp-link-meta-end

ckd8:
   SUBROUTINE

   STA   __local_ckd8__v2
   SEC
   SBC   #$12
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   CLC
   ADC   #$0C
   STA   __local_ckd8__0
   LDA   __local_ckd8__v2
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   HARGS+5
   LDA   __local_ckd8__0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDY   #$00
   STY   HARGS+2
   STY   HARGS+3
   STY   HARGS+6
   STA   HARGS+7
   LDA   __local_ckd8__v2
   STA   HARGS+4
   JSR   mul32
   SEC
   LDA   HARGS+9
   SBC   #$80
   LDA   HARGS+10
   SBC   #$00
   LDA   HARGS+11
   SBC   #$00
   BCS   .or_true@0
   LDA   HARGS+9
   BNE   .or_true@0
   LDA   HARGS+8
   CMP   #$0C
   BNE   .or_true@0
   LDA   #$00
   TAX
   RTS
.or_true@0:
   LDA   #$01
   LDX   #$00
   RTS

ckd9:
   SUBROUTINE

   CMP   #$09
   LDA   #$03
   ADC   #$00
   SEC
   SBC   #$11
   STA   __local_ckd9__1
   LDA   #$00
   SBC   #$00
   STA   __local_ckd9__0
   LDA   #$00
   ROL
   EOR   #$01
   CMP   #$01
   BNE   .or_true@2
   LDA   __local_ckd9__0
   CMP   #$FF
   BNE   .or_true@2
   LDA   __local_ckd9__1
   CMP   #$F3
   BNE   .or_true@2
   LDA   #$00
   TAX
   RTS
.or_true@2:
   LDA   #$01
   LDX   #$00
   RTS

ckd10:
   SUBROUTINE

   LDX   #$00
   TXA
   RTS

ckd11:
   SUBROUTINE

   CMP   #$01
   ADC   #$12
   STA   __local_ckd11__7
   JSR   ckd11@run0
   STA   __local_ckd11__6
   JSR   ckd11@run0
   STA   __local_ckd11__5
   JSR   ckd11@run0
   STA   __local_ckd11__4
   JSR   ckd11@run0
   STA   __local_ckd11__3
   JSR   ckd11@run0
   STA   __local_ckd11__2
   JSR   ckd11@run0
   STA   __local_ckd11__1
   JSR   ckd11@run0
   STA   __local_ckd11__v3
   BVC   .vthread@0
   LDA   #$01
   BNE   .vthread@1
.vthread@0:
   LDA   __local_ckd11__v3
   BNE   .or_true@6
   LDA   __local_ckd11__1
   BNE   .or_true@6
   LDA   __local_ckd11__2
   BNE   .or_true@6
   LDA   __local_ckd11__3
   BNE   .or_true@6
   LDA   __local_ckd11__4
   BNE   .or_true@6
   LDA   __local_ckd11__5
   BNE   .or_true@6
   LDA   __local_ckd11__6
   BNE   .or_true@6
   LDA   __local_ckd11__7
   CMP   #$79
   BNE   .or_true@6
   LDA   #$00
   TAX
   RTS
.or_true@6:
   LDA   #$01
.vthread@1:
   LDX   #$00
   RTS

ckd11@run0:
   SUBROUTINE

   LDA   #$00
   ADC   #$00
   RTS

ckd:
   SUBROUTINE

   STA   __local_ckd__v0
   TYA
   JSR   ckd8
   STX   __local_ckd__fail_1
   ORA   __local_ckd__fail_1
   BEQ   .if_end@8
.ckd@ssa_block@1:
   LDA   #$01
.if_end@8:
   STA   __local_ckd__fail_1
   LDA   __local_ckd__v0
   JSR   ckd9
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@9
   LDA   __local_ckd__fail_1
   ORA   #$02
   STA   __local_ckd__fail_1
.if_end@9:
   JSR   ckd10
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
   BEQ   .if_end@10
   LDA   __local_ckd__fail_1
   ORA   #$04
   STA   __local_ckd__fail_1
.if_end@10:
   LDA   __zpabi_ckd__v3
   JSR   ckd11
   STX   __local_ckd__v0
   ORA   __local_ckd__v0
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
   STX   __local_check__v1
   CMP   #$FF
   BNE   .check@ssa_block@1
   LDA   #$00
   BEQ   .if_end@12
.check@ssa_block@1:
   LDA   #$01
.if_end@12:
   STA   __local_check__fail
   LDX   #$00
   CPY   #$01
   BEQ   .if_end@16
   ORA   #$04
   STA   __local_check__fail
.if_end@16:
   LDA   __local_check__v1
   CMP   #$31
   BEQ   .if_end@17
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@17:
   LDA   __zpabi_check__v3
   CMP   #$66
   BEQ   .if_end@18
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@18:
   TXA
   SEC
   SBC   __local_check__v0
   STA   __local_check__0
   TXA
   SBC   #$00
   STA   __local_check__v2
   TXA
   AND   __local_check__0
   STA   __local_check__0
   TXA
   AND   __local_check__v2
   STA   __local_check__v2
   LDA   __zpabi_check__v4_0
   AND   __local_check__0
   STA   __local_check__2
   LDA   __zpabi_check__v4_1
   AND   __local_check__v2
   ORA   __local_check__2
   BEQ   .if_end@19
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@19:
   LDA   __zpabi_check__v4_1
   ORA   __zpabi_check__v4_0
   BEQ   .cmp_true@5
   TXA
   JMP   .cmp_end@4
.cmp_true@5:
   LDA   #$01
.cmp_end@4:
   EOR   __local_check__v1
   CMP   #$31
   BEQ   .if_end@20
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@20:
   LDA   __local_check__v0
   CMP   #$FF
   BEQ   .if_end@21
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@21:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$66
   STA   __zpabi_check__v3
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v5_0
   STA   __zpabi_check__v5_1
   LDX   #$31
   LDY   #$01
   JSR   check
   STA   __local_main__3
   STX   __local_main__2
   LDA   #$66
   STA   __zpabi_ckd__v3
   LDA   #$FF
   STA   __zpabi_ckd__v4_0
   STA   __zpabi_ckd__v4_1
   STA   __zpabi_ckd__v5_0
   STA   __zpabi_ckd__v5_1
   LDX   #$31
   LDY   #$01
   JSR   ckd
   ORA   __local_main__3
   TAY
   TXA
   ORA   __local_main__2
   TAX
   TYA
   RTS
