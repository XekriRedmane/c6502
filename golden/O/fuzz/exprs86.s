SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_check__v2_2	EQU	$82
__zpabi_check__v2_3	EQU	$83
__zpabi_check__v2_4	EQU	$84
__zpabi_check__v2_5	EQU	$85
__zpabi_check__v3_0	EQU	$86
__zpabi_check__v3_1	EQU	$87
__zpabi_check__v3_2	EQU	$88
__zpabi_check__v5_0	EQU	$89
__zpabi_check__v5_1	EQU	$8A
__zpabi_check__v5_2	EQU	$8B
__zpabi_check__v5_3	EQU	$8C
__zpabi_check__v5_4	EQU	$8D
__zpabi_check__v5_5	EQU	$8E
__zpabi_check__v5_6	EQU	$8F
__zpabi_check__v5_7	EQU	$90
__local_check__fail_1	EQU	$92
__local_check__fail_0	EQU	$93
__local_check__0	EQU	$94
__local_check__1	EQU	$95
__local_check__2	EQU	$96
__local_check__3	EQU	$97
__local_check__4	EQU	$98
__local_check__5	EQU	$99
__local_check__6	EQU	$9A
__local_check__7	EQU	$9B
__local_check__8	EQU	$9C
__local_check__9	EQU	$9D
__local_check__10	EQU	$9E
__local_check__11	EQU	$9F
__local_check__12	EQU	$A0
__local_check__13	EQU	$A1
__local_check__14	EQU	$A2
__local_check__v0	EQU	$A3
__local_check__v4	EQU	$A4
__local_check__v1	EQU	$A5

; @zp-link-meta-begin
; def check params=__zpabi_check__v0,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v2_4,__zpabi_check__v2_5,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v4,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3,__zpabi_check__v5_4,__zpabi_check__v5_5,__zpabi_check__v5_6,__zpabi_check__v5_7 locals=__local_check__fail_1,__local_check__fail_0,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__6,__local_check__7,__local_check__8,__local_check__9,__local_check__10,__local_check__11,__local_check__12,__local_check__13,__local_check__14,__local_check__v0,__local_check__v4,__local_check__v1 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,,Y,,,,,,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item check@run1 section=.text local=true zero=false
; item check@run0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=32
; @zp-link-meta-end

check:
   SUBROUTINE

   STA   __local_check__v0
   STX   __local_check__v1
   STY   __local_check__v4
   TXA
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
   LDA   #$FF
   EOR   __zpabi_check__v3_0
   STA   __local_check__2
   LDA   #$FF
   EOR   __zpabi_check__v3_1
   STA   __local_check__1
   LDA   #$01
   EOR   __zpabi_check__v3_2
   STA   __local_check__0
   LDA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .check@ssa_block@9
   LDA   __local_check__v0
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__2
   LDA   #$00
   CMP   __zpabi_check__v3_2
   BNE   .cmp_true@2
   CMP   __zpabi_check__v3_1
   BNE   .cmp_true@2
   LDA   #$02
   CMP   __zpabi_check__v3_0
   BNE   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   STA   __local_check__0
   LDA   __local_check__v0
   EOR   __local_check__0
   ORA   __local_check__2
   BNE   .if_end@8
.check@ssa_block@9:
   LDA   __local_check__fail_0
   ORA   #$04
   STA   __local_check__fail_0
   LDA   #$00
   STA   __local_check__fail_1
.if_end@8:
   LDA   #$FF
   CLC
   SBC   __zpabi_check__v2_0
   LDA   #$FF
   SBC   __zpabi_check__v2_1
   LDA   #$FF
   SBC   __zpabi_check__v2_2
   LDA   #$7F
   SBC   __zpabi_check__v2_3
   LDA   #$00
   SBC   __zpabi_check__v2_4
   LDA   #$00
   SBC   __zpabi_check__v2_5
   LDA   #$00
   ROL
   STA   __local_check__6
   LDA   #$00
   BPL   .sx_done@6
   LDA   #$FF
