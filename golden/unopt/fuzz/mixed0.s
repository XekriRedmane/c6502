SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
w0	EQU	$26
l0	EQU	$28
b0	EQU	$2C
s1	EQU	$2F
e0	EQU	$31
e1	EQU	$3A
vg	EQU	$3D

f0:
   SUBROUTINE

   ; prologue: 3 arg bytes, 242 local bytes
   SEC
   LDA   SSP
   SBC   #$F4
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$F3
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   e2
   LDY   #$01
   STA   (FP),Y
   LDA   e2+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$01
   LDY   #$F5
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   s1+1
   CMP   s1+1
   BNE   .thread@0
   LDA   s1
   CMP   s1
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   JMP   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDY   #$08
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@5
   JMP   .if_else@1
.lb_skip@5:
   LDA   #<e0
   LDY   #$0A
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$0C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0D
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$0E
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$40
   LDY   #$12
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@0
   LDA   g0
   LDY   #$14
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$14
   ADC   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   STA   g1
   LDA   w1
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDA   w1+1
   SBC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   w1
   INY
   LDA   (FP),Y
   STA   w1+1
.lb_skip@0:
   JMP   .if_end@0
.if_else@1:
   LDA   #$FF
   LDY   #$1D
   STA   (FP),Y
   LDA   #$7E
   INY
   STA   (FP),Y
   SEC
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   #<e2
   INY
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$03
   STA   e2
   LDA   #<e0
   LDY   #$24
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$26
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$27
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
.if_end@0:
   LDA   #$05
   LDY   #$03
   STA   (FP),Y
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.loop@0_start:
   LDY   #$03
   LDA   (FP),Y
   CMP   #$FF
   INY
   LDA   (FP),Y
   SBC   #$00
   INY
   LDA   (FP),Y
   SBC   #$00
   LDA   #$00
   ROL
   LDY   #$2C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@4
   JMP   .loop@0_break
.lb_skip@4:
   LDA   #<e1
   LDY   #$2E
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDY   #$31
   SBC   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lb_skip@3
   JMP   .loop@0_continue
.lb_skip@3:
   INY
   STA   (FP),Y
   LDY   #$07
   STA   (FP),Y
.loop@1_start:
   LDY   #$3C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$02
   DEY
   CMP   (FP),Y
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$3E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@2
   JMP   .loop@1_break
.lb_skip@2:
   LDA   s1
   ORA   s1+1
   BEQ   .lnot_true@7
   LDA   #$00
   JMP   .lnot_end@8
.lnot_true@7:
   LDA   #$01
.lnot_end@8:
   LDY   #$40
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_else@6
   LDY   #$07
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$44
   STA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$47
   STA   (FP),Y
   TAX
   LDA   #$F8
   STA   aw,X
   LDA   #$76
   STA   aw+1,X
   LDA   #$01
   LDY   #$F5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .if_end@5
.if_else@6:
   LDA   #<as
   LDY   #$48
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$4C
   STA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$4F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   CLC
   LDY   #$50
   ADC   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   ADC   #$00
   LDY   #$53
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$54
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$55
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$57
   STA   (FP),Y
   LDA   w0
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDA   w0+1
   DEY
   SBC   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$F7
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$5E
   STA   (FP),Y
   LDY   #$60
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$61
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   CLC
   LDY   #$62
   ADC   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   ADC   #$00
   LDY   #$65
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$66
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$67
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$69
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   w0
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$70
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   LDY   #$6D
   STA   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$71
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   CLC
   LDY   #$72
   ADC   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   ADC   #$00
   LDY   #$75
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$76
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$77
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$78
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   SEC
   LDY   #$78
   SBC   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$79
   SBC   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   CLC
   LDY   #$7A
   ADC   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$7B
   ADC   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   CMP   #$7F
   BNE   .cmp_true@9
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@9
   LDA   #$00
   JMP   .cmp_end@10
.cmp_true@9:
   LDA   #$01
.cmp_end@10:
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@1
   JMP   .if_end@7
