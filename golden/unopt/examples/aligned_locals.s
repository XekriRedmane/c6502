SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

aligned:
   SUBROUTINE

   ; prologue: 4 arg bytes, 5 local bytes
   SEC
   LDA   SSP
   SBC   #$07
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$06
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
   JSR   udivmod16
   LDA   HARGS+6
   LDY   #$01
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   CMP   #$00
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   BEQ   .cmp_true@0
.thread@0:
   LDA   #$00
   JMP   .cmp_end@1
.cmp_true@0:
   LDA   #$01
.cmp_end@1:
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$0B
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

count_bits:
   SUBROUTINE

   ; prologue: 3 arg bytes, 70 local bytes
   SEC
   LDA   SSP
   SBC   #$48
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$47
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   SSP
   CMP   #$FF
   LDA   SSP+1
   SBC   #$00
   LDY   #$02
   STA   (FP),Y
   SEC
   SBC   #$01
   STA   SSP+1
   LDA   #$FF
   STA   SSP
   LDA   #$00
   DEY
   STA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDA   #$00
   CLC
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$07
   STA   (FP),Y
   STA   DPTR+1
   LDA   #$00
   STA   DPTR
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$01
   LDY   #$08
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@0_start:
   LDY   #$0A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cmp_end@4
   LDA   #$01
.cmp_end@4:
   LDY   #$0C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@1
   JMP   .loop@0_break
.lb_skip@1:
   LDY   #$01
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LSR
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   ROR
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   CLC
   LDY   #$12
   ADC   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$15
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$16
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   CLC
   LDY   #$1B
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   CLC
   LDY   #$22
   ADC   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   ADC   #$00
   LDY   #$25
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$09
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$26
   STA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDY   #$27
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@1_start:
   LDY   #$2B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$2D
   CMP   (FP),Y
   LDA   #$00
   SBC   #$00
   BVC   .cmp_novf@5
   EOR   #$80
.cmp_novf@5:
   ASL
   LDA   #$00
   ROL
   LDY   #$2F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@0
   JMP   .loop@1_break
.lb_skip@0:
   LDY   #$01
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   CLC
   LDY   #$33
   ADC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$36
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$37
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   CLC
   LDY   #$38
   ADC   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   ADC   #$00
   LDY   #$3B
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$3C
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   CLC
   LDY   #$3D
   ADC   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   ADC   #$00
   LDY   #$40
   STA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$41
   STA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
   LDY   #$01
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$43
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
   LDY   #$43
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   JSR   aligned
   LDY   #$44
   STA   (FP),Y
   ORA   #$00
   BEQ   .cond_else@0
   LDY   #$27
   LDA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   JMP   .cond_end@1
.cond_else@0:
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.cond_end@1:
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$4B
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$47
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

moved:
   SUBROUTINE

   ; prologue: 19 arg bytes, 54 local bytes
   SEC
   LDA   SSP
   SBC   #$38
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$37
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
   SBC   #$1F
   AND   #$F0
   LDY   #$01
   STA   (FP),Y
   LDA   SSP+1
   SBC   #$00
   INY
   STA   (FP),Y
   SEC
   DEY
   LDA   (FP),Y
   SBC   #$01
   STA   SSP
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$07
   STA   (DPTR),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$08
   STA   (DPTR),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$09
   STA   (DPTR),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$0A
   STA   (DPTR),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$0B
   STA   (DPTR),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$0C
   STA   (DPTR),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$0D
   STA   (DPTR),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$0E
   STA   (DPTR),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$0F
   STA   (DPTR),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$04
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
   LDY   #$04
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$10
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   aligned
   LDY   #$05
   STA   (FP),Y
   ORA   #$00
   BEQ   .lnot_true@6
   LDA   #$00
   JMP   .lnot_end@7
.lnot_true@6:
   LDA   #$01
.lnot_end@7:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@2
   JMP   .if_end@2
.lb_skip@2:
   LDA   #$10
   LDY   #$08
   STA   (FP),Y
