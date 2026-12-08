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
__zpabi_check__v2_4	EQU	$86
__zpabi_check__v2_5	EQU	$87
__zpabi_check__v4_0	EQU	$88
__zpabi_check__v4_1	EQU	$89
__zpabi_check__v5_0	EQU	$8A
__zpabi_check__v5_1	EQU	$8B
__local_check__fail	EQU	$8D
__local_check__0	EQU	$8E
__local_check__1	EQU	$8F
__local_check__2	EQU	$90
__local_check__3	EQU	$91
__local_check__4	EQU	$92
__local_check__5	EQU	$93
__local_check__v3	EQU	$94
__local_check__v0_1	EQU	$95
__local_check__v0_0	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v2_0,__zpabi_check__v2_1,__zpabi_check__v2_2,__zpabi_check__v2_3,__zpabi_check__v2_4,__zpabi_check__v2_5,__zpabi_check__v3,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v3,__local_check__v0_1,__local_check__v0_0 indirect=false in_cycle=false param_regs=A,X,,,,,,,,,Y,,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$01
   STA   __zpabi_check__v1_0
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v5_0
   LDA   #$80
   STA   __zpabi_check__v2_5
   LDA   #$00
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v2_0
   STA   __zpabi_check__v2_1
   STA   __zpabi_check__v2_2
   STA   __zpabi_check__v2_3
   STA   __zpabi_check__v2_4
   STA   __zpabi_check__v4_1
   STA   __zpabi_check__v5_1
   LDX   #$00
   LDY   #$80

check:
   SUBROUTINE

   STA   __local_check__v0_0
   STX   __local_check__v0_1
   STY   __local_check__v3
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v4_0
   STA   __local_check__0
   LDA   __zpabi_check__v1_1
   ORA   __zpabi_check__v4_1
   BNE   .jcmp_skip@0
   LDA   __local_check__0
   CMP   #$01
   BNE   .jcmp_skip@0
   LDA   #$00
   BEQ   .if_end@0
.jcmp_skip@0:
   LDA   #$01
.if_end@0:
   STA   __local_check__fail
   LDY   #$00
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .if_end@3
   LDA   __zpabi_check__v5_0
   CLC
   ADC   __zpabi_check__v2_0
   STA   __local_check__5
   LDA   __zpabi_check__v5_1
   ADC   __zpabi_check__v2_1
   STA   __local_check__4
   TYA
   ADC   __zpabi_check__v2_2
   STA   __local_check__3
   TYA
   ADC   __zpabi_check__v2_3
   STA   __local_check__2
   TYA
   ADC   __zpabi_check__v2_4
   STA   __local_check__1
   TYA
   ADC   __zpabi_check__v2_5
   STA   __local_check__0
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __local_check__5
   TAX
   LDA   __zpabi_check__v4_1
   ADC   __local_check__4
   STA   __local_check__4
   TYA
   ADC   __local_check__3
   STA   __local_check__3
   TYA
   ADC   __local_check__2
   STA   __local_check__2
   TYA
   ADC   __local_check__1
   STA   __local_check__1
   TYA
   ADC   __local_check__0
   STA   __local_check__0
   TXA
   ORA   __local_check__4
   ORA   __local_check__3
   ORA   __local_check__2
   ORA   __local_check__1
   ORA   __local_check__0
   BEQ   .if_end@3
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@3:
   LDA   #$00
   STA   __local_check__0
   STA   __local_check__1
   LDX   __zpabi_check__v1_0
   BEQ   .shift_done@2
.shift_loop@1:
   ASL   __local_check__0
   ROL   __local_check__1
   DEX
   BNE   .shift_loop@1
.shift_done@2:
   LDA   __local_check__0
   ORA   __local_check__1
   BEQ   .if_end@4
   LDA   __local_check__fail
   ORA   #$04
   STA   __local_check__fail
.if_end@4:
   LDA   __zpabi_check__v1_0
   CMP   __zpabi_check__v5_0
   LDA   __zpabi_check__v1_1
   SBC   __zpabi_check__v5_1
   TYA
   ROL
   TAX
   LDA   #$0E
   CMP   __zpabi_check__v1_0
   LDA   #$0C
   SBC   __zpabi_check__v1_1
   TYA
   ROL
   STA   __local_check__0
   TXA
   EOR   __local_check__0
   STA   __local_check__0
   LDA   #$07
   SEC
   SBC   __local_check__0
   CMP   #$07
   BEQ   .if_end@10
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
.if_end@10:
   LDA   __local_check__v3
   CLC
   SBC   __zpabi_check__v4_0
   TYA
   SBC   __zpabi_check__v4_1
   TYA
   ROL
   STA   __local_check__1
   LDA   __local_check__v0_0
   ORA   __local_check__v0_1
   BEQ   .lnot_true@3
   TYA
   JMP   .lnot_end@4
.lnot_true@3:
   LDA   #$01
.lnot_end@4:
   STA   __local_check__0
   LDA   __local_check__1
   CMP   __local_check__0
   TYA
   ROL
   EOR   __zpabi_check__v2_0
   STA   __local_check__5
   TYA
   EOR   __zpabi_check__v2_1
   STA   __local_check__4
   TYA
   EOR   __zpabi_check__v2_2
   STA   __local_check__3
   TYA
   EOR   __zpabi_check__v2_3
   STA   __local_check__2
   TYA
   EOR   __zpabi_check__v2_4
   STA   __local_check__1
   TYA
   EOR   __zpabi_check__v2_5
   CMP   #$80
   BNE   .jcmp_skip@5
   LDA   __local_check__1
   BNE   .jcmp_skip@5
   LDA   __local_check__2
   BNE   .jcmp_skip@5
   LDA   __local_check__3
   BNE   .jcmp_skip@5
   LDA   __local_check__4
   BNE   .jcmp_skip@5
   LDA   __local_check__5
   CMP   #$01
   BEQ   .if_end@11
.jcmp_skip@5:
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@11:
   LDA   __zpabi_check__v4_0
   CLC
   SBC   __zpabi_check__v1_0
   LDA   __zpabi_check__v4_1
   SBC   __zpabi_check__v1_1
   TYA
   ROL
   STA   __local_check__0
   TYA
   CMP   __local_check__0
   ROL
   AND   __zpabi_check__v2_0
   BEQ   .if_end@12
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@12:
   TYA
   TAX
   LDA   __local_check__fail
   RTS