.lb_skip@1:
   LDA   #<ae
   LDY   #$80
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$83
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$80
   LDA   (FP),Y
   CLC
   LDY   #$82
   ADC   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$83
   ADC   (FP),Y
   LDY   #$85
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$86
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$87
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$88
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$89
   STA   (FP),Y
   LDA   #<e0
   INY
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$8C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8D
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   CLC
   LDY   #$8E
   ADC   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$8F
   ADC   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDA   w1
   ORA   w0
   INY
   STA   (FP),Y
   LDA   w1+1
   ORA   w0+1
   INY
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   CLC
   LDY   #$92
   ADC   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$93
   ADC   (FP),Y
   LDY   #$95
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lnot_true@12
   LDA   #$00
   JMP   .lnot_end@13
.lnot_true@12:
   LDA   #$01
.lnot_end@13:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_end@8
   LDA   #$01
   LDY   #$98
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$F7
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$F3
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS
.if_end@8:
.if_end@7:
   LDY   #$F7
   LDA   (FP),Y
   LDY   #$99
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$9B
   STA   (FP),Y
   LDY   #$9D
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$9E
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$F7
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$A5
   STA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$A8
   STA   (FP),Y
   TAX
   LDY   #$F5
   LDA   (FP),Y
   STA   aw,X
   INY
   LDA   (FP),Y
   STA   aw+1,X
   LDY   #$A1
   LDA   (FP),Y
   LDY   #$F5
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   LDY   #$F6
   STA   (FP),Y
.if_end@5:
   LDY   #$07
   LDA   (FP),Y
   LDY   #$A9
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
.loop@0_continue:
   LDY   #$03
   LDA   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$AE
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   SBC   #$00
   LDY   #$AF
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   SBC   #$00
   LDY   #$B0
   STA   (FP),Y
   LDY   #$AE
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDY   #$AF
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDY   #$B0
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDA   vg
   LDY   #$B1
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$B4
   STA   (FP),Y
   LDY   #$B6
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$B7
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$01
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$BC
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$BD
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$BE
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$C1
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$B8
   LDA   (FP),Y
   LDY   #$C3
   STA   (FP),Y
   LDY   #$B9
   LDA   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   LDY   #$C1
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@15
.shift_loop@14:
   LDY   #$C3
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@14
.shift_done@15:
   LDA   g2
   LDY   #$C5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$C7
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C9
   STA   (FP),Y
   TAX
   LDA   a0,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$01
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$CF
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$CB
   LDA   (FP),Y
   LDY   #$D0
   ORA   (FP),Y
   LDY   #$D2
   STA   (FP),Y
   LDY   #$D4
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$D3
   STA   (FP),Y
   LDY   #$D6
   STA   (FP),Y
   LDY   #$C3
   LDA   (FP),Y
   LDY   #$D5
   EOR   (FP),Y
   LDY   #$D7
   STA   (FP),Y
   LDY   #$C4
   LDA   (FP),Y
   LDY   #$D8
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$DB
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$DD
   STA   (FP),Y
   LDY   #$DF
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$E0
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$D9
   LDA   (FP),Y
   CLC
   LDY   #$E1
   ADC   (FP),Y
   LDY   #$E3
   STA   (FP),Y
   LDY   #$DA
   LDA   (FP),Y
   ADC   #$00
   LDY   #$E4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$E5
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$E6
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$D7
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$D8
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<e0
   LDY   #$E7
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$E9
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$EA
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$EB
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   STA   HARGS+1
   LDY   #$EC
   LDA   (FP),Y
   STA   HARGS
   LDA   #$01
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   LDY   #$F0
   STA   (FP),Y
   LDY   #$F2
   STA   (FP),Y
   LDA   HARGS+7
   DEY
   STA   (FP),Y
   INY
   LDA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$F7
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

f1:
   SUBROUTINE

   ; prologue: 1 arg bytes, 109 local bytes
   SEC
   LDA   SSP
   SBC   #$6F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$6E
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   CLC
   LDA   FP
   ADC   #$01
   LDY   #$07
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   l0
   LDY   #$00
   STA   (DPTR),Y
   LDA   l0+1
   INY
   STA   (DPTR),Y
   LDA   l0+2
   INY
   STA   (DPTR),Y
   LDA   l0+3
   INY
   STA   (DPTR),Y
   LDA   #<ae
   LDY   #$09
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$10
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   CLC
   LDY   #$11
   ADC   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$14
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$15
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$16
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$18
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS
   JSR   umul8x8
   LDY   #$1C
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   CLC
   LDY   #$1B
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$1C
   ADC   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$1F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$20
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$21
   AND   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$22
   AND   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$25
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   ADC   #$00
   LDY   #$26
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$23
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$FB
   INY
   STA   (FP),Y
   DEY
   STA   (FP),Y
