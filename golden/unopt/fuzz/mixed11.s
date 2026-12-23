SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g2	EQU	$26
l0	EQU	$27
b0	EQU	$2B
s0	EQU	$2E
e1	EQU	$2F
e2	EQU	$32

f0:
   SUBROUTINE

   ; prologue: 2 arg bytes, 67 local bytes
   SEC
   LDA   SSP
   SBC   #$45
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$44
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
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   g2
   INY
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
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$0A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   CLC
   LDY   #$0B
   ADC   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$0F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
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
   LDA   aw+12
   INY
   STA   (FP),Y
   LDA   aw+13
   INY
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   CLC
   LDY   #$13
   ADC   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$14
   ADC   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDA   #$FF
   CLC
   DEY
   ADC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDA   #$00
   DEY
   ADC   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDA   #$00
   LDY   #$1B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$1D
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1E
   STA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   LDY   #$1F
   STA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
.loop@0_start:
   LDY   #$20
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$07
   DEY
   CMP   (FP),Y
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$22
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@0_break
   LDA   s1
   LDY   #$24
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDA   #<e0
   LDY   #$28
   STA   (FP),Y
   LDA   #>e0
   INY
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
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$33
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
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$37
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$3B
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
   LDY   #$38
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDA   #<e0
   LDY   #$40
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$42
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$43
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$30
   LDA   (FP),Y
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

   ; epilogue
   CLC
   LDA   FP
   ADC   #$47
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$44
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f1:
   SUBROUTINE

   ; prologue: 2 arg bytes, 89 local bytes
   SEC
   LDA   SSP
   SBC   #$5B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$5A
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   aw+14
   LDY   #$01
   STA   (FP),Y
   LDA   aw+15
   INY
   STA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$5C
   LDY   #$07
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   LDA   #$00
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
   LDA   g0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$11
   STA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$14
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   CLC
   LDY   #$15
   ADC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$18
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$19
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$1C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1E
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$09
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #<e2
   INY
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   e2
   LDA   #$00
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@1_start:
   LDY   #$28
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@1
   DEY
   LDA   (FP),Y
   CMP   #$06
   BNE   .cmp_true@1
   LDA   #$00
   JMP   .cmp_end@2
.cmp_true@1:
   LDA   #$01
.cmp_end@2:
   LDY   #$2A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@0
   JMP   .loop@1_break
.lb_skip@0:
   LDA   s1
   LDY   #$2C
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   s1
   INY
   LDA   (FP),Y
   STA   s1+1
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
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$33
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
   LDY   #$36
   STA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$39
   STA   (FP),Y
   TAX
   LDY   #$32
   LDA   (FP),Y
   STA   aw,X
   INY
   LDA   (FP),Y
   STA   aw+1,X
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$3C
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$3F
   STA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
   LDA   #<e0
   LDY   #$40
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$42
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$43
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$45
   STA   (FP),Y
   LDA   #<ae
   INY
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$49
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   CLC
   LDY   #$48
   ADC   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$49
   ADC   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$4C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4D
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$4F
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
   LDY   #$52
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@5
.shift_loop@4:
   LDY   #$54
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@4
.shift_done@5:
   LDY   #$44
   LDA   (FP),Y
   CLC
   LDY   #$54
   ADC   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$55
   ADC   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$56
   ORA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$57
   ORA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$5D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$5A
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f2:
   SUBROUTINE

   ; prologue: 2 arg bytes, 203 local bytes
   SEC
   LDA   SSP
   SBC   #$CD
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$CC
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<e0
   LDY   #$01
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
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
   SEC
   INY
   LDA   (FP),Y
   SBC   #$80
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cond_else@0
   LDA   g2
   LDY   #$09
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$0B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0D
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
   DEY
   LDA   (FP),Y
   LSR
   LSR
   LDY   #$11
   STA   (FP),Y
   LDA   #$00
   ASL
   ASL
   ASL
   ASL
   ASL
   ASL
   ORA   (FP),Y
   STA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   JMP   .cond_end@1
.cond_else@0:
   LDA   #<e1
   LDY   #$18
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$1A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   e2
   LDY   #$1F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   CLC
   LDY   #$20
   ADC   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
