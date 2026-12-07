SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v1_0	EQU	$80
__zpabi_check__v1_1	EQU	$81
__zpabi_check__v1_2	EQU	$82
__zpabi_check__v1_3	EQU	$83
__zpabi_check__v2_0	EQU	$84
__zpabi_check__v2_1	EQU	$85
__zpabi_check__v4	EQU	$86
__zpabi_check__v5_0	EQU	$87
__zpabi_check__v5_1	EQU	$88
__local_check__fail_1	EQU	$8A
__local_check__fail_0	EQU	$8B
__local_check__0	EQU	$8C
__local_check__1	EQU	$8D
__local_check__2	EQU	$8E
__local_check__3	EQU	$8F
__local_check__4	EQU	$90
__local_check__5	EQU	$91
__local_check__6	EQU	$92
__local_check__7	EQU	$93
__local_check__8	EQU	$94
__local_check__9	EQU	$95
__local_check__10	EQU	$96
__local_check__11	EQU	$97
__local_check__v3	EQU	$98
__local_check__v0_1	EQU	$99
__local_check__v0_0	EQU	$9A

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__v3,__local_check__v0_1,__local_check__v0_0,__local_check__12,__local_check__13,__local_check__14,__local_check__15,__local_check__16 indirect=false in_cycle=false param_regs=A,X,,,,,,,Y,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=22
; @zp-link-meta-end

check:
   SUBROUTINE

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   LDA   __zpabi_check__v4
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__3
   LDA   #$00
   BPL   .sx_done@2
   LDA   #$FF
.sx_done@2:
   STA   __local_check__11
   STA   __local_check__10
   STA   __local_check__9
   STA   __local_check__8
   STA   __local_check__7
   LDA   __zpabi_check__v5_0
   STA   __local_check__5
   LDA   __zpabi_check__v5_1
   STA   __local_check__6
   LDX   __zpabi_check__v2_0
   BEQ   .shift_done@4
.shift_loop@3:
   LDA   __local_check__6
   ASL
   ROR   __local_check__6
   ROR   __local_check__5
   DEX
   BNE   .shift_loop@3
.shift_done@4:
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@6
.shift_loop@5:
   LDA   __local_check__6
   ASL
   ROR   __local_check__6
   ROR   __local_check__5
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   __local_check__6
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   STA   __local_check__fail_0
   STA   __local_check__fail_1
   LDA   __local_check__3
   SEC
   SBC   __local_check__5
   STA   __local_check__4
   LDA   #$00
   SBC   __local_check__6
   STA   __local_check__3
   LDA   __local_check__11
   SBC   __local_check__2
   STA   __local_check__2
   LDA   __local_check__10
   SBC   __local_check__1
   STA   __local_check__1
   LDA   __local_check__9
   SBC   __local_check__0
   STA   __local_check__0
   LDA   __local_check__8
   SBC   __local_check__fail_0
   STA   __local_check__fail_0
   LDA   __local_check__7
   SBC   __local_check__fail_1
   AND   #$0F
   EOR   #$08
   SEC
   SBC   #$08
   BNE   .jcmp_skip@9
   LDA   __local_check__fail_0
   BNE   .jcmp_skip@9
   LDA   __local_check__0
   BNE   .jcmp_skip@9
   LDA   __local_check__1
   BNE   .jcmp_skip@9
   LDA   __local_check__2
   BNE   .jcmp_skip@9
   LDA   __local_check__3
   BNE   .jcmp_skip@9
   LDA   __local_check__4
   CMP   #$01
   BNE   .jcmp_skip@9
   LDA   #$00
   STA   __local_check__fail_0
   BEQ   .if_end@0
.jcmp_skip@9:
   LDA   #$01
   STA   __local_check__fail_0
   LDA   #$00
.if_end@0:
   STA   __local_check__fail_1
   LDA   __local_check__v0_1
   BNE   .jcmp_skip@10
   LDA   __local_check__v0_0
   CMP   #$01
   BEQ   .if_end@1
.jcmp_skip@10:
   LDA   __local_check__fail_0
   ORA   #$02
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@1:
   LDA   __zpabi_check__v5_0
   ORA   __zpabi_check__v5_1
   BEQ   .and_false@2
   LDA   #$01
   STA   __local_check__9
   LDA   #$00
   BEQ   .and_end@3
.and_false@2:
   LDA   #$00
   STA   __local_check__9
.and_end@3:
   STA   __local_check__8
   TYA
   BMI   .sx_neg@11
   LDA   #$00
   BEQ   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   STA   __local_check__10
   TYA
   ORA   __zpabi_check__v2_0
   STA   HARGS
   LDA   __local_check__10
   ORA   __zpabi_check__v2_1
   STA   HARGS+1
   LDA   __zpabi_check__v4
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+7
   BMI   .sx_neg@13
   LDA   #$00
   BEQ   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   HARGS+6
   CMP   __local_check__9
   LDA   HARGS+7
   SBC   __local_check__8
   LDA   __local_check__5
   SBC   #$00
   LDA   __local_check__4
   SBC   #$00
   LDA   __local_check__3
   SBC   #$00
   LDA   __local_check__2
   SBC   #$00
   LDA   __local_check__1
   SBC   #$00
   LDA   __local_check__0
   SBC   #$00
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__0
   LDA   #$00
   BNE   .jcmp_skip@16
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@4
.jcmp_skip@16:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
.if_end@4:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .lnot_true@17
   LDA   #$00
   BEQ   .lnot_end@18
.lnot_true@17:
   LDA   #$01