.loop@2_start:
   ORA   #$00
   BEQ   .loop@2_break
   LDA   #$00
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   EOR   #$FF
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$27
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   JMP   .loop@2_start
.loop@2_break:
   LDA   #<ae
   LDY   #$38
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   w1
   AND   #$01
   INY
   STA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   LDY   #$3B
   STA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$3F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   CLC
   LDY   #$40
   ADC   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   ADC   #$00
   LDY   #$43
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$44
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$45
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$47
   STA   (FP),Y
   LDA   w1
   EOR   #$FF
   INY
   STA   (FP),Y
   LDA   w1+1
   EOR   #$FF
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$4C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@17
.shift_loop@16:
   LDY   #$4F
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@16
.shift_done@17:
   LDY   #$46
   LDA   (FP),Y
   LDY   #$4E
   EOR   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4F
   EOR   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<ae
   LDY   #$52
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$56
   STA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   STA   HARGS
   TXA
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$59
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   CLC
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$5E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$61
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$80
   LDY   #$63
   STA   (FP),Y
   LDA   #<e0
   INY
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$66
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$67
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$69
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$62
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   JSR   f0
   LDY   #$6B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$70
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$6E
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS

f2:
   SUBROUTINE

   ; prologue: 5 arg bytes, 181 local bytes
   SEC
   LDA   SSP
   SBC   #$B7
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$B6
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<ae
   LDY   #$01
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   vg
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$06
   STA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$0A
   ADC   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   LDA   g2
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$14
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@19
.shift_loop@18:
   LDY   #$16
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@18
.shift_done@19:
   LDY   #$16
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$05
   LDY   #$1C
   STA   (FP),Y
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.loop@3_start:
   LDY   #$1C
   LDA   (FP),Y
   CMP   #$FF
   INY
   LDA   (FP),Y
   SBC   #$00
   INY
   LDA   (FP),Y
   SBC   #$00
   TXA
   ROL
   LDY   #$21
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@3_break
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$26
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   SBC   #$00
   LDY   #$27
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   SBC   #$00
   LDY   #$28
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   JMP   .loop@3_start
.loop@3_break:
   LDA   #$06
   LDY   #$29
   STA   (FP),Y
   LDY   #$20
   STA   (FP),Y
.loop@4_start:
   LDY   #$2A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@20
   LDA   #$00
   JMP   .cmp_end@21
.cmp_true@20:
   LDA   #$01
.cmp_end@21:
   LDY   #$2C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@12
   JMP   .loop@4_break
.lb_skip@12:
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cmp_true@22
   LDA   #$00
   JMP   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   LDY   #$31
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@11
   JMP   .case@6
.lb_skip@11:
   LDY   #$2F
   LDA   (FP),Y
   CMP   #$01
   BEQ   .cmp_true@24
   LDA   #$00
.cmp_true@24:
   LDY   #$33
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@10
   JMP   .case@7
.lb_skip@10:
   LDY   #$2F
   LDA   (FP),Y
   CMP   #$02
   BEQ   .cmp_true@26
   LDA   #$00
   JMP   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   LDY   #$35
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@9
   JMP   .case@8
.lb_skip@9:
   LDY   #$2F
   LDA   (FP),Y
   CMP   #$03
   BEQ   .cmp_true@28
   LDA   #$00
   JMP   .cmp_end@29
.cmp_true@28:
   LDA   #$01
.cmp_end@29:
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@8
   JMP   .case@9
.lb_skip@8:
   LDY   #$2F
   LDA   (FP),Y
   CMP   #$04
   BEQ   .cmp_true@30
   LDA   #$00
   JMP   .cmp_end@31
.cmp_true@30:
   LDA   #$01
.cmp_end@31:
   LDY   #$39
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@7
   JMP   .case@10
.lb_skip@7:
   LDY   #$2F
   LDA   (FP),Y
   CMP   #$05
   BEQ   .cmp_true@32
   LDA   #$00
   JMP   .cmp_end@33
.cmp_true@32:
   LDA   #$01
.cmp_end@33:
   LDY   #$3B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@6
   JMP   .case@11
.lb_skip@6:
   JMP   .switch@5_break
.case@6:
   CLC
   LDA   FP
   ADC   #$BA
   LDY   #$3D
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$3F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$40
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$50
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$A0
   INY
   STA   (DPTR),Y
   JMP   .switch@5_break
