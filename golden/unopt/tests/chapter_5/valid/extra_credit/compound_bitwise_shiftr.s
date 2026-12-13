SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 4 local bytes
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

   LDA   #$78
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LSR
   STA   (FP),Y
   LDA   #$78
   DEY
   STA   (FP),Y
   ROR
   STA   (FP),Y
   LDA   #$00
   LSR
   INY
   STA   (FP),Y
   LDA   #$3C
   ROR
   DEY
   STA   (FP),Y
   LDA   #$00
   LSR
   INY
   STA   (FP),Y
   LDA   #$1E
   ROR
   DEY
   STA   (FP),Y
   LDA   #$00
   LSR
   INY
   STA   (FP),Y
   LDA   #$0F
   ROR
   DEY
   STA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   TAX
   LDA   #$07

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$06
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
   PLA
   TAX
   PLA
   RTS
