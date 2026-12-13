SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 46 local bytes
   SEC
   LDA   SSP
   SBC   #$30
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$2F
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
   SBC   #$00
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   SBC   #$CA
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$9A
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$3B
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
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   #$36
   INY
   STA   (FP),Y
   LDA   #$65
   INY
   STA   (FP),Y
   LDA   #$C4
   INY
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   #$00
   SBC   #$0A
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDA   #$F6
   DEY
   STA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDA   #$FF
   INY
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
   LDA   #$00
   SEC
   SBC   #$F6
   INY
   STA   (FP),Y
   LDA   #$36
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$65
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$C4
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$FF
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$FF
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$FF
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$FF
   SBC   #$FF
   INY
   STA   (FP),Y
   LDA   #$0A
   LDY   #$09
   STA   (FP),Y
   LDA   #$36
   INY
   STA   (FP),Y
   LDA   #$65
   INY
   STA   (FP),Y
   LDA   #$C4
   INY
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   SEC
   LDA   #$00
   SBC   #$F6
   LDY   #$25
   STA   (FP),Y
   LDA   #$00
   SBC   #$C9
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$9A
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   #$3B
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
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   LDA   #$FF
   CMP   #$FF
   BNE   .cmp_true@2
   LDA   #$C4
   CMP   #$C4
   BNE   .cmp_true@2
   LDA   #$65
   CMP   #$65
   BNE   .cmp_true@2
   LDA   #$36
   CMP   #$36
   BNE   .cmp_true@2
   LDA   #$0A
   CMP   #$0A
   BNE   .cmp_true@2
   LDA   #$00
   JMP   .cmp_end@3
.cmp_true@2:
   LDA   #$01
.cmp_end@3:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BEQ   .if_end@0
   LDX   #$00
   LDA   #$01

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$30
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
   TAX
   PLA
   RTS
.if_end@0:
   LDX   #$00

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$30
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
   TAX
   PLA
   RTS