.case@7:
   LDA   #<ae
   LDY   #$41
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   vg
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$46
   STA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$49
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   CLC
   LDY   #$4A
   ADC   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$4E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$52
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   INY
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   LDA   #$05
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   LDY   #$54
   STA   (FP),Y
   LDA   HARGS+6
   INY
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   LDA   HARGS+8
   INY
   STA   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$59
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5A
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5B
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$5E
   STA   (FP),Y
   LDY   #$60
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$61
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   LDY   #$65
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$66
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$69
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   INY
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   LDY   #$69
   LDA   (FP),Y
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   LDY   #$6B
   STA   (FP),Y
   LDA   HARGS+6
   INY
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   LDA   HARGS+8
   INY
   STA   (FP),Y
   LDA   #<e0
   INY
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$71
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$72
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   JMP   .switch@5_break
.case@8:
   LDA   #$22
   STA   s1
   LDA   #$0E
   STA   s1+1
   JMP   .switch@5_break
.case@9:
   LDA   #$03
   LDY   #$73
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   w1
   INY
   STA   (FP),Y
   LDA   w1+1
   INY
   STA   (FP),Y
   LDX   #$03
.shift_loop@34:
   LDY   #$75
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@34
   STA   w0+1
   DEY
   LDA   (FP),Y
   STA   w0
   LDA   #<e1
   LDY   #$77
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$79
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$1A
   CMP   (FP),Y
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$1B
   SBC   (FP),Y
   BVC   .cmp_novf@36
   EOR   #$80
.cmp_novf@36:
   ASL
   TXA
   ROL
   EOR   #$01
   LDY   #$7F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$BC
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$B6
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS
.case@10:
   LDA   #<as
   LDY   #$82
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS
   LDA   #$02
   JSR   umul8x8
   LDY   #$85
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   CLC
   LDY   #$84
   ADC   (FP),Y
   LDY   #$86
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   LDY   #$85
   ADC   (FP),Y
   LDY   #$87
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$88
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$89
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$8A
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   STA   e1
   INY
   LDA   (FP),Y
   STA   e1+1
   INY
   LDA   (FP),Y
   STA   e1+2
   JMP   .switch@5_break
.case@11:
   LDA   #<e1
   LDY   #$8B
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$8D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$90
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$97
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$98
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lnot_true@37
   LDA   #$00
   JMP   .lnot_end@38
.lnot_true@37:
   LDA   #$01
.lnot_end@38:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_end@9
   LDA   vg
   LDY   #$9B
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   STA   vg
   LDA   s1
   INY
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   STA   s1
   LDA   #$00
   STA   s1+1
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
.if_end@9:
.switch@5_break:
   LDY   #$20
   LDA   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   JMP   .loop@4_start
.loop@4_break:
   LDA   #<as
   LDY   #$A1
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS
   JSR   umul8x8
   LDY   #$A4
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$A1
   LDA   (FP),Y
   CLC
   LDY   #$A3
   ADC   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   LDY   #$A4
   ADC   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$A7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A8
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$A9
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   STA   s1+1
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   STA   s1
   LDA   #<e1
   LDY   #$AD
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$AF
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B0
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$B1
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$B2
   STA   (FP),Y
   CMP   w0+1
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   CMP   w0
   BEQ   .cmp_true@39
.thread@1:
   LDA   #$00
   JMP   .cmp_end@40
.cmp_true@39:
   LDA   #$01
.cmp_end@40:
   LDY   #$B3
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$B5
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$BC
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

mix:
   SUBROUTINE

   ; prologue: 1 arg bytes, 12 local bytes
   SEC
   LDA   SSP
   SBC   #$0E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0D
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   acc
   STA   HARGS
   LDA   acc+1
   STA   HARGS+1
   LDA   #$05
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$01
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$05
   ADC   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$08
   STA   (FP),Y
   LDA   acc+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   CLC
   LDY   #$09
   ADC   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   acc
   INY
   LDA   (FP),Y
   STA   acc+1

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0F
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

mixw:
   SUBROUTINE

   ; prologue: 2 arg bytes, 4 local bytes
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$05
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   INY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   STA   (SSP),Y
   JSR   mix
   LDY   #$08
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix

   ; epilogue
   CLC
   LDA   FP
   ADC   #$08
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

