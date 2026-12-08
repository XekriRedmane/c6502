SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

f4:
   SUBROUTINE

   TYA
   PHA
   ; prologue: 6 arg bytes, 66 local bytes
   SEC
   LDA   SSP
   SBC   #$44
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$43
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$47
   LDA   (FP),Y
   INY
   ORA   (FP),Y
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
   AND   #$07
   LDY   #$03
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$04
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@3
.shift_loop@2:
   LDY   #$05
   LDA   (FP),Y
   ASL
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@2
.shift_done@3:
   LDY   #$05
   LDA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$01
   CLC
   INY
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@0
   LDY   #$45
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@4
   LDA   #$00
   JMP   .sx_done@5
.sx_neg@4:
   LDA   #$FF
.sx_done@5:
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$0B
   CMP   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0C
   SBC   (FP),Y
   BVC   .cmp_novf@6
   EOR   #$80
.cmp_novf@6:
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
   INY
   ORA   (FP),Y
   BEQ   .and_false@0
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@1
.and_false@0:
   LDA   #$00
   LDY   #$0F
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@1:
   DEY
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$13
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$14
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@8
.shift_loop@7:
   LDY   #$16
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@7
.shift_done@8:
   LDA   g0
   LDY   #$17
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@9
   LDA   #$00
   JMP   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   INY
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$17
   EOR   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$18
   EOR   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$15
   CMP   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$16
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1E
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
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@13
   LDA   #$00
   JMP   .sx_done@14
.sx_neg@13:
   LDA   #$FF
.sx_done@14:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@15
   LDA   #$00
   JMP   .sx_done@16
.sx_neg@15:
   LDA   #$FF
.sx_done@16:
   INY
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   INY
   LDA   (FP),Y
   STA   HARGS+2
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+3
   LDY   #$27
   LDA   (FP),Y
   STA   HARGS+4
   INY
   LDA   (FP),Y
   STA   HARGS+5
   INY
   LDA   (FP),Y
   STA   HARGS+6
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   LDY   #$2A
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   AND   #$7F
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   EOR   #$40
   LDY   #$32
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$35
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@17
   LDA   #$00
   JMP   .sx_done@18
.sx_neg@17:
   LDA   #$FF
.sx_done@18:
   INY
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3A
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
   LDY   #$06
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   BNE   .cmp_true@19
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@19
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@19
   LDA   #$00
   JMP   .cmp_end@20
.cmp_true@19:
   LDA   #$01
.cmp_end@20:
   LDY   #$40
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   CMP   #$01
   LDA   #$00
   ROL
   PHA
   CLC
   LDA   FP
   ADC   #$4A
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
   LSR
   PLA
   TAY
   RTS

f3:
   SUBROUTINE

   ; prologue: 2 arg bytes, 100 local bytes
   SEC
   LDA   SSP
   SBC   #$66
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$65
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$68
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@22
   LDA   #$00
   JMP   .sx_done@23
.sx_neg@22:
   LDA   #$FF
.sx_done@23:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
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
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$68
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
   LDA   #$E9
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDY   #$09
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
   LDY   #$0D
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDA   g0
   BNE   .or_true@2
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@3
.or_true@2:
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@3:
   LDY   #$0D
   LDA   (FP),Y
   CLC
   LDY   #$0F
   ADC   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$10
   ADC   (FP),Y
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
   LDY   #$05
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lnot_true@26
   LDA   #$00
   JMP   .lnot_end@27
.lnot_true@26:
   LDA   #$01
.lnot_end@27:
   LDY   #$15
   STA   (FP),Y
   LDA   #$00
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
   BMI   .sx_neg@28
   LDA   #$00
   JMP   .sx_done@29
.sx_neg@28:
   LDA   #$FF
.sx_done@29:
   INY
   STA   (FP),Y
   INY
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@31
   LDA   #$FF
.sx_done@31:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$08
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   CMP   (FP),Y
   BNE   .thread@0
   LDY   #$20
   LDA   (FP),Y
   LDY   #$06
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   CMP   (FP),Y
   BEQ   .cmp_true@32