.sx_done@6:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __zpabi_check__v5_0
   EOR   __local_check__6
   STA   __local_check__14
   LDA   __zpabi_check__v5_1
   STA   __local_check__13
   LDA   __zpabi_check__v5_2
   EOR   __local_check__5
   STA   __local_check__12
   LDA   __zpabi_check__v5_3
   EOR   __local_check__4
   STA   __local_check__11
   LDA   __zpabi_check__v5_4
   EOR   __local_check__3
   STA   __local_check__10
   LDA   __zpabi_check__v5_5
   EOR   __local_check__2
   STA   __local_check__9
   LDA   __zpabi_check__v5_6
   EOR   __local_check__1
   STA   __local_check__8
   LDA   __zpabi_check__v5_7
   EOR   __local_check__0
   STA   __local_check__7
   LDA   __local_check__v0
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   __local_check__1
   LDA   #$01
   SEC
   SBC   __local_check__v0
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   JSR   check@run1
   CMP   __local_check__v0
   LDA   #$00
   SBC   __local_check__1
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   JSR   check@run1
   STA   __local_check__6
   LDA   #$00
   BPL   .sx_done@12
   LDA   #$FF
.sx_done@12:
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   LDA   __local_check__14
   CMP   __local_check__6
   LDA   __local_check__13
   SBC   #$00
   LDA   __local_check__12
   SBC   __local_check__5
   LDA   __local_check__11
   SBC   __local_check__4
   LDA   __local_check__10
   SBC   __local_check__3
   LDA   __local_check__9
   SBC   __local_check__2
   LDA   __local_check__8
   SBC   __local_check__1
   LDA   __local_check__7
   SBC   __local_check__0
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   JSR   check@run1
   STA   __local_check__0
   LDA   #$00
   BNE   .jcmp_skip@14
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@9
.jcmp_skip@14:
   LDA   __local_check__fail_0
   ORA   #$08
   STA   __local_check__fail_0
.if_end@9:
   TXA
   BMI   .sx_neg@15
   LDA   #$00
   BEQ   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   STA   __local_check__v0
   TXA
   BMI   .sx_neg@17
   LDA   #$00
   BEQ   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   STA   __local_check__14
   STA   __local_check__13
   STA   __local_check__12
   STA   __local_check__11
   STA   __local_check__10
   STA   __local_check__9
   STA   __local_check__8
   LDA   #$FF
   ORA   __local_check__v1
   STA   __local_check__7
   LDA   #$7F
   ORA   __local_check__14
   STA   __local_check__6
   LDA   __local_check__13
   STA   __local_check__5
   STA   __local_check__4
   STA   __local_check__3
   STA   __local_check__2
   STA   __local_check__1
   STA   __local_check__0
   CPX   __local_check__7
   SBC   __local_check__6
   LDA   __local_check__13
   SBC   __local_check__5
   LDA   __local_check__12
   SBC   __local_check__4
   LDA   __local_check__11
   SBC   __local_check__3
   LDA   __local_check__10
   SBC   __local_check__2
   LDA   __local_check__9
   SBC   __local_check__1
   LDA   __local_check__8
   SBC   __local_check__0
   BVC   .cmp_novf@19
   EOR   #$80
.cmp_novf@19:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__4
   LDA   #$00
   BPL   .sx_done@21
   LDA   #$FF
.sx_done@21:
   STA   __local_check__1
   LDY   __local_check__4
   STY   __local_check__5
   AND   #$03
   AND   #$03
   BNE   .jcmp_skip@22
   LDA   __local_check__1
   BNE   .jcmp_skip@22
   LDA   #$00
   BNE   .jcmp_skip@22
   LDA   __local_check__5
   CMP   #$01
   BEQ   .if_end@10
.jcmp_skip@22:
   LDA   __local_check__fail_0
   ORA   #$10
   STA   __local_check__fail_0