mixl:
   SUBROUTINE

   ; prologue: 4 arg bytes, 8 local bytes
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$09
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   INY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   JSR   mixw
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$09
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

dumpg:
   SUBROUTINE

   ; prologue: 0 arg bytes, 216 local bytes
   SEC
   LDA   SSP
   SBC   #$DA
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$D9
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g0
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g2
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   w0
   LDY   #$01
   STA   (SSP),Y
   LDA   w0+1
   INY
   STA   (SSP),Y
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   w1
   LDY   #$01
   STA   (SSP),Y
   LDA   w1+1
   INY
   STA   (SSP),Y
   JSR   mixw
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   l0
   LDY   #$01
   STA   (SSP),Y
   LDA   l0+1
   INY
   STA   (SSP),Y
   LDA   l0+2
   INY
   STA   (SSP),Y
   LDA   l0+3
   INY
   STA   (SSP),Y
   JSR   mixl
   LDA   b0
   LDY   #$01
   STA   (FP),Y
   LDA   b0+1
   INY
   STA   (FP),Y
   LDA   b0+2
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$01
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mixl
   LDA   s0
   LDY   #$05
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   s1
   LDY   #$06
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<e0
   LDY   #$08
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e0
   LDY   #$0A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e0
   LDY   #$0B
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$0D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$12
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   #<e0
   LDY   #$13
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$15
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$16
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$17
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e0
   LDY   #$19
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$1B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$1E
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<e0
   LDY   #$1F
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$22
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$23
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e1
   LDY   #$24
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$26
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e1
   LDY   #$27
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$2C
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<e2
   LDY   #$2D
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e2
   LDY   #$2F
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e2
   LDY   #$30
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$32
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$33
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$34
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   vg
   LDY   #$35
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #$00
   LDY   #$36
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@12_start:
   LDY   #$38
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$10
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@42
   EOR   #$80
.cmp_novf@42:
   ASL
   LDA   #$00
   ROL
   LDY   #$3A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@12_break
   LDY   #$37
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   TAX
   LDA   a0,X
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDY   #$37
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   JMP   .loop@12_start
.loop@12_break:
   LDY   #$42
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@13_start:
   LDY   #$44
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@43
   EOR   #$80
.cmp_novf@43:
   ASL
   LDA   #$00
   ROL
   LDY   #$46
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@13_break
   LDY   #$43
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   TAX
   LDA   a1,X
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDY   #$43
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   JMP   .loop@13_start
.loop@13_break:
   LDY   #$4E
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@14_start:
   LDY   #$50
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@44
   EOR   #$80
.cmp_novf@44:
   ASL
   LDA   #$00
   ROL
   LDY   #$52
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@14_break
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   STA   HARGS
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$57
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   JMP   .loop@14_start
.loop@14_break:
   LDY   #$5C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@15_start:
   LDY   #$5E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@45
   EOR   #$80
.cmp_novf@45:
   ASL
   LDA   #$00
   ROL
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@15
   JMP   .loop@15_break
.lb_skip@15:
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$65
   STA   (FP),Y
   TAX
   LDA   al,X
   INY
   STA   (FP),Y
   LDA   al+1,X
   INY
   STA   (FP),Y
   LDA   al+2,X
   INY
   STA   (FP),Y
   LDA   al+3,X
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$66
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$67
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   JMP   .loop@15_start
.loop@15_break:
   LDY   #$6C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@16_start:
   LDY   #$6E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@46
   EOR   #$80
.cmp_novf@46:
   ASL
   LDA   #$00
   ROL
   LDY   #$70
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@14
   JMP   .loop@16_break
.lb_skip@14:
   LDA   #<as
   LDY   #$72
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$76
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$77
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   CLC
   LDY   #$78
   ADC   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$7C
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<as
   LDY   #$7D
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$82
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   CLC
   LDY   #$83
   ADC   (FP),Y
   LDY   #$85
   STA   (FP),Y
   LDY   #$7E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$86
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$87
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$88
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$89
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$8A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   JMP   .loop@16_start
.loop@16_break:
   LDY   #$8D
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@17_start:
   LDY   #$8F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$02
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@47
   EOR   #$80
.cmp_novf@47:
   ASL
   LDA   #$00
   ROL
   LDY   #$91
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@13
   JMP   .loop@17_break