.clear@3:
   SEC
   SBC   #$01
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
   ADC   #$10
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
   LDY   #$09
   ADC   (FP),Y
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
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$08
   LDA   (FP),Y
   BNE   .clear@3
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$10
   LDY   #$0F
   STA   (FP),Y
   LDY   #$02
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
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$04
   LDA   (DPTR),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$05
   LDA   (DPTR),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$06
   LDA   (DPTR),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$07
   LDA   (DPTR),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$08
   LDA   (DPTR),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$09
   LDA   (DPTR),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$0A
   LDA   (DPTR),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$0B
   LDA   (DPTR),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$0C
   LDA   (DPTR),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$0D
   LDA   (DPTR),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$0E
   LDA   (DPTR),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$39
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
   LDY   #$14
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$07
   STA   (DPTR),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$08
   STA   (DPTR),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$09
   STA   (DPTR),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$0A
   STA   (DPTR),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$0B
   STA   (DPTR),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$0C
   STA   (DPTR),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$0D
   STA   (DPTR),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$0E
   STA   (DPTR),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$0F
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$4B
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$37
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS
.if_end@2:
   LDY   #$01
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0E
   LDY   #$23
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$24
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$26
   ADC   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$10
   LDY   #$2D
   STA   (FP),Y
.copy@4:
   SEC
   SBC   #$01
   LDY   #$2D
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$2E
   ADC   (FP),Y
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
   LDY   #$39
   LDA   (FP),Y
   CLC
   LDY   #$2E
   ADC   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   ADC   #$00
   LDY   #$36
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   DEY
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$2D
   LDA   (FP),Y
   BNE   .copy@4

   ; epilogue
   CLC
   LDA   FP
   ADC   #$4B
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$37
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   RTS

descend:
   SUBROUTINE

   ; prologue: 3 arg bytes, 226 local bytes
   SEC
   LDA   SSP
   SBC   #$E4
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$E3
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
   SBC   #$5F
   AND   #$C0
   LDY   #$01
   STA   (FP),Y
   LDA   SSP+1
   SBC   #$00
   INY
   STA   (FP),Y
   SEC
   DEY
   LDA   (FP),Y
   SBC   #$01
   STA   SSP
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   SSP+1
   LDA   #$01
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$04
   LDY   #$06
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
   LDA   #$01
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$02
   LDY   #$08
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$09
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   ADC   #$00
   LDY   #$0A
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$02
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$E6
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   STA   DPTR
   LDY   #$02
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   STA   DPTR+1
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0C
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
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDA   #$05
   LDY   #$10
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$11
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$12
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$05
   LDY   #$00
   STA   (DPTR),Y
   INY
   LDA   (FP),Y
   CLC
   ADC   #$40
   LDY   #$13
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$14
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$E6
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$E7
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$13
   LDA   (FP),Y
   CLC
   ADC   #$02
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
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   LDA   #$0E
   LDY   #$17
   STA   (FP),Y
.clear@5:
   SEC
   SBC   #$01
   LDY   #$17
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$1A
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$18
   ADC   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1D
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$17
   LDA   (FP),Y
   BNE   .clear@5
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$1E
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0E
   LDY   #$20
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$21
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$1E
   LDA   (FP),Y
   CLC
   ADC   #$0F
   LDY   #$22
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   ADC   #$00
   LDY   #$23
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDA   #$00
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$24
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@2_start:
   LDY   #$26
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$0D
   CMP   (FP),Y
   LDA   #$00
   SBC   #$00
   LDA   #$00
   ROL
   LDY   #$2A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .loop@2_break
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$2C
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2D
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   CLC
   LDY   #$31
   ADC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$34
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$25
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$35
   STA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   JMP   .loop@2_start
.loop@2_break:
   LDY   #$36
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .cmp_end@9
   LDA   #$01
.cmp_end@9:
   LDY   #$3A
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .lb_skip@6
   JMP   .if_end@6
.lb_skip@6:
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$3E
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   LDY   #$E6
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   #$05
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$41
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$43
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$44
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$40
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   JSR   descend
   LDY   #$45
   STA   (FP),Y
   LDY   #$37
   STA   (FP),Y
