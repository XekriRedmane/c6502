SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

ckd8:
   SUBROUTINE

   ; prologue: 1 arg bytes, 22 local bytes
   SEC
   LDA   SSP
   SBC   #$18
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$17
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
   LDY   #$0B
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   JMP   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   INY
   STA   (FP),Y
   LDA   #$01
   INY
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
   LDY   #$03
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
   JSR   mul16
   LDA   HARGS+4
   LDY   #$09
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$09
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDA   #$00
   LDY   #$0D
   STA   (FP),Y
   INY
   STA   (FP),Y
   CMP   #$00
   BEQ   .cmp_end@3
   LDA   #$01
.cmp_end@3:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@0
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$12
   CMP   (FP),Y
   BNE   .cmp_true@4
   LDY   #$01
   LDA   (FP),Y
   LDY   #$11
   CMP   (FP),Y
   BNE   .cmp_true@4
   LDA   #$00
   JMP   .cmp_end@5
.cmp_true@4:
   LDA   #$01
.cmp_end@5:
   LDY   #$13
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@0
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@1
.or_true@0:
   LDA   #$01
   LDY   #$15
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@1:
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$19
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$17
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

ckd9:
   SUBROUTINE

   ; prologue: 1 arg bytes, 185 local bytes
   SEC
   LDA   SSP
   SBC   #$BB
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$BA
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
   LDY   #$9E
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@7
   LDA   #$00
   JMP   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$0A
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@9
   EOR   #$80
.cmp_novf@9:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$0F
   CLC
   DEY
   ADC   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   DEY
   ADC   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   ASL
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   SEC
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   LDA   #$FF
   SBC   #$00
   BVC   .cmp_novf@10
   EOR   #$80
.cmp_novf@10:
   ASL
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@11
   LDA   #$00
   JMP   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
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
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$19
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
   INY
   STA   (FP),Y
   SEC
   LDY   #$19
   SBC   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDA   #$00
   LDY   #$1A
   SBC   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$00
   LDY   #$1B
   SBC   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDA   #$00
   LDY   #$1C
   SBC   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDA   #$00
   LDY   #$1D
   SBC   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$00
   LDY   #$1E
   SBC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDA   #$00
   LDY   #$1F
   SBC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDA   #$00
   LDY   #$20
   SBC   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$21
   EOR   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$22
   EOR   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$23
   EOR   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$24
   EOR   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$25
   EOR   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$26
   EOR   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$27
   EOR   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$28
   EOR   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   SEC
   LDY   #$21
   SBC   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$22
   SBC   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$23
   SBC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$24
   SBC   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$25
   SBC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$26
   SBC   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$27
   SBC   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$28
   SBC   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$39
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
   INY
   STA   (FP),Y
   SEC
   LDY   #$39
   SBC   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDA   #$00
   LDY   #$3A
   SBC   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDA   #$00
   LDY   #$3B
   SBC   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDA   #$00
   LDY   #$3C
   SBC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDA   #$00
   LDY   #$3D
   SBC   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDA   #$00
   LDY   #$3E
   SBC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDA   #$00
   LDY   #$3F
   SBC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDA   #$00
   LDY   #$40
   SBC   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDA   #$F7
   LDY   #$41
   EOR   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDA   #$FF
   LDY   #$42
   EOR   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDA   #$FF
   LDY   #$43
   EOR   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDA   #$FF
   LDY   #$44
   EOR   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDA   #$FF
   LDY   #$45
   EOR   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDA   #$FF
   LDY   #$46
   EOR   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDA   #$FF
   LDY   #$47
   EOR   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDA   #$FF
   LDY   #$48
   EOR   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   SEC
   LDY   #$41
   SBC   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$42
   SBC   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$43
   SBC   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$44
   SBC   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$45
   SBC   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$46
   SBC   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$47
   SBC   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$48
   SBC   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$31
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
   INY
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
   LDY   #$51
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
   INY
   LDA   (FP),Y
   STA   HARGS+12
   INY
   LDA   (FP),Y
   STA   HARGS+13
   INY
   LDA   (FP),Y
   STA   HARGS+14
   INY
   LDA   (FP),Y
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   LDY   #$59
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
   LDA   HARGS+23
   INY
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_true@14
   LDA   #$00
   JMP   .cmp_end@13
