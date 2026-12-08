SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
__zpabi_check__v0_0	EQU	$80
__zpabi_check__v0_1	EQU	$81
__zpabi_check__v0_2	EQU	$82
__zpabi_check__v0_3	EQU	$83
__zpabi_check__v1_0	EQU	$84
__zpabi_check__v1_1	EQU	$85
__zpabi_check__v1_2	EQU	$86
__zpabi_check__v1_3	EQU	$87
__zpabi_check__v3_0	EQU	$88
__zpabi_check__v3_1	EQU	$89
__zpabi_check__v4_0	EQU	$8A
__zpabi_check__v4_1	EQU	$8B
__zpabi_check__v5_0	EQU	$8C
__zpabi_check__v5_1	EQU	$8D
__local_check__fail	EQU	$8F
__local_check__0	EQU	$90
__local_check__1	EQU	$91
__local_check__2	EQU	$92
__local_check__3	EQU	$93
__local_check__4	EQU	$94
__local_check__5	EQU	$95
__local_check__v2	EQU	$96

; @zp-link-meta-begin
; def check params=__zpabi_check__v0_0,__zpabi_check__v0_1,__zpabi_check__v0_2,__zpabi_check__v0_3,__zpabi_check__v1_0,__zpabi_check__v1_1,__zpabi_check__v1_2,__zpabi_check__v1_3,__zpabi_check__v2,__zpabi_check__v3_0,__zpabi_check__v3_1,__zpabi_check__v4_0,__zpabi_check__v4_1,__zpabi_check__v5_0,__zpabi_check__v5_1 locals=__local_check__fail,__local_check__0,__local_check__1,__local_check__2,__local_check__3,__local_check__4,__local_check__5,__local_check__v2 indirect=false in_cycle=false param_regs=,,,,,,,,Y,,,,,,
; def main params= locals=__local_main__0 indirect=false in_cycle=false
; call main -> check
; item main section=.text local=false zero=false into=check
; item check section=.text local=false zero=false
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

main:
   SUBROUTINE

   LDA   #$00
   STA   __zpabi_check__v0_0
   STA   __zpabi_check__v0_1
   STA   __zpabi_check__v0_2
   STA   __zpabi_check__v0_3
   STA   __zpabi_check__v1_1
   STA   __zpabi_check__v1_2
   STA   __zpabi_check__v1_3
   STA   __zpabi_check__v3_0
   LDA   #$0F
   STA   __zpabi_check__v1_0
   LDA   #$80
   STA   __zpabi_check__v3_1
   LDA   #$FF
   STA   __zpabi_check__v4_0
   STA   __zpabi_check__v4_1
   LDA   #$30
   STA   __zpabi_check__v5_0
   LDA   #$DF
   STA   __zpabi_check__v5_1
   LDY   #$FF

check:
   SUBROUTINE

   STY   __local_check__v2
   LDA   __zpabi_check__v0_0
   ORA   __zpabi_check__v0_1
   ORA   __zpabi_check__v0_2
   ORA   __zpabi_check__v0_3
   BNE   .check@ssa_block@1
   LDA   #$00
   BEQ   .if_end@0
.check@ssa_block@1:
   LDA   #$01
.if_end@0:
   STA   __local_check__fail
   LDY   #$00
   LDA   __local_check__v2
   BMI   .sx_neg@0
   TYA
   JMP   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   STA   __local_check__5
   LDA   __local_check__v2
   BMI   .sx_neg@2
   TYA
   JMP   .sx_done@3
.sx_neg@2:
   LDA   #$FF
.sx_done@3:
   TAX
   PHA
   LSR
   PLA
   ROR
   STA   __local_check__4
   TXA
   ROR
   STA   __local_check__3
   LDA   __local_check__v2
   ROR
   STA   __local_check__2
   TYA
   ROR
   STA   __local_check__1
   LDA   __zpabi_check__v1_0
   ORA   __zpabi_check__v1_1
   ORA   __zpabi_check__v1_2
   ORA   __zpabi_check__v1_3
   BEQ   .lnot_true@4
   TYA
   JMP   .lnot_end@5
.lnot_true@4:
   LDA   #$01
.lnot_end@5:
   CMP   __local_check__1
   TYA
   SBC   __local_check__2
   TYA
   SBC   __local_check__3
   TYA
   SBC   __local_check__4
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   TYA
   ROL
   STA   __local_check__4
   LDA   __zpabi_check__v5_1
   BMI   .sx_neg@7
   TYA
   JMP   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   TAX
   PHA
   LDA   __zpabi_check__v5_0
   SEC
   SBC   __zpabi_check__v0_0
   STA   __local_check__3
   LDA   __zpabi_check__v5_1
   SBC   __zpabi_check__v0_1
   STA   __local_check__2
   TXA
   SBC   __zpabi_check__v0_2
   STA   __local_check__1
   PLA
   SBC   __zpabi_check__v0_3
   TAX
   LDA   __local_check__3
   CMP   #$FF
   LDA   __local_check__2
   SBC   #$FF
   LDA   __local_check__1
   SBC   #$FF
   TXA
   SBC   #$FF
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   TYA
   ROL
   EOR   #$01
   CMP   __local_check__4
   BCS   .if_end@1
   LDA   __local_check__fail
   ORA   #$02
   STA   __local_check__fail
.if_end@1:
   LDA   __zpabi_check__v3_1
   CMP   #$80
   BNE   .jcmp_skip@10
   LDA   __zpabi_check__v3_0
   BEQ   .sx_neg@11
.jcmp_skip@10:
   LDA   __local_check__fail
   ORA   #$10
   STA   __local_check__fail
   LDA   __zpabi_check__v3_1
   BPL   .sx_done@12
.sx_neg@11:
.sx_done@12:
   LDA   #$07
   CMP   __zpabi_check__v3_0
   LDX   #$00
   LDA   __zpabi_check__v4_0
   CMP   __local_check__v2
   LDA   __zpabi_check__v4_1
   SBC   __local_check__5
   TYA
   ROL
   CPX   #$00
   BEQ   .shift_done@14
.shift_loop@13:
   LSR
   DEX
   BNE   .shift_loop@13
.shift_done@14:
   CMP   #$01
   BEQ   .if_end@5
   LDA   __local_check__fail
   ORA   #$20
   STA   __local_check__fail
.if_end@5:
   LDA   __zpabi_check__v4_0
   CLC
   ADC   __zpabi_check__v1_0
   STA   __local_check__5
   LDA   __zpabi_check__v4_1
   ADC   __zpabi_check__v1_1
   STA   __local_check__4
   TYA
   ADC   __zpabi_check__v1_2
   STA   __local_check__3
   TYA
   ADC   __zpabi_check__v1_3
   STA   __local_check__2
   LDA   __zpabi_check__v5_0
   CLC
   ADC   #$02
   TAX
   LDA   __zpabi_check__v5_1
   ADC   #$00
   PHA
   TXA
   CMP   #$FF
   PLA
   SBC   #$00
   BVC   .cmp_novf@15
   EOR   #$80
.cmp_novf@15:
   ASL
   TYA
   ROL
   EOR   #$01
   STA   __local_check__0
   LDA   __local_check__2
   BNE   .if_end@6
   LDA   __local_check__3
   BNE   .if_end@6
   LDA   __local_check__4
   BNE   .if_end@6
   LDA   __local_check__5
   CMP   __local_check__0
   BNE   .if_end@6
   LDA   __local_check__fail
   ORA   #$40
   STA   __local_check__fail
.if_end@6:
   TYA
   TAX
   LDA   __local_check__fail
   RTS
