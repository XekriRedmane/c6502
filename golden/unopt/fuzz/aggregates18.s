SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
z0	EQU	$26
z1	EQU	$27
gu	EQU	$29
zp	EQU	$2D
vl	EQU	$2F

f0:
   SUBROUTINE

   ; prologue: 11 arg bytes, 121 local bytes
   SEC
   LDA   SSP
   SBC   #$7B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$7A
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
   ADC   #$7C
   LDY   #$01
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   STA   zp
   DEY
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   STA   zp+1
   CLC
   LDA   FP
   ADC   #$05
   LDY   #$0B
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
   LDA   g0
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   gp
   CLC
   ADC   #$03
   INY
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LSR
   DEY
   LDA   (FP),Y
   ROR
   LDY   #$13
   STA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$18
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$19
   STA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   CLC
   LDY   #$1B
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$20
   ORA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$25
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$26
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$27
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$28
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   LDA   #<nod
   LDY   #$29
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LSR
   DEY
   LDA   (FP),Y
   ROR
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$32
   STA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$35
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   CLC
   LDY   #$36
   ADC   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$39
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0A
   LDY   #$3A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3B
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$3E
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$40
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$41
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   STA   HARGS
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$43
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   CLC
   LDY   #$44
   ADC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   ADC   #$00
   LDY   #$47
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$4A
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$48
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$05
   LDA   (FP),Y
   STA   mm+6
   INY
   LDA   (FP),Y
   STA   mm+7
   INY
   LDA   (FP),Y
   STA   mm+8
   INY
   LDA   (FP),Y
   STA   mm+9
   INY
   LDA   (FP),Y
   STA   mm+10
   INY
   LDA   (FP),Y
   STA   mm+11
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$4C
   STA   (FP),Y
   LDA   z0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$00
   LDA   (zp),Y
   LDY   #$4F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   CLC
   LDY   #$52
   ADC   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   CLC
   LDY   #$57
   ADC   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<gu
   INY
   STA   (FP),Y
   LDA   #>gu
   INY
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$62
   STA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$63
   STA   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   CLC
   LDY   #$65
   ADC   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$68
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$69
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   SEC
   LDY   #$6A
   SBC   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6F
   AND   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDY   #$75
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   INY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$01
   LDY   #$76
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<by
   INY
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   STA   zp+1
   DEY
   LDA   (FP),Y
   STA   zp
   LDA   #$01
   TAX

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$86
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$7A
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

f1:
   SUBROUTINE

   TXA
   PHA
   ; prologue: 1 arg bytes, 58 local bytes
   SEC
   LDA   SSP
   SBC   #$3C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$3B
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   z0
   BEQ   .lnot_true@0
   LDA   #$00
   JMP   .lnot_end@1
.lnot_true@0:
   LDA   #$01
.lnot_end@1:
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@2
   JMP   .or_true@0
.lb_skip@2:
   LDA   gp
   CLC
   ADC   #$03
   LDY   #$03
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$07
   STA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$08
   STA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   CLC
   LDY   #$0A
   ADC   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$04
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
   ORA   #$00
   BEQ   .lnot_true@2
   LDA   #$00
   JMP   .lnot_end@3
.lnot_true@2:
   LDA   #$01
.lnot_end@3:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@0
   LDY   #$11
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@1
.or_true@0:
   LDA   #$01
   LDY   #$11
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@1:
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@1
   JMP   .if_end@2
.lb_skip@1:
   LDA   #<by
   LDY   #$13
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$10
   LDY   #$15
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$16
   STA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDA   #$05
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<by
   INY
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
.loop@0_start:
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$21
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$22
   STA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$23
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$0F
   LDY   #$26
   STA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$2B
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2C
   STA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$28
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1A
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$2D
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   ORA   #$00
   BEQ   .lb_skip@0
   JMP   .loop@0_start
.lb_skip@0:
.if_end@2:
   LDA   #$01
   LDY   #$2E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDA   #$01
   DEY
   STA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$02
   INY
   STA   (FP),Y
   LDA   gp
   CLC
   ADC   #$07
   INY
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$02
   LDY   #$00
   STA   (DPTR),Y
   CLC
   LDA   FP
   ADC   #$3D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$3B
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   TAX
   RTS

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 49 local bytes
   SEC
   LDA   SSP
   SBC   #$33
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$32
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
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@4
   JMP   .if_end@4