.cond_end@1:
   LDY   #$27
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$2F
   STA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$32
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   CLC
   LDY   #$33
   ADC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$37
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$38
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$3A
   STA   (FP),Y
   LDA   w0
   EOR   #$FF
   INY
   STA   (FP),Y
   LDA   w0+1
   EOR   #$FF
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
   ADC   #$06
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
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$42
   STA   (FP),Y
   LDA   #$E4
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDA   #$4D
   DEY
   SBC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$43
   ORA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$44
   ORA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$45
   EOR   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$46
   EOR   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$47
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   SEC
   LDA   #$00
   SBC   #$01
   LDY   #$49
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@2_start:
   LDA   #<e2
   LDY   #$4B
   STA   (FP),Y
   LDA   #>e2
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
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
   LDA   #<e0
   INY
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   SEC
   LDY   #$57
   SBC   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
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
   LDY   #$28
   LDA   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   CLC
   LDY   #$63
   ADC   (FP),Y
   LDY   #$65
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$67
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$40
   LDY   #$6A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@2
   JMP   .if_end@2
.lb_skip@2:
   LDA   #<as
   LDY   #$6C
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   w0
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   LDY   #$6F
   STA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$73
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   CLC
   LDY   #$74
   ADC   (FP),Y
   LDY   #$76
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$77
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$78
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$79
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$7B
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$80
   STA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$83
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   CLC
   LDY   #$84
   ADC   (FP),Y
   LDY   #$86
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$87
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$88
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$89
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   CLC
   LDA   #$01
   LDY   #$8A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<ae
   INY
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDA   g2
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$90
   STA   (FP),Y
   LDY   #$92
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$93
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   CLC
   LDY   #$94
   ADC   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$97
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$98
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$99
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$9A
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$9B
   STA   (FP),Y
   LDY   #$9D
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$9C
   STA   (FP),Y
   LDY   #$CE
   LDA   (FP),Y
   CLC
   LDY   #$9C
   ADC   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   LDY   #$CF
   LDA   (FP),Y
   LDY   #$9D
   ADC   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDA   #$00
   LDY   #$A2
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$CE
   LDA   (FP),Y
   AND   #$03
   LDY   #$A4
   STA   (FP),Y
   LDY   #$CF
   LDA   (FP),Y
   LDA   #$00
   LDY   #$A5
   STA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   LDY   #$A4
   LDA   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDY   #$A8
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$A9
   STA   (FP),Y
   TAX
   LDY   #$A0
   LDA   (FP),Y
   STA   al,X
   INY
   LDA   (FP),Y
   STA   al+1,X
   INY
   LDA   (FP),Y
   STA   al+2,X
   INY
   LDA   (FP),Y
   STA   al+3,X
   LDA   g0
   LDY   #$AA
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$80
   LDY   #$AC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_end@4

   ; epilogue
   CLC
   LDA   FP
   ADC   #$CF
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$CC
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS
.if_end@4:
.if_end@2:
   LDY   #$29
   LDA   (FP),Y
   LDY   #$AE
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$AF
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$B0
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B1
   STA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$B0
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   CMP   #$02
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   LDY   #$B2
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@1
   JMP   .loop@2_start
.lb_skip@1:
   LDA   #<ae
   LDY   #$B4
   STA   (FP),Y
   LDA   #>ae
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
   AND   #$01
   LDY   #$B8
   STA   (FP),Y
   LDY   #$BA
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$BB
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$B4
   LDA   (FP),Y
   CLC
   LDY   #$BC
   ADC   (FP),Y
   LDY   #$BE
   STA   (FP),Y
   LDY   #$B5
   LDA   (FP),Y
   ADC   #$00
   LDY   #$BF
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$C0
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$C1
   LDY   #$C4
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
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$CE
   LDA   (FP),Y
   LDY   #$C6
   STA   (FP),Y
   LDY   #$C8
   STA   (FP),Y
   LDY   #$CF
   LDA   (FP),Y
   LDY   #$C7
   STA   (FP),Y
   LDY   #$C9
   STA   (FP),Y
   LDY   #$C4
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$CA
   STA   (FP),Y
   LDY   #$C5
   LDA   (FP),Y
   ADC   #$00
   LDY   #$CB
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$C8
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$C9
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$C1
   LDA   (FP),Y
   STA   e1
   INY
   LDA   (FP),Y
   STA   e1+1
   INY
   LDA   (FP),Y
   STA   e1+2

   ; epilogue
   CLC
   LDA   FP
   ADC   #$CF
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$CC
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f3:
   SUBROUTINE

   ; prologue: 2 arg bytes, 219 local bytes
   SEC
   LDA   SSP
   SBC   #$DD
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$DC
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   s1
   LDY   #$01
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   LDA   #$01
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
   LDA   #$03
   INY
   STA   (FP),Y
   LDY   #$06
   STA   (FP),Y
.loop@3_start:
   ORA   #$00
   BNE   .lb_skip@3
   JMP   .loop@3_break