.lb_skip@13:
   LDA   #<ae
   LDY   #$93
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$97
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$98
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   CLC
   LDY   #$99
   ADC   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$9D
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<ae
   LDY   #$9E
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$A3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   CLC
   LDY   #$A4
   ADC   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDY   #$9F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$A8
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A9
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$AC
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$AD
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$AB
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$AC
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$AD
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   #<ae
   LDY   #$AE
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$B2
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$B3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$AE
   LDA   (FP),Y
   CLC
   LDY   #$B4
   ADC   (FP),Y
   LDY   #$B6
   STA   (FP),Y
   LDY   #$AF
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$B8
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B9
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$BA
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<ae
   LDY   #$BC
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$BE
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C0
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$C1
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   CLC
   LDY   #$C2
   ADC   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   LDY   #$BD
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C5
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$C6
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C7
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$C8
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$C9
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$C9
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<ae
   LDY   #$CA
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$CC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$CE
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$CF
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$CA
   LDA   (FP),Y
   CLC
   LDY   #$D0
   ADC   (FP),Y
   LDY   #$D2
   STA   (FP),Y
   LDY   #$CB
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$D4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D5
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$D6
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$D7
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   JMP   .loop@17_start
.loop@17_break:

   ; epilogue
   CLC
   LDA   FP
   ADC   #$DA
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$D9
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 53 local bytes
   SEC
   LDA   SSP
   SBC   #$37
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$36
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<e1
   LDY   #$01
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$03
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$04
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$06
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$07
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$08
   STA   (FP),Y
   LDA   #$7F
   INY
   STA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDA   #$FF
   DEY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$07
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$7F
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$0C
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   LDA   #<e2
   LDY   #$0E
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e2
   LDY   #$10
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   LDY   #$12
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   JSR   mixw
   JSR   dumpg
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$E8
   LDY   #$01
   STA   (SSP),Y
   LDA   #$03
   INY
   STA   (SSP),Y
   LDA   e1
   INY
   STA   (SSP),Y
   LDA   e1+1
   INY
   STA   (SSP),Y
   LDA   e1+2
   INY
   STA   (SSP),Y
   JSR   f2
   LDY   #$16
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   JSR   dumpg
   LDA   vg
   LDY   #$18
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$AD
   LDY   #$01
   STA   (SSP),Y
   LDA   #$81
   INY
   STA   (SSP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   JSR   f0
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   JSR   dumpg
   LDA   #<ae
   LDY   #$1B
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS
   LDA   #$01
   JSR   umul8x8
   LDY   #$1E
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   CLC
   LDY   #$1D
   ADC   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$1E
   ADC   (FP),Y
   LDY   #$20
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$22
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$23
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   LDY   #$24
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   TXA
   INY
   STA   (SSP),Y
   JSR   mixw
   LDA   #<e0
   LDY   #$28
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$2D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$FF
   LDY   #$2E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$7F
   LDY   #$2F
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   e1
   INY
   STA   (SSP),Y
   LDA   e1+1
   INY
   STA   (SSP),Y
   LDA   e1+2
   INY
   STA   (SSP),Y
   JSR   f2
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   mix
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   LDY   #$32
   STA   (FP),Y
   LDA   acc+1
   AND   #$7F
   INY
   STA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   INY
   LDA   (FP),Y
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$37
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$36
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   PLA
   RTS

g0:
   DC.B  $41

g1:
   DC.B  $75

g2:
   DC.B  $2D

w1:
   DC.W  $0060

s0:
   DC.B  $0C

e2:
   DC.B  $46
   DC.B  $01

a0:
   DS.B  16

a1:
   DS.B  8

aw:
   DS.B  16

al:
   DS.B  16

as:
   DS.B  12

ae:
   DS.B  18

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   w0+1
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   STA   s1+1
   STA   e0+2
   STA   e0+3
   STA   e0+4
   STA   e0+7
   STA   e1+2
   LDA   #$11
   STA   w0
   LDA   #$66
   STA   l0
   LDA   #$5A
   STA   b0
   LDA   #$2A
   STA   s1
   LDA   #$0C
   STA   e0
   LDA   #$2D
   STA   e0+1
   LDA   #$37
   STA   e0+5
   LDA   #$28
   STA   e0+6
   LDA   #$4E
   STA   e0+8
   LDA   #$3D
   STA   e1
   LDA   #$38
   STA   e1+1
   LDA   #$6B
   STA   vg
   RTS