.cmp_true@14:
   LDA   #$01
.cmp_end@13:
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
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   CLC
   LDY   #$62
   ADC   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$63
   ADC   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$64
   ADC   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$65
   ADC   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$66
   ADC   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$67
   ADC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$68
   ADC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$69
   ADC   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$59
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
   INY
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
   LDY   #$6A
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
   INY
   LDA   (FP),Y
   STA   HARGS+12
   INY
   LDA   (FP),Y
   STA   HARGS+13
   INY
   LDA   (FP),Y
   STA   HARGS+14
   INY
   LDA   (FP),Y
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   LDY   #$72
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
   LDA   HARGS+23
   INY
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_end@15
   LDA   #$01
.cmp_end@15:
   LDY   #$7A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$58
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$78
   LDA   (FP),Y
   LDY   #$57
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$77
   LDA   (FP),Y
   LDY   #$56
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$76
   LDA   (FP),Y
   LDY   #$55
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$75
   LDA   (FP),Y
   LDY   #$54
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$74
   LDA   (FP),Y
   LDY   #$53
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$73
   LDA   (FP),Y
   LDY   #$52
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDY   #$72
   LDA   (FP),Y
   LDY   #$51
   CMP   (FP),Y
   BNE   .cmp_true@16
   LDA   #$00
   JMP   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   LDY   #$7B
   STA   (FP),Y
   DEY
   AND   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   INY
   EOR   (FP),Y
   LDY   #$7D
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
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDY   #$7E
   SBC   (FP),Y
   LDY   #$86
   STA   (FP),Y
   LDA   #$00
   LDY   #$7F
   SBC   (FP),Y
   LDY   #$87
   STA   (FP),Y
   LDA   #$00
   LDY   #$80
   SBC   (FP),Y
   LDY   #$88
   STA   (FP),Y
   LDA   #$00
   LDY   #$81
   SBC   (FP),Y
   LDY   #$89
   STA   (FP),Y
   LDA   #$00
   LDY   #$82
   SBC   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDA   #$00
   LDY   #$83
   SBC   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   LDA   #$00
   LDY   #$84
   SBC   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDA   #$00
   LDY   #$85
   SBC   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$86
   EOR   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$87
   EOR   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$88
   EOR   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$89
   EOR   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$8A
   EOR   (FP),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$8B
   EOR   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$8C
   EOR   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$8D
   EOR   (FP),Y
   LDY   #$95
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   SEC
   LDY   #$86
   SBC   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$87
   SBC   (FP),Y
   LDY   #$97
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$88
   SBC   (FP),Y
   LDY   #$98
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$89
   SBC   (FP),Y
   LDY   #$99
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$8A
   SBC   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$8B
   SBC   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$8C
   SBC   (FP),Y
   LDY   #$9C
   STA   (FP),Y
   LDY   #$95
   LDA   (FP),Y
   LDY   #$8D
   SBC   (FP),Y
   LDY   #$9D
   STA   (FP),Y
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$96
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$98
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$07
   STA   (DPTR),Y
   LDY   #$86
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$A4
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A0
   EOR   (FP),Y
   LDY   #$A8
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A1
   EOR   (FP),Y
   LDY   #$A9
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A2
   EOR   (FP),Y
   LDY   #$AA
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A3
   EOR   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A4
   EOR   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A5
   EOR   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A6
   EOR   (FP),Y
   LDY   #$AE
   STA   (FP),Y
   LDA   #$FF
   LDY   #$A7
   EOR   (FP),Y
   LDY   #$AF
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   CLC
   LDY   #$A8
   SBC   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$A9
   SBC   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$AA
   SBC   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$AB
   SBC   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$AC
   SBC   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$AD
   SBC   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$AE
   SBC   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$AF
   SBC   (FP),Y
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$B0
   ORA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$01
   BNE   .cmp_true@19
   LDA   #$00
   JMP   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   LDY   #$B4
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@2
   LDY   #$08
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   CMP   #$79
   BNE   .cmp_true@21
   LDA   #$00
   JMP   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   LDY   #$B6
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@2
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@3
.or_true@2:
   LDA   #$01
   LDY   #$B8
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@3:
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$BC
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$BA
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