.lb_skip@3:
   LDA   #$FE
   SEC
   SBC   #$FF
   LDY   #$0A
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$0F
   DEY
   STA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   SEC
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .default@10
.shift_loop@20:
   LDY   #$2B
   LDA   (FP),Y
   ASL
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@20
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$31
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$34
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$37
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   DEY
   LDA   (FP),Y
   JSR   umul8x8
   LDY   #$3C
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDA   l0
   STA   HARGS
   LDA   l0+1
   STA   HARGS+1
   LDA   l0+2
   STA   HARGS+2
   LDA   l0+3
   STA   HARGS+3
   LDA   (FP),Y
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   LDY   #$3D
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
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$41
   AND   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$42
   AND   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$43
   AND   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$44
   AND   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$4A
   EOR   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$4B
   EOR   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$51
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$52
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@23
.shift_loop@22:
   LDY   #$53
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   DEX
   BNE   .shift_loop@22
.shift_done@23:
   LDA   #<ae
   LDY   #$55
   STA   (FP),Y
   LDA   #>ae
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
   AND   #$01
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$5A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   LDA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5C
   STA   (FP),Y
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   CLC
   LDY   #$5D
   ADC   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$5E
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$61
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$62
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$53
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   JMP   .switch@4_break
.default@10:
   LDA   #<e0
   LDY   #$75
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$77
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$78
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$7A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$7B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$00
   LDY   #$7C
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
.switch@4_break:
   LDA   #<aw
   LDY   #$7D
   STA   (FP),Y
   LDA   #>aw
   INY
   STA   (FP),Y
   LDA   w1
   AND   #$07
   INY
   STA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   LDY   #$83
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   LDY   #$80
   STA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$84
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   CLC
   LDY   #$85
   ADC   (FP),Y
   LDY   #$87
   STA   (FP),Y
   LDY   #$7E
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
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$8B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8C
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   JMP   .loop@3_start
.loop@3_break:
   LDY   #$03
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$90
   LDY   #$99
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
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$00
   LDY   #$9B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   LDA   #$01
   DEY
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$9F
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A0
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDA   #<ae
   LDY   #$A1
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
   LDY   #$A5
   STA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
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
   LDY   #$A1
   LDA   (FP),Y
   CLC
   LDY   #$A9
   ADC   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AC
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$AD
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AE
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$AF
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$B0
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B1
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #<ae
   LDY   #$B2
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$B4
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$B6
   STA   (FP),Y
   LDY   #$B8
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$B9
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$B2
   LDA   (FP),Y
   CLC
   LDY   #$BA
   ADC   (FP),Y
   LDY   #$BC
   STA   (FP),Y
   LDY   #$B3
   LDA   (FP),Y
   ADC   #$00
   LDY   #$BD
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$BE
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$BF
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$C0
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$C1
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$C2
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$C3
   STA   (FP),Y
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   LDY   #$C1
   LDA   (FP),Y
   LDY   #$C5
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$C6
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C7
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$C4
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$C5
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   (FP),Y
   LDY   #$C8
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$C9
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$CA
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$90
   LDA   (FP),Y
   STA   e0
   INY
   LDA   (FP),Y
   STA   e0+1
   INY
   LDA   (FP),Y
   STA   e0+2
   INY
   LDA   (FP),Y
   STA   e0+3
   INY
   LDA   (FP),Y
   STA   e0+4
   INY
   LDA   (FP),Y
   STA   e0+5
   INY
   LDA   (FP),Y
   STA   e0+6
   INY
   LDA   (FP),Y
   STA   e0+7
   INY
   LDA   (FP),Y
   STA   e0+8
   SEC
   LDA   #$00
   SBC   #$04
   LDY   #$CB
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$FC
   INY
   STA   (FP),Y
   LDY   #$08
   STA   (FP),Y
.loop@11_start:
   ORA   #$00
   BEQ   .loop@11_break
   LDY   #$DE
   LDA   (FP),Y
   CLC
   ADC   (FP),Y
   LDY   #$CE
   STA   (FP),Y
   LDY   #$DF
   LDA   (FP),Y
   ADC   (FP),Y
   LDY   #$CF
   STA   (FP),Y
   LDY   #$D1
   STA   (FP),Y
   LDY   #$CE
   LDA   (FP),Y
   LDY   #$D0
   STA   (FP),Y
   INY
   LDA   (FP),Y
   CMP   s1+1
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   s1
   BEQ   .cmp_true@24
.thread@0:
   LDA   #$00
   JMP   .cmp_end@25
.cmp_true@24:
   LDA   #$01