.lnot_end@18:
   STA   __local_check__2
   LDA   __zpabi_check__v5_0
   AND   __zpabi_check__v2_0
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   AND   __zpabi_check__v2_1
   STA   __local_check__0
   LDA   #$00
   CMP   __local_check__0
   BNE   .cmp_end@20
   LDA   __local_check__2
   CMP   __local_check__1
   BEQ   .cmp_true@19
   LDA   #$00
   BEQ   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   CMP   __zpabi_check__v5_0
   LDA   #$00
   SBC   __zpabi_check__v5_1
   BVC   .jcmp_novf@22
   EOR   #$80
.jcmp_novf@22:
   BMI   .if_end@5
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@5:
   LDA   __zpabi_check__v2_0
   SEC
   SBC   __zpabi_check__v4
   STA   __local_check__0
   LDA   __zpabi_check__v2_1
   SBC   #$00
   STA   __local_check__1
   LDA   __local_check__v3
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   LDA   #$7F
   EOR   __local_check__v3
   STA   HARGS
   LDA   #$00
   EOR   __local_check__4
   STA   HARGS+1
   LDA   #$00
   EOR   __local_check__3
   STA   HARGS+2
   LDA   #$00
   EOR   __local_check__2
   STA   HARGS+3
   LDA   #$02
   STA   HARGS+4
   LDA   #$00
   STA   HARGS+5
   LDY   #$00
   STY   HARGS+6
   STA   HARGS+7
   JSR   sdivmod32
   LDX   HARGS+12
   BEQ   .shift_done@26
.shift_loop@25:
   LDA   __local_check__1
   ASL
   ROR   __local_check__1
   ROR   __local_check__0
   DEX
   BNE   .shift_loop@25
.shift_done@26:
   LDA   __local_check__1
   BNE   .jcmp_skip@27
   LDA   __local_check__0
   CMP   #$03
   BEQ   .if_end@6
.jcmp_skip@27:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@6:
   LDA   __zpabi_check__v2_1
   BMI   .sx_neg@28
   LDA   #$00
   BEQ   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   #$01
   CLC
   ADC   __zpabi_check__v2_0
   STA   __local_check__7
   LDA   #$00
   ADC   __zpabi_check__v2_1
   STA   __local_check__6
   LDA   #$00
   ADC   __local_check__5
   STA   __local_check__5
   LDA   #$00
   ADC   __local_check__4
   STA   __local_check__4
   LDA   #$00
   ADC   __local_check__3
   STA   __local_check__3
   LDA   #$00
   ADC   __local_check__2
   STA   __local_check__2
   LDA   #$00
   ADC   __local_check__1
   STA   __local_check__1
   LDA   #$00
   ADC   __local_check__0
   AND   #$0F
   EOR   #$08
   SEC
   SBC   #$08
   STA   __local_check__0
   LDA   __local_check__7
   ORA   __local_check__6
   ORA   __local_check__5
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .and_false@7
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __zpabi_check__v2_0
   STA   __local_check__1
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v2_1
   ORA   __local_check__1
   BEQ   .and_false@7
   LDA   #$01
   BNE   .and_end@8
.and_false@7:
   LDA   #$00
.and_end@8:
   STA   __local_check__9
   LDA   __local_check__v3
   ORA   __local_check__v0_0
   STA   __local_check__1
   LDA   __local_check__10
   ORA   __local_check__v0_1
   STA   __local_check__5
   BMI   .sx_neg@30
   LDA   #$00
   BEQ   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__7
   SEC
   SBC   #$80
   STA   __local_check__0
   LDA   __local_check__3
   SBC   #$00
   STA   __local_check__3
   LDA   __local_check__2
   SBC   #$00
   STA   __local_check__2
   BCS   .carry_inc@0
   DEC   __local_check__7
.carry_inc@0:
   LDA   __local_check__5
   STA   __local_check__6
   LDA   __local_check__4
   STA   __local_check__5
   LDA   __local_check__0
   STA   __local_check__4
   LDA   __local_check__7
   AND   #$0F
   LDX   __local_check__6
   STX   __local_check__7
   LDX   __local_check__5
   STX   __local_check__6
   LDX   __local_check__4
   STX   __local_check__5
   LDX   __local_check__3
   STX   __local_check__4
   LDX   __local_check__2
   STX   __local_check__3
   EOR   #$08
   SEC
   SBC   #$08
   STA   __local_check__2
   LDA   __local_check__9
   ORA   __local_check__1
   STA   __local_check__1
   LDA   __local_check__7
   STA   __local_check__0
   LDA   __local_check__2
   CMP   #$FF
   BNE   .jcmp_skip@32
   LDA   __local_check__3
   CMP   #$FF
   BNE   .jcmp_skip@32
   LDA   __local_check__4
   CMP   #$FF
   BNE   .jcmp_skip@32
   LDA   __local_check__5
   CMP   #$80
   BNE   .jcmp_skip@32
   LDA   __local_check__6
   BNE   .jcmp_skip@32
   LDA   __local_check__0
   BNE   .jcmp_skip@32
   LDA   __local_check__1
   CMP   #$01
   BEQ   .if_end@9
.jcmp_skip@32:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@9:
   LDA   __local_check__v0_1
   BNE   .jcmp_skip@33
   LDA   __local_check__v0_0
   CMP   #$01
   BEQ   .if_end@10
.jcmp_skip@33:
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@10:
   LDA   __local_check__v3
   CMP   #$01
   BEQ   .if_end@11
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@11:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

main:
   SUBROUTINE

   LDA   #$0D
   STA   __zpabi_check__v1_0
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v2_1
   LDA   #$04
   STA   __zpabi_check__v2_0
   LDA   #$01
   STA   __zpabi_check__v4
   LDA   #$D0
   STA   __zpabi_check__v5_0
   LDA   #$1F
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$01
   TYA
   JMP   check