ckd10:
   SUBROUTINE

   ; prologue: 1 arg bytes, 41 local bytes
   SEC
   LDA   SSP
   SBC   #$2B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$2A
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
   LDY   #$20
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@24
   LDA   #$00
   JMP   .sx_done@25
.sx_neg@24:
   LDA   #$FF
.sx_done@25:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$0E
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@26
   EOR   #$80
.cmp_novf@26:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$04
   CLC
   DEY
   ADC   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   DEY
   ADC   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$10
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
   LDY   #$0F
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$17
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   SBC   #$00
   LDY   #$18
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   SBC   #$00
   LDY   #$19
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1A
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1B
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1C
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1D
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1E
   STA   (FP),Y
   LDA   #$00
   ROL
   EOR   #$01
   INY
   STA   (FP),Y
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$17
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$07
   STA   (DPTR),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@29
   LDA   #$00
   JMP   .cmp_end@30
.cmp_true@29:
   LDA   #$01
.cmp_end@30:
   LDY   #$24
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@4
   LDY   #$08
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@31
   DEY
   LDA   (FP),Y
   CMP   #$03
   BNE   .cmp_true@31
   LDA   #$00
   JMP   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   LDY   #$26
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@4
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@5
.or_true@4:
   LDA   #$01
   LDY   #$28
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@5:
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$2C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$2A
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

ckd11:
   SUBROUTINE

   ; prologue: 0 arg bytes, 179 local bytes
   SEC
   LDA   SSP
   SBC   #$B5
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$B4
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
   LDY   #$96
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   LDY   #$03
   STA   (FP),Y
   LDA   #$80
   INY
   STA   (FP),Y
   LDA   #$FF
   SEC
   SBC   #$00
   BVC   .cmp_novf@34
   EOR   #$80
.cmp_novf@34:
   ASL
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ASL
   LDA   #$00
   ROL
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
   ORA   #$00
   BMI   .sx_neg@35
   LDA   #$00
   JMP   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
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
   LDY   #$05
   LDA   (FP),Y
   LDY   #$0F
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
   INY
   STA   (FP),Y
   SEC
   LDY   #$0F
   SBC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDA   #$00
   LDY   #$10
   SBC   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDA   #$00
   LDY   #$11
   SBC   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDA   #$00
   LDY   #$12
   SBC   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDA   #$00
   LDY   #$13
   SBC   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   LDY   #$14
   SBC   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDA   #$00
   LDY   #$15
   SBC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDA   #$00
   LDY   #$16
   SBC   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDA   #$FF
   LDY   #$17
   EOR   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDA   #$FF
   LDY   #$18
   EOR   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDA   #$FF
   LDY   #$19
   EOR   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDA   #$FF
   LDY   #$1A
   EOR   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$FF
   LDY   #$1B
   EOR   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDA   #$FF
   LDY   #$1C
   EOR   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDA   #$FF
   LDY   #$1D
   EOR   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$FF
   LDY   #$1E
   EOR   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   SEC
   LDY   #$17
   SBC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$18
   SBC   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$19
   SBC   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$1A
   SBC   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$1B
   SBC   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$1C
   SBC   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$1D
   SBC   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$1E
   SBC   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$2F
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
   INY
   STA   (FP),Y
   SEC
   LDY   #$2F
   SBC   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   LDY   #$30
   SBC   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDA   #$00
   LDY   #$31
   SBC   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDA   #$00
   LDY   #$32
   SBC   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDA   #$00
   LDY   #$33
   SBC   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDA   #$00
   LDY   #$34
   SBC   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$00
   LDY   #$35
   SBC   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDA   #$00
   LDY   #$36
   SBC   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$37
   EOR   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$38
   EOR   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$39
   EOR   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$3A
   EOR   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$3B
   EOR   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$3C
   EOR   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$3D
   EOR   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$3E
   EOR   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   SEC
   LDY   #$37
   SBC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$38
   SBC   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$39
   SBC   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$3A
   SBC   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$3B
   SBC   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$3C
   SBC   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$3D
   SBC   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$3E
   SBC   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$27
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
   INY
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
   LDY   #$47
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
   INY
   LDA   (FP),Y
   STA   HARGS+12
   INY
   LDA   (FP),Y
   STA   HARGS+13
   INY
   LDA   (FP),Y
   STA   HARGS+14
   INY
   LDA   (FP),Y
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   LDY   #$4F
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
   LDA   HARGS+23
   INY
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_true@38
   LDA   #$00
   JMP   .cmp_end@37