.cmp_end@25:
   LDY   #$D2
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_end@5
   LDA   #$02
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.if_end@5:
   LDY   #$08
   LDA   (FP),Y
   LDY   #$D4
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   JMP   .loop@11_start
.loop@11_break:
   LDY   #$03
   LDA   (FP),Y
   CLC
   ADC   w1
   LDY   #$D6
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   ADC   w1+1
   LDY   #$D7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$FF
   LDY   #$D8
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$00
   LDY   #$D9
   STA   (FP),Y
   LDY   #$DB
   STA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDY   #$D8
   LDA   (FP),Y
   LDY   #$DA
   STA   (FP),Y
   LDY   #$01
   STA   (FP),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$DF
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$DC
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

f4:
   SUBROUTINE

   ; prologue: 6 arg bytes, 151 local bytes
   SEC
   LDA   SSP
   SBC   #$99
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$98
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$D5
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDA   #$D5
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   LDA   #$01
   DEY
   STA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$0C
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   CLC
   LDY   #$0D
   ADC   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   ADC   #$00
   LDY   #$10
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$11
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$12
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$13
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@27
   LDA   #$00
   JMP   .sx_done@28
.sx_neg@27:
   LDA   #$FF
.sx_done@28:
   INY
   STA   (FP),Y
   LDA   #<ae
   INY
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$1A
   STA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$1D
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   CLC
   LDY   #$1E
   ADC   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   ADC   #$00
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$22
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$23
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$24
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #<ae
   INY
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$2B
   STA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$2E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   CLC
   LDY   #$2F
   ADC   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   ADC   #$00
   LDY   #$32
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$33
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$34
   ORA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@29
   LDA   #$00
   JMP   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   INY
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$3A
   CMP   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$3B
   SBC   (FP),Y
   BVC   .cmp_novf@31
   EOR   #$80
.cmp_novf@31:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@5
   JMP   .if_end@6
.lb_skip@5:
   LDA   b0
   SEC
   SBC   #$01
   LDY   #$3E
   STA   (FP),Y
   LDA   b0+1
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   b0+2
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   STA   b0
   INY
   LDA   (FP),Y
   STA   b0+1
   INY
   LDA   (FP),Y
   STA   b0+2
   LDY   #$02
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$43
   STA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$46
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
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
   CLC
   ADC   #$01
   LDY   #$4B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$47
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
.if_end@6:
   LDA   #$FF
   LDY   #$4D
   STA   (FP),Y
   LDY   #$04
   STA   (FP),Y
.loop@12_start:
   LDA   #<as
   LDY   #$4E
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$52
   STA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$55
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   CLC
   LDY   #$56
   ADC   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$5A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$5D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$5E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$5F
   STA   (FP),Y
   LDA   #$60
   DEY
   ORA   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDA   #$26
   DEY
   ORA   (FP),Y
   LDY   #$61
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$01
   INY
   LDA   (FP),Y
   SBC   #$01
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .loop@12_break
   LDY   #$04
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   ORA   #$00
   BEQ   .lb_skip@4
   JMP   .loop@12_start
.lb_skip@4:
.loop@12_break:
   LDA   #<e1
   LDY   #$66
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$68
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$69
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$6B
   STA   (FP),Y
   LDA   #<e1
   INY
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$6E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$71
   STA   (FP),Y
   LDA   w0
   INY
   STA   (FP),Y
   LDA   w0+1
   INY
   STA   (FP),Y
   LDX   #$05
.shift_loop@32:
   LDY   #$73
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@32
   LDA   w0
   LDY   #$74
   STA   (FP),Y
   LDA   w0+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$78
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$7A
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$7C
   STA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   INY
   STA   (FP),Y
   TXA
   LDY   #$7D
   STA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   LDA   #$08
   STA   HARGS
   DEY
   LDA   (FP),Y
   JSR   umul8x8
   LDY   #$82
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$74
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
   LDY   #$81
   LDA   (FP),Y
   STA   HARGS+4
   JSR   lsr32
   LDA   HARGS+5
   LDY   #$83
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
   LDA   #$F8
   INY
   STA   (FP),Y
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   AND   #$F8
   LDY   #$8B
   STA   (FP),Y
   LDY   #$84
   LDA   (FP),Y
   AND   #$01
   LDY   #$8C
   STA   (FP),Y
   LDY   #$85
   LDA   (FP),Y
   LDA   #$00
   LDY   #$8D
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   LDA   #$00
   LDY   #$8E
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$8F
   EOR   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$90
   EOR   (FP),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$70
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$91
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$93
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   CLC
   LDY   #$93
   ADC   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$94
   ADC   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$95
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$96
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$10
   LDY   #$97
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$9F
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