.thread@0:
   LDA   #$00
   JMP   .cmp_end@33
.cmp_true@32:
   LDA   #$01
.cmp_end@33:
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
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@38
   LDA   #$FF
.sx_done@38:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$29
   AND   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$2A
   AND   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$2B
   AND   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$2C
   AND   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$05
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
   LDY   #$2D
   LDA   (FP),Y
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   LDY   #$31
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
   LDY   #$25
   LDA   (FP),Y
   LDY   #$31
   EOR   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$32
   EOR   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$33
   EOR   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$34
   EOR   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3A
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
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$67
   LDA   (FP),Y
   BEQ   .cond_else@4
   LDA   #$FF
   LDY   #$41
   STA   (FP),Y
   LDA   #$7F
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@39
   LDA   #$00
   JMP   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$05
   CMP   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$06
   SBC   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$07
   SBC   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$08
   SBC   (FP),Y
   BVC   .cmp_novf@41
   EOR   #$80
.cmp_novf@41:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$45
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   JMP   .cond_end@5
.cond_else@4:
   LDA   #$04
   LDY   #$47
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.cond_end@5:
   DEY
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@42
   LDA   #$00
   JMP   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   CLC
   LDY   #$49
   ADC   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$4A
   ADC   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$4B
   ADC   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$4C
   ADC   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDA   #$64
   BEQ   .lnot_true@44
   LDA   #$00
   JMP   .lnot_end@45
.lnot_true@44:
   LDA   #$01
.lnot_end@45:
   LDY   #$51
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$E8
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   TAX
   CPX   #$00
   BEQ   .shift_done@47
.shift_loop@46:
   LDY   #$57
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
   BNE   .shift_loop@46
.shift_done@47:
   LDY   #$56
   LDA   (FP),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$53
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   JSR   f4
   LDA   #$00
   ROL
   LDY   #$5B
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
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$5C
   EOR   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$5D
   EOR   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$5E
   EOR   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$5F
   EOR   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$68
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

f2:
   SUBROUTINE

   ; prologue: 0 arg bytes, 136 local bytes
   SEC
   LDA   SSP
   SBC   #$8A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$89
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   CLC
   ADC   g0
   LDY   #$01
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   EOR   #$02
   INY
   STA   (FP),Y
   SEC
   SBC   #$02
   INY
   STA   (FP),Y
   INY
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
   LDA   #$64
   DEY
   CMP   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@50
   EOR   #$80
.cmp_novf@50:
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
   LDY   #$09
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   EOR   #$02
   INY
   STA   (FP),Y
   SEC
   SBC   #$02
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@51
   LDA   #$00
   JMP   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0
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
   ORA   #$01
   LDY   #$14
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$17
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
   LDY   #$16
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
   LDY   #$20
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$00
   BNE   .lnot_end@58
   LDA   #$01
.lnot_end@58:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@6
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@59
   LDA   #$00
   JMP   .sx_done@60
.sx_neg@59:
   LDA   #$FF
.sx_done@60:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$2B
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$24
   LDA   (FP),Y
   LDY   #$2A
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$23
   LDA   (FP),Y
   LDY   #$29
   CMP   (FP),Y
   BNE   .thread@1
   LDY   #$22
   LDA   (FP),Y
   LDY   #$28
   CMP   (FP),Y
   BEQ   .cmp_true@61
.thread@1:
   LDA   #$00
   JMP   .cmp_end@62
.cmp_true@61:
   LDA   #$01
.cmp_end@62:
   LDY   #$2C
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
   LDY   #$2E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@7:
   DEY
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@64
   LDA   #$00
   JMP   .sx_done@65
.sx_neg@64:
   LDA   #$FF
.sx_done@65:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   INY
   STA   (FP),Y
   PHP
   SEI
   LDY   #$34
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   AND   #$7F
   LDY   #$3D
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$3D
   LDA   (FP),Y
   EOR   #$40
   LDY   #$40
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$43
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@67
   LDA   #$FF
.sx_done@67:
   INY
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
   BPL   .sx_done@69
   LDA   #$FF
.sx_done@69:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$49
   ORA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$4A
   ORA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$4B
   ORA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$4C
   ORA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$45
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
   LDY   #$4D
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
   LDA   HARGS+8
   LDY   #$51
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
   LDY   #$51
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDA   #$FF
   BEQ   .and_false@8
   LDA   g0
   BEQ   .and_false@8
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@9
.and_false@8:
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@9:
   DEY
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$44
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDA   g0
   INY
   STA   (SSP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   JSR   f4
   LDA   #$00
   ROL
   LDY   #$5B
   STA   (FP),Y
   ORA   #$00
   BEQ   .if_else@11
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@71
   LDA   #$FF
.sx_done@71:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   CLC
   LDY   #$5C
   ADC   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$5D
   ADC   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$5E
   ADC   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$5F
   ADC   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   JMP   .if_end@10
.if_else@11:
   LDA   #$05
   LDY   #$64
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@73
   LDA   #$FF
.sx_done@73:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$64
   EOR   (FP),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$65
   EOR   (FP),Y
   LDY   #$69
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$66
   EOR   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$67
   EOR   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
.if_end@10:
   PLP
   LDA   g0
   LDY   #$6C
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@74
   LDA   #$00
   JMP   .sx_done@75
.sx_neg@74:
   LDA   #$FF
.sx_done@75:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$6F
   CMP   (FP),Y
   BNE   .cmp_true@76
   LDY   #$36
   LDA   (FP),Y
   LDY   #$6E
   CMP   (FP),Y
   BNE   .cmp_true@76
   LDY   #$35
   LDA   (FP),Y
   LDY   #$6D
   CMP   (FP),Y
   BNE   .cmp_true@76
   LDY   #$34
   LDA   (FP),Y
   LDY   #$6C
   CMP   (FP),Y
   BNE   .cmp_true@76
   LDA   #$00
   JMP   .cmp_end@77
.cmp_true@76:
   LDA   #$01
.cmp_end@77:
   LDY   #$70
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@79
   LDA   #$00
   JMP   .sx_done@80
.sx_neg@79:
   LDA   #$FF
.sx_done@80:
   INY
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
   BPL   .sx_done@82
   LDA   #$FF
.sx_done@82:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$76
   ORA   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$77
   ORA   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$78
   ORA   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$79
   ORA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$72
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
   LDY   #$7A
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
   LDY   #$7E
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
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@84
   LDA   #$FF
.sx_done@84:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$85
   CMP   (FP),Y
   BNE   .cmp_true@85
   LDY   #$80
   LDA   (FP),Y
   LDY   #$84
   CMP   (FP),Y
   BNE   .cmp_true@85
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$83
   CMP   (FP),Y
   BNE   .cmp_true@85
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$82
   CMP   (FP),Y
   BNE   .cmp_true@85
   LDA   #$00
   JMP   .cmp_end@86
.cmp_true@85:
   LDA   #$01
.cmp_end@86:
   LDY   #$86
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$88
   STA   (FP),Y
   CMP   #$01

   ; epilogue
   PHP
   CLC
   LDA   FP
   ADC   #$8A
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
   PLP
   RTS

f1:
   SUBROUTINE

   ; prologue: 13 arg bytes, 181 local bytes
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

   LDY   #$BF
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@88
   LDA   #$00
   JMP   .sx_done@89
.sx_neg@88:
   LDA   #$FF
.sx_done@89:
   INY
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   BEQ   .and_false@12
   LDY   #$06
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@12
   LDA   #$01
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@13
.and_false@12:
   LDA   #$00
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@13:
   DEY
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@90
   LDA   #$00
   JMP   .sx_done@91
.sx_neg@90:
   LDA   #$FF
.sx_done@91:
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@92
   LDA   #$00
   JMP   .sx_done@93
.sx_neg@92:
   LDA   #$FF
.sx_done@93:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$0E
   AND   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$0F
   AND   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$10
   AND   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$11
   EOR   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$12
   EOR   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$13
   EOR   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@94
   LDA   #$00
   JMP   .sx_done@95
.sx_neg@94:
   LDA   #$FF
.sx_done@95:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@96
   LDA   #$00
   JMP   .sx_done@97
.sx_neg@96:
   LDA   #$FF
.sx_done@97:
   INY
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$06
   CMP   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$07
   SBC   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$08
   SBC   (FP),Y
   BVC   .cmp_novf@98
   EOR   #$80
.cmp_novf@98:
   ASL
   LDA   #$00
   ROL
   LDY   #$1E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@99
   LDA   #$00
   JMP   .sx_done@100
.sx_neg@99:
   LDA   #$FF
.sx_done@100:
   INY
   STA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@101
   LDA   #$00
   JMP   .sx_done@102
.sx_neg@101:
   LDA   #$FF
.sx_done@102:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   ORA   #$01
   LDY   #$26
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   INY
   LDA   (FP),Y
   STA   HARGS+2
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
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
   ASL
   LDA   #$00
   ADC   #$FF
   EOR   #$FF
   STA   HARGS+7
   JSR   sdivmod32
   LDA   HARGS+8
   LDY   #$29
   STA   (FP),Y
   LDA   HARGS+9
   INY
   STA   (FP),Y
   LDA   HARGS+10
   INY
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   AND   #$7F
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   EOR   #$40
   LDY   #$31
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$34
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$20
   CMP   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$21
   SBC   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$22
   SBC   (FP),Y
   BVC   .cmp_novf@103
   EOR   #$80
.cmp_novf@103:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$35
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@104
   LDA   #$00
   JMP   .sx_done@105
.sx_neg@104:
   LDA   #$FF
.sx_done@105:
   INY
   STA   (FP),Y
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
   INY
   STA   (FP),Y
   LDY   #$B8
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$40
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@107
   LDA   #$FF
.sx_done@107:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$BF
   CMP   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$C0
   SBC   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$C1
   SBC   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$C2
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$45
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   CLC
   LDY   #$45
   ADC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$46
   ADC   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$B8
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
   LDY   #$BA
   LDA   (FP),Y
   BEQ   .cond_else@14
   LDY   #$BC
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   JMP   .cond_end@15
.cond_else@14:
   LDA   #$05
   LDY   #$49
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.cond_end@15:
   LDY   #$06
   LDA   (FP),Y
   CLC
   LDY   #$49
   ADC   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$4A
   ADC   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$4B
   ADC   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   AND   #$7F
   LDY   #$51
   STA   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$52
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   EOR   #$40
   LDY   #$54
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$53
   LDA   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$54
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$57
   STA   (FP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$57
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   PHP
   SEI
   LDY   #$B8
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$58
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$5A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$C3
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$5C
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   udivmod16
   LDA   HARGS+6
   LDY   #$5E
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   SBC   #$06
   INY
   LDA   (FP),Y
   SBC   #$00
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDA   #$07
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
   LDY   #$63
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f3
   LDY   #$64
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@108
   LDA   #$00
   JMP   .sx_done@109
.sx_neg@108:
   LDA   #$FF
.sx_done@109:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$65
   EOR   (FP),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$66
   EOR   (FP),Y
   LDY   #$69
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$67
   EOR   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   PLP
   LDA   g0
   LDY   #$6B
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@110
   LDA   #$00
   JMP   .sx_done@111
.sx_neg@110:
   LDA   #$FF
.sx_done@111:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   CLC
   LDY   #$06
   ADC   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$07
   ADC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$08
   ADC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$70
   LDA   (FP),Y
   AND   #$7F
   LDY   #$73
   STA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$75
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   EOR   #$40
   LDY   #$76
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$77
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$78
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$79
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   EOR   #$02
   INY
   STA   (FP),Y
   SEC
   SBC   #$02
   INY
   STA   (FP),Y
   STA   g0
   PHP
   SEI
   LDY   #$06
   LDA   (FP),Y
   CMP   #$E8
   INY
   LDA   (FP),Y
   SBC   #$03
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@112
   EOR   #$80
.cmp_novf@112:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$7E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   LDY   #$C3
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   LDY   #$C4
   LDA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$3B
   CMP   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$3C
   SBC   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   LDY   #$3D
   SBC   (FP),Y
   LDY   #$84
   LDA   (FP),Y
   LDY   #$3E
   SBC   (FP),Y
   LDA   #$00
   ROL
   LDY   #$85
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$87
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$88
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@113
   LDA   #$00
   JMP   .sx_done@114
.sx_neg@113:
   LDA   #$FF
.sx_done@114:
   INY
   STA   (FP),Y
   LDY   #$BB
   LDA   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@115
   LDA   #$00
   JMP   .sx_done@116
.sx_neg@115:
   LDA   #$FF
.sx_done@116:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$BC
   LDA   (FP),Y
   CLC
   LDY   #$8A
   ADC   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$BD
   LDA   (FP),Y
   LDY   #$8B
   ADC   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$8C
   ADC   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$8F
   LDA   (FP),Y
   AND   #$7F
   LDY   #$92
   STA   (FP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$93
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   EOR   #$40
   LDY   #$95
   STA   (FP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$97
   STA   (FP),Y
   LDY   #$95
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$98
   STA   (FP),Y
   LDY   #$96
   LDA   (FP),Y
   LDY   #$99
   STA   (FP),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$06
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$80
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   JSR   f4
   LDA   #$00
   ROL
   LDY   #$9B
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@0
   JMP   .if_else@17
.lb_skip@0:
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   #$03
   LDY   #$9C
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9D
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9E
   STA   (FP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$A0
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   AND   #$7F
   LDY   #$A1
   STA   (FP),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$A0
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$A1
   LDA   (FP),Y
   EOR   #$40
   LDY   #$A4
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDY   #$A3
   LDA   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDY   #$A4
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$A7
   STA   (FP),Y
   LDY   #$A5
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$A6
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   JMP   .if_end@16
.if_else@17:
   LDY   #$06
   LDA   (FP),Y
   EOR   #$05
   LDY   #$A8
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$A9
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
.if_end@16:
   PLP
   LDA   g0
   BEQ   .and_false@18
   LDY   #$C3
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .and_false@18
   LDA   #$01
   LDY   #$AB
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@19
.and_false@18:
   LDA   #$00
   LDY   #$AB
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@19:
   LDY   #$18
   LDA   (FP),Y
   BEQ   .and_false@20
   LDA   #$01
   LDY   #$AD
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@21
.and_false@20:
   LDA   #$00
   LDY   #$AD
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@21:
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$AF
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDY   #$AB
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$AF
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   LDY   #$B1
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@117
   DEY
   LDA   (FP),Y
   BNE   .cmp_true@117
   LDA   #$00
   JMP   .cmp_end@118
.cmp_true@117:
   LDA   #$01
.cmp_end@118:
   LDY   #$B3
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$B5
   STA   (FP),Y
   CMP   #$01

   ; epilogue
   PHP
   CLC
   LDA   FP
   ADC   #$C4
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
   PLP
   RTS

f0:
   SUBROUTINE

   ; prologue: 11 arg bytes, 93 local bytes
   SEC
   LDA   SSP
   SBC   #$5F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$5E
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
   INY
   STA   (FP),Y
   LDA   g0
   EOR   g0
   INY
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   EOR   (FP),Y
   LDY   #$04
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@120
   LDA   #$00
   JMP   .sx_done@121
.sx_neg@120:
   LDA   #$FF
.sx_done@121:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$07
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$08
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@123
.shift_loop@122:
   LDY   #$09
   LDA   (FP),Y
   ASL
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@122
.shift_done@123:
   LDY   #$09
   LDA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@124
   LDA   #$00
   JMP   .sx_done@125
.sx_neg@124:
   LDA   #$FF
.sx_done@125:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@0_start:
   LDY   #$62
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$10
   STA   (FP),Y
   ORA   #$00
   BEQ   .loop@0_break
   LDY   #$62
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$12
   ADC   (FP),Y
   LDY   #$16
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$13
   ADC   (FP),Y
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$19
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$63
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDY   #$64
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@126
   LDA   #$00
   JMP   .sx_done@127
.sx_neg@126:
   LDA   #$FF
.sx_done@127:
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$1E
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   TAX
   CPX   #$00
   BEQ   .shift_done@129
.shift_loop@128:
   LDY   #$1F
   LDA   (FP),Y
   ASL
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@128
.shift_done@129:
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$00
   LDY   #$01
   STA   (SSP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   JSR   f3
   LDY   #$20
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@130
   LDA   #$00
   JMP   .sx_done@131
.sx_neg@130:
   LDA   #$FF
.sx_done@131:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$21
   EOR   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$22
   EOR   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$23
   EOR   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDA   g0
   LDY   #$27
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@132
   LDA   #$00
   JMP   .sx_done@133
.sx_neg@132:
   LDA   #$FF
.sx_done@133:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   CLC
   LDY   #$0D
   ADC   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$0E
   ADC   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$0F
   ADC   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   AND   #$7F
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   EOR   #$40
   LDY   #$32
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   SEC
   SBC   #$40
   LDY   #$35
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   EOR   #$02
   INY
   STA   (FP),Y
   SEC
   SBC   #$02
   INY
   STA   (FP),Y
   STA   g0
   LDY   #$69
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@134
   LDA   #$00
   JMP   .sx_done@135
.sx_neg@134:
   LDA   #$FF
.sx_done@135:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$3E
   LDY   #$45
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
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   DEY
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$07
   LDY   #$49
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$4A
   STA   (FP),Y
   LDY   #$65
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
   LDY   #$49
   LDA   (FP),Y
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   LDY   #$4B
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
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$3E
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$52
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$53
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@136
   LDA   #$00
   JMP   .sx_done@137
.sx_neg@136:
   LDA   #$FF
.sx_done@137:
   INY
   STA   (FP),Y
   LDA   #$FF
   CLC
   DEY
   ADC   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDA   #$7F
   DEY
   ADC   (FP),Y
   LDY   #$57
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@22
   LDY   #$64
   LDA   (FP),Y
   BNE   .or_true@22
   LDA   #$00
   LDY   #$58
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@23
.or_true@22:
   LDA   #$01
   LDY   #$58
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@23:
   CLC
   LDA   FP
   ADC   #$3E
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$5C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$5D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$58
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$60
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$6A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$5E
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

   ; prologue: 0 arg bytes, 75 local bytes
   SEC
   LDA   SSP
   SBC   #$4D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$4C
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$AB
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@139
   LDA   #$FF
.sx_done@139:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$05
   LDY   #$0C
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0B
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #<str@0
   INY
   STA   (SSP),Y
   LDA   #>str@0
   INY
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDA   #$63
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$05
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$0E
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
   LDY   #$17
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$1A
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$0E
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1F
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
   LDY   #$17
   LDA   (FP),Y
   CLC
   LDY   #$20
   ADC   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$21
   ADC   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$22
   ADC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$23
   ADC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$0E
   INY
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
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
   LDY   #$2E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@140
   LDA   #$00
   JMP   .sx_done@141
.sx_neg@140:
   LDA   #$FF
.sx_done@141:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   CLC
   LDY   #$2E
   ADC   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$2F
   ADC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$30
   ADC   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$31
   ADC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$36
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
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0
   BMI   .sx_neg@142
   LDA   #$00
   JMP   .sx_done@143
.sx_neg@142:
   LDA   #$FF
.sx_done@143:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3A
   EOR   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$3B
   EOR   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$3C
   EOR   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3D
   EOR   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$36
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
   LDY   #$42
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
   LDY   #$36
   LDA   (FP),Y
   LDY   #$42
   EOR   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$43
   EOR   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$44
   EOR   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$45
   EOR   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$4B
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
   ADC   #$4D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$4C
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
   DC.B  $7F, $05, $78, $00

g0:
   DC.B  $01
