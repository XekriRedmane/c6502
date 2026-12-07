SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

f4:
   SUBROUTINE

   ; prologue: 5 arg bytes, 52 local bytes
   SEC
   LDA   SSP
   SBC   #$36
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$35
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g1
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$64
   LDY   #$03
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$02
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
   ORA   #$00
   BMI   .sx_neg@0
   LDA   #$00
   JMP   .sx_done@1
.sx_neg@0:
   LDA   #$FF
.sx_done@1:
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDA   #$00
   SEC
   LDY   #$38
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@2
   EOR   #$80
.cmp_novf@2:
   ASL
   LDA   #$00
   ROL
   LDY   #$18
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
.loop@0_start:
   LDY   #$1C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$1E
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@0
   JMP   .loop@0_break
.lb_skip@0:
   LDY   #$1C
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
   INY
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   CLC
   LDY   #$20
   ADC   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$21
   ADC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$22
   ADC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$23
   ADC   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$24
   ADC   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   AND   #$03
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$31
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   ADC   #$00
   LDY   #$32
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDY   #$38
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$34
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
   ADC   #$3B
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$35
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

f3:
   SUBROUTINE

   ; prologue: 11 arg bytes, 54 local bytes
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

   LDA   #$01
   LDY   #$01
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   LDY   #$03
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
   LDY   #$03
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@6
   LDA   #$FF
.sx_done@6:
   LDY   #$0B
   STA   (FP),Y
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
   INY
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$12
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$02
   LDY   #$13
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$14
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$13
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$43
   LDA   (FP),Y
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
   BMI   .sx_neg@7
   LDA   #$00
   JMP   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   CLC
   LDY   #$0D
   ADC   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$0E
   ADC   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$0F
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$10
   ADC   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   CLC
   LDY   #$1B
   ADC   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$1C
   ADC   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$1D
   ADC   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$1E
   ADC   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDA   #$00
   LDY   #$23
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@10
   LDA   #$FF
.sx_done@10:
   LDY   #$25
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   CLC
   LDY   #$23
   SBC   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$24
   SBC   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$25
   SBC   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$26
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
   LDY   #$29
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$29
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #<str@0
   INY
   STA   (SSP),Y
   LDA   #>str@0
   INY
   STA   (SSP),Y
   JSR   f4
   LDY   #$2D
   STA   (FP),Y
   TXA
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
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$2F
   EOR   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$30
   EOR   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$31
   EOR   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$32
   EOR   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$01

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$43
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
   PLA
   RTS

f2:
   SUBROUTINE

   ; prologue: 15 arg bytes, 94 local bytes
   SEC
   LDA   SSP
   SBC   #$60
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$5F
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$69
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@11
   LDA   #$00
   JMP   .sx_done@12
.sx_neg@11:
   LDA   #$FF
.sx_done@12:
   LDY   #$03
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
   LDY   #$03
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$0A
   STA   (FP),Y
   LDA   g0
   ORA   g0+1
   ORA   g0+2
   ORA   g0+3
   ORA   g0+4
   BNE   .or_true@0
   LDY   #$69
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@0
   LDA   #$00
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@1
.or_true@0:
   LDA   #$01
   LDY   #$0B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@1:
   LDY   #$09
   LDA   (FP),Y
   CLC
   LDY   #$0B
   ADC   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$0C
   ADC   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   SEC
   LDY   #$11
   SBC   (FP),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$12
   SBC   (FP),Y
   BVC   .cmp_novf@13
   EOR   #$80
.cmp_novf@13:
   ASL
   LDA   #$00
   ROL
   LDY   #$13
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   CLC
   LDY   #$13
   ADC   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$14
   ADC   (FP),Y
   LDY   #$16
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
   BMI   .sx_neg@14
   LDA   #$00
   JMP   .sx_done@15
.sx_neg@14:
   LDA   #$FF
.sx_done@15:
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   CLC
   LDY   #$17
   ADC   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$18
   ADC   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$19
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$1A
   ADC   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
.loop@1_start:
   LDY   #$1F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$21
   STA   (FP),Y
   ORA   #$00
   BNE   .lb_skip@1
   JMP   .loop@1_break