f5:
   SUBROUTINE

   ; prologue: 5 arg bytes, 192 local bytes
   SEC
   LDA   SSP
   SBC   #$C2
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$C1
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g2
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
   LDY   #$05
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$06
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
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   l0
   LDY   #$0B
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   ADC   l0+1
   LDY   #$0C
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   ADC   l0+2
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   ADC   l0+3
   LDY   #$0E
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$16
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
   LDA   #<e1
   INY
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$1D
   STA   (FP),Y
   DEY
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
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$20
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0F
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$C3
   LDY   #$22
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<e1
   LDY   #$23
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$26
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$E9
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   #$E9
   STA   HARGS+2
   LDA   #$03
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   LDY   #$2B
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   LDA   #$84
   DEY
   EOR   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   #$BE
   DEY
   EOR   (FP),Y
   LDY   #$2E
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
   LDY   #$31
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$32
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$33
   CMP   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$34
   SBC   (FP),Y
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@10
   JMP   .if_end@8
.lb_skip@10:
   LDA   #<e1
   LDY   #$37
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$39
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$3C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .lb_skip@9
   JMP   .if_else@10
.lb_skip@9:
   LDA   #<e1
   INY
   STA   (FP),Y
   LDA   #>e1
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
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$42
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   ASL
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$44
   STA   (FP),Y
   ROL
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ASL
   STA   (FP),Y
   INY
   LDA   (FP),Y
   ROL
   STA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   CMP   s1
   INY
   LDA   (FP),Y
   SBC   s1+1
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   ASL
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@8
   JMP   .if_else@12
.lb_skip@8:
   LDA   #<as
   LDY   #$49
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$4D
   STA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$50
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   CLC
   LDY   #$51
   ADC   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$54
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$55
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$56
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$58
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
   LDY   #$5B
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5E
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   LDY   #$5F
   ORA   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$60
   ORA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$61
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   g0
   LDY   #$63
   STA   (FP),Y
   LDA   #$00
   INY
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
   LDA   a1,X
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$6B
   ORA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$6E
   STA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$72
   STA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$75
   STA   (FP),Y
   TAX
   LDA   tab,X
   INY
   STA   (FP),Y
   LDA   tab+1,X
   INY
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$7C
   STA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$7F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   CLC
   LDY   #$80
   ADC   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   ADC   #$00
   LDY   #$83
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$84
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$85
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$86
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$87
   STA   (FP),Y
   LDA   #$01
   CLC
   DEY
   ADC   (FP),Y
   LDY   #$88
   STA   (FP),Y
   LDA   #$00
   DEY
   ADC   (FP),Y
   LDY   #$89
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
   LDY   #$89
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$76
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   JMP   .if_end@9
.if_else@12:
   LDA   #$02
   LDY   #$8A
   STA   (FP),Y
   LDA   w1
   AND   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   TAX
   LDA   #$02
   STA   a1,X
   JMP   .if_end@9
.if_else@10:
   LDA   w0
   STA   w1
   LDA   w0+1
   STA   w1+1
.if_end@9:
.if_end@8:
   LDA   #$06
   LDY   #$17
   STA   (FP),Y
   LDA   #$01
   INY
   STA   (FP),Y
.loop@13_start:
   LDY   #$17
   LDA   (FP),Y
   CMP   #$FF
   INY
   LDA   (FP),Y
   SBC   #$00
   LDA   #$00
   ROL
   LDY   #$90
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@7
.lb_skip@11:
   JMP   .loop@13_break
.lb_skip@7:
   LDA   s1
   ORA   s1+1
   BNE   .lb_skip@11
   LDA   #$05
   LDY   #$19
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.loop@14_start:
   LDY   #$19
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .lb_skip@6
   JMP   .loop@14_break