.cmp_true@38:
   LDA   #$01
.cmp_end@37:
   LDY   #$57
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
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   CLC
   LDY   #$58
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$59
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$5B
   ADC   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$5C
   ADC   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$5D
   ADC   (FP),Y
   LDY   #$65
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$5E
   ADC   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$5F
   ADC   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$4F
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
   INY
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
   LDY   #$60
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
   INY
   LDA   (FP),Y
   STA   HARGS+12
   INY
   LDA   (FP),Y
   STA   HARGS+13
   INY
   LDA   (FP),Y
   STA   HARGS+14
   INY
   LDA   (FP),Y
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   LDY   #$68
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
   LDA   HARGS+23
   INY
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_end@39
   LDA   #$01
.cmp_end@39:
   LDY   #$70
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4E
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$4D
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$4C
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$4B
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$4A
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$49
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$69
   LDA   (FP),Y
   LDY   #$48
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDY   #$68
   LDA   (FP),Y
   LDY   #$47
   CMP   (FP),Y
   BNE   .cmp_true@40
   LDA   #$00
   JMP   .cmp_end@41
.cmp_true@40:
   LDA   #$01
.cmp_end@41:
   LDY   #$71
   STA   (FP),Y
   DEY
   AND   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   INY
   EOR   (FP),Y
   LDY   #$73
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
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDY   #$74
   SBC   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDA   #$00
   LDY   #$75
   SBC   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDA   #$00
   LDY   #$76
   SBC   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   LDY   #$77
   SBC   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   LDA   #$00
   LDY   #$78
   SBC   (FP),Y
   LDY   #$80
   STA   (FP),Y
   LDA   #$00
   LDY   #$79
   SBC   (FP),Y
   LDY   #$81
   STA   (FP),Y
   LDA   #$00
   LDY   #$7A
   SBC   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDA   #$00
   LDY   #$7B
   SBC   (FP),Y
   LDY   #$83
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$7C
   EOR   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$7D
   EOR   (FP),Y
   LDY   #$85
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$7E
   EOR   (FP),Y
   LDY   #$86
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$7F
   EOR   (FP),Y
   LDY   #$87
   STA   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   LDY   #$80
   EOR   (FP),Y
   LDY   #$88
   STA   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$81
   EOR   (FP),Y
   LDY   #$89
   STA   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$82
   EOR   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$83
   EOR   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   LDY   #$84
   LDA   (FP),Y
   SEC
   LDY   #$7C
   SBC   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDY   #$85
   LDA   (FP),Y
   LDY   #$7D
   SBC   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   LDY   #$7E
   SBC   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$7F
   SBC   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$80
   SBC   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$81
   SBC   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$82
   SBC   (FP),Y
   LDY   #$92
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$83
   SBC   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$95
   STA   (FP),Y
   INY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$94
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$95
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$98
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$99
   STA   (FP),Y
   LDA   #$00
   LDY   #$7E
   AND   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDA   #$00
   LDY   #$7F
   AND   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   LDA   #$00
   LDY   #$80
   AND   (FP),Y
   LDY   #$9C
   STA   (FP),Y
   LDA   #$00
   LDY   #$81
   AND   (FP),Y
   LDY   #$9D
   STA   (FP),Y
   LDA   #$00
   LDY   #$82
   AND   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   LDA   #$00
   LDY   #$83
   AND   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   LDA   #$FF
   LDY   #$98
   EOR   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDA   #$FF
   LDY   #$99
   EOR   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDA   #$00
   LDY   #$9A
   EOR   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDA   #$00
   LDY   #$9B
   EOR   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDA   #$00
   LDY   #$9C
   EOR   (FP),Y
   LDY   #$A4
   STA   (FP),Y
   LDA   #$00
   LDY   #$9D
   EOR   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDA   #$00
   LDY   #$9E
   EOR   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDA   #$00
   LDY   #$9F
   EOR   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   CLC
   LDY   #$A0
   SBC   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$A1
   SBC   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$A2
   SBC   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$A3
   SBC   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   LDY   #$A4
   SBC   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$A5
   SBC   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$A6
   SBC   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$A7
   SBC   (FP),Y
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$A8
   ORA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@43
   LDA   #$00
   JMP   .cmp_end@44
.cmp_true@43:
   LDA   #$01
.cmp_end@44:
   LDY   #$AC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@6
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$80
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$AF
   CMP   (FP),Y
   BNE   .cmp_true@45
   LDY   #$01
   LDA   (FP),Y
   LDY   #$AE
   CMP   (FP),Y
   BNE   .cmp_true@45
   LDA   #$00
   JMP   .cmp_end@46
.cmp_true@45:
   LDA   #$01
.cmp_end@46:
   LDY   #$B0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@6
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@7
.or_true@6:
   LDA   #$01
   LDY   #$B2
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@7:
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$B5
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$B4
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

ckd:
   SUBROUTINE

   ; prologue: 22 arg bytes, 18 local bytes
   SEC
   LDA   SSP
   SBC   #$14
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$13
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
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   ckd8
   LDY   #$03
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@8
   LDY   #$01
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ORA   #$01
   LDY   #$06
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@8:
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   ckd9
   LDY   #$07
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@9
   LDY   #$01
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ORA   #$02
   LDY   #$0A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@9:
   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   JSR   ckd10
   LDY   #$0B
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@10
   LDY   #$01
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ORA   #$04
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@10:
   JSR   ckd11
   LDY   #$0F
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@11
   LDY   #$01
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ORA   #$08
   LDY   #$12
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@11:
   LDY   #$02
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
   ADC   #$2A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$13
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

check:
   SUBROUTINE

   ; prologue: 22 arg bytes, 109 local bytes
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

   LDA   #$00
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$07
   BEQ   .and_false@12
   LDY   #$76
   LDA   (FP),Y
   BEQ   .and_false@12
   LDA   #$01
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@13
.and_false@12:
   LDA   #$00
   LDY   #$03
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@13:
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@48
   LDA   #$00
   JMP   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@50
   LDY   #$0C
   LDA   (FP),Y
   BNE   .cmp_true@50
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@50
   LDA   #$00
   JMP   .cmp_end@51
.cmp_true@50:
   LDA   #$01
.cmp_end@51:
   LDY   #$11
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@14
   LDY   #$01
   LDA   (FP),Y
   ORA   #$01
   LDY   #$13
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@14:
   LDY   #$76
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@53
   LDA   #$00
   JMP   .sx_done@54
.sx_neg@53:
   LDA   #$FF
.sx_done@54:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@55
   LDA   #$00
   JMP   .sx_done@56
.sx_neg@55:
   LDA   #$FF
.sx_done@56:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$17
   CMP   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$18
   SBC   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$19
   SBC   (FP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$1A
   SBC   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$1B
   SBC   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$1C
   SBC   (FP),Y
   BVC   .cmp_novf@57
   EOR   #$80
.cmp_novf@57:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@58
   LDA   #$00
   JMP   .sx_done@59
.sx_neg@58:
   LDA   #$FF
.sx_done@59:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$7E
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$21
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1D
   CMP   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$1E
   SBC   (FP),Y
   BVC   .cmp_novf@60
   EOR   #$80
.cmp_novf@60:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$23
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@61
   LDA   #$00
   JMP   .sx_done@62
.sx_neg@61:
   LDA   #$FF
.sx_done@62:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   INY
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@63
   LDY   #$2A
   LDA   (FP),Y
   BNE   .cmp_true@63
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@63
   LDA   #$00
   JMP   .cmp_end@64
.cmp_true@63:
   LDA   #$01
.cmp_end@64:
   LDY   #$2D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@15
   LDY   #$01
   LDA   (FP),Y
   ORA   #$02
   LDY   #$2F
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@15:
   LDY   #$76
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@66
   LDA   #$00
   JMP   .sx_done@67
.sx_neg@66:
   LDA   #$FF
.sx_done@67:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@68
   LDA   #$00
   JMP   .sx_done@69
.sx_neg@68:
   LDA   #$FF
.sx_done@69:
   INY
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$36
   CMP   (FP),Y
   BNE   .cmp_true@70
   LDY   #$32
   LDA   (FP),Y
   LDY   #$35
   CMP   (FP),Y
   BNE   .cmp_true@70
   LDA   #$00
   JMP   .cmp_end@71
.cmp_true@70:
   LDA   #$01
.cmp_end@71:
   LDY   #$37
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@16
   LDY   #$01
   LDA   (FP),Y
   ORA   #$04
   LDY   #$39
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@16:
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$3E
   CMP   (FP),Y
   BNE   .cmp_true@73
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$3D
   CMP   (FP),Y
   BNE   .cmp_true@73
   LDA   #$00
   JMP   .cmp_end@74
.cmp_true@73:
   LDA   #$01
.cmp_end@74:
   LDY   #$3F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@17
   LDY   #$01
   LDA   (FP),Y
   ORA   #$08
   LDY   #$41
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@17:
   LDA   #$80
   LDY   #$43
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@76
   LDA   #$00
   JMP   .sx_done@77
.sx_neg@76:
   LDA   #$FF
.sx_done@77:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7E
   AND   (FP),Y
   LDY   #$46
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7F
   AND   (FP),Y
   LDY   #$47
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDA   #$80
   INY
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$4B
   CMP   (FP),Y
   BNE   .cmp_true@78
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4A
   CMP   (FP),Y
   BNE   .cmp_true@78
   LDA   #$00
   JMP   .cmp_end@79
.cmp_true@78:
   LDA   #$01
.cmp_end@79:
   LDY   #$4C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@18
   LDY   #$01
   LDA   (FP),Y
   ORA   #$10
   LDY   #$4E
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@18:
   LDA   #$7F
   LDY   #$50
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
   LDY   #$50
   LDA   (FP),Y
   CMP   #$7F
   BNE   .cmp_true@81
   LDA   #$00
   JMP   .cmp_end@82
.cmp_true@81:
   LDA   #$01
.cmp_end@82:
   LDY   #$56
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@19
   LDY   #$01
   LDA   (FP),Y
   ORA   #$20
   LDY   #$58
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@19:
   LDA   #$00
   LDY   #$5A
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
   LDY   #$5B
   LDA   (FP),Y
   CMP   #$01
   BNE   .cmp_true@83
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@83
   LDA   #$00
   JMP   .cmp_end@84
.cmp_true@83:
   LDA   #$01
.cmp_end@84:
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@20
   LDY   #$01
   LDA   (FP),Y
   ORA   #$40
   LDY   #$62
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$63
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@20:
   LDA   #$00
   LDY   #$64
   STA   (FP),Y
   LDA   #$80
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
   LDY   #$65
   LDA   (FP),Y
   CMP   #$80
   BNE   .cmp_true@86
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@86
   LDA   #$00
   JMP   .cmp_end@87
.cmp_true@86:
   LDA   #$01
.cmp_end@87:
   LDY   #$6A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@21
   LDY   #$01
   LDA   (FP),Y
   ORA   #$80
   LDY   #$6C
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
.if_end@21:
   LDY   #$02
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
   ADC   #$85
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

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 14 local bytes
   SEC
   LDA   SSP
   SBC   #$10
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0F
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
   LDA   #$FF
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$16
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$05
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDA   #$9A
   INY
   STA   (SSP),Y
   LDA   #$91
   INY
   STA   (SSP),Y
   LDA   #$B0
   INY
   STA   (SSP),Y
   LDA   #$22
   INY
   STA   (SSP),Y
   LDA   #$2B
   INY
   STA   (SSP),Y
   LDA   #$07
   INY
   STA   (SSP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$10
   STA   (SSP),Y
   LDA   #$06
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   JSR   check
   LDY   #$05
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$16
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$05
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   INY
   LDA   (FP),Y
   STA   (SSP),Y
   LDA   #$9A
   INY
   STA   (SSP),Y
   LDA   #$91
   INY
   STA   (SSP),Y
   LDA   #$B0
   INY
   STA   (SSP),Y
   LDA   #$22
   INY
   STA   (SSP),Y
   LDA   #$2B
   INY
   STA   (SSP),Y
   LDA   #$07
   INY
   STA   (SSP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$10
   STA   (SSP),Y
   LDA   #$06
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   JSR   ckd
   LDY   #$0B
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$0B
   ORA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0C
   ORA   (FP),Y
   LDY   #$0E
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
   ADC   #$10
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0F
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