.lb_skip@4:
   LDY   #$06
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$08
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   LDA   #<nod
   INY
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$0F
   STA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$12
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   LDY   #$13
   ADC   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$16
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   JSR   f2
   LDY   #$17
   STA   (FP),Y
   ORA   #$00
   BEQ   .if_end@5
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   STA   g0
.if_end@5:
.if_end@4:
   LDA   #$7F
   LDY   #$1A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<by
   INY
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
.loop@1_start:
   LDA   #<by
   LDY   #$20
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$20
   LDY   #$22
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$23
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$1E
   SBC   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$1F
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$24
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@3
   JMP   .loop@1_break
.lb_skip@3:
   LDY   #$1E
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$26
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$29
   EOR   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$2E
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1E
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$30
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$31
   STA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
   LDA   z0

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$36
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$32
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

   ; prologue: 2 arg bytes, 10 local bytes
   SEC
   LDA   SSP
   SBC   #$0C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0B
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   h
   LDY   #$01
   STA   (FP),Y
   LDA   h+1
   INY
   STA   (FP),Y
   LDX   #$05
.shift_loop@6:
   LDY   #$01
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@6
   LDA   h+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   LSR
   STA   (FP),Y
   LSR
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$03
   ORA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0D
   EOR   (FP),Y
   LDY   #$07
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0E
   EOR   (FP),Y
   LDY   #$08
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$09
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   h
   INY
   LDA   (FP),Y
   STA   h+1

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0E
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

sum_scalars:
   SUBROUTINE

   ; prologue: 0 arg bytes, 44 local bytes
   SEC
   LDA   SSP
   SBC   #$2E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$2D
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   z0
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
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
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   z1
   LDY   #$01
   STA   (SSP),Y
   LDA   z1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   gl
   LDY   #$03
   STA   (FP),Y
   LDA   gl+1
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
   LDY   #$04
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   gl+2
   LDY   #$05
   STA   (FP),Y
   LDA   gl+3
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0A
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
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<gu
   LDY   #$0B
   STA   (FP),Y
   LDA   #>gu
   INY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$0E
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   LDY   #$0D
   ADC   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$0E
   ADC   (FP),Y
   LDY   #$10
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$12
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
   LDY   #$12
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<gu
   LDY   #$13
   STA   (FP),Y
   LDA   #>gu
   INY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$01
   JSR   umul8x8
   LDY   #$16
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   CLC
   LDY   #$15
   ADC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$16
   ADC   (FP),Y
   LDY   #$18
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$1A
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
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   vw
   LDY   #$1B
   STA   (FP),Y
   LDA   vw+1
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
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   vl
   LDY   #$1D
   STA   (FP),Y
   LDA   vl+1
   INY
   STA   (FP),Y
   LDA   vl+2
   INY
   STA   (FP),Y
   LDA   vl+3
   INY
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$22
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
   LDY   #$22
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   vl
   LDY   #$23
   STA   (FP),Y
   LDA   vl+1
   INY
   STA   (FP),Y
   LDA   vl+2
   INY
   STA   (FP),Y
   LDA   vl+3
   INY
   STA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDA   #$00
   LDY   #$29
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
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
   JSR   mix

   ; epilogue
   CLC
   LDA   FP
   ADC   #$2E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$2D
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

