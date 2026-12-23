SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
s0	EQU	$2B
e2	EQU	$2C

f0:
   SUBROUTINE

   ; prologue: 7 arg bytes, 204 local bytes
   SEC
   LDA   SSP
   SBC   #$CE
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$CD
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
   ADC   #$01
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
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$13
   STA   (FP),Y
   LDA   l0
   SEC
   LDY   #$10
   SBC   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDA   l0+1
   LDY   #$11
   SBC   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDA   l0+2
   LDY   #$12
   SBC   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDA   l0+3
   LDY   #$13
   SBC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<ae
   INY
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
   LDY   #$28
   STA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$2B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   CLC
   LDY   #$2C
   ADC   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$30
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$31
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$32
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   AND   #$0F
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$39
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
   LDA   vg
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   SEC
   LDY   #$3E
   SBC   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$43
   ORA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$46
   STA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cmp_true@0
   LDA   #$00
   JMP   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDY   #$4A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .case@1
   LDY   #$48
   LDA   (FP),Y
   CMP   #$01
   BEQ   .cmp_true@2
   LDA   #$00
.cmp_true@2:
   LDY   #$4C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .case@2
   LDY   #$48
   LDA   (FP),Y
   CMP   #$02
   BEQ   .cmp_true@4
   LDA   #$00
   JMP   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   LDY   #$4E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@2
   JMP   .case@3
.lb_skip@2:
   JMP   .switch@0_break
.case@1:
   LDA   #$03
   LDY   #$50
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$53
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   TAX
   LDA   #$03
   STA   a0,X
   JMP   .switch@0_break
.case@2:
   LDA   #<ae
   LDY   #$56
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
   LDY   #$5B
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   CLC
   LDY   #$5F
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   ADC   #$00
   LDY   #$62
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$63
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
   AND   #$0F
   LDY   #$67
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$69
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
   LDY   #$63
   LDA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$6B
   ADC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #<e1
   LDY   #$72
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$74
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$80
   LDY   #$77
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@0
   LDA   #$02
   LDY   #$79
   STA   (FP),Y
   STA   g1
.lb_skip@0:
   JMP   .switch@0_break
.case@3:
   LDA   q0
   ORA   q0
   LDY   #$7A
   STA   (FP),Y
   LDA   q0+1
   ORA   q0+1
   INY
   STA   (FP),Y
   LDA   q0+2
   ORA   q0+2
   INY
   STA   (FP),Y
   LDA   q0+3
   ORA   q0+3
   INY
   STA   (FP),Y
   LDA   q0+4
   ORA   q0+4
   INY
   STA   (FP),Y
   LDA   q0+5
   ORA   q0+5
   INY
   STA   (FP),Y
   LDA   q0+6
   ORA   q0+6
   INY
   STA   (FP),Y
   LDA   q0+7
   ORA   q0+7
   INY
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   STA   q0
   INY
   LDA   (FP),Y
   STA   q0+1
   INY
   LDA   (FP),Y
   STA   q0+2
   INY
   LDA   (FP),Y
   STA   q0+3
   INY
   LDA   (FP),Y
   STA   q0+4
   INY
   LDA   (FP),Y
   STA   q0+5
   INY
   LDA   (FP),Y
   STA   q0+6
   INY
   LDA   (FP),Y
   STA   q0+7
.switch@0_break:
   LDA   #$03
   LDY   #$20
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@4_start:
   LDY   #$20
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .lb_skip@1
   JMP   .loop@4_break