.lb_skip@6:
   LDA   w0
   CLC
   ADC   #$E7
   LDY   #$92
   STA   (FP),Y
   LDA   w0+1
   ADC   #$8A
   INY
   STA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LSR
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   ROR
   STA   (FP),Y
   INY
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   INY
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   LDA   #$00
   LDY   #$96
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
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
   LDA   #$04
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$9E
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDA   w0
   LDY   #$9F
   STA   (FP),Y
   LDA   w0+1
   INY
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@36
.shift_loop@35:
   LDY   #$A0
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@35
.shift_done@36:
   LDY   #$9F
   LDA   (FP),Y
   AND   #$1F
   LDY   #$A1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   TXA
   LDY   #$A2
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$A1
   EOR   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$95
   LDA   (FP),Y
   LDY   #$A4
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
   LDY   #$A7
   STA   (FP),Y
   LDY   #$A9
   STA   (FP),Y
   STA   HARGS
   TXA
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$AA
   STA   (FP),Y
   TAX
   LDY   #$A3
   LDA   (FP),Y
   STA   aw,X
   INY
   LDA   (FP),Y
   STA   aw+1,X
   LDY   #$19
   LDA   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$AD
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   SBC   #$00
   LDY   #$AE
   STA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$AD
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   JMP   .loop@14_start
.loop@14_break:
   LDY   #$17
   LDA   (FP),Y
   LDY   #$AF
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$B1
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   SBC   #$00
   LDY   #$B2
   STA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$B1
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   JMP   .loop@13_start
.loop@13_break:
   LDA   #<e0
   LDY   #$B3
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$B5
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B6
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$B7
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$B8
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$B9
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$BA
   STA   (FP),Y
   LDY   #$B7
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$BB
   STA   (FP),Y
   LDY   #$B8
   LDA   (FP),Y
   SBC   #$00
   LDY   #$BC
   STA   (FP),Y
   LDY   #$B9
   LDA   (FP),Y
   SBC   #$00
   LDY   #$BD
   STA   (FP),Y
   LDY   #$BA
   LDA   (FP),Y
   SBC   #$00
   LDY   #$BE
   STA   (FP),Y
   LDY   #$B5
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$BF
   STA   (FP),Y
   INY
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$C7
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

f6:
   SUBROUTINE

   ; prologue: 4 arg bytes, 145 local bytes
   SEC
   LDA   SSP
   SBC   #$93
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$92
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
   LDA   g0
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$05
   STA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$08
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$09
   ADC   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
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
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$13
   STA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$16
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   CLC
   LDY   #$17
   ADC   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$18
   ADC   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   LDY   #$1D
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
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
   ADC   #$06
   LDY   #$27
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$28
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$2B
   LDY   #$2D
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$FF
   SEC
   LDY   #$94
   SBC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDA   #$7F
   LDY   #$95
   SBC   (FP),Y
   LDY   #$34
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
   LDY   #$37
   STA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$3A
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
   INY
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   CLC
   LDY   #$3B
   ADC   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$3C
   ADC   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDA   #<e1
   INY
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$41
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$42
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$43
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$44
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$FA
   LDY   #$45
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$C8
   LDY   #$46
   STA   (FP),Y
   LDA   #$FF
   DEY
   ORA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   CLC
   LDY   #$47
   ADC   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$48
   ADC   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDA   #<as
   INY
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   g2
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$4F
   STA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$52
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   CLC
   LDY   #$53
   ADC   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$56
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$57
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$58
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$49
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   g0
   LDY   #$59
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$5B
   STA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5E
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   STA   w0
   LDA   aw+1,X
   INY
   STA   (FP),Y
   STA   w0+1
   SEC
   LDA   #$00
   SBC   #$03
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$FD
   INY
   STA   (FP),Y
   LDY   #$32
   STA   (FP),Y
.loop@15_start:
   LDY   #$64
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@37
   LDA   #$00
   JMP   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$02
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@39
   EOR   #$80
.cmp_novf@39:
   ASL
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@15_break
   LDA   #<e1
   LDY   #$68
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   e1
   LDY   #$6A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$40
   LDY   #$6D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   JMP   .loop@15_start
.loop@15_break:
   LDA   #$09
   LDY   #$71
   STA   (FP),Y
.copy@15:
   SEC
   SBC   #$01
   LDY   #$71
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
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
   LDY   #$72
   ADC   (FP),Y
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
   LDA   #<e0
   INY
   STA   (FP),Y
   LDA   #>e0
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$72
   ADC   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$7C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$78
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$71
   LDA   (FP),Y
   BNE   .copy@15
   LDY   #$2F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$7E
   STA   (FP),Y
   LDA   #<ae
   INY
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
   LDY   #$83
   STA   (FP),Y
   LDY   #$85
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$86
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7F
   LDA   (FP),Y
   CLC
   LDY   #$87
   ADC   (FP),Y
   LDY   #$89
   STA   (FP),Y
   LDY   #$80
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$8B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8C
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$8E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$7D
   SBC   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$7E
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$8F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$97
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

   ; prologue: 0 arg bytes, 215 local bytes
   SEC
   LDA   SSP
   SBC   #$D9
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$D8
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
   LDA   #$00
   LDY   #$35
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@16_start:
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$10
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@40
   EOR   #$80
.cmp_novf@40:
   ASL
   LDA   #$00
   ROL
   LDY   #$39
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@16_break
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3D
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
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   JMP   .loop@16_start
.loop@16_break:
   LDY   #$41
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@17_start:
   LDY   #$43
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@41
   EOR   #$80