sum_node:
   SUBROUTINE

   ; prologue: 1 arg bytes, 155 local bytes
   SEC
   LDA   SSP
   SBC   #$9D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$9C
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<nod
   LDY   #$01
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$06
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$07
   ADC   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$0E
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$13
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   CLC
   LDY   #$14
   ADC   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$18
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$19
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$1B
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
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$1C
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$21
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   CLC
   LDY   #$22
   ADC   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$03
   LDY   #$26
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$27
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   CLC
   LDY   #$2B
   ADC   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$2F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$32
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$37
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   CLC
   LDY   #$38
   ADC   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$03
   LDY   #$3C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$3E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$40
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$43
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$48
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   CLC
   LDY   #$49
   ADC   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$07
   LDY   #$4D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$4F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$52
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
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
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$57
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   CLC
   LDY   #$58
   ADC   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$07
   LDY   #$5C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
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
   LDY   #$61
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$62
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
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
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$67
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   CLC
   LDY   #$68
   ADC   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0A
   LDY   #$6C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6D
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$6F
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   CLC
   LDY   #$6E
   ADC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$6F
   ADC   (FP),Y
   LDY   #$71
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$73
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
   LDY   #$73
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$74
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$76
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$78
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$79
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   CLC
   LDY   #$7A
   ADC   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0A
   LDY   #$7E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7F
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$01
   JSR   umul8x8
   LDY   #$81
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$7E
   LDA   (FP),Y
   CLC
   LDY   #$80
   ADC   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$81
   ADC   (FP),Y
   LDY   #$83
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$84
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$85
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
   LDY   #$85
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$86
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$88
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$8B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   CLC
   LDY   #$8C
   ADC   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0E
   LDY   #$90
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$91
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$93
   STA   (FP),Y
   LDA   #<nod
   INY
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   SEC
   LDY   #$94
   SBC   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$95
   SBC   (FP),Y
   LDY   #$97
   STA   (FP),Y
   STA   HARGS+1
   DEY
   LDA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$98
   STA   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDA   HARGS+5
   DEY
   STA   (FP),Y
   LDY   #$9B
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
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix

   ; epilogue
   CLC
   LDA   FP
   ADC   #$9E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$9C
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

sum_tables:
   SUBROUTINE

   ; prologue: 1 arg bytes, 133 local bytes
   SEC
   LDA   SSP
   SBC   #$87
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$86
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<tt
   LDY   #$01
   STA   (FP),Y
   LDA   #>tt
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$06
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$07
   ADC   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<tt
   LDY   #$0E
   STA   (FP),Y
   LDA   #>tt
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$13
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   CLC
   LDY   #$14
   ADC   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$18
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$19
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1A
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<tt
   LDY   #$1E
   STA   (FP),Y
   LDA   #>tt
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$23
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   CLC
   LDY   #$24
   ADC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$27
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$28
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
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
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$88
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   STA   HARGS
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$32
   STA   (FP),Y
   TAX
   LDA   wt,X
   INY
   STA   (FP),Y
   LDA   wt+1,X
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
   LDY   #$34
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<m2
   LDY   #$35
   STA   (FP),Y
   LDA   #>m2
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$3A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   CLC
   LDY   #$3B
   ADC   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3E
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   CLC
   LDY   #$42
   ADC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$3E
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
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<m2
   LDY   #$49
   STA   (FP),Y
   LDA   #>m2
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$4E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   CLC
   LDY   #$4F
   ADC   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$52
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$53
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$54
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$55
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<mm
   LDY   #$58
   STA   (FP),Y
   LDA   #>mm
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$5C
   STA   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$06
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   CLC
   LDY   #$60
   ADC   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   ADC   #$00
   LDY   #$63
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$64
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$65
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$67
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
   LDY   #$67
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   LDA   #<mm
   LDY   #$68
   STA   (FP),Y
   LDA   #>mm
   INY
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$6C
   STA   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$06
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$6F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   CLC
   LDY   #$70
   ADC   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   ADC   #$00
   LDY   #$73
   STA   (FP),Y
   LDY   #$88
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   CLC
   LDY   #$77
   ADC   (FP),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$73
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
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$88
   LDA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$80
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   TAX
   LDA   vb,X
   INY
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix

   ; epilogue
   CLC
   LDA   FP
   ADC   #$88
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$86
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

sum_rest:
   SUBROUTINE

   ; prologue: 0 arg bytes, 78 local bytes
   SEC
   LDA   SSP
   SBC   #$50
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$4F
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$00
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@2_start:
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@8
   EOR   #$80
.cmp_novf@8:
   ASL
   LDA   #$00
   ROL
   LDY   #$05
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@2_break
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$02
   LDA   (FP),Y
   DEY
   STA   (SSP),Y
   JSR   sum_node
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$02
   LDA   (FP),Y
   DEY
   STA   (SSP),Y
   JSR   sum_tables
   LDY   #$02
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@3_start:
   LDY   #$0B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$28
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@3_break
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   TAX
   LDA   by,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   JMP   .loop@3_start
.loop@3_break:
   LDY   #$17
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@4_start:
   LDY   #$19
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$10
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@5
   JMP   .loop@4_break
