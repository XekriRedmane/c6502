SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_check__v2_2	EQU	$82
__zpabi_check__v2_3	EQU	$83
__zpabi_check__v3	EQU	$84
__zpabi_check__v4	EQU	$85
__zpabi_check__v5_0	EQU	$86
__zpabi_check__v5_1	EQU	$87
__zpabi_check__v5_2	EQU	$88
__zpabi_check__v5_3	EQU	$89
__local_check__fail_1	EQU	$8B
__local_check__fail_0	EQU	$8C
__local_check__0	EQU	$8D
__local_check__1	EQU	$8E
__local_check__2	EQU	$8F
__local_check__3	EQU	$90
__local_check__4	EQU	$91
__local_check__5	EQU	$92
__local_check__6	EQU	$93
__local_check__7	EQU	$94
__local_check__8	EQU	$95
__local_check__9	EQU	$96
__local_check__v1	EQU	$97
__local_check__v0_1	EQU	$98
__local_check__v0_0	EQU	$99

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__v1,__local_check__v0_1,__local_check__v0_0,__local_check__10 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v2_0
   STA   HARGS+4
   LDA   __zpabi_check__v2_1
   STA   HARGS+5
   LDA   __zpabi_check__v2_2
   STA   HARGS+6
   LDA   __zpabi_check__v2_3
   STA   HARGS+7
   RTS

main:
   SUBROUTINE

   LDA   #$80
   STA   __zpabi_check__v2_3
   LDA   #$FF
   STA   __zpabi_check__v3
   LDA   #$96
   STA   __zpabi_check__v4
   LDA   #$0B
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDX   #$C4
   LDY   #$80
   LDA   #$BB

check:
   SUBROUTINE

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v1
   LDA   __zpabi_check__v3
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__9
   LDA   __zpabi_check__v3
   BMI   .sx_neg@2
   LDA   #$00
   BEQ   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   STA   __local_check__0
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   #$00
   CLC
   SBC   __zpabi_check__v3
   LDA   #$80
   SBC   __local_check__0
   LDA   #$00
   SBC   __local_check__fail_0
   LDA   #$00
   SBC   __local_check__fail_1
   LDA   #$00
   ROL
   ORA   __zpabi_check__v3
   TAY
   LDA   __local_check__v0_0
   EOR   #$FE
   STA   __local_check__fail_0
   TXA
   EOR   #$FF
   STA   __local_check__fail_1
   TYA
   CMP   __local_check__fail_0
   LDA   __local_check__9
   SBC   __local_check__fail_1
   LDA   #$00
   ROL
   CMP   #$01
   BNE   .check@ssa_block@1
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@0
.check@ssa_block@1:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@0:
   STA   __local_check__fail_1
   LDA   __zpabi_check__v4
   BMI   .sx_neg@4
   LDA   #$00
   BEQ   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   TAY
   LDA   __zpabi_check__v3
   CMP   #$02
   LDA   __local_check__9
   SBC   #$00
   LDA   #$00
   ROL
   STA   __local_check__1
   LDA   __zpabi_check__v4
   CMP   __local_check__v1
   TYA
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   LDX   __local_check__1
   STX   HARGS
   JSR   umul8x8
   TAY
   SEC
   LDA   #$00
   SBC   __zpabi_check__v5_0
   STA   __local_check__3
   LDA   #$00
   SBC   __zpabi_check__v5_1
   STA   __local_check__2
   LDA   #$00
   SBC   __zpabi_check__v5_2
   STA   __local_check__1
   LDA   #$00
   SBC   __zpabi_check__v5_3
   STA   __local_check__0
   LDA   HARGS+1
   EOR   __local_check__3
   STA   __local_check__3
   TYA
   EOR   __local_check__2
   STA   __local_check__2
   LDA   #$00
   EOR   __local_check__1
   STA   __local_check__1
   LDA   #$00
   EOR   __local_check__0
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__1
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@7
   LDA   __local_check__3
   CMP   #$F4
   BEQ   .if_end@1
.jcmp_skip@7:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
.if_end@1:
   LDA   __zpabi_check__v4
   BMI   .sx_neg@8
   LDA   #$00
   BEQ   .sx_done@9
.sx_neg@8:
   LDA   #$FF
.sx_done@9:
   STA   __local_check__8
   STA   __local_check__7
   STA   __local_check__6
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   LDA   __zpabi_check__v4
   STA   HARGS
   JSR   check@run0
   JSR   mul32
   SEC
   LDA   #$00
   SBC   HARGS+8
   TAY
   LDA   #$00
   SBC   HARGS+9
   STA   __local_check__2
   LDA   #$00
   SBC   HARGS+10
   STA   __local_check__1
   LDA   #$00
   SBC   HARGS+11
   STA   __local_check__0
   TYA
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@2
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@2:
   LDA   __local_check__v0_0
   EOR   #$FF
   STA   __local_check__5
   LDA   __local_check__v0_1
   EOR   #$FF
   STA   __local_check__4
   LDA   __local_check__v0_0
   CLC
   ADC   #$7F
   STA   __local_check__3
   LDA   __local_check__v0_1
   ADC   #$00
   STA   __local_check__2
   LDA   #$00
   ADC   #$00
   STA   __local_check__1
   LDA   #$00
   ADC   #$00
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@11
   CMP   __local_check__1
   BNE   .cmp_end@11
   LDA   __local_check__4
   CMP   __local_check__2
   BNE   .thread@0
   LDA   __local_check__5
   CMP   __local_check__3
   BEQ   .cmp_true@10
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   STA   __local_check__4
   LDA   __local_check__v1
   SEC
   SBC   __zpabi_check__v3
   STA   __local_check__1
   LDA   #$00
   SBC   __local_check__9
   STA   __local_check__0
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   HARGS+2
   STA   HARGS+3
   LDA   __local_check__1
   STA   HARGS
   LDA   __local_check__0
   STA   HARGS+1
   LDA   __zpabi_check__v5_0
   STA   HARGS+4
   LDA   __zpabi_check__v5_1
   STA   HARGS+5
   LDA   __zpabi_check__v5_2
   STA   HARGS+6
   LDA   __zpabi_check__v5_3
   STA   HARGS+7
   JSR   sdivmod32
   LDA   __local_check__4
   CMP   HARGS+12
   LDA   #$00
   SBC   HARGS+13
   LDA   #$00
   SBC   HARGS+14
   LDA   #$00
   SBC   HARGS+15
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   ASL
   LDA   #$00
   ROL
   CMP   #$01
   BEQ   .if_end@3
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@3:
   LDA   __zpabi_check__v4
   STA   HARGS
   LDA   __local_check__8
   STA   HARGS+1
   LDA   __local_check__7
   STA   HARGS+2
   LDA   __local_check__6
   STA   HARGS+3
   JSR   check@run0
   JSR   udivmod32
   LDA   HARGS+15
   CMP   #$7F
   BNE   .jcmp_skip@16
   LDA   HARGS+14
   CMP   #$FF
   BNE   .jcmp_skip@16
   LDA   HARGS+13
   CMP   #$FF
   BNE   .jcmp_skip@16
   LDA   HARGS+12
   CMP   #$96
   BEQ   .if_end@4
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@4:
   LDA   __local_check__v1
   CMP   #$80
   BEQ   .if_end@5
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@5:
   LDA   __local_check__v0_1
   CMP   #$C4
   BNE   .jcmp_skip@17
   LDA   __local_check__v0_0
   CMP   #$BB
   BEQ   .if_end@7
.jcmp_skip@17:
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@7:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS
