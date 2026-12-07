SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

f4:
   SUBROUTINE

   ; prologue: 2 arg bytes, 37 local bytes
   SEC
   LDA   SSP
   SBC   #$27
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$26
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$E8
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   INY
   STA   (FP),Y
   LDA   g1+3
   BMI   .sx_neg@0
   LDA   #$00
   JMP   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   LDY   #$07
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CMP   g0+6
   BNE   .cmp_true@2
   CMP   g0+5
   BNE   .cmp_true@2
   CMP   g0+4
   BNE   .cmp_true@2
   LDY   #$06
   LDA   (FP),Y
   CMP   g0+3
   BNE   .cmp_true@2
   DEY
   LDA   (FP),Y
   CMP   g0+2
   BNE   .cmp_true@2
   DEY
   LDA   (FP),Y
   CMP   g0+1
   BNE   .cmp_true@2
   DEY
   LDA   (FP),Y
   CMP   g0
   BNE   .cmp_true@2
   LDA   #$00
   JMP   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   LDY   #$0A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   BNE   .or_true@0
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   ORA   g0+4
   ORA   g0+5
   ORA   g0+6
   BNE   .or_true@0
   LDA   #$00
   LDY   #$0C
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@1
.or_true@0:
   LDA   #$01
   LDY   #$0C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@1:
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$0C
   AND   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0D
   AND   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$11
   LDY   #$14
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
   LDY   #$10
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$01
   LDY   #$16
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@6
   LDA   #$FF
.sx_done@6:
   LDY   #$18
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$16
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
   LDA   g1
   STA   HARGS+4
   LDA   g1+1
   STA   HARGS+5
   LDA   g1+2
   STA   HARGS+6
   LDA   g1+3
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   LDY   #$1A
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
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$24
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   ADC   #$00
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$22
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$28
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$11
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$29
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$26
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

   ; prologue: 5 arg bytes, 152 local bytes
   SEC
   LDA   SSP
   SBC   #$9A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$99
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g1
   SEC
   SBC   g1
   LDY   #$01
   STA   (FP),Y
   LDA   g1+1
   SBC   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   SBC   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   SBC   g1+3
   INY
   STA   (FP),Y
   LDA   g1+3
   CMP   (FP),Y
   BNE   .cmp_true@7
   LDA   g1+2
   DEY
   CMP   (FP),Y
   BNE   .cmp_true@7
   LDA   g1+1
   DEY
   CMP   (FP),Y
   BNE   .cmp_true@7
   LDA   g1
   DEY
   CMP   (FP),Y
   BNE   .cmp_true@7
   LDA   #$00
   JMP   .cmp_end@8
.cmp_true@7:
   LDA   #$01
.cmp_end@8:
   LDY   #$05
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@10
   LDA   #$00
   JMP   .sx_done@11
.sx_neg@10:
   LDA   #$FF
.sx_done@11:
   LDY   #$0D
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   CLC
   ADC   g0
   LDY   #$12
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   ADC   g0+1
   LDY   #$13
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   ADC   g0+2
   LDY   #$14
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   ADC   g0+3
   LDY   #$15
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   ADC   g0+4
   LDY   #$16
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   ADC   g0+5
   LDY   #$17
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   ADC   g0+6
   LDY   #$18
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   AND   #$01
   LDY   #$1F
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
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
   LDY   #$1F
   LDA   (FP),Y
   EOR   #$01
   LDY   #$26
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$2D
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@12
   LDA   #$00
   JMP   .sx_done@13
.sx_neg@12:
   LDA   #$FF
.sx_done@13:
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   CLC
   LDY   #$27
   ADC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$28
   ADC   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$29
   ADC   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$2A
   ADC   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$2B
   ADC   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$2C
   ADC   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$2D
   ADC   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   AND   #$01
   LDY   #$42
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   EOR   #$01
   LDY   #$49
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$50
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$52
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDA   #<f4
   LDY   #$53
   STA   (FP),Y
   LDA   #>f4
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$57
   LDY   #$5A
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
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
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$55
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   LDY   #$57
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$5C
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
   LDY   #$61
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
   CLC
   LDA   FP
   ADC   #$5C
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
   LDY   #$68
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$69
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$6B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@14
   LDA   #$00
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   LDY   #$6E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   CLC
   LDY   #$6C
   ADC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$6D
   ADC   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$6E
   ADC   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$65
   LDA   (FP),Y
   LDY   #$6F
   ADC   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$75
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@16
   LDA   #$00
   JMP   .sx_done@17
.sx_neg@16:
   LDA   #$FF
.sx_done@17:
   LDY   #$76
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$70
   EOR   (FP),Y
   LDY   #$78
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$71
   EOR   (FP),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$72
   EOR   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$73
   EOR   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@18
   LDA   #$00
   JMP   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   LDY   #$80
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   CLC
   LDY   #$7E
   ADC   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDA   g1+1
   LDY   #$7F
   ADC   (FP),Y
   LDY   #$83
   STA   (FP),Y
   LDA   g1+2
   LDY   #$80
   ADC   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDA   g1+3
   LDY   #$81
   ADC   (FP),Y
   LDY   #$85
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   STA   g1
   INY
   LDA   (FP),Y
   STA   g1+1
   INY
   LDA   (FP),Y
   STA   g1+2
   INY
   LDA   (FP),Y
   STA   g1+3
   LDA   #$65
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   STA   HARGS+1
   LDA   #$64
   STA   HARGS
   DEY
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$88
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@20
   LDA   #$00
   JMP   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   LDY   #$8C
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$8A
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
   LDY   #$9B
   LDA   (FP),Y
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   INY
   LDA   (FP),Y
   STA   HARGS+6
   INY
   LDA   (FP),Y
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   LDY   #$8E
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
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   STA   HARGS+16
   INY
   LDA   (FP),Y
   STA   HARGS+17
   INY
   LDA   (FP),Y
   STA   HARGS+18
   INY
   LDA   (FP),Y
   STA   HARGS+19
   INY
   LDA   (FP),Y
   STA   HARGS+20
   INY
   LDA   (FP),Y
   STA   HARGS+21
   INY
   LDA   (FP),Y
   STA   HARGS+22

   ; epilogue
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
   RTS

f2:
   SUBROUTINE

   ; prologue: 0 arg bytes, 123 local bytes
   SEC
   LDA   SSP
   SBC   #$7D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$7C
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   EOR   g0
   LDY   #$01
   STA   (FP),Y
   LDA   g0+1
   EOR   g0+1
   INY
   STA   (FP),Y
   LDA   g0+2
   EOR   g0+2
   INY
   STA   (FP),Y
   LDA   g0+3
   EOR   g0+3
   INY
   STA   (FP),Y
   LDA   g0+4
   EOR   g0+4
   INY
   STA   (FP),Y
   LDA   g0+5
   EOR   g0+5
   INY
   STA   (FP),Y
   LDA   g0+6
   EOR   g0+6
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@2
   LDA   g1
   AND   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   AND   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   AND   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   AND   g1+3
   INY
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@2
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@3
.and_false@2:
   LDA   #$00
   LDY   #$0C
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@3:
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@22
   LDA   #$00
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   LDY   #$10
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   AND   #$03
   LDY   #$21
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   INY
   STA   (FP),Y
   LDA   g1+3
   BMI   .sx_neg@24
   LDA   #$00
   JMP   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   LDY   #$26
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g0+6
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0+5
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0+4
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0+3
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0+2
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0+1
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDA   g0
   DEY
   CMP   (FP),Y
   BEQ   .cmp_true@26
.thread@0:
   LDA   #$00
   JMP   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   LDY   #$29
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@29
   LDA   #$00
   JMP   .sx_done@30
.sx_neg@29:
   LDA   #$FF
.sx_done@30:
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   AND   #$03
   LDY   #$30
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$30
   CMP   (FP),Y
   BNE   .cmp_true@31
   LDY   #$20
   LDA   (FP),Y
   LDY   #$2F
   CMP   (FP),Y
   BNE   .cmp_true@31
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$2E
   CMP   (FP),Y
   BNE   .cmp_true@31
   LDA   #$00
   JMP   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   LDY   #$31
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@34
   LDA   #$00
   JMP   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   LDY   #$35
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   LDA   #$7F
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@36
   LDA   #$00
   JMP   .sx_done@37
.sx_neg@36:
   LDA   #$FF
.sx_done@37:
   LDY   #$3F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   ORA   g1+1
   ORA   g1+2
   ORA   g1+3
   BEQ   .lnot_true@38
   LDA   #$00
   JMP   .lnot_end@39
.lnot_true@38:
   LDA   #$01
.lnot_end@39:
   LDY   #$41
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+16
   LDY   #$44
   STA   (FP),Y
   LDA   HARGS+17
   INY
   STA   (FP),Y
   LDA   HARGS+18
   INY
   STA   (FP),Y
   LDA   HARGS+19
   INY
   STA   (FP),Y
   LDA   HARGS+20
   INY
   STA   (FP),Y
   LDA   HARGS+21
   INY
   STA   (FP),Y
   LDA   HARGS+22
   INY
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$4B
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
   INY
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$44
   EOR   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$45
   EOR   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$46
   EOR   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$47
   EOR   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$48
   EOR   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$49
   EOR   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$4A
   EOR   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   CLC
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDA   g1+1
   LDY   #$5B
   ADC   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDA   g1+2
   LDY   #$5C
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDA   g1+3
   LDY   #$5D
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   STA   g1
   INY
   LDA   (FP),Y
   STA   g1+1
   INY
   LDA   (FP),Y
   STA   g1+2
   INY
   LDA   (FP),Y
   STA   g1+3
   LDA   #<f4
   INY
   STA   (FP),Y
   LDA   #>f4
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$65
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$66
   LDY   #$69
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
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
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$64
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   CLC
   LDA   FP
   ADC   #$66
   LDY   #$6B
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
   LDY   #$6D
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6E
   EOR   (FP),Y
   LDY   #$72
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6F
   EOR   (FP),Y
   LDY   #$73
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$64
   BEQ   .lnot_true@40
   LDA   #$00
   JMP   .lnot_end@41
.lnot_true@40:
   LDA   #$01
.lnot_end@41:
   LDY   #$75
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
   LDY   #$75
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
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$79
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_end@42
   LDA   #$01
.cmp_end@42:
   LDY   #$7B
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$7D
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

   ; prologue: 5 arg bytes, 245 local bytes
   SEC
   LDA   SSP
   SBC   #$F7
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$F6
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   LDY   #$01
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   LDY   #$F8
   LDA   (FP),Y
   CLC
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$05
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$07
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   LDY   #$09
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BNE   .or_true@6
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   ORA   g0+4
   ORA   g0+5
   ORA   g0+6
   BNE   .or_true@6
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@7
.or_true@6:
   LDA   #$01
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@7:
   LDY   #$0D
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@4
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   INY
   STA   (FP),Y
   LDY   #$FB
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$11
   LDA   (FP),Y
   LDY   #$FA
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$10
   LDA   (FP),Y
   LDY   #$F9
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$F8
   CMP   (FP),Y
   BEQ   .cmp_true@43
.thread@1:
   LDA   #$00
   JMP   .cmp_end@44
.cmp_true@43:
   LDA   #$01
.cmp_end@44:
   LDY   #$13
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@4
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@5
.and_false@4:
   LDA   #$00
   LDY   #$15
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@5:
   LDY   #$15
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@46
   LDA   #$00
   JMP   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   LDY   #$19
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   AND   #$03
   LDY   #$1C
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@48
   LDA   #$00
   JMP   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   LDY   #$24
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@51
   LDA   #$FF
.sx_done@51:
   LDY   #$2B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   LDY   #$29
   AND   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   g1+1
   LDY   #$2A
   AND   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDA   g1+2
   LDY   #$2B
   AND   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDA   g1+3
   LDY   #$2C
   AND   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDA   g0
   STA   HARGS
   LDA   g0+1
   STA   HARGS+1
   LDA   g0+2
   STA   HARGS+2
   LDA   g0+3
   STA   HARGS+3
   LDA   g0+4
   STA   HARGS+4
   LDA   g0+5
   STA   HARGS+5
   LDA   g0+6
   STA   HARGS+6
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+7
   LDY   #$2D
   LDA   (FP),Y
   STA   HARGS+8
   JSR   asr64
   LDA   HARGS+9
   LDY   #$31
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDA   HARGS+11
   INY
   STA   (FP),Y
   LDA   HARGS+12
   INY
   STA   (FP),Y
   LDA   HARGS+13
   INY
   STA   (FP),Y
   LDA   HARGS+14
   INY
   STA   (FP),Y
   LDA   HARGS+15
   INY
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$37
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$27
   LDA   (FP),Y
   LDY   #$36
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$26
   LDA   (FP),Y
   LDY   #$35
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$25
   LDA   (FP),Y
   LDY   #$34
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$24
   LDA   (FP),Y
   LDY   #$33
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$23
   LDA   (FP),Y
   LDY   #$32
   CMP   (FP),Y
   BNE   .thread@2
   LDY   #$22
   LDA   (FP),Y
   LDY   #$31
   CMP   (FP),Y
   BEQ   .cmp_true@52
.thread@2:
   LDA   #$00
   JMP   .cmp_end@53
.cmp_true@52:
   LDA   #$01
.cmp_end@53:
   LDY   #$38
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDA   #$07
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   DEY
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$3C
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@55
   LDA   #$00
   JMP   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
   LDY   #$40
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   g1+2
   INY
   STA   (FP),Y
   LDA   g1+3
   INY
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   SEC
   LDY   #$F8
   SBC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$F9
   SBC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$FA
   SBC   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$FB
   SBC   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$3E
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
   LDY   #$46
   LDA   (FP),Y
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   INY
   LDA   (FP),Y
   STA   HARGS+6
   INY
   LDA   (FP),Y
   STA   HARGS+7
   JSR   mul32
   LDA   HARGS+8
   LDY   #$4A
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
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$FC
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   SEC
   SBC   #$07
   LDY   #$5E
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   SBC   #$00
   LDY   #$5F
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   CLC
   LDY   #$5E
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$5F
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$60
   ADC   (FP),Y
   LDY   #$64
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$61
   ADC   (FP),Y
   LDY   #$65
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDA   #$01
   LDY   #$67
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@58
   LDA   #$FF
.sx_done@58:
   LDY   #$69
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$67
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   JSR   f3
   LDA   HARGS+16
   LDY   #$6C
   STA   (FP),Y
   LDA   HARGS+17
   INY
   STA   (FP),Y
   LDA   HARGS+18
   INY
   STA   (FP),Y
   LDA   HARGS+19
   INY
   STA   (FP),Y
   LDA   HARGS+20
   INY
   STA   (FP),Y
   LDA   HARGS+21
   INY
   STA   (FP),Y
   LDA   HARGS+22
   INY
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$73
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
   INY
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$6C
   EOR   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$6D
   EOR   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$6E
   EOR   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$6F
   EOR   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$70
   EOR   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$71
   EOR   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$72
   EOR   (FP),Y
   LDY   #$80
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$82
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
   INY
   STA   (FP),Y
   LDA   g0
   CLC
   LDY   #$82
   ADC   (FP),Y
   LDY   #$89
   STA   (FP),Y
   LDA   g0+1
   LDY   #$83
   ADC   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDA   g0+2
   LDY   #$84
   ADC   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   LDA   g0+3
   LDY   #$85
   ADC   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDA   g0+4
   LDY   #$86
   ADC   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDA   g0+5
   LDY   #$87
   ADC   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDA   g0+6
   LDY   #$88
   ADC   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$8F
   LDA   (FP),Y
   AND   #$01
   LDY   #$96
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$97
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$98
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$99
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   LDY   #$95
   LDA   (FP),Y
   LDY   #$9C
   STA   (FP),Y
   LDY   #$96
   LDA   (FP),Y
   EOR   #$01
   LDY   #$9D
   STA   (FP),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   LDY   #$98
   LDA   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$A4
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   STA   g0
   INY
   LDA   (FP),Y
   STA   g0+1
   INY
   LDA   (FP),Y
   STA   g0+2
   INY
   LDA   (FP),Y
   STA   g0+3
   INY
   LDA   (FP),Y
   STA   g0+4
   INY
   LDA   (FP),Y
   STA   g0+5
   INY
   LDA   (FP),Y
   STA   g0+6
   JSR   f2
   LDY   #$A5
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@1
   JMP   .if_else@9