.lb_skip@1:
   LDY   #$D3
   LDA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDY   #$D4
   LDA   (FP),Y
   LDY   #$83
   STA   (FP),Y
   LDY   #$D5
   LDA   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDA   b0
   LDY   #$D3
   STA   (FP),Y
   LDA   b0+1
   INY
   STA   (FP),Y
   LDA   b0+2
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   STA   b0
   INY
   LDA   (FP),Y
   STA   b0+1
   INY
   LDA   (FP),Y
   STA   b0+2
   LDY   #$20
   LDA   (FP),Y
   LDY   #$85
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$86
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$87
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$88
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   SBC   #$00
   LDY   #$89
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   SBC   #$00
   LDY   #$8A
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   JMP   .loop@4_start
.loop@4_break:
   LDA   #<ae
   LDY   #$8B
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS
   LDA   #$01
   JSR   umul8x8
   LDY   #$8E
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   CLC
   LDY   #$8D
   ADC   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$8E
   ADC   (FP),Y
   LDY   #$90
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$91
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$92
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$97
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   ADC   #$00
   LDY   #$98
   STA   (FP),Y
   LDY   #$95
   LDA   (FP),Y
   ADC   #$00
   LDY   #$99
   STA   (FP),Y
   LDY   #$96
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9A
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$98
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDA   vg
   LDY   #$9B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$9E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   TAX
   LDA   a1,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LSR
   LSR
   LSR
   LSR
   LSR
   LSR
   LDY   #$A4
   STA   (FP),Y
   LDA   #$00
   ASL
   ASL
   ORA   (FP),Y
   STA   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   AND   #$07
   LDY   #$AC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$AE
   STA   (FP),Y
   TAX
   LDA   a1,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<e1
   INY
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$B4
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$B7
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$B9
   STA   (FP),Y
   LDY   #$BB
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$BA
   STA   (FP),Y
   LDY   #$BD
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   DEY
   LDA   (FP),Y
   JSR   umul8x8
   LDY   #$BF
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$B0
   LDA   (FP),Y
   LDY   #$C0
   STA   (FP),Y
   LDY   #$B1
   LDA   (FP),Y
   LDY   #$C1
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@7
.shift_loop@6:
   LDY   #$C1
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@6
.shift_done@7:
   LDY   #$C0
   LDA   (FP),Y
   AND   #$F8
   LDY   #$C2
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$C3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$C5
   EOR   (FP),Y
   LDY   #$C7
   STA   (FP),Y
   LDY   #$C9
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$C8
   STA   (FP),Y
   LDA   #$00
   LDY   #$CB
   STA   (FP),Y
   INY
   STA   (FP),Y
   STA   HARGS+9
   STA   HARGS+10
   LDY   #$CA
   LDA   (FP),Y
   STA   HARGS+8

   ; epilogue
   CLC
   LDA   FP
   ADC   #$D5
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$CD
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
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

   ; prologue: 0 arg bytes, 232 local bytes
   SEC
   LDA   SSP
   SBC   #$EA
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$E9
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
   LDA   q0
   LDY   #$35
   STA   (FP),Y
   LDA   q0+1
   INY
   STA   (FP),Y
   LDA   q0+2
   INY
   STA   (FP),Y
   LDA   q0+3
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$35
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   q0+2
   LDY   #$39
   STA   (FP),Y
   LDA   q0+3
   INY
   STA   (FP),Y
   LDA   q0+4
   INY
   STA   (FP),Y
   LDA   q0+5
   INY
   STA   (FP),Y
   LDA   q0+6
   INY
   STA   (FP),Y
   LDA   q0+7
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$44
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$41
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   vg
   LDY   #$45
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
   LDY   #$46
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@5_start:
   LDY   #$48
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$10
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   LDY   #$4A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@5_break
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4E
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
   LDY   #$47
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   JMP   .loop@5_start
.loop@5_break:
   LDY   #$52
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@6_start:
   LDY   #$54
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   LDY   #$56
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@6_break
   LDY   #$53
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5A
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
   LDY   #$53
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   JMP   .loop@6_start
.loop@6_break:
   LDY   #$5E
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@7_start:
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   LDY   #$62
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@7_break
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$66
   STA   (FP),Y
   STA   HARGS
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$67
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
   LDY   #$69
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   JMP   .loop@7_start
.loop@7_break:
   LDY   #$6C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@8_start:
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
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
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
   BNE   .lb_skip@5
   JMP   .loop@8_break
.lb_skip@5:
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$75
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
   LDY   #$76
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   JMP   .loop@8_start
.loop@8_break:
   LDY   #$7C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@9_start:
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@12
   EOR   #$80