.if_end@10:
   LDA   __local_check__v0
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_check__0
   STX   HARGS
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   LDA   __local_check__v0
   STA   HARGS+1
   LDA   __local_check__0
   AND   #$03
   STA   HARGS+5
   LDA   __zpabi_check__v2_0
   STA   HARGS+8
   LDA   __zpabi_check__v2_1
   STA   HARGS+9
   LDA   __zpabi_check__v2_2
   STA   HARGS+10
   LDA   __zpabi_check__v2_3
   STA   HARGS+11
   LDA   __zpabi_check__v2_4
   STA   HARGS+12
   LDA   __zpabi_check__v2_5
   STA   HARGS+13
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDX   #$04
.check@reroll@0:
   LDA   HARGS+16,X
   STA   HARGS,X
   DEX
   BPL   .check@reroll@0
   LDA   HARGS+21
   AND   #$03
   STA   HARGS+5
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   LDA   __zpabi_check__v5_0
   STA   HARGS+8
   LDA   __zpabi_check__v5_1
   STA   HARGS+9
   LDA   __zpabi_check__v5_2
   STA   HARGS+10
   LDA   __zpabi_check__v5_3
   STA   HARGS+11
   LDA   __zpabi_check__v5_4
   STA   HARGS+12
   LDA   __zpabi_check__v5_5
   STA   HARGS+13
   LDA   __zpabi_check__v5_6
   STA   HARGS+14
   LDA   __zpabi_check__v5_7
   STA   HARGS+15
   JSR   sdivmod64
   LDA   HARGS+24
   ORA   HARGS+25
   ORA   HARGS+26
   ORA   HARGS+27
   ORA   HARGS+28
   ORA   HARGS+29
   ORA   HARGS+30
   ORA   HARGS+31
   BNE   .check@ssa_block@14
   JSR   check@run0
   BEQ   .if_end@13
.check@ssa_block@14:
   LDA   __local_check__fail_0
   ORA   #$20
   STA   __local_check__fail_0
.if_end@13:
   LDA   #$00
   CMP   __zpabi_check__v5_7
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_6
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_5
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_4
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_3
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_2
   BNE   .cmp_true@25
   CMP   __zpabi_check__v5_1
   BNE   .cmp_true@25
   LDA   __local_check__v4
   CMP   __zpabi_check__v5_0
   BNE   .cmp_true@25
   LDA   #$00
   BEQ   .cmp_end@26
.cmp_true@25:
   LDA   #$01
.cmp_end@26:
   STA   __local_check__0
   LDA   #$01
   CMP   __local_check__0
   LDA   #$00
   SBC   #$00
   BVC   .jcmp_novf@28
   EOR   #$80
.jcmp_novf@28:
   BPL   .if_end@18
   LDA   __local_check__fail_0
   ORA   #$40
   STA   __local_check__fail_0
.if_end@18:
   JSR   check@run0
   BEQ   .if_end@19
   LDA   __local_check__fail_0
   ORA   #$80
   STA   __local_check__fail_0
.if_end@19:
   LDX   __local_check__fail_1
   LDA   __local_check__fail_0
   RTS

check@run1:
   SUBROUTINE

   ASL
   LDA   #$00
   ROL
   EOR   #$01
   RTS

check@run0:
   SUBROUTINE

   LDA   __zpabi_check__v2_0
   ORA   __zpabi_check__v2_1
   ORA   __zpabi_check__v2_2
   ORA   __zpabi_check__v2_3
   ORA   __zpabi_check__v2_4
   ORA   __zpabi_check__v2_5
   RTS

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v3_0
   LDA   #$0C
   STA   __zpabi_check__v5_0
   LDA   #$00
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v2_4
   STA   __zpabi_check__v2_5
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   STA   __zpabi_check__v5_4
   STA   __zpabi_check__v5_5
   STA   __zpabi_check__v5_6
   STA   __zpabi_check__v5_7
   LDX   #$00
   LDY   #$FF
   LDA   #$80
   JMP   check
