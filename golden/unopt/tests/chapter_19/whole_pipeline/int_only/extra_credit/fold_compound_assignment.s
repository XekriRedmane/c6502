SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

target:
   SUBROUTINE

   ; prologue: 0 arg bytes, 246 local bytes
   SEC
   LDA   SSP
   SBC   #$F8
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$F7
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   SEC
   LDA   #$00
   SBC   #$64
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$04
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
   LDY   #$0C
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
   LDA   #$9C
   LDY   #$03
   STA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDA   #$64
   LDY   #$13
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
   LDY   #$1C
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
   LDA   #$64
   LDY   #$1B
   STA   (FP),Y
   LDA   #$C8
   LDY   #$23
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
   LDY   #$2C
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
   LDA   #$C8
   LDY   #$2B
   STA   (FP),Y
   LDA   #$2C
   LDY   #$33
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
   INY
   STA   (FP),Y
   LDA   #$2C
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
   INY
   STA   (FP),Y
   LDA   #$90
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
   INY
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDA   #$0A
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
   LDA   #$9C
   CLC
   LDY   #$53
   ADC   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   LDA   #$FF
   LDY   #$54
   ADC   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDA   #$FF
   LDY   #$55
   ADC   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDA   #$FF
   LDY   #$56
   ADC   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDA   #$FF
   LDY   #$57
   ADC   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDA   #$FF
   LDY   #$58
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDA   #$FF
   LDY   #$59
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDA   #$FF
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDA   #$14
   LDY   #$63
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
   LDA   #$64
   SEC
   LDY   #$63
   SBC   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   LDA   #$00
   LDY   #$64
   SBC   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDA   #$00
   LDY   #$65
   SBC   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDA   #$00
   LDY   #$66
   SBC   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDA   #$00
   LDY   #$67
   SBC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDA   #$00
   LDY   #$68
   SBC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDA   #$00
   LDY   #$69
   SBC   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDA   #$00
   LDY   #$6A
   SBC   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$70
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$1E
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
   INY
   STA   (FP),Y
   STA   HARGS+1
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDA   #$C8
   STA   HARGS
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
   LDY   #$7B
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
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$80
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDA   #$64
   LDY   #$83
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
   LDY   #$3B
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
   LDA   #$64
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   STA   HARGS+10
   STA   HARGS+11
   STA   HARGS+12
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   sdivmod64
   LDA   HARGS+16
   LDY   #$8B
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
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDA   #$06
   LDY   #$93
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
   LDY   #$3B
   LDA   (FP),Y
   CLC
   ADC   #$06
   LDY   #$9B
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9C
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9D
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9E
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9F
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A0
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A1
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A2
   STA   (FP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$A0
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$A1
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$4B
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
   LDY   #$9B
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
   JSR   sdivmod64
   LDA   HARGS+24
   LDY   #$A3
   STA   (FP),Y
   LDA   HARGS+25
   INY
   STA   (FP),Y
   LDA   HARGS+26
   INY
   STA   (FP),Y
   LDA   HARGS+27
   INY
   STA   (FP),Y
   LDA   HARGS+28
   INY
   STA   (FP),Y
   LDA   HARGS+29
   INY
   STA   (FP),Y
   LDA   HARGS+30
   INY
   STA   (FP),Y
   LDA   HARGS+31
   INY
   STA   (FP),Y
   LDY   #$A3
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$A4
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$A5
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$A6
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$52
   STA   (FP),Y
   SEC
   LDA   #$00
   SBC   #$5A
   LDY   #$AB
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$AE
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
   LDA   #$A6
   LDY   #$AD
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$FF
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   #$A6
   BEQ   .cmp_true@22
.thread@0:
   LDA   #$00
   JMP   .cmp_end@23
.cmp_true@22:
   LDA   #$01
.cmp_end@23:
   LDY   #$B5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .and_false@6
   LDA   #$50
   LDY   #$B7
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
   LDY   #$22
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   BNE   .thread@1
   DEY
   LDA   (FP),Y
   CMP   #$50
   BEQ   .cmp_true@27
.thread@1:
   LDA   #$00
   JMP   .cmp_end@28
.cmp_true@27:
   LDA   #$01
.cmp_end@28:
   LDY   #$BF
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .and_false@6
   LDA   #$01
   LDY   #$C1
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@7
.and_false@6:
   LDY   #$C1
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@7:
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@0
   JMP   .and_false@4
.lb_skip@0:
   LDA   #$70
   LDY   #$C3
   STA   (FP),Y
   LDA   #$17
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
   LDY   #$32
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   CMP   #$17
   BNE   .thread@2
   DEY
   LDA   (FP),Y
   CMP   #$70
   BEQ   .cmp_true@32
.thread@2:
   LDA   #$00
   JMP   .cmp_end@33
.cmp_true@32:
   LDA   #$01
.cmp_end@33:
   LDY   #$CB
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .and_false@4
   LDA   #$01
   LDY   #$CD
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@5
.and_false@4:
   LDY   #$CD
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@5:
   DEY
   LDA   (FP),Y
   BEQ   .and_false@2
   LDA   #$09
   LDY   #$CF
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
   LDY   #$42
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   BNE   .thread@3
   DEY
   LDA   (FP),Y
   CMP   #$09
   BEQ   .cmp_true@37
.thread@3:
   LDA   #$00
   JMP   .cmp_end@38
.cmp_true@37:
   LDA   #$01
.cmp_end@38:
   LDY   #$D7
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .and_false@2
   LDA   #$01
   LDY   #$D9
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@3
.and_false@2:
   LDY   #$D9
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@3:
   DEY
   LDA   (FP),Y
   BEQ   .and_false@0
   LDA   #$04
   LDY   #$DB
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
   LDY   #$52
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   BNE   .thread@4
   DEY
   LDA   (FP),Y
   CMP   #$04
   BEQ   .cmp_true@42
.thread@4:
   LDA   #$00
   JMP   .cmp_end@43
.cmp_true@42:
   LDA   #$01
.cmp_end@43:
   LDY   #$E3
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .and_false@0
   LDA   #$01
   LDY   #$E5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@1
.and_false@0:
   LDY   #$E5
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@1:
   DEY
   LDA   (FP),Y
   BEQ   .if_end@8
   LDA   #$00
   LDY   #$E7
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
   INY
   STA   (FP),Y
   STA   HARGS+16
   STA   HARGS+17
   STA   HARGS+18
   STA   HARGS+19
   STA   HARGS+20
   STA   HARGS+21
   STA   HARGS+22
   STA   HARGS+23

   ; epilogue
   CLC
   LDA   FP
   ADC   #$F8
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$F7
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS
.if_end@8:
   LDA   #$01
   LDY   #$EF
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
   STA   HARGS+17
   STA   HARGS+18
   STA   HARGS+19
   STA   HARGS+20
   STA   HARGS+21
   STA   HARGS+22
   STA   HARGS+23
   LDA   #$01
   STA   HARGS+16

   ; epilogue
   CLC
   LDA   FP
   ADC   #$F8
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

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes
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

   JSR   target
   LDA   HARGS+16
   LDY   #$01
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
   LDY   #$01
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$0A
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