.if_end@6:
   LDA   #$01
   LDY   #$46
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$47
   LDY   #$69
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$57
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$58
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$59
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$5A
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$5B
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$04
   LDA   (DPTR),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$05
   LDA   (DPTR),Y
   LDY   #$5E
   STA   (FP),Y
   LDY   #$06
   LDA   (DPTR),Y
   LDY   #$5F
   STA   (FP),Y
   LDY   #$07
   LDA   (DPTR),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$08
   LDA   (DPTR),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$09
   LDA   (DPTR),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$0A
   LDA   (DPTR),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$0B
   LDA   (DPTR),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$0C
   LDA   (DPTR),Y
   LDY   #$65
   STA   (FP),Y
   LDY   #$0D
   LDA   (DPTR),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$0E
   LDA   (DPTR),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$0F
   LDA   (DPTR),Y
   LDY   #$68
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$13
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   LDY   #$65
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   LDY   #$66
   LDA   (FP),Y
   LDY   #$10
   STA   (SSP),Y
   LDY   #$67
   LDA   (FP),Y
   LDY   #$11
   STA   (SSP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$12
   STA   (SSP),Y
   LDA   #$01
   INY
   STA   (SSP),Y
   JSR   moved
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$6B
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6C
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
   LDY   #$49
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$4C
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$07
   STA   (DPTR),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$08
   STA   (DPTR),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$09
   STA   (DPTR),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$0A
   STA   (DPTR),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$0B
   STA   (DPTR),Y
   LDY   #$53
   LDA   (FP),Y
   LDY   #$0C
   STA   (DPTR),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$0D
   STA   (DPTR),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$0E
   STA   (DPTR),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$0F
   STA   (DPTR),Y
   CLC
   LDA   FP
   ADC   #$04
   LDY   #$6D
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$6F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$70
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$71
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$01
   BNE   .cmp_true@10
   LDA   #$00
   JMP   .cmp_end@11
.cmp_true@10:
   LDA   #$01
.cmp_end@11:
   LDY   #$74
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@19
   CLC
   LDA   FP
   ADC   #$04
   LDY   #$76
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$02
   BNE   .cmp_true@12
   LDA   #$00
   JMP   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   LDY   #$7D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@19
   LDY   #$7F
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@20
.or_true@19:
   LDA   #$01
   LDY   #$7F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@20:
   DEY
   LDA   (FP),Y
   BNE   .or_true@17
   LDY   #$01
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$83
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$84
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$85
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$E6
   LDA   (FP),Y
   LDY   #$88
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   LDY   #$89
   CMP   (FP),Y
   BNE   .cmp_true@14
   LDA   #$00
   JMP   .cmp_end@15
.cmp_true@14:
   LDA   #$01
.cmp_end@15:
   LDY   #$8B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@17
   LDY   #$8D
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@18
.or_true@17:
   LDA   #$01
   LDY   #$8D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@18:
   DEY
   LDA   (FP),Y
   BNE   .or_true@15
   LDY   #$01
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$02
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
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CMP   #$05
   BNE   .cmp_true@16
   LDA   #$00
   JMP   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   LDY   #$96
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@15
   LDY   #$98
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@16
.or_true@15:
   LDA   #$01
   LDY   #$98
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@16:
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@5
   JMP   .or_true@13
.lb_skip@5:
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$40
   LDY   #$9A
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9B
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$00
   JSR   umul8x8
   LDY   #$9D
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   CLC
   LDY   #$9C
   ADC   (FP),Y
   LDY   #$9E
   STA   (FP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$9D
   ADC   (FP),Y
   LDY   #$9F
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$A0
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$E7
   CMP   (FP),Y
   BNE   .cmp_true@18
   LDY   #$A0
   LDA   (FP),Y
   LDY   #$E6
   CMP   (FP),Y
   BNE   .cmp_true@18
   LDA   #$00
   JMP   .cmp_end@19
.cmp_true@18:
   LDA   #$01
.cmp_end@19:
   LDY   #$A2
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@13
   LDY   #$A4
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@14
.or_true@13:
   LDA   #$01
   LDY   #$A4
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@14:
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@4
   JMP   .or_true@11
.lb_skip@4:
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$40
   LDY   #$A6
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A7
   STA   (FP),Y
   LDA   #$02
   STA   HARGS
   LDA   #$04
   JSR   umul8x8
   LDY   #$A9
   STA   (FP),Y
   LDA   HARGS+1
   DEY
   STA   (FP),Y
   LDY   #$A6
   LDA   (FP),Y
   CLC
   LDY   #$A8
   ADC   (FP),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$A9
   ADC   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$AC
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$AD
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@21
   DEY
   LDA   (FP),Y
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   LDY   #$AE
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@11
   LDY   #$B0
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@12
.or_true@11:
   LDA   #$01
   LDY   #$B0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@12:
   DEY
   LDA   (FP),Y
   BNE   .or_true@9
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$B2
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0D
   LDY   #$B4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B5
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$B6
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$B9
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$B7
   LDA   (FP),Y
   LDY   #$B9
   CMP   (FP),Y
   BNE   .cmp_true@24
   LDA   #$00
   JMP   .cmp_end@25
.cmp_true@24:
   LDA   #$01
.cmp_end@25:
   LDY   #$BB
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@9
   LDY   #$BD
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@10
.or_true@9:
   LDA   #$01
   LDY   #$BD
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@10:
   DEY
   LDA   (FP),Y
   BEQ   .lb_skip@3
   JMP   .or_true@7
.lb_skip@3:
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$BF
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C0
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$0E
   LDY   #$C1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$C2
   STA   (FP),Y
   STA   DPTR+1
   DEY
   LDA   (FP),Y
   STA   DPTR
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$C3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$C6
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$C8
   STA   (FP),Y
   LDA   #$00
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   #$00
   CMP   (FP),Y
   BNE   .cmp_true@26
   LDY   #$C4
   LDA   (FP),Y
   LDY   #$C8
   CMP   (FP),Y
   BNE   .cmp_true@26
   LDA   #$00
   JMP   .cmp_end@27
.cmp_true@26:
   LDA   #$01
.cmp_end@27:
   LDY   #$CA
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@7
   LDY   #$CC
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@8
.or_true@7:
   LDA   #$01
   LDY   #$CC
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@8:
   DEY
   LDA   (FP),Y
   BEQ   .if_end@21
   LDY   #$37
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$CE
   STA   (FP),Y
   LDY   #$37
   STA   (FP),Y
.if_end@21:
   LDY   #$01
   LDA   (FP),Y
   LDY   #$CF
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$D0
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
   LDY   #$D0
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$02
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   aligned
   LDY   #$D1
   STA   (FP),Y
   ORA   #$00
   BEQ   .lnot_true@29
   LDA   #$00
   JMP   .lnot_end@30
.lnot_true@29:
   LDA   #$01
.lnot_end@30:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@24
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$40
   LDY   #$D4
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$D5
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
   LDY   #$D5
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$40
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   aligned
   LDY   #$D6
   STA   (FP),Y
   ORA   #$00
   BEQ   .lnot_true@31
   LDA   #$00
   JMP   .lnot_end@32
.lnot_true@31:
   LDA   #$01
.lnot_end@32:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@24
   LDY   #$D9
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@25
.or_true@24:
   LDA   #$01
   LDY   #$D9
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@25:
   DEY
   LDA   (FP),Y
   BNE   .or_true@22
   LDY   #$01
   LDA   (FP),Y
   CLC
   ADC   #$50
   LDY   #$DB
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   ADC   #$00
   LDY   #$DC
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
   LDY   #$DC
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$10
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   aligned
   LDY   #$DD
   STA   (FP),Y
   ORA   #$00
   BEQ   .lnot_true@33
   LDA   #$00
   JMP   .lnot_end@34
.lnot_true@33:
   LDA   #$01
.lnot_end@34:
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BNE   .or_true@22
   LDY   #$E0
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@23
.or_true@22:
   LDA   #$01
   LDY   #$E0
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@23:
   DEY
   LDA   (FP),Y
   BEQ   .if_end@26
   LDY   #$37
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$E2
   STA   (FP),Y
   LDY   #$37
   STA   (FP),Y
.if_end@26:
   LDY   #$37
   LDA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$E7
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$E3
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 11 local bytes
   SEC
   LDA   SSP
   SBC   #$0D
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0C
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #<@19.bytes
   LDY   #$01
   STA   (FP),Y
   LDA   #>@19.bytes
   INY
   STA   (FP),Y
   LDA   #$05
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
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
   LDA   #$05
   INY
   STA   (SSP),Y
   JSR   count_bits
   LDY   #$04
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   CMP   #$00
   BNE   .cmp_true@35
   DEY
   LDA   (FP),Y
   CMP   #$0E
   BNE   .cmp_true@35
   TXA
   JMP   .cmp_end@36
.cmp_true@35:
   LDA   #$01
.cmp_end@36:
   LDY   #$06
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   BEQ   .if_end@27
   LDX   #$00
   LDA   #$01

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$0D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0C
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
.if_end@27:
   LDA   #$14
   LDY   #$08
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$14
   LDY   #$01
   STA   (SSP),Y
   LDA   #$07
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   descend
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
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
   ADC   #$0D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0C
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

@19.bytes:
   DC.B  $00, $01, $80, $FF, $5A