.lb_skip@5:
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   TAX
   LDA   buf,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$18
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   TAX
   LDA   sb,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$18
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   JMP   .loop@4_start
.loop@4_break:
   LDA   #<by
   LDY   #$2B
   STA   (FP),Y
   LDA   #>by
   INY
   STA   (FP),Y
   LDA   zp+1
   CMP   (FP),Y
   BNE   .thread@0
   LDA   zp
   DEY
   CMP   (FP),Y
   BEQ   .cmp_true@11
.thread@0:
   LDA   #$00
   JMP   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
   LDY   #$2D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$2F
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<nod
   LDY   #$31
   STA   (FP),Y
   LDA   #>nod
   INY
   STA   (FP),Y
   LDA   gp
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDA   gp+1
   DEY
   SBC   (FP),Y
   LDY   #$34
   STA   (FP),Y
   STA   HARGS+1
   DEY
   LDA   (FP),Y
   STA   HARGS
   LDA   #$10
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$35
   STA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDA   HARGS+5
   DEY
   STA   (FP),Y
   LDY   #$38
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
   LDY   #$38
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   CLC
   LDA   FP
   ADC   #$39
   LDY   #$3D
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
   LDA   gf
   LDY   #$00
   STA   (DPTR),Y
   LDA   gf+1
   INY
   STA   (DPTR),Y
   LDA   gf+2
   INY
   STA   (DPTR),Y
   LDA   gf+3
   INY
   STA   (DPTR),Y
   CLC
   LDA   FP
   ADC   #$39
   LDY   #$41
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$40
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   CLC
   LDY   #$3F
   ADC   (FP),Y
   LDY   #$43
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$40
   ADC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$46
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
   LDY   #$46
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix
   CLC
   LDA   FP
   ADC   #$39
   LDY   #$49
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$01
   JSR   umul8x8
   LDY   #$48
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   CLC
   LDY   #$47
   ADC   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$48
   ADC   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$4E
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
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mix

   ; epilogue
   CLC
   LDA   FP
   ADC   #$50
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$4F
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

   ; prologue: 0 arg bytes, 178 local bytes
   SEC
   LDA   SSP
   SBC   #$B4
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$B3
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$01
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDA   #$01
   DEY
   STA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   STA   HARGS
   LDA   #$06
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$08
   STA   (FP),Y
   TAX
   LDA   mm,X
   INY
   STA   (FP),Y
   LDA   mm+1,X
   INY
   STA   (FP),Y
   LDA   mm+2,X
   INY
   STA   (FP),Y
   LDA   mm+3,X
   INY
   STA   (FP),Y
   LDA   mm+4,X
   INY
   STA   (FP),Y
   LDA   mm+5,X
   INY
   STA   (FP),Y
   LDA   z0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ASL
   LDA   #$00
   ROL
   LDY   #$11
   STA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDA   #<gu
   INY
   STA   (FP),Y
   LDA   #>gu
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   gu
   LDY   #$16
   STA   (FP),Y
   LDA   gu+1
   INY
   STA   (FP),Y
   LDA   gu+2
   INY
   STA   (FP),Y
   LDA   gu+3
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$09
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   JSR   f0
   LDY   #$1A
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1C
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
   CLC
   LDY   #$1D
   ADC   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   STA   g0
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #$80
   LDY   #$26
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$80
   LDY   #$01
   STA   (SSP),Y
   JSR   f1
   LDA   g0
   LDY   #$27
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   #<tt
   LDY   #$29
   STA   (FP),Y
   LDA   #>tt
   INY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS
   LDA   #$02
   JSR   umul8x8
   LDY   #$2C
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   CLC
   LDY   #$2B
   ADC   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2C
   ADC   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$2F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$30
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$31
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f2
   LDY   #$33
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   g1
   DEY
   EOR   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   g1
   INY
   LDA   (FP),Y
   STA   g1+1
   LDA   g0
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   g0
   LDY   #$3A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$03
   STA   HARGS
   LDA   (FP),Y
   JSR   umul8x8
   LDY   #$3F
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$40
   LDY   #$46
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
   LDA   (zp),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$49
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$46
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$4B
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   LDA   gp
   CLC
   ADC   #$0E
   LDY   #$4D
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$50
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$51
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$52
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$55
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   ADC   #$00
   LDY   #$56
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$53
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<tt
   LDY   #$57
   STA   (FP),Y
   LDA   #>tt
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LSR
   DEY
   LDA   (FP),Y
   ROR
   LDY   #$5B
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$60
   STA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$63
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   CLC
   LDY   #$64
   ADC   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$58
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   z0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$6B
   EOR   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   gp
   CLC
   ADC   #$0A
   LDY   #$70
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$73
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$75
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$40
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   JSR   f0
   LDY   #$76
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$78
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   CLC
   LDY   #$7B
   ADC   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   STA   g0
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDA   gp
   CLC
   ADC   #$0A
   LDY   #$82
   STA   (FP),Y
   LDA   gp+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   z0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LSR
   DEY
   LDA   (FP),Y
   ROR
   LDY   #$86
   STA   (FP),Y
   LDY   #$88
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$8B
   STA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$8C
   STA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   CLC
   LDY   #$8E
   ADC   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   ADC   #$00
   LDY   #$91
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$92
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   CLC
   LDY   #$95
   ADC   (FP),Y
   LDY   #$97
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$99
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
   LDA   g0
   LDY   #$9A
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   LDY   #$00
   LDA   (zp),Y
   LDY   #$9C
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$9F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$A0
   EOR   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$A4
   STA   (FP),Y
   LDA   #$00
   DEY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDA   gp
   INY
   STA   (SSP),Y
   LDA   gp+1
   INY
   STA   (SSP),Y
   JSR   f2
   LDY   #$A5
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
   CLC
   LDY   #$A6
   ADC   (FP),Y
   LDY   #$AA
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   STA   g0
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   mix
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   g1
   LDY   #$01
   STA   (SSP),Y
   LDA   g1+1
   INY
   STA   (SSP),Y
   JSR   mix
   JSR   sum_scalars
   JSR   sum_rest
   LDA   h
   LDY   #$AF
   STA   (FP),Y
   LDA   h+1
   AND   #$7F
   INY
   STA   (FP),Y
   LDY   #$B2
   STA   (FP),Y
   LDY   #$AF
   LDA   (FP),Y
   LDY   #$B1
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
   ADC   #$B4
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$B3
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
   DC.B  $03

