SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_check__v2_0	EQU	$82
__zpabi_check__v2_1	EQU	$83
__zpabi_check__v2_2	EQU	$84
__zpabi_check__v2_3	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_check__v4_2	EQU	$8A
__zpabi_check__v4_3	EQU	$8B
__local_check__fail	EQU	$8D
__local_check__0	EQU	$8E
__local_check__1	EQU	$8F
__local_check__2	EQU	$90
__local_check__3	EQU	$91
__local_check__4	EQU	$92
__local_check__5	EQU	$93
__local_check__6	EQU	$94
__local_check__7	EQU	$95
__local_check__15	EQU	$9D
__local_check__16	EQU	$9E
__local_check__v5	EQU	$9F
__local_check__v0	EQU	$A0

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__15,__local_check__16,__local_check__v5,__local_check__v0 indirect=false in_cycle=false param_regs=A,,,,,,,,,,,,,Y
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=2
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   LDA   #$06
   STA   __zpabi_check__v4_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v4_3
   LDY   #$0C

check:
   SUBROUTINE

   STA   __local_check__v0
   STY   __local_check__v5
   LDA   __zpabi_check__v4_3
   BNE   .jcmp_skip@0
   LDA   __zpabi_check__v4_2
   BNE   .jcmp_skip@0
   LDA   __zpabi_check__v4_1
   BNE   .jcmp_skip@0
   LDA   __zpabi_check__v4_0
   CMP   #$06
   BNE   .jcmp_skip@0
   LDA   #$00
   BEQ   .if_end@0
.jcmp_skip@0:
   LDA   #$01
.if_end@0:
   STA   __local_check__fail
   LDY   #$00
   LDA   __zpabi_check__v1_1
   AND   __zpabi_check__v3_1
   ASL
   TYA
   ROL
   EOR   #$01
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@2
.shift_loop@1:
   LSR
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   ORA   #$00
   BEQ   .if_end@1
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@1:
   LDA   __local_check__v0
   BEQ   .if_end@2
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@2:
   LDA   __local_check__v5
   BMI   .sx_neg@3
   TYA
   JMP   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   __local_check__16
   LDA   __local_check__v5
   BMI   .sx_neg@5
   TYA
   JMP   .sx_done@6
.sx_neg@5:
   LDA   #$FF
.sx_done@6:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v2_0
   CLC
   SBC   __local_check__v5
   LDA   __zpabi_check__v2_1
   SBC   __local_check__2
   LDA   __zpabi_check__v2_2
   SBC   __local_check__1
   LDA   __zpabi_check__v2_3
   SBC   __local_check__0
   TYA
   ROL
   STA   __local_check__7
   LDX   #$00
   LDA   #$FE
   EOR   __local_check__7
   STA   __local_check__15
   LDA   #$01
   CLC
   ADC   __local_check__v5
   STA   __local_check__1
   TXA
   ADC   __local_check__16
   STA   __local_check__0
   SEC
   TXA
   SBC   __local_check__1
   STA   __local_check__7
   TXA
   SBC   __local_check__0
   STA   __local_check__6
   BMI   .sx_neg@7
   TXA
   JMP   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   AND   #$3F
   STA   __local_check__0
   LDA   #$3F
   CMP   __local_check__0
   BNE   .if_end@3
   LDA   #$FF
   CMP   __local_check__1
   BNE   .if_end@3
   CMP   __local_check__2
   BNE   .if_end@3
   CMP   __local_check__3
   BNE   .if_end@3
   CMP   __local_check__4
   BNE   .if_end@3
   CMP   __local_check__5
   BNE   .if_end@3
   CMP   __local_check__6
   BNE   .if_end@3
   LDA   __local_check__15
   CMP   __local_check__7
   BNE   .if_end@3
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@3:
   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   BEQ   .if_end@4
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@4:
   LDA   __local_check__v0
   CMP   #$80
   BEQ   .cmp_true@12
   TXA
   JMP   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   STA   __local_check__2
   LDA   __zpabi_check__v1_0
   CMP   __local_check__v0
   LDA   __zpabi_check__v1_1
   SBC   #$00
   BVC   .cmp_novf@14
   EOR   #$80
.cmp_novf@14:
   ASL
   TXA
   ROL
   STA   __local_check__1
   LDA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_0
   BEQ   .cmp_end@15
   LDA   #$01
.cmp_end@15:
   AND   __local_check__1
   STA   HARGS
   LDA   __local_check__2
   CLC
   SBC   #$00
   TXA
   ROL
   JSR   umul8x8
   ORA   HARGS+1
   BEQ   .if_end@6
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@6:
   LDA   __local_check__v0
   BEQ   .if_end@7
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@7:
   TYA
   TAX
   LDA   __local_check__fail
   RTS
