SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v2_0	EQU	$80
__zpabi_check__v2_1	EQU	$81
__zpabi_check__v3_0	EQU	$82
__zpabi_check__v3_1	EQU	$83
__zpabi_check__v3_2	EQU	$84
__zpabi_check__v3_3	EQU	$85
__zpabi_check__v4_0	EQU	$86
__zpabi_check__v4_1	EQU	$87
__zpabi_check__v4_2	EQU	$88
__zpabi_check__v4_3	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__zpabi_check__v5_2	EQU	$8C
__zpabi_check__v5_3	EQU	$8D
__local_check__fail	EQU	$8F
__local_check__0	EQU	$90
__local_check__1	EQU	$91
__local_check__3	EQU	$93
__local_check__4	EQU	$94
__local_check__v0_1	EQU	$96
__local_check__v0_0	EQU	$97

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v3_2,__zpabi_check__v3_3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v4_2,__zpabi_check__v4_3,__zpabi_check__v5_0,__zpabi_check__v5_1,__zpabi_check__v5_2,__zpabi_check__v5_3 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__v1,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,Y,,,,,,,,,,,,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item check section=.text local=false zero=false
; item main section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

check:
   SUBROUTINE

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   LDA   __zpabi_check__v2_0
   CLC
   SBC   __local_check__v0_0
   LDA   __zpabi_check__v2_1
   SBC   __local_check__v0_1
   LDA   #$00
   ROL
   STA   __local_check__4
   BMI   .sx_neg@0
   LDA   #$00
   BEQ   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__3
   LDA   __zpabi_check__v3_0
   EOR   #$7F
   CMP   #$45
   LDA   __zpabi_check__v3_1
   SBC   #$00
   LDA   __zpabi_check__v3_2
   SBC   #$00
   LDA   __zpabi_check__v3_3
   SBC   #$00
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   CMP   __local_check__4
   LDA   #$00
   SBC   __local_check__3
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   STA   __local_check__fail
   LDA   #$00
   BNE   .jcmp_skip@4
   LDA   __local_check__fail
   CMP   #$01
   BNE   .jcmp_skip@4
   LDA   #$00
   BEQ   .if_end@0
.jcmp_skip@4:
   LDA   #$01
.if_end@0:
   STA   __local_check__fail
   LDX   #$00
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@1
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@1:
   CPY   #$06
   BEQ   .if_end@2
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@2:
   LDA   __zpabi_check__v5_3
   BNE   .jcmp_skip@5
   LDA   __zpabi_check__v5_2
   BNE   .jcmp_skip@5
   LDA   __zpabi_check__v5_1
   BNE   .jcmp_skip@5
   LDA   __zpabi_check__v5_0
   CMP   #$01
   BEQ   .if_end@3
.jcmp_skip@5:
   LDA   __local_check__fail
   ORA   #$08
   STA   __local_check__fail
.if_end@3:
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@8
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@8:
   TYA
   BMI   .sx_neg@6
   TXA
   JMP   .sx_done@7
.sx_neg@6:
   LDA   #$FF
.sx_done@7:
   STA   __local_check__1
   TXA
   CMP   __zpabi_check__v2_1
   BNE   .cmp_end@9
   LDA   #$02
   CMP   __zpabi_check__v2_0
   BEQ   .cmp_true@8
   TXA
   JMP   .cmp_end@9
.cmp_true@8:
   LDA   #$01
.cmp_end@9:
   STA   __local_check__0
   LDA   __local_check__1
   BNE   .cmp_true@11
   CPY   __local_check__0
   BNE   .cmp_true@11
   TXA
   JMP   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   STA   __local_check__0
   LDA   __zpabi_check__v2_1
   BNE   .cmp_true@14
   LDA   __zpabi_check__v2_0
   CMP   __local_check__0
   BNE   .cmp_true@14
   TXA
   JMP   .cmp_end@15
.cmp_true@14:
   LDA   #$01
.cmp_end@15:
   STA   __local_check__0
   TXA
   BNE   .jcmp_skip@17
   LDA   __local_check__0
   CMP   #$01
   BEQ   .if_end@9
.jcmp_skip@17:
   LDA   __local_check__fail
   ORA   #$80
   STA   __local_check__fail
.if_end@9:
   LDA   __local_check__fail
   RTS

main:
   SUBROUTINE

   LDA   #$72
   STA   __zpabi_check__v2_0
   LDA   #$07
   STA   __zpabi_check__v2_1
   LDA   #$01
   STA   __zpabi_check__v3_0
   STA   __zpabi_check__v5_0
   LDA   #$80
   STA   __zpabi_check__v4_3
   LDA   #$00
   STA   __zpabi_check__v3_1
   STA   __zpabi_check__v3_2
   STA   __zpabi_check__v3_3
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v4_2
   STA   __zpabi_check__v5_1
   STA   __zpabi_check__v5_2
   STA   __zpabi_check__v5_3
   LDX   #$00
   LDY   #$06
   JMP   check