.cmp_novf@41:
   ASL
   LDA   #$00
   ROL
   LDY   #$45
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@17_break
   LDY   #$42
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$49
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
   LDY   #$42
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   JMP   .loop@17_start
.loop@17_break:
   LDY   #$4D
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@18_start:
   LDY   #$4F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$08
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@42
   EOR   #$80
.cmp_novf@42:
   ASL
   LDA   #$00
   ROL
   LDY   #$51
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@18_break
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   STA   HARGS
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$56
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
   LDY   #$58
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   JMP   .loop@18_start
.loop@18_break:
   LDY   #$5B
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@19_start:
   LDY   #$5D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@43
   EOR   #$80
.cmp_novf@43:
   ASL
   LDA   #$00
   ROL
   LDY   #$5F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@14
   JMP   .loop@19_break
.lb_skip@14:
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$63
   STA   (FP),Y
   STA   HARGS
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$64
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
   LDY   #$65
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$66
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$67
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$69
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   JMP   .loop@19_start
.loop@19_break:
   LDY   #$6B
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@20_start:
   LDY   #$6D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$04
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@44
   EOR   #$80
.cmp_novf@44:
   ASL
   LDA   #$00
   ROL
   LDY   #$6F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@13
   JMP   .loop@20_break
.lb_skip@13:
   LDA   #<as
   LDY   #$71
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$75
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$76
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   CLC
   LDY   #$77
   ADC   (FP),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$72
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
   LDY   #$7C
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   STA   HARGS
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$81
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   CLC
   LDY   #$82
   ADC   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$85
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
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
   LDY   #$89
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   JMP   .loop@20_start
.loop@20_break:
   LDY   #$8C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@21_start:
   LDY   #$8E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$02
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@45
   EOR   #$80
.cmp_novf@45:
   ASL
   LDA   #$00
   ROL
   LDY   #$90
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@12
   JMP   .loop@21_break
.lb_skip@12:
   LDA   #<ae
   LDY   #$92
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$96
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$97
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   CLC
   LDY   #$98
   ADC   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$9C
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
   LDY   #$9D
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$A2
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   CLC
   LDY   #$A3
   ADC   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   ADC   #$00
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
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$AC
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$AB
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$AC
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   LDA   #<ae
   LDY   #$AD
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$AF
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$B1
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$B2
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$AD
   LDA   (FP),Y
   CLC
   LDY   #$B3
   ADC   (FP),Y
   LDY   #$B5
   STA   (FP),Y
   LDY   #$AE
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B6
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$B7
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B8
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$B9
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
   LDY   #$BB
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$BD
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$BF
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$C0
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   CLC
   LDY   #$C1
   ADC   (FP),Y
   LDY   #$C3
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$C5
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C6
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$C7
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$C8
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
   LDY   #$C8
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   mixw
   LDA   #<ae
   LDY   #$C9
   STA   (FP),Y
   LDA   #>ae
   INY
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$CB
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$CD
   STA   (FP),Y
   STA   HARGS
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$CE
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$C9
   LDA   (FP),Y
   CLC
   LDY   #$CF
   ADC   (FP),Y
   LDY   #$D1
   STA   (FP),Y
   LDY   #$CA
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D2
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$08
   LDY   #$D3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D4
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$D5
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
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$D6
   STA   (FP),Y
   CLC
   ADC   #$01
   INY
   STA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   JMP   .loop@21_start