.lb_skip@1:
   LDY   #$1F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$22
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
   LDY   #$05
   LDA   (FP),Y
   CLC
   LDY   #$23
   ADC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$24
   ADC   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$25
   ADC   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$26
   ADC   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$2D
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   ADC   #$00
   LDY   #$2E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   JMP   .loop@1_start
.loop@1_break:
   SEC
   LDA   #$00
   LDY   #$67
   SBC   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDA   #$00
   LDY   #$68
   SBC   (FP),Y
   LDY   #$30
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$32
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$34
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$39
   STA   (FP),Y
   LDA   #$FF
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$38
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
   LDA   HARGS+6
   LDY   #$3C
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$37
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #<str@1
   INY
   STA   (SSP),Y
   LDA   #>str@1
   INY
   STA   (SSP),Y
   JSR   f4
   LDY   #$3E
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$40
   EOR   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$41
   EOR   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$42
   EOR   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$43
   EOR   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDA   g0
   LDY   #$48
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
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$4B
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@17
   LDA   #$FF
.sx_done@17:
   LDY   #$52
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$6B
   LDA   (FP),Y
   LDY   #$50
   AND   (FP),Y
   LDY   #$54
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$51
   AND   (FP),Y
   LDY   #$55
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$52
   AND   (FP),Y
   LDY   #$56
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$53
   AND   (FP),Y
   LDY   #$57
   STA   (FP),Y
   LDY   #$6B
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
   LDY   #$54
   LDA   (FP),Y
   STA   HARGS+4
   JSR   asl32
   LDA   HARGS+5
   LDY   #$58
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
   LDY   #$4C
   LDA   (FP),Y
   SEC
   LDY   #$58
   SBC   (FP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$59
   SBC   (FP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$5A
   SBC   (FP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$5B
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
   LDY   #$5E
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$6F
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

   ; prologue: 8 arg bytes, 132 local bytes
   SEC
   LDA   SSP
   SBC   #$86
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$85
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
   EOR   #$FF
   LDY   #$01
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$02
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$03
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$04
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@19
   LDA   #$FF
.sx_done@19:
   LDY   #$07
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$05
   SBC   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$06
   SBC   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$07
   SBC   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$08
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
   LDY   #$0B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@20
   LDA   #$00
   JMP   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$26
   LDY   #$55
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$2B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$2D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$2F
   STA   (FP),Y
   LDA   #$64
   BEQ   .and_false@2
   LDA   #$FF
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
   LDY   #$30
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@3:
   LDY   #$30
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$33
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$37
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$3B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$3D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$3F
   STA   (FP),Y
   LDA   #$E8
   SEC
   LDY   #$0B
   SBC   (FP),Y
   LDA   #$03
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@22
   EOR   #$80
.cmp_novf@22:
   ASL
   LDA   #$00
   ROL
   LDY   #$40
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@23
   LDA   #$00
   JMP   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   LDY   #$44
   STA   (FP),Y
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
   LDY   #$48
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@25
   LDA   #$00
   JMP   .sx_done@26
.sx_neg@25:
   LDA   #$FF
.sx_done@26:
   LDY   #$4A
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$49
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   LDY   #$4A
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   CMP   g0+4
   BNE   .cmp_true@27
   DEY
   LDA   (FP),Y
   CMP   g0+3
   BNE   .cmp_true@27
   CMP   g0+2
   BNE   .cmp_true@27
   LDY   #$4E
   LDA   (FP),Y
   CMP   g0+1
   BNE   .cmp_true@27
   DEY
   LDA   (FP),Y
   CMP   g0
   BNE   .cmp_true@27
   LDA   #$00
   JMP   .cmp_end@28
.cmp_true@27:
   LDA   #$01
.cmp_end@28:
   LDY   #$52
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$54
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<str@2
   LDY   #$01
   STA   (SSP),Y
   LDA   #>str@2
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
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   JSR   f2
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
   LDY   #$21
   LDA   (FP),Y
   LDY   #$58
   EOR   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$59
   EOR   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$5A
   EOR   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$5B
   EOR   (FP),Y
   LDY   #$60
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$5C
   EOR   (FP),Y
   LDY   #$61
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$62
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$63
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@30
   LDA   #$00
   JMP   .sx_done@31
.sx_neg@30:
   LDA   #$FF
.sx_done@31:
   LDY   #$64
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$69
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   CLC
   LDY   #$67
   ADC   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$68
   ADC   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$69
   ADC   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$6A
   ADC   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$6B
   ADC   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$70
   LDA   (FP),Y
   AND   #$03
   LDY   #$75
   STA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$01
   BEQ   .and_false@4
   LDA   #$02
   BEQ   .and_false@4
   LDA   #$01
   LDY   #$76
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   JMP   .and_end@5
.and_false@4:
   LDA   #$00
   LDY   #$76
   STA   (FP),Y
   INY
   STA   (FP),Y
.and_end@5:
   LDY   #$76
   LDA   (FP),Y
   LDY   #$78
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$79
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@32
   LDA   #$00
   JMP   .sx_done@33
.sx_neg@32:
   LDA   #$FF
.sx_done@33:
   LDY   #$7A
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   CLC
   SBC   g0
   INY
   LDA   (FP),Y
   SBC   g0+1
   INY
   LDA   (FP),Y
   SBC   g0+2
   INY
   LDA   (FP),Y
   SBC   g0+3
   INY
   LDA   (FP),Y
   SBC   g0+4
   LDA   #$00
   ROL
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$84
   STA   (FP),Y
   CMP   #$01

   ; epilogue
   PHP
   CLC
   LDA   FP
   ADC   #$8E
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

   ; prologue: 10 arg bytes, 225 local bytes
   SEC
   LDA   SSP
   SBC   #$E3
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$E2
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   AND   #$07
   LDY   #$01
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
   LDY   #$E6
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
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$01
   LDA   (FP),Y
   STA   HARGS+8
   JSR   lsr64
   LDA   HARGS+9
   LDY   #$06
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
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@34
   LDA   #$00
   JMP   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   LDY   #$0F
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   SEC
   LDY   #$06
   SBC   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$07
   SBC   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$08
   SBC   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   LDY   #$09
   SBC   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$0A
   SBC   (FP),Y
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
   LDY   #$EB
   LDA   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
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
   AND   #$07
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDA   #$00
   LDY   #$22
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@37
.shift_loop@36:
   LDY   #$24
   LDA   (FP),Y
   LSR
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ROR
   STA   (FP),Y
   DEX
   BNE   .shift_loop@36
.shift_done@37:
   LDY   #$1B
   LDA   (FP),Y
   CLC
   LDY   #$23
   ADC   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$1C
   LDA   (FP),Y
   LDY   #$24
   ADC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   CLC
   LDY   #$25
   ADC   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$26
   ADC   (FP),Y
   LDY   #$28
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDA   g0
   LDY   #$E6
   ORA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDA   g0+1
   LDY   #$E7
   ORA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDA   g0+2
   LDY   #$E8
   ORA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDA   g0+3
   LDY   #$E9
   ORA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDA   g0+4
   LDY   #$EA
   ORA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$E6
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$E7
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$2E
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDA   #<str@3
   INY
   STA   (SSP),Y
   LDA   #>str@3
   INY
   STA   (SSP),Y
   JSR   f4
   LDY   #$31
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$31
   EOR   (FP),Y
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$32
   EOR   (FP),Y
   LDY   #$36
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@38
   LDA   #$00
   JMP   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   LDY   #$3B
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDA   g0
   CLC
   LDY   #$3E
   ADC   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDA   g0+1
   LDY   #$3F
   ADC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDA   g0+2
   LDY   #$40
   ADC   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDA   g0+3
   LDY   #$41
   ADC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDA   g0+4
   LDY   #$42
   ADC   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   AND   #$03
   LDY   #$4C
   STA   (FP),Y
   LDY   #$48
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
   LDY   #$19
   LDA   (FP),Y
   LDY   #$4D
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$4D
   LDY   #$93
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   LDA   g0
   LDY   #$4F
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$51
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$52
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$54
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$55
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$56
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$59
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@40
   LDA   #$00
   JMP   .sx_done@41
.sx_neg@40:
   LDA   #$FF
.sx_done@41:
   LDY   #$5B
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDY   #$5A
   LDA   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$60
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   SEC
   LDY   #$E6
   SBC   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$E7
   SBC   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$E8
   SBC   (FP),Y
   LDY   #$65
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$E9
   SBC   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$EA
   SBC   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$68
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$69
   STA   (FP),Y
   LDY   #$65
   LDA   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$66
   LDA   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   LDY   #$67
   LDA   (FP),Y
   AND   #$03
   LDY   #$6C
   STA   (FP),Y
   LDY   #$68
   LDA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$70
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$72
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$74
   STA   (FP),Y
   LDA   #$07
   BNE   .or_true@6
   LDY   #$E6
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@6
   LDA   #$00
   LDY   #$75
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@7
.or_true@6:
   LDA   #$01
   LDY   #$75
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@7:
   LDY   #$75
   LDA   (FP),Y
   LDY   #$77
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$01
   LDY   #$78
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$79
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$01
   LDY   #$7A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$7C
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@42
   LDA   #$00
   JMP   .sx_done@43
.sx_neg@42:
   LDA   #$FF
.sx_done@43:
   LDY   #$81
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$84
   STA   (FP),Y
   LDY   #$80
   LDA   (FP),Y
   LDY   #$85
   STA   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$86
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDA   g0
   LDY   #$84
   AND   (FP),Y
   LDY   #$89
   STA   (FP),Y
   LDA   g0+1
   LDY   #$85
   AND   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDA   g0+2
   LDY   #$86
   AND   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   LDA   g0+3
   LDY   #$87
   AND   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDA   g0+4
   LDY   #$88
   AND   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$92
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<str@4
   LDY   #$01
   STA   (SSP),Y
   LDA   #>str@4
   INY
   STA   (SSP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   JSR   f2
   LDY   #$95
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$96
   EOR   (FP),Y
   LDY   #$98
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$97
   EOR   (FP),Y
   LDY   #$99
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$4D
   ADC   (FP),Y
   LDY   #$9A
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$4E
   ADC   (FP),Y
   LDY   #$9B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$9C
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$9D
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@44
   LDA   #$00
   JMP   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   LDY   #$9E
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDA   g0
   CLC
   LDY   #$A1
   ADC   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDA   g0+1
   LDY   #$A2
   ADC   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   LDA   g0+2
   LDY   #$A3
   ADC   (FP),Y
   LDY   #$A8
   STA   (FP),Y
   LDA   g0+3
   LDY   #$A4
   ADC   (FP),Y
   LDY   #$A9
   STA   (FP),Y
   LDA   g0+4
   LDY   #$A5
   ADC   (FP),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$A6
   LDA   (FP),Y
   LDY   #$AB
   STA   (FP),Y
   LDY   #$A7
   LDA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   LDY   #$A9
   LDA   (FP),Y
   LDY   #$AE
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   AND   #$03
   LDY   #$AF
   STA   (FP),Y
   LDY   #$AB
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
   LDY   #$19
   LDA   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$B1
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@46
   LDA   #$00
   JMP   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   LDY   #$B2
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$B0
   LDA   (FP),Y
   LDY   #$B5
   STA   (FP),Y
   LDY   #$B1
   LDA   (FP),Y
   LDY   #$B6
   STA   (FP),Y
   LDY   #$B2
   LDA   (FP),Y
   LDY   #$B7
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   CMP   g0+4
   BNE   .cmp_true@48
   DEY
   LDA   (FP),Y
   CMP   g0+3
   BNE   .cmp_true@48
   CMP   g0+2
   BNE   .cmp_true@48
   LDY   #$B6
   LDA   (FP),Y
   CMP   g0+1
   BNE   .cmp_true@48
   DEY
   LDA   (FP),Y
   CMP   g0
   BNE   .cmp_true@48
   LDA   #$00
   JMP   .cmp_end@49
.cmp_true@48:
   LDA   #$01
.cmp_end@49:
   LDY   #$BA
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lb_skip@2
   JMP   .or_true@8
.lb_skip@2:
   LDY   #$19
   LDA   (FP),Y
   ORA   #$01
   LDY   #$BC
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$BD
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$BE
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$BF
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@51
   LDA   #$00
   JMP   .sx_done@52
.sx_neg@51:
   LDA   #$FF
.sx_done@52:
   LDY   #$C0
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$C3
   STA   (FP),Y
   LDY   #$BF
   LDA   (FP),Y
   LDY   #$C4
   STA   (FP),Y
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$C5
   STA   (FP),Y
   INY
   STA   (FP),Y
   AND   #$03
   INY
   STA   (FP),Y
   LDY   #$E6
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
   LDA   #$00
   STA   HARGS+5
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$C3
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
   LDA   #$00
   STA   HARGS+13
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   LDY   #$C8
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
   LDY   #$C8
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@8
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@9
.or_true@8:
   LDA   #$01
   LDY   #$CD
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@9:
   LDY   #$CD
   LDA   (FP),Y
   LDY   #$CF
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$D0
   LDY   #$D3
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
   LDY   #$CF
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   g1
   LDY   #$D5
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$E6
   LDA   (FP),Y
   AND   #$07
   LDY   #$D7
   STA   (FP),Y
   LDY   #$E7
   LDA   (FP),Y
   LDA   #$00
   LDY   #$D8
   STA   (FP),Y
   LDY   #$E8
   LDA   (FP),Y
   LDA   #$00
   LDY   #$D9
   STA   (FP),Y
   LDY   #$E9
   LDA   (FP),Y
   LDA   #$00
   LDY   #$DA
   STA   (FP),Y
   LDY   #$EA
   LDA   (FP),Y
   LDA   #$00
   LDY   #$DB
   STA   (FP),Y
   LDA   #$64
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$D7
   LDA   (FP),Y
   TAX
   BEQ   .shift_done@54
.shift_loop@53:
   LDY   #$DD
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
   BNE   .shift_loop@53
.shift_done@54:
   LDY   #$D5
   LDA   (FP),Y
   LDY   #$DC
   AND   (FP),Y
   LDY   #$DE
   STA   (FP),Y
   LDY   #$D6
   LDA   (FP),Y
   LDY   #$DD
   AND   (FP),Y
   LDY   #$DF
   STA   (FP),Y
   LDY   #$D3
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$E0
   STA   (FP),Y
   LDY   #$D4
   LDA   (FP),Y
   ADC   #$00
   LDY   #$E1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$DE
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$DF
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$E4
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$D0
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$D1
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$D2
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$ED
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$E2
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

   ; prologue: 0 arg bytes, 60 local bytes
   SEC
   LDA   SSP
   SBC   #$3E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$3D
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$03
   LDY   #$01
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$02
   LDY   #$05
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDA   #$BF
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
   LDY   #$01
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDA   #<str@5
   INY
   STA   (SSP),Y
   LDA   #>str@5
   INY
   STA   (SSP),Y
   JSR   f0
   LDY   #$02
   LDA   (FP),Y
   LDY   #$07
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$07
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
   LDY   #$0C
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
   ADC   #$07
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
   LDY   #$13
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$14
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$16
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
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   CLC
   LDY   #$17
   ADC   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$18
   ADC   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$19
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$1A
   ADC   (FP),Y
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
   LDA   g1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$27
   EOR   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$28
   EOR   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$29
   EOR   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$2A
   EOR   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$2B
   EOR   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$2C
   EOR   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$2D
   EOR   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$2E
   EOR   (FP),Y
   LDY   #$32
   STA   (FP),Y
   LDY   #$2F
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   LDY   #$30
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$1F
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
   LDY   #$33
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
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$33
   EOR   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$34
   EOR   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$35
   EOR   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$36
   EOR   (FP),Y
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
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$3E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$3D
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

str@1:
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00

str@2:
   DC.B  $61, $62, $20, $63, $64, $20, $65, $66, $20, $67, $68, $00

str@3:
   DC.B  $C1, $FF, $00

str@4:
   DC.B  $C1, $FF, $00

str@5:
   DC.B  $C1, $FF, $00

g0:
   DC.B  $34
   DS.B  4

g1:
   DC.B  $57