.cmp_novf@12:
   ASL
   LDA   #$00
   ROL
   LDY   #$80
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@4
   JMP   .loop@9_break
.lb_skip@4:
   LDA   #<as
   LDY   #$82
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$86
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$87
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   CLC
   LDY   #$88
   ADC   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$8C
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
   LDY   #$8D
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$92
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   CLC
   LDY   #$93
   ADC   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$96
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$97
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$98
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$99
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$9A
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
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   JMP   .loop@9_start
.loop@9_break:
   LDY   #$9D
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@10_start:
   LDY   #$9F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$02
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   LDY   #$A1
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@3
   JMP   .loop@10_break
.lb_skip@3:
   LDA   #<ae
   LDY   #$A3
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$A8
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$A3
   LDA   (FP),Y
   CLC
   LDY   #$A9
   ADC   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$A4
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AC
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$AD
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
   LDY   #$AE
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$9E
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
   ADC   #$01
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
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$BB
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$BC
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$BD
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$BA
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$BB
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   #<ae
   LDY   #$BE
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$C0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C2
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$C3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   CLC
   LDY   #$C4
   ADC   (FP),Y
   LDY   #$C6
   STA   (FP),Y
   LDY   #$BF
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$C8
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C9
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$CA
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
   LDY   #$CC
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$CE
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$D0
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$D1
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$CC
   LDA   (FP),Y
   CLC
   LDY   #$D2
   ADC   (FP),Y
   LDY   #$D4
   STA   (FP),Y
   LDY   #$CD
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D5
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$D6
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D7
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$D8
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$D9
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
   LDY   #$D9
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<ae
   LDY   #$DA
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$DC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$DE
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$DF
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$DA
   LDA   (FP),Y
   CLC
   LDY   #$E0
   ADC   (FP),Y
   LDY   #$E2
   STA   (FP),Y
   LDY   #$DB
   LDA   (FP),Y
   ADC   #$00
   LDY   #$E3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$E4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$E5
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$E6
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
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$E7
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   JMP   .loop@10_start
.loop@10_break:

   ; epilogue
   CLC
   LDA   FP
   ADC   #$EA
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$E9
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

   ; prologue: 0 arg bytes, 45 local bytes
   SEC
   LDA   SSP
   SBC   #$2F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$2E
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   l0
   LDY   #$01
   STA   (FP),Y
   LDA   l0+1
   INY
   STA   (FP),Y
   LDA   l0+2
   INY
   STA   (FP),Y
   LDA   l0+3
   INY
   STA   (FP),Y
   LDA   b0
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDA   b0+1
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   b0+2
   SBC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$07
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
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   JSR   f0
   LDA   HARGS+8
   LDY   #$08
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$10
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
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mixl
   JSR   dumpg
   LDA   g2
   LDY   #$12
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$14
   STA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$17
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
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f0
   LDA   HARGS+8
   LDY   #$20
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$28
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
   LDY   #$26
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mixl
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   LDY   #$2A
   STA   (FP),Y
   LDA   acc+1
   AND   #$7F
   INY
   STA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2C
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
   ADC   #$2F
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$2E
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
   DC.B  $1A

g1:
   DC.B  $69

w0:
   DC.W  $0042

w1:
   DC.W  $0009

b0:
   DC.B  $6E
   DS.B  2

s1:
   DC.W  $0024

e0:
   DC.B  $16
   DC.L  $00000057
   DC.B  $26
   DC.W  $0054
   DC.B  $2E

e1:
   DC.B  $62
   DC.W  $001E

q0:
   DC.L  $00000011
   DC.L  $00000000

vg:
   DC.B  $44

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
   STA   l0+1
   STA   l0+2
   STA   l0+3
   LDA   #$67
   STA   g2
   LDA   #$2E
   STA   l0
   LDA   #$2D
   STA   s0
   LDA   #$30
   STA   e2
   LDA   #$05
   STA   e2+1
   RTS