.loop@21_break:

   ; epilogue
   CLC
   LDA   FP
   ADC   #$D9
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$D8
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

   ; prologue: 0 arg bytes, 173 local bytes
   SEC
   LDA   SSP
   SBC   #$AF
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$AE
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<as
   LDY   #$01
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$05
   STA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$08
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$09
   ADC   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0C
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
   LDY   #$10
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f0
   LDA   g1
   LDY   #$11
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$13
   STA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$16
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
   LDY   #$18
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f1
   JSR   dumpg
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
   JSR   f2
   JSR   dumpg
   LDA   s1
   LDY   #$19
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
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f3
   JSR   dumpg
   LDA   aw+10
   LDY   #$1B
   STA   (FP),Y
   LDA   aw+11
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$1D
   LDY   #$21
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
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<as
   LDY   #$23
   STA   (FP),Y
   LDA   #>as
   INY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS
   LDA   #$02
   JSR   umul8x8
   LDY   #$26
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   CLC
   LDY   #$25
   ADC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$26
   ADC   (FP),Y
   LDY   #$28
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
   LDY   #$21
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$2D
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   w0
   AND   #$07
   LDY   #$2F
   STA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   LDY   #$30
   STA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$34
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
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   JSR   f4
   LDY   #$37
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
   LDA   s1
   LDY   #$39
   STA   (FP),Y
   LDA   s1+1
   INY
   STA   (FP),Y
   LDA   s1+1
   BMI   .sx_neg@46
   LDA   #$00
   JMP   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   INY
   STA   (FP),Y
   LDA   #<g0
   INY
   STA   (FP),Y
   LDA   #>g0
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$39
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   JSR   f5
   LDY   #$3E
   STA   (FP),Y
   INY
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
   LDA   g0
   LDY   #$41
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$43
   STA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$46
   STA   (FP),Y
   TAX
   LDA   aw,X
   INY
   STA   (FP),Y
   LDA   aw+1,X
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
   CLC
   ADC   #$01
   LDY   #$4B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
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
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4D
   EOR   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4E
   EOR   (FP),Y
   LDY   #$50
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   s1
   INY
   STA   (SSP),Y
   LDA   s1+1
   INY
   STA   (SSP),Y
   JSR   f6
   LDY   #$51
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
   LDA   #<as
   LDY   #$53
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$57
   STA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$5A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   CLC
   LDY   #$5B
   ADC   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$5F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$60
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$62
   STA   (FP),Y
   LDA   w1
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDA   w1+1
   DEY
   SBC   (FP),Y
   LDY   #$64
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
   LDY   #$64
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$02
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f1
   JSR   dumpg
   LDA   #<e1
   LDY   #$65
   STA   (FP),Y
   LDA   #>e1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$67
   STA   (FP),Y
   DEY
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
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$6A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$FF
   LDY   #$6B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$00
   LDY   #$6C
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
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f2
   LDA   #<as
   LDY   #$6D
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$71
   STA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$74
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   CLC
   LDY   #$75
   ADC   (FP),Y
   LDY   #$77
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$78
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
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f3
   CLC
   LDA   FP
   ADC   #$7D
   LDY   #$81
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
   LDA   w0
   LDY   #$00
   STA   (DPTR),Y
   LDA   w0+1
   INY
   STA   (DPTR),Y
   LDA   #<ae
   LDY   #$83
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
   LDY   #$87
   STA   (FP),Y
   LDY   #$89
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$09
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$8A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   CLC
   LDY   #$8B
   ADC   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$84
   LDA   (FP),Y
   ADC   #$00
   LDY   #$8E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$8F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$90
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$93
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   ADC   #$00
   LDY   #$94
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$91
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   g2
   LDY   #$95
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$97
   STA   (FP),Y
   LDY   #$99
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$02
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$9A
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
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$80
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   JSR   f4
   LDY   #$9D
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
   LDA   #<g0
   LDY   #$9F
   STA   (FP),Y
   LDA   #>g0
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$29
   LDY   #$01
   STA   (SSP),Y
   LDA   #$FB
   INY
   STA   (SSP),Y
   LDA   #$93
   INY
   STA   (SSP),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$A0
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   JSR   f5
   LDY   #$A1
   STA   (FP),Y
   INY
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
   LDA   #$FF
   CMP   w0
   SBC   w0+1
   LDA   #$00
   ROL
   LDY   #$A4
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cond_else@16
   LDA   w0
   LDY   #$A6
   STA   (FP),Y
   LDA   w0+1
   INY
   STA   (FP),Y
   JMP   .cond_end@17
.cond_else@16:
   LDA   w1
   LDY   #$A6
   STA   (FP),Y
   LDA   w1+1
   INY
   STA   (FP),Y
.cond_end@17:
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   s1
   INY
   STA   (SSP),Y
   LDA   s1+1
   INY
   STA   (SSP),Y
   JSR   f6
   LDY   #$A8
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
   LDY   #$AA
   STA   (FP),Y
   LDA   acc+1
   AND   #$7F
   INY
   STA   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$AC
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
   ADC   #$AF
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$AE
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
   DC.B  $39

g1:
   DC.B  $66

w0:
   DC.W  $0039

w1:
   DC.W  $000B

s1:
   DC.W  $0004

e0:
   DC.B  $4C
   DC.L  $00000003
   DC.B  $63
   DC.W  $003B
   DC.B  $29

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

tab:
   DC.W  f0
   DC.W  f1
   DC.W  f2
   DC.W  f3

acc:
   DC.W  $0001

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   l0+1
   STA   l0+2
   STA   l0+3
   STA   b0+1
   STA   b0+2
   STA   e1+2
   LDA   #$4E
   STA   g2
   LDA   #$32
   STA   l0
   LDA   #$5E
   STA   b0
   LDA   #$01
   STA   s0
   LDA   #$19
   STA   e1
   LDA   #$42
   STA   e1+1
   LDA   #$25
   STA   e2
   LDA   #$3F
   STA   e2+1
   RTS
