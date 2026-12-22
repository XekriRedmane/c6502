SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
l0	EQU	$27
e2	EQU	$2B
vg	EQU	$2D

f0:
   SUBROUTINE

   ; prologue: 0 arg bytes, 118 local bytes
   SEC
   LDA   SSP
   SBC   #$78
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$77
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
   LDA   g1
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
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$0A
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
   AND   #$03
   LDY   #$12
   STA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$15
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
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$16
   ORA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$17
   ORA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$18
   ORA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$19
   ORA   (FP),Y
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
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDA   #<g0
   INY
   STA   (FP),Y
   LDA   #>g0
   INY
   STA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDA   #$00
   LDY   #$26
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$05
   INY
   STA   (FP),Y
   LDY   #$27
   STA   (FP),Y
.loop@0_start:
   LDA   l0
   SEC
   SBC   #$01
   LDY   #$2B
   STA   (FP),Y
   LDA   l0+1
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   l0+2
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   l0+3
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   STA   l0
   INY
   LDA   (FP),Y
   STA   l0+1
   INY
   LDA   (FP),Y
   STA   l0+2
   INY
   LDA   (FP),Y
   STA   l0+3
   LDY   #$27
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   ORA   #$00
   BNE   .loop@0_start
   LDA   g0
   LDY   #$31
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$33
   STA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$36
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
   LDY   #$37
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$3E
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
   LDY   #$41
   STA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$04
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$44
   STA   (FP),Y
   TAX
   LDA   l0
   STA   al,X
   LDA   l0+1
   STA   al+1,X
   LDA   l0+2
   STA   al+2,X
   LDA   l0+3
   STA   al+3,X
   LDY   #$3B
   LDA   (FP),Y
   STA   l0
   INY
   LDA   (FP),Y
   STA   l0+1
   INY
   LDA   (FP),Y
   STA   l0+2
   INY
   LDA   (FP),Y
   STA   l0+3
   LDA   #$07
   LDY   #$45
   STA   (FP),Y
   LDY   #$29
   STA   (FP),Y
.loop@1_start:
   ORA   #$00
   BEQ   .loop@1_break
   LDY   #$1E
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$46
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   SBC   #$00
   LDY   #$47
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   SBC   #$00
   LDY   #$48
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   SBC   #$00
   LDY   #$49
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   SEC
   SBC   #$01
   INY
   STA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
   LDA   #<as
   LDY   #$4C
   STA   (FP),Y
   LDA   #>as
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
   AND   #$03
   LDY   #$51
   STA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   STA   HARGS
   LDA   #$00
   DEY
   STA   (FP),Y
   LDA   #$03
   STA   HARGS+1
   JSR   mul8
   LDA   HARGS+2
   LDY   #$54
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   CLC
   LDY   #$55
   ADC   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$58
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$5B
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$5C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$5D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$5E
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$61
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$63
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
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$65
   ORA   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$68
   STA   (FP),Y
   LDA   #$61
   DEY
   EOR   (FP),Y
   LDY   #$69
   STA   (FP),Y
   LDA   #$55
   DEY
   EOR   (FP),Y
   LDY   #$6A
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
   LDY   #$6D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6E
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$69
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$00
   SEC
   LDY   #$1E
   SBC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDA   #$01
   LDY   #$1F
   SBC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDA   #$00
   LDY   #$20
   SBC   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDA   #$00
   LDY   #$21
   SBC   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDA   #$67
   CLC
   LDY   #$6F
   ADC   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDA   #$45
   LDY   #$70
   ADC   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDA   #$23
   LDY   #$71
   ADC   (FP),Y
   LDY   #$75
   STA   (FP),Y
   LDA   #$01
   LDY   #$72
   ADC   (FP),Y
   LDY   #$76
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   STA   HARGS+8
   INY
   LDA   (FP),Y
   STA   HARGS+9
   INY
   LDA   (FP),Y
   STA   HARGS+10
   INY
   LDA   (FP),Y
   STA   HARGS+11

   ; epilogue
   CLC
   LDA   FP
   ADC   #$78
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
.loop@2_start:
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
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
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
   BEQ   .loop@2_break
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
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$42
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@3_start:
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
   BVC   .cmp_novf@1
   EOR   #$80
.cmp_novf@1:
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
   BEQ   .loop@3_break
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
   JMP   .loop@3_start
.loop@3_break:
   LDY   #$4E
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@4_start:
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
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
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
   BEQ   .loop@4_break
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
   JMP   .loop@4_start
.loop@4_break:
   LDY   #$5C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@5_start:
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
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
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
   BNE   .lb_skip@2
   JMP   .loop@5_break
.lb_skip@2:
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
   JMP   .loop@5_start
.loop@5_break:
   LDY   #$6C
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@6_start:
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
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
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
   BNE   .lb_skip@1
   JMP   .loop@6_break
.lb_skip@1:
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
   JMP   .loop@6_start
.loop@6_break:
   LDY   #$8D
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@7_start:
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
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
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
   BNE   .lb_skip@0
   JMP   .loop@7_break
.lb_skip@0:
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
   JMP   .loop@7_start
.loop@7_break:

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

   ; prologue: 0 arg bytes, 20 local bytes
   SEC
   LDA   SSP
   SBC   #$16
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$15
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   JSR   f0
   LDA   HARGS+8
   LDY   #$01
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDA   HARGS+11
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$06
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
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$05
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   JSR   f0
   LDA   HARGS+8
   LDY   #$09
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDA   HARGS+11
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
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
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   mixl
   JSR   dumpg
   JSR   dumpg
   LDA   acc
   LDY   #$11
   STA   (FP),Y
   LDA   acc+1
   AND   #$7F
   INY
   STA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$13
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
   ADC   #$16
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$15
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
   DC.B  $25

g2:
   DC.B  $75

w0:
   DC.W  $0031

w1:
   DC.W  $006E

b0:
   DC.B  $46
   DS.B  2

s0:
   DC.B  $68

s1:
   DC.W  $0070

e0:
   DC.B  $45
   DC.L  $0000000F
   DC.B  $5B
   DC.W  $0051
   DC.B  $08

e1:
   DC.B  $0A
   DC.W  $0040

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
   LDA   #$5A
   STA   g1
   LDA   #$6C
   STA   l0
   LDA   #$4C
   STA   e2
   LDA   #$12
   STA   e2+1
   LDA   #$75
   STA   vg
   RTS