.lb_skip@1:
   LDY   #$55
   LDA   (FP),Y
   CLC
   ADC   #$03
   LDY   #$A6
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A7
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A8
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A9
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AA
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AB
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   ADC   #$00
   LDY   #$AC
   STA   (FP),Y
   LDY   #$A6
   LDA   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$AE
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$AF
   STA   (FP),Y
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$B1
   STA   (FP),Y
   LDY   #$AB
   LDA   (FP),Y
   LDY   #$B2
   STA   (FP),Y
   LDY   #$AC
   LDA   (FP),Y
   AND   #$01
   LDY   #$B3
   STA   (FP),Y
   LDY   #$AD
   LDA   (FP),Y
   LDY   #$B4
   STA   (FP),Y
   LDY   #$AE
   LDA   (FP),Y
   LDY   #$B5
   STA   (FP),Y
   LDY   #$AF
   LDA   (FP),Y
   LDY   #$B6
   STA   (FP),Y
   LDY   #$B0
   LDA   (FP),Y
   LDY   #$B7
   STA   (FP),Y
   LDY   #$B1
   LDA   (FP),Y
   LDY   #$B8
   STA   (FP),Y
   LDY   #$B2
   LDA   (FP),Y
   LDY   #$B9
   STA   (FP),Y
   LDY   #$B3
   LDA   (FP),Y
   EOR   #$01
   LDY   #$BA
   STA   (FP),Y
   LDY   #$B4
   LDA   (FP),Y
   LDY   #$BB
   STA   (FP),Y
   LDY   #$B5
   LDA   (FP),Y
   LDY   #$BC
   STA   (FP),Y
   LDY   #$B6
   LDA   (FP),Y
   LDY   #$BD
   STA   (FP),Y
   LDY   #$B7
   LDA   (FP),Y
   LDY   #$BE
   STA   (FP),Y
   LDY   #$B8
   LDA   (FP),Y
   LDY   #$BF
   STA   (FP),Y
   LDY   #$B9
   LDA   (FP),Y
   LDY   #$C0
   STA   (FP),Y
   LDY   #$BA
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$C1
   STA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$BF
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   LDY   #$C1
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   JMP   .if_end@8
.if_else@9:
   LDY   #$55
   LDA   (FP),Y
   EOR   #$05
   LDY   #$C2
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$C3
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$C5
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$C6
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$C7
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$C8
   STA   (FP),Y
   LDY   #$C2
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$C3
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$C4
   LDA   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$C5
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$C6
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$C7
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   LDY   #$C8
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
.if_end@8:
   LDA   g0
   CLC
   LDY   #$55
   ADC   (FP),Y
   LDY   #$C9
   STA   (FP),Y
   LDA   g0+1
   LDY   #$56
   ADC   (FP),Y
   LDY   #$CA
   STA   (FP),Y
   LDA   g0+2
   LDY   #$57
   ADC   (FP),Y
   LDY   #$CB
   STA   (FP),Y
   LDA   g0+3
   LDY   #$58
   ADC   (FP),Y
   LDY   #$CC
   STA   (FP),Y
   LDA   g0+4
   LDY   #$59
   ADC   (FP),Y
   LDY   #$CD
   STA   (FP),Y
   LDA   g0+5
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$CE
   STA   (FP),Y
   LDA   g0+6
   LDY   #$5B
   ADC   (FP),Y
   LDY   #$CF
   STA   (FP),Y
   LDY   #$C9
   LDA   (FP),Y
   LDY   #$D0
   STA   (FP),Y
   LDY   #$CA
   LDA   (FP),Y
   LDY   #$D1
   STA   (FP),Y
   LDY   #$CB
   LDA   (FP),Y
   LDY   #$D2
   STA   (FP),Y
   LDY   #$CC
   LDA   (FP),Y
   LDY   #$D3
   STA   (FP),Y
   LDY   #$CD
   LDA   (FP),Y
   LDY   #$D4
   STA   (FP),Y
   LDY   #$CE
   LDA   (FP),Y
   LDY   #$D5
   STA   (FP),Y
   LDY   #$CF
   LDA   (FP),Y
   AND   #$01
   LDY   #$D6
   STA   (FP),Y
   LDY   #$D0
   LDA   (FP),Y
   LDY   #$D7
   STA   (FP),Y
   LDY   #$D1
   LDA   (FP),Y
   LDY   #$D8
   STA   (FP),Y
   LDY   #$D2
   LDA   (FP),Y
   LDY   #$D9
   STA   (FP),Y
   LDY   #$D3
   LDA   (FP),Y
   LDY   #$DA
   STA   (FP),Y
   LDY   #$D4
   LDA   (FP),Y
   LDY   #$DB
   STA   (FP),Y
   LDY   #$D5
   LDA   (FP),Y
   LDY   #$DC
   STA   (FP),Y
   LDY   #$D6
   LDA   (FP),Y
   EOR   #$01
   LDY   #$DD
   STA   (FP),Y
   LDY   #$D7
   LDA   (FP),Y
   LDY   #$DE
   STA   (FP),Y
   LDY   #$D8
   LDA   (FP),Y
   LDY   #$DF
   STA   (FP),Y
   LDY   #$D9
   LDA   (FP),Y
   LDY   #$E0
   STA   (FP),Y
   LDY   #$DA
   LDA   (FP),Y
   LDY   #$E1
   STA   (FP),Y
   LDY   #$DB
   LDA   (FP),Y
   LDY   #$E2
   STA   (FP),Y
   LDY   #$DC
   LDA   (FP),Y
   LDY   #$E3
   STA   (FP),Y
   LDY   #$DD
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$E4
   STA   (FP),Y
   LDY   #$DE
   LDA   (FP),Y
   STA   g0
   INY
   LDA   (FP),Y
   STA   g0+1
   INY
   LDA   (FP),Y
   STA   g0+2
   INY
   LDA   (FP),Y
   STA   g0+3
   INY
   LDA   (FP),Y
   STA   g0+4
   INY
   LDA   (FP),Y
   STA   g0+5
   INY
   LDA   (FP),Y
   STA   g0+6
   LDA   #$EB
   BEQ   .lnot_true@59
   LDA   #$00
   JMP   .lnot_end@60