g1:
   DC.W  $02BC

gl:
   DC.L  $89ABCDEF

gf:
   DC.L  $40200000

gd:
   DC.L  $00000000
   DC.L  $C01F0000

nod:
   DC.B  $01
   DC.W  $0002
   DC.B  $03, $04, $05, $06
   DC.B  $07
   DC.W  $0008
   DC.L  $00000009
   DC.W  nod+16
   DC.B  $0B
   DC.W  $012C
   DC.B  $01, $00, $00, $00
   DC.B  $02
   DC.W  $0258
   DC.B  $01, $02, $03, $04
   DC.W  nod+32
   DS.B  14
   DC.W  nod+48
   DC.B  $FF
   DS.B  13
   DC.W  nod

gp:
   DC.W  nod+32

ps:
   DC.W  nod+32
   DC.W  nod
   DC.W  nod+16

tt:
   DC.B  $01
   DC.B  $FF
   DC.B  $02, $03
   DC.B  $04
   DC.B  $05
   DS.B  3
   DC.B  $80
   DS.B  6

mm:
   DC.B  $01, $02, $03, $04
   DC.W  $0005
   DC.B  $09, $00, $00, $00
   DC.W  $03E8

by:
   DC.B  $01, $02, $03, $FA, $80, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00
   DC.B  $00, $00, $00, $00, $00, $00, $00, $00

wt:
   DC.W  $0001
   DC.W  $0100
   DC.W  $FFFF
   DC.W  $0080

m2:
   DS.B  16

buf:
   DC.B  $48, $65, $6C, $6C, $6F, $2C, $20, $77, $6F, $72, $00, $00, $00, $00, $00, $00

sb:
   DC.B  $68, $65, $6C, $70, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00, $00

msg:
   DC.B  $73, $6F, $6D, $65, $20, $74, $65, $78, $74, $20, $7A, $00

vb:
   DC.B  $01, $02, $03

vw:
   DC.W  $0009

h:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   gu+1
   STA   gu+2
   STA   gu+3
   STA   vl
   STA   vl+1
   STA   vl+3
   LDA   #$09
   STA   z0
   LDA   #$34
   STA   z1
   LDA   #$12
   STA   z1+1
   LDA   #$4D
   STA   gu
   LDA   #<by
   STA   zp
   LDA   #>by
   STA   zp+1
   LDA   #$01
   STA   vl+2
   RTS