.lnot_true@59:
   LDA   #$01
.lnot_end@60:
   LDY   #$E5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lb_skip@0
   JMP   .or_true@10
.lb_skip@0:
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$E7
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$E8
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$E9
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
   LDY   #$55
   LDA   (FP),Y
   SEC
   LDY   #$E7
   SBC   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$E8
   SBC   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   LDY   #$E9
   SBC   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$EA
   SBC   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$EB
   SBC   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$EC
   SBC   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$ED
   SBC   (FP),Y
   BVC   .cmp_novf@61
   EOR   #$80
.cmp_novf@61:
   ASL
   LDA   #$00
   ROL
   LDY   #$EE
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@10
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@11
.or_true@10:
   LDA   #$01
   LDY   #$F0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@11:
   LDY   #$F0
   LDA   (FP),Y
   LDY   #$F2
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$F3
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@62
   LDA   #$00
   JMP   .sx_done@63
.sx_neg@62:
   LDA   #$FF
.sx_done@63:
   LDY   #$F4
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$F2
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
   ADC   #$FC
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

f0:
   SUBROUTINE

   ; prologue: 8 arg bytes, 82 local bytes
   SEC
   LDA   SSP
   SBC   #$54
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$53
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$02
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@65
   LDA   #$FF
.sx_done@65:
   LDY   #$03
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@67
   LDA   #$FF
.sx_done@67:
   LDY   #$07
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   LDY   #$05
   ORA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDA   g1+1
   LDY   #$06
   ORA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   LDA   g1+2
   LDY   #$07
   ORA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDA   g1+3
   LDY   #$08
   ORA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$01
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
   LDY   #$09
   LDA   (FP),Y
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   INY
   LDA   (FP),Y
   STA   HARGS+6
   INY
   LDA   (FP),Y
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+12
   LDY   #$0D
   STA   (FP),Y
   LDA   HARGS+13
   INY
   STA   (FP),Y
   LDA   HARGS+14
   INY
   STA   (FP),Y
   LDA   HARGS+15
   INY
   STA   (FP),Y
   LDY   #$58
   LDA   (FP),Y
   AND   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   AND   (FP),Y
   LDY   #$12
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   SEC
   LDY   #$13
   SBC   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$14
   SBC   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$15
   SBC   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$16
   SBC   (FP),Y
   BVC   .cmp_novf@68
   EOR   #$80
.cmp_novf@68:
   ASL
   LDA   #$00
   ROL
   LDY   #$17
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@69
   LDA   #$00
   JMP   .sx_done@70
.sx_neg@69:
   LDA   #$FF
.sx_done@70:
   LDY   #$1B
   STA   (FP),Y
   INY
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
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$23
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
   LDA   g0
   LDY   #$21
   EOR   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   g0+1
   LDY   #$22
   EOR   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDA   g0+2
   LDY   #$23
   EOR   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDA   g0+3
   LDY   #$24
   EOR   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDA   g0+4
   LDY   #$25
   EOR   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDA   g0+5
   LDY   #$26
   EOR   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   g0+6
   LDY   #$27
   EOR   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$33
   CMP   (FP),Y
   BEQ   .cmp_true@71
   LDA   #$00
   JMP   .cmp_end@72
.cmp_true@71:
   LDA   #$01
.cmp_end@72:
   LDY   #$35
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@12
   LDA   #$FF
   EOR   #$FF
   INY
   STA   (FP),Y
   LDA   #$00
   EOR   #$FF
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@12
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@13
.or_true@12:
   LDA   #$01
   LDY   #$39
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@13:
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
.loop@0_start:
   LDY   #$3D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$3F
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@2
   JMP   .loop@0_break
.lb_skip@2:
   LDY   #$3D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$40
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
   LDY   #$1D
   LDA   (FP),Y
   CLC
   LDY   #$41
   ADC   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$42
   ADC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$43
   ADC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$44
   ADC   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$1D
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
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$4B
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$4C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDY   #$55
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$4F
   LDY   #$51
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
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$50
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
   ADC   #$5C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$53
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

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 39 local bytes
   SEC
   LDA   SSP
   SBC   #$29
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$28
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$58
   LDY   #$01
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$28
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$0C
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDA   #<str@0
   INY
   STA   (SSP),Y
   LDA   #>str@0
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$02
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$04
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
   LDY   #$08
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$09
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@73
   LDA   #$00
   JMP   .sx_done@74
.sx_neg@73:
   LDA   #$FF
.sx_done@74:
   LDY   #$0C
   STA   (FP),Y
   INY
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
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   LDA   g0+2
   INY
   STA   (FP),Y
   LDA   g0+3
   INY
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   EOR   g1
   LDY   #$16
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   EOR   g1+1
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   EOR   g1+2
   LDY   #$18
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   EOR   g1+3
   LDY   #$19
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$16
   EOR   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$17
   EOR   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$18
   EOR   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$19
   EOR   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0E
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
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   LDY   #$1E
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
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$1E
   EOR   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$1F
   EOR   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$20
   EOR   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$21
   EOR   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$27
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
   ADC   #$29
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$28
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

str@0:
   DC.B  $C1, $FF, $00

g0:
   DC.B  $33
   DS.B  6

g1:
   DC.L  $0000000D
