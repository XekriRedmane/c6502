SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

rec:
   SUBROUTINE

   ; prologue: 4 arg bytes, 54 local bytes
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

   LDY   #$3B
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   #$07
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
   DEY
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   ORA   #$00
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
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@3
   LDA   #$FF
.sx_done@3:
   LDY   #$0B
   STA   (FP),Y
   INY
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
   JSR   mul32
   LDA   HARGS+8
   LDY   #$0D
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
   LDA   #$00
   SEC
   LDY   #$39
   SBC   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@4
   EOR   #$80
.cmp_novf@4:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$15
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .if_end@0
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDA   #$00
   LDY   #$18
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
   ADC   #$3C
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
   TAX
   PLA
   RTS
.if_end@0:
   LDY   #$39
   LDA   (FP),Y
   SEC
   SBC   #$01
   LDY   #$19
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   SBC   #$00
   LDY   #$1A
   STA   (FP),Y
   LDY   #$3B
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   #$03
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$1B
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   LDY   #$39
   ADC   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3A
   ADC   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$20
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDY   #$19
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$1A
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
   JSR   rec
   LDY   #$21
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$00
   INY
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
   LDA   #$0F
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   ORA   #$00
   BPL   .sx_done@6
   LDA   #$FF
.sx_done@6:
   LDY   #$2B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$29
   AND   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$2A
   AND   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$2B
   AND   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$2C
   AND   (FP),Y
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
   LDY   #$27
   LDA   (FP),Y
   CLC
   LDY   #$31
   ADC   (FP),Y
   LDY   #$33
   STA   (FP),Y
   LDY   #$28
   LDA   (FP),Y
   LDY   #$32
   ADC   (FP),Y
   LDY   #$34
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$03
   LDY   #$36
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
   ADC   #$3C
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
   TAX
   PLA
   RTS

f4:
   SUBROUTINE

   ; prologue: 18 arg bytes, 88 local bytes
   SEC
   LDA   SSP
   SBC   #$5A
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$59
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
   LDA   g0+1
   BMI   .sx_neg@7
   LDA   #$00
   JMP   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   LDY   #$03
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   SEC
   LDY   #$63
   SBC   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$64
   SBC   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$65
   SBC   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$66
   SBC   (FP),Y
   LDA   #$00
   ROL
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
   ORA   #$00
   BMI   .sx_neg@9
   LDA   #$00
   JMP   .sx_done@10
.sx_neg@9:
   LDA   #$FF
.sx_done@10:
   LDY   #$09
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$07
   LDA   (FP),Y
   LDY   #$5D
   EOR   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$5E
   EOR   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$5F
   EOR   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$60
   EOR   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$61
   EOR   (FP),Y
   LDY   #$11
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$62
   EOR   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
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
   ORA   #$64
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$15
   LDA   (FP),Y
   EOR   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   EOR   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1A
   CMP   (FP),Y
   BNE   .cmp_true@11
   LDY   #$17
   LDA   (FP),Y
   LDY   #$19
   CMP   (FP),Y
   BNE   .cmp_true@11
   LDA   #$00
   JMP   .cmp_end@12
.cmp_true@11:
   LDA   #$01
.cmp_end@12:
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
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   DEY
   LDA   (FP),Y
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
   LDY   #$63
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$65
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$66
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDA   #$00
   STA   HARGS
   LDX   #$08
   LSR   HARGS
.mul_loop@14:
   BCC   .mul_skip@15
   CLC
   ADC   #$64
.mul_skip@15:
   ROR
   ROR   HARGS
   DEX
   BNE   .mul_loop@14
   LDY   #$32
   STA   (FP),Y
   LDA   HARGS
   DEY
   STA   (FP),Y
   INY
   ORA   (FP),Y
   BEQ   .lnot_true@16
   LDA   #$00
   JMP   .lnot_end@17
.lnot_true@16:
   LDA   #$01
.lnot_end@17:
   LDY   #$33
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@18
   LDA   #$00
   JMP   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   LDY   #$37
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$39
   LDY   #$40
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
   LDY   #$35
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@20
   LDA   #$00
   JMP   .sx_done@21
.sx_neg@20:
   LDA   #$FF
.sx_done@21:
   LDY   #$44
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$42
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
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$5D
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
   LDA   #$00
   STA   HARGS+14
   STA   HARGS+15
   JSR   mul64
   LDA   HARGS+16
   LDY   #$48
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
   LDY   #$48
   LDA   (FP),Y
   LDY   #$4E
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$39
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
   LDY   #$51
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$52
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDA   g1
   ORA   g1+1
   BEQ   .lnot_true@22
   LDA   #$00
   JMP   .lnot_end@23
.lnot_true@22:
   LDA   #$01
.lnot_end@23:
   LDY   #$53
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$39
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
   LDY   #$57
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$58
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
   LDY   #$5B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$39
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$6C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$59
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

   ; prologue: 14 arg bytes, 110 local bytes
   SEC
   LDA   SSP
   SBC   #$70
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$6F
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   #$FF
   CLC
   LDY   #$73
   ADC   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDA   #$7F
   LDY   #$74
   ADC   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDA   #$00
   LDY   #$75
   ADC   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDA   #$00
   LDY   #$76
   ADC   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDA   #$00
   LDY   #$77
   ADC   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDA   #$00
   LDY   #$78
   ADC   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDA   g1
   ORA   g1+1
   BEQ   .lnot_true@24
   LDA   #$00
   JMP   .lnot_end@25
.lnot_true@24:
   LDA   #$01
.lnot_end@25:
   LDY   #$07
   STA   (FP),Y
   LDA   #$00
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
   ORA   #$00
   BMI   .sx_neg@26
   LDA   #$00
   JMP   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   LDY   #$0B
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0E
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDY   #$05
   LDA   (FP),Y
   LDY   #$0D
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDY   #$04
   LDA   (FP),Y
   LDY   #$0C
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDY   #$03
   LDA   (FP),Y
   LDY   #$0B
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDY   #$02
   LDA   (FP),Y
   LDY   #$0A
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDY   #$01
   LDA   (FP),Y
   LDY   #$09
   CMP   (FP),Y
   BNE   .cmp_true@28
   LDA   #$00
   JMP   .cmp_end@29
.cmp_true@28:
   LDA   #$01
.cmp_end@29:
   LDY   #$0F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$11
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   g1
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   g1+1
   LDY   #$18
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   CLC
   LDY   #$17
   SBC   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$18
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
   LDY   #$1B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   LDY   #$1D
   SBC   (FP),Y
   LDY   #$21
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1E
   SBC   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$26
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$26
   CMP   (FP),Y
   BNE   .cmp_true@31
   LDY   #$21
   LDA   (FP),Y
   LDY   #$25
   CMP   (FP),Y
   BNE   .cmp_true@31
   LDA   #$00
   JMP   .cmp_end@32
.cmp_true@31:
   LDA   #$01
.cmp_end@32:
   LDY   #$27
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$30
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@34
   LDA   #$00
   JMP   .sx_done@35
.sx_neg@34:
   LDA   #$FF
.sx_done@35:
   LDY   #$31
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$73
   LDA   (FP),Y
   ORA   #$01
   LDY   #$33
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$2D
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
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   INY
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
   LDA   #$00
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   LDY   #$39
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
   LDY   #$39
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$40
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   rec
   LDY   #$41
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$43
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   CLC
   LDY   #$43
   ADC   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$44
   ADC   (FP),Y
   LDY   #$46
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$49
   CMP   (FP),Y
   BNE   .cmp_true@36
   LDA   #$00
   JMP   .cmp_end@37
.cmp_true@36:
   LDA   #$01
.cmp_end@37:
   LDY   #$4B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$4D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$4E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$4F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$50
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@38
   LDA   #$00
   JMP   .sx_done@39
.sx_neg@38:
   LDA   #$FF
.sx_done@39:
   LDY   #$51
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$53
   LDY   #$5A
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
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDA   #$E9
   LDY   #$5C
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDY   #$79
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
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$5E
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDA   #$07
   BNE   .or_true@1
   LDY   #$7B
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@1
   LDA   #$00
   LDY   #$60
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@2
.or_true@1:
   LDA   #$01
   LDY   #$60
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@2:
   LDY   #$5E
   LDA   (FP),Y
   SEC
   LDY   #$60
   SBC   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$61
   SBC   (FP),Y
   BVC   .cmp_novf@40
   EOR   #$80
.cmp_novf@40:
   ASL
   LDA   #$00
   ROL
   LDY   #$62
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$64
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$53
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
   LDY   #$67
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$68
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$64
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   SEC
   LDA   #$00
   SBC   #$00
   LDY   #$69
   STA   (FP),Y
   LDA   #$00
   SBC   #$00
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$53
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
   LDY   #$6D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$6E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$69
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$6A
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$71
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
   LDY   #$55
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$57
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$58
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$59
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$7E
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$6F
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

   ; prologue: 4 arg bytes, 198 local bytes
   SEC
   LDA   SSP
   SBC   #$C8
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$C7
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$CB
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@41
   LDA   #$00
   JMP   .sx_done@42
.sx_neg@41:
   LDA   #$FF
.sx_done@42:
   LDY   #$03
   STA   (FP),Y
   LDY   #$C9
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   g0
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$04
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   LDY   #$02
   SBC   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$03
   SBC   (FP),Y
   BVC   .cmp_novf@43
   EOR   #$80
.cmp_novf@43:
   ASL
   LDA   #$00
   ROL
   LDY   #$06
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$FF
   ORA   g1
   INY
   STA   (FP),Y
   LDA   #$7F
   ORA   g1+1
   INY
   STA   (FP),Y
   LDA   #$00
   BNE   .or_true@3
   LDY   #$CB
   LDA   (FP),Y
   BNE   .or_true@3
   LDA   #$00
   LDY   #$0C
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@4
.or_true@3:
   LDA   #$01
   LDY   #$0C
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@4:
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   CLC
   LDY   #$0E
   SBC   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$0F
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
   LDY   #$12
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$13
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@44
   LDA   #$00
   JMP   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   LDY   #$14
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$12
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$13
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$14
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #$07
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
   LDY   #$C9
   LDA   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$CA
   LDA   (FP),Y
   LDY   #$21
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@46
   LDA   #$00
   JMP   .sx_done@47
.sx_neg@46:
   LDA   #$FF
.sx_done@47:
   LDY   #$22
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$CC
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@48
   LDA   #$00
   JMP   .sx_done@49
.sx_neg@48:
   LDA   #$FF
.sx_done@49:
   LDY   #$2C
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   CLC
   LDY   #$24
   ADC   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$2B
   LDA   (FP),Y
   LDY   #$25
   ADC   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2C
   LDA   (FP),Y
   LDY   #$26
   ADC   (FP),Y
   LDY   #$30
   STA   (FP),Y
   LDY   #$2D
   LDA   (FP),Y
   LDY   #$27
   ADC   (FP),Y
   LDY   #$31
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@50
   LDA   #$00
   JMP   .sx_done@51
.sx_neg@50:
   LDA   #$FF
.sx_done@51:
   LDY   #$33
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$32
   LDA   (FP),Y
   CLC
   LDY   #$2E
   ADC   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$2F
   ADC   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$34
   LDA   (FP),Y
   LDY   #$30
   ADC   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$31
   ADC   (FP),Y
   LDY   #$39
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$3A
   STA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$3B
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@52
   LDA   #$00
   JMP   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   LDY   #$3C
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@54
   LDA   #$00
   JMP   .sx_done@55
.sx_neg@54:
   LDA   #$FF
.sx_done@55:
   LDY   #$42
   STA   (FP),Y
   LDA   #$FF
   SEC
   DEY
   SBC   (FP),Y
   LDY   #$43
   STA   (FP),Y
   LDA   #$00
   DEY
   SBC   (FP),Y
   LDY   #$44
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$45
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$49
   LDY   #$50
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$51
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
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$44
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$46
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$47
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$48
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   JSR   f3
   CLC
   LDA   FP
   ADC   #$49
   LDY   #$52
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$54
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$55
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$56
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
   LDY   #$24
   LDA   (FP),Y
   LDY   #$57
   EOR   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$58
   EOR   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$59
   EOR   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$5A
   EOR   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$27
   STA   (FP),Y
   LDA   g0
   LDY   #$5F
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   LDA   g0+1
   BMI   .sx_neg@56
   LDA   #$00
   JMP   .sx_done@57
.sx_neg@56:
   LDA   #$FF
.sx_done@57:
   LDY   #$61
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   CLC
   LDY   #$24
   ADC   (FP),Y
   LDY   #$63
   STA   (FP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$25
   ADC   (FP),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$61
   LDA   (FP),Y
   LDY   #$26
   ADC   (FP),Y
   LDY   #$65
   STA   (FP),Y
   LDY   #$62
   LDA   (FP),Y
   LDY   #$27
   ADC   (FP),Y
   LDY   #$66
   STA   (FP),Y
   LDY   #$63
   LDA   (FP),Y
   LDY   #$67
   STA   (FP),Y
   LDY   #$64
   LDA   (FP),Y
   LDY   #$68
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   g0
   INY
   LDA   (FP),Y
   STA   g0+1
   LDA   #<f4
   INY
   STA   (FP),Y
   LDA   #>f4
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@58
   LDA   #$00
   JMP   .sx_done@59
.sx_neg@58:
   LDA   #$FF
.sx_done@59:
   LDY   #$6E
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@60
   LDA   #$00
   JMP   .sx_done@61
.sx_neg@60:
   LDA   #$FF
.sx_done@61:
   LDY   #$75
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   SEC
   LDY   #$24
   SBC   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$25
   SBC   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$26
   SBC   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$27
   SBC   (FP),Y
   BVC   .cmp_novf@62
   EOR   #$80
.cmp_novf@62:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$77
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$79
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@63
   LDA   #$00
   JMP   .sx_done@64
.sx_neg@63:
   LDA   #$FF
.sx_done@64:
   LDY   #$7B
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   LDY   #$27
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@65
   LDA   #$00
   JMP   .sx_done@66
.sx_neg@65:
   LDA   #$FF
.sx_done@66:
   LDY   #$81
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$83
   LDY   #$8A
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$72
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$73
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$7E
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   LDY   #$7F
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   LDY   #$80
   LDA   (FP),Y
   LDY   #$10
   STA   (SSP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$11
   STA   (SSP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$12
   STA   (SSP),Y
   LDY   #$6B
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   LDY   #$83
   LDA   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDY   #$84
   LDA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$85
   LDA   (FP),Y
   LDY   #$8E
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   LDY   #$8F
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$90
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$92
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$8C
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
   LDY   #$95
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$96
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$97
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$98
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$8C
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
   LDY   #$9B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$9C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$9D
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
   LDY   #$95
   LDA   (FP),Y
   CLC
   LDY   #$9E
   ADC   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$96
   LDA   (FP),Y
   LDY   #$9F
   ADC   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$A0
   ADC   (FP),Y
   LDY   #$A4
   STA   (FP),Y
   LDY   #$98
   LDA   (FP),Y
   LDY   #$A1
   ADC   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$8C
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
   LDY   #$A8
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A9
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$AA
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$AB
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$AC
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$AD
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@67
   LDA   #$00
   JMP   .sx_done@68
.sx_neg@67:
   LDA   #$FF
.sx_done@68:
   LDY   #$AE
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$A2
   LDA   (FP),Y
   CLC
   LDY   #$AC
   ADC   (FP),Y
   LDY   #$B0
   STA   (FP),Y
   LDY   #$A3
   LDA   (FP),Y
   LDY   #$AD
   ADC   (FP),Y
   LDY   #$B1
   STA   (FP),Y
   LDY   #$A4
   LDA   (FP),Y
   LDY   #$AE
   ADC   (FP),Y
   LDY   #$B2
   STA   (FP),Y
   LDY   #$A5
   LDA   (FP),Y
   LDY   #$AF
   ADC   (FP),Y
   LDY   #$B3
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$B0
   EOR   (FP),Y
   LDY   #$B4
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$B1
   EOR   (FP),Y
   LDY   #$B5
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$B2
   EOR   (FP),Y
   LDY   #$B6
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$B3
   EOR   (FP),Y
   LDY   #$B7
   STA   (FP),Y
   LDY   #$B4
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$B5
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$B6
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$B7
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$E8
   INY
   STA   (SSP),Y
   LDA   #$03
   INY
   STA   (SSP),Y
   JSR   rec
   LDY   #$B8
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$BA
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$BB
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@69
   LDA   #$00
   JMP   .sx_done@70
.sx_neg@69:
   LDA   #$FF
.sx_done@70:
   LDY   #$BC
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$16
   LDA   (FP),Y
   CLC
   LDY   #$BA
   ADC   (FP),Y
   LDY   #$BE
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$BB
   ADC   (FP),Y
   LDY   #$BF
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$BC
   ADC   (FP),Y
   LDY   #$C0
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$BD
   ADC   (FP),Y
   LDY   #$C1
   STA   (FP),Y
   LDY   #$BE
   LDA   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$BF
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$C0
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$C1
   LDA   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$C2
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@71
   LDA   #$00
   JMP   .sx_done@72
.sx_neg@71:
   LDA   #$FF
.sx_done@72:
   LDY   #$C3
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$FF
   LDY   #$C4
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   SBC   #$7F
   LDY   #$C5
   STA   (FP),Y
   DEY
   ORA   (FP),Y
   BEQ   .cmp_end@73
   LDA   #$01
.cmp_end@73:
   LDY   #$C6
   STA   (FP),Y

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$CC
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

   ; prologue: 12 arg bytes, 161 local bytes
   SEC
   LDA   SSP
   SBC   #$A3
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$A2
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$A9
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$AA
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDY   #$AB
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDY   #$AC
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDY   #$AD
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$AE
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   SEC
   LDA   #$00
   SBC   g0
   INY
   STA   (FP),Y
   LDA   #$00
   SBC   g0+1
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
   ORA   #$00
   BMI   .sx_neg@74
   LDA   #$00
   JMP   .sx_done@75
.sx_neg@74:
   LDA   #$FF
.sx_done@75:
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
   LDY   #$A6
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
   LDY   #$06
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BNE   .thread@0
   DEY
   LDA   (FP),Y
   CMP   (FP),Y
   BEQ   .cmp_true@76
.thread@0:
   LDA   #$00
   JMP   .cmp_end@77
.cmp_true@76:
   LDA   #$01
.cmp_end@77:
   LDY   #$13
   STA   (FP),Y
   LDA   #$00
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
   LDY   #$A6
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$15
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$16
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$AF
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   CLC
   ADC   #$FF
   LDY   #$19
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$1A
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
   BMI   .sx_neg@79
   LDA   #$00
   JMP   .sx_done@80
.sx_neg@79:
   LDA   #$FF
.sx_done@80:
   LDY   #$1D
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   CLC
   LDY   #$1B
   ADC   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$1C
   ADC   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$1D
   ADC   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$1E
   ADC   (FP),Y
   LDY   #$24
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$1F
   ADC   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$20
   ADC   (FP),Y
   LDY   #$26
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$01
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$02
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   LDY   #$03
   STA   (FP),Y
   LDY   #$24
   LDA   (FP),Y
   LDY   #$04
   STA   (FP),Y
   LDY   #$25
   LDA   (FP),Y
   LDY   #$05
   STA   (FP),Y
   LDY   #$26
   LDA   (FP),Y
   LDY   #$06
   STA   (FP),Y
   LDA   #<f4
   LDY   #$27
   STA   (FP),Y
   LDA   #>f4
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$29
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$2A
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$2C
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@81
   LDA   #$00
   JMP   .sx_done@82
.sx_neg@81:
   LDA   #$FF
.sx_done@82:
   LDY   #$2F
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$01
   LDA   (FP),Y
   SEC
   LDY   #$2B
   SBC   (FP),Y
   LDY   #$02
   LDA   (FP),Y
   LDY   #$2C
   SBC   (FP),Y
   LDY   #$03
   LDA   (FP),Y
   LDY   #$2D
   SBC   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$2E
   SBC   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$2F
   SBC   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$30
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
   LDY   #$33
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$34
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@83
   LDA   #$00
   JMP   .sx_done@84
.sx_neg@83:
   LDA   #$FF
.sx_done@84:
   LDY   #$35
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$39
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@85
   LDA   #$00
   JMP   .sx_done@86
.sx_neg@85:
   LDA   #$FF
.sx_done@86:
   LDY   #$3A
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$3D
   LDY   #$44
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$45
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$33
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$34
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
   LDY   #$37
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$39
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$3B
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$3C
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDA   #$E8
   INY
   STA   (SSP),Y
   LDA   #$03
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
   LDY   #$29
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   LDY   #$3D
   LDA   (FP),Y
   LDY   #$46
   STA   (FP),Y
   LDY   #$3E
   LDA   (FP),Y
   LDY   #$47
   STA   (FP),Y
   LDY   #$3F
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$40
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$41
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$42
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$43
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$46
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
   LDY   #$4F
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$50
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$51
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$52
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$46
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
   LDY   #$55
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$56
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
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
   LDY   #$4F
   LDA   (FP),Y
   CLC
   LDY   #$58
   ADC   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$59
   ADC   (FP),Y
   LDY   #$5D
   STA   (FP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$5A
   ADC   (FP),Y
   LDY   #$5E
   STA   (FP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$5B
   ADC   (FP),Y
   LDY   #$5F
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$46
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
   LDY   #$62
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$63
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$64
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$65
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$66
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$67
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@87
   LDA   #$00
   JMP   .sx_done@88
.sx_neg@87:
   LDA   #$FF
.sx_done@88:
   LDY   #$68
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$5C
   LDA   (FP),Y
   CLC
   LDY   #$66
   ADC   (FP),Y
   LDY   #$6A
   STA   (FP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$67
   ADC   (FP),Y
   LDY   #$6B
   STA   (FP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$68
   ADC   (FP),Y
   LDY   #$6C
   STA   (FP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$69
   ADC   (FP),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$6A
   EOR   (FP),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$6B
   EOR   (FP),Y
   LDY   #$6F
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$6C
   EOR   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$6D
   EOR   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$0E
   STA   (FP),Y
   LDY   #$70
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDY   #$71
   LDA   (FP),Y
   LDY   #$10
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@89
   LDA   #$00
   JMP   .sx_done@90
.sx_neg@89:
   LDA   #$FF
.sx_done@90:
   LDY   #$73
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$74
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$75
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@91
   LDA   #$00
   JMP   .sx_done@92
.sx_neg@91:
   LDA   #$FF
.sx_done@92:
   LDY   #$76
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   SEC
   LDY   #$74
   SBC   (FP),Y
   LDY   #$78
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$75
   SBC   (FP),Y
   LDY   #$79
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$76
   SBC   (FP),Y
   LDY   #$7A
   STA   (FP),Y
   LDY   #$10
   LDA   (FP),Y
   LDY   #$77
   SBC   (FP),Y
   LDY   #$7B
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@93
   LDA   #$00
   JMP   .sx_done@94
.sx_neg@93:
   LDA   #$FF
.sx_done@94:
   LDY   #$7D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$7E
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   EOR   #$FF
   LDY   #$7F
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@95
   LDA   #$00
   JMP   .sx_done@96
.sx_neg@95:
   LDA   #$FF
.sx_done@96:
   LDY   #$82
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$80
   LDA   (FP),Y
   SEC
   LDY   #$78
   SBC   (FP),Y
   LDY   #$81
   LDA   (FP),Y
   LDY   #$79
   SBC   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$7A
   SBC   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   LDY   #$7B
   SBC   (FP),Y
   BVC   .cmp_novf@97
   EOR   #$80
.cmp_novf@97:
   ASL
   LDA   #$00
   ROL
   LDY   #$84
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$86
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$87
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@98
   LDA   #$00
   JMP   .sx_done@99
.sx_neg@98:
   LDA   #$FF
.sx_done@99:
   LDY   #$88
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$8A
   LDY   #$91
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
   LDY   #$86
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDA   #$64
   LDY   #$93
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   CLC
   ADC   #$04
   LDY   #$94
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   ADC   #$00
   LDY   #$95
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$93
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$96
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@100
   LDA   #$00
   JMP   .sx_done@101
.sx_neg@100:
   LDA   #$FF
.sx_done@101:
   LDY   #$97
   STA   (FP),Y
   LDY   #$A8
   LDA   (FP),Y
   LDY   #$98
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@102
   LDA   #$00
   JMP   .sx_done@103
.sx_neg@102:
   LDA   #$FF
.sx_done@103:
   LDY   #$99
   STA   (FP),Y
   LDY   #$96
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
   JSR   mul16
   LDA   HARGS+4
   LDY   #$9A
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDA   #$07
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$9A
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
   LDY   #$9E
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDY   #$91
   LDA   (FP),Y
   CLC
   ADC   #$05
   LDY   #$A0
   STA   (FP),Y
   LDY   #$92
   LDA   (FP),Y
   ADC   #$00
   LDY   #$A1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$9F
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$A4
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$8A
   LDA   (FP),Y
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$8B
   LDA   (FP),Y
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$8C
   LDA   (FP),Y
   LDY   #$02
   STA   (DPTR),Y
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$03
   STA   (DPTR),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$04
   STA   (DPTR),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$05
   STA   (DPTR),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$06
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$AF
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$A2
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

   ; prologue: 1 arg bytes, 234 local bytes
   SEC
   LDA   SSP
   SBC   #$EC
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$EB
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
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDA   g0
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   LDY   #$03
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDA   #$7F
   CMP   (FP),Y
   BNE   .cmp_true@104
   LDA   #$FF
   DEY
   CMP   (FP),Y
   BNE   .cmp_true@104
   LDA   #$00
   JMP   .cmp_end@105
.cmp_true@104:
   LDA   #$01
.cmp_end@105:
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
   DEY
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   AND   #$0F
   LDY   #$0A
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$0C
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@5
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$0D
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$0F
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$11
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$12
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$11
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+6
   LDY   #$13
   STA   (FP),Y
   LDA   HARGS+7
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .or_true@5
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   JMP   .or_end@6
.or_true@5:
   LDA   #$01
   LDY   #$15
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
.or_end@6:
   LDY   #$15
   LDA   (FP),Y
   LDY   #$17
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$18
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@107
   LDA   #$00
   JMP   .sx_done@108
.sx_neg@107:
   LDA   #$FF
.sx_done@108:
   LDY   #$19
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$17
   LDA   (FP),Y
   LDY   #$1D
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$1E
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$1F
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$23
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$25
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ORA   #$01
   LDY   #$27
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$28
   STA   (FP),Y
   LDY   #$23
   LDA   (FP),Y
   STA   HARGS
   INY
   LDA   (FP),Y
   STA   HARGS+1
   LDY   #$27
   LDA   (FP),Y
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   LDY   #$29
   STA   (FP),Y
   LDA   HARGS+5
   INY
   STA   (FP),Y
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$2B
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   LDA   g0
   DEY
   AND   (FP),Y
   LDY   #$2D
   STA   (FP),Y
   LDA   g0+1
   DEY
   AND   (FP),Y
   LDY   #$2E
   STA   (FP),Y
   LDY   #$29
   LDA   (FP),Y
   LDY   #$2D
   AND   (FP),Y
   LDY   #$2F
   STA   (FP),Y
   LDY   #$2A
   LDA   (FP),Y
   LDY   #$2E
   AND   (FP),Y
   LDY   #$30
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$31
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$32
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@109
   LDA   #$00
   JMP   .sx_done@110
.sx_neg@109:
   LDA   #$FF
.sx_done@110:
   LDY   #$33
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$31
   LDA   (FP),Y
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
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   #<f4
   INY
   STA   (FP),Y
   LDA   #>f4
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3D
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$3E
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$3F
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@111
   LDA   #$00
   JMP   .sx_done@112
.sx_neg@111:
   LDA   #$FF
.sx_done@112:
   LDY   #$40
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$41
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$42
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@113
   LDA   #$00
   JMP   .sx_done@114
.sx_neg@113:
   LDA   #$FF
.sx_done@114:
   LDY   #$43
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   ORA   #$01
   LDY   #$47
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$48
   STA   (FP),Y
   LDY   #$1F
   LDA   (FP),Y
   LDY   #$49
   STA   (FP),Y
   LDY   #$20
   LDA   (FP),Y
   LDY   #$4A
   STA   (FP),Y
   LDY   #$21
   LDA   (FP),Y
   LDY   #$4B
   STA   (FP),Y
   LDY   #$22
   LDA   (FP),Y
   LDY   #$4C
   STA   (FP),Y
   LDY   #$41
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
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   INY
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
   LDA   #$00
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+24
   LDY   #$4D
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
   LDY   #$ED
   LDA   (FP),Y
   LDY   #$53
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$57
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@115
   LDA   #$00
   JMP   .sx_done@116
.sx_neg@115:
   LDA   #$FF
.sx_done@116:
   LDY   #$58
   STA   (FP),Y
   LDA   g0
   SEC
   DEY
   SBC   (FP),Y
   LDA   g0+1
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@117
   EOR   #$80
.cmp_novf@117:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   LDY   #$59
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5B
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$5C
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@118
   LDA   #$00
   JMP   .sx_done@119
.sx_neg@118:
   LDA   #$FF
.sx_done@119:
   LDY   #$5D
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$61
   LDY   #$68
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$69
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$4D
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$4E
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$4F
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$50
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$51
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$52
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDY   #$53
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDY   #$54
   LDA   (FP),Y
   LDY   #$0A
   STA   (SSP),Y
   LDY   #$55
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$56
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$5B
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$5C
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   LDY   #$5D
   LDA   (FP),Y
   LDY   #$0F
   STA   (SSP),Y
   LDY   #$5E
   LDA   (FP),Y
   LDY   #$10
   STA   (SSP),Y
   LDY   #$5F
   LDA   (FP),Y
   LDY   #$11
   STA   (SSP),Y
   LDY   #$60
   LDA   (FP),Y
   LDY   #$12
   STA   (SSP),Y
   LDY   #$3D
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall
   CLC
   LDA   FP
   ADC   #$61
   LDY   #$6A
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
   LDY   #$6C
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$6D
   STA   (FP),Y
   LDY   #$02
   LDA   (DPTR),Y
   LDY   #$6E
   STA   (FP),Y
   LDY   #$03
   LDA   (DPTR),Y
   LDY   #$6F
   STA   (FP),Y
   LDY   #$6C
   LDA   (FP),Y
   LDY   #$70
   STA   (FP),Y
   LDY   #$6D
   LDA   (FP),Y
   LDY   #$71
   STA   (FP),Y
   LDY   #$6E
   LDA   (FP),Y
   LDY   #$72
   STA   (FP),Y
   LDY   #$6F
   LDA   (FP),Y
   LDY   #$73
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   LDY   #$70
   EOR   (FP),Y
   LDY   #$74
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$71
   EOR   (FP),Y
   LDY   #$75
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$72
   EOR   (FP),Y
   LDY   #$76
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$73
   EOR   (FP),Y
   LDY   #$77
   STA   (FP),Y
   LDY   #$74
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$75
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$76
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$77
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDA   g1
   LDY   #$78
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$78
   LDA   (FP),Y
   CLC
   LDY   #$35
   ADC   (FP),Y
   LDY   #$7C
   STA   (FP),Y
   LDY   #$79
   LDA   (FP),Y
   LDY   #$36
   ADC   (FP),Y
   LDY   #$7D
   STA   (FP),Y
   LDY   #$7A
   LDA   (FP),Y
   LDY   #$37
   ADC   (FP),Y
   LDY   #$7E
   STA   (FP),Y
   LDY   #$7B
   LDA   (FP),Y
   LDY   #$38
   ADC   (FP),Y
   LDY   #$7F
   STA   (FP),Y
   LDY   #$7C
   LDA   (FP),Y
   LDY   #$80
   STA   (FP),Y
   LDY   #$7D
   LDA   (FP),Y
   LDY   #$81
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   g1
   INY
   LDA   (FP),Y
   STA   g1+1
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
.loop@0_start:
   LDY   #$82
   LDA   (FP),Y
   SEC
   SBC   #$03
   INY
   LDA   (FP),Y
   SBC   #$00
   BVC   .cmp_novf@120
   EOR   #$80
.cmp_novf@120:
   ASL
   LDA   #$00
   ROL
   LDY   #$84
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   INY
   ORA   (FP),Y
   BNE   .lb_skip@0
   JMP   .loop@0_break
.lb_skip@0:
   LDA   g1
   LDY   #$86
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$86
   LDA   (FP),Y
   LDY   #$35
   ORA   (FP),Y
   LDY   #$8A
   STA   (FP),Y
   LDY   #$87
   LDA   (FP),Y
   LDY   #$36
   ORA   (FP),Y
   LDY   #$8B
   STA   (FP),Y
   LDY   #$88
   LDA   (FP),Y
   LDY   #$37
   ORA   (FP),Y
   LDY   #$8C
   STA   (FP),Y
   LDY   #$89
   LDA   (FP),Y
   LDY   #$38
   ORA   (FP),Y
   LDY   #$8D
   STA   (FP),Y
   LDY   #$8A
   LDA   (FP),Y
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
   LDY   #$8D
   LDA   (FP),Y
   LDY   #$91
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$3A
   LDA   (FP),Y
   LDY   #$94
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@121
   LDA   #$00
   JMP   .sx_done@122
.sx_neg@121:
   LDA   #$FF
.sx_done@122:
   LDY   #$95
   STA   (FP),Y
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$98
   LDY   #$9F
   STA   (FP),Y
   LDA   FP+1
   ADC   #$00
   INY
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$0E
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   DEY
   LDA   (FP),Y
   LDY   #$01
   STA   (SSP),Y
   LDY   #$A0
   LDA   (FP),Y
   LDY   #$02
   STA   (SSP),Y
   LDY   #$8E
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$8F
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   LDY   #$90
   LDA   (FP),Y
   LDY   #$05
   STA   (SSP),Y
   LDY   #$91
   LDA   (FP),Y
   LDY   #$06
   STA   (SSP),Y
   LDY   #$92
   LDA   (FP),Y
   LDY   #$07
   STA   (SSP),Y
   LDY   #$93
   LDA   (FP),Y
   LDY   #$08
   STA   (SSP),Y
   LDA   g0
   INY
   STA   (SSP),Y
   LDA   g0+1
   INY
   STA   (SSP),Y
   LDY   #$94
   LDA   (FP),Y
   LDY   #$0B
   STA   (SSP),Y
   LDY   #$95
   LDA   (FP),Y
   LDY   #$0C
   STA   (SSP),Y
   LDY   #$96
   LDA   (FP),Y
   LDY   #$0D
   STA   (SSP),Y
   LDY   #$97
   LDA   (FP),Y
   LDY   #$0E
   STA   (SSP),Y
   JSR   f3
   LDY   #$98
   LDA   (FP),Y
   LDY   #$A1
   STA   (FP),Y
   LDY   #$99
   LDA   (FP),Y
   LDY   #$A2
   STA   (FP),Y
   LDY   #$9A
   LDA   (FP),Y
   LDY   #$A3
   STA   (FP),Y
   LDY   #$9B
   LDA   (FP),Y
   LDY   #$A4
   STA   (FP),Y
   LDY   #$9C
   LDA   (FP),Y
   LDY   #$A5
   STA   (FP),Y
   LDY   #$9D
   LDA   (FP),Y
   LDY   #$A6
   STA   (FP),Y
   LDY   #$9E
   LDA   (FP),Y
   LDY   #$A7
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$A1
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
   CLC
   LDA   FP
   ADC   #$A1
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
   LDY   #$B0
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$B1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$B2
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
   LDY   #$AA
   LDA   (FP),Y
   CLC
   LDY   #$B3
   ADC   (FP),Y
   LDY   #$B7
   STA   (FP),Y
   LDY   #$AB
   LDA   (FP),Y
   LDY   #$B4
   ADC   (FP),Y
   LDY   #$B8
   STA   (FP),Y
   LDY   #$AC
   LDA   (FP),Y
   LDY   #$B5
   ADC   (FP),Y
   LDY   #$B9
   STA   (FP),Y
   LDY   #$AD
   LDA   (FP),Y
   LDY   #$B6
   ADC   (FP),Y
   LDY   #$BA
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$A1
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
   LDY   #$BD
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   ADC   #$00
   LDY   #$BE
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   LDY   #$BF
   STA   (FP),Y
   LDY   #$01
   LDA   (DPTR),Y
   LDY   #$C0
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$C2
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@123
   LDA   #$00
   JMP   .sx_done@124
.sx_neg@123:
   LDA   #$FF
.sx_done@124:
   LDY   #$C3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$B7
   LDA   (FP),Y
   CLC
   LDY   #$C1
   ADC   (FP),Y
   LDY   #$C5
   STA   (FP),Y
   LDY   #$B8
   LDA   (FP),Y
   LDY   #$C2
   ADC   (FP),Y
   LDY   #$C6
   STA   (FP),Y
   LDY   #$B9
   LDA   (FP),Y
   LDY   #$C3
   ADC   (FP),Y
   LDY   #$C7
   STA   (FP),Y
   LDY   #$BA
   LDA   (FP),Y
   LDY   #$C4
   ADC   (FP),Y
   LDY   #$C8
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$C9
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   LDY   #$CA
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@125
   LDA   #$00
   JMP   .sx_done@126
.sx_neg@125:
   LDA   #$FF
.sx_done@126:
   LDY   #$CB
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$C5
   LDA   (FP),Y
   CLC
   LDY   #$C9
   ADC   (FP),Y
   LDY   #$CD
   STA   (FP),Y
   LDY   #$C6
   LDA   (FP),Y
   LDY   #$CA
   ADC   (FP),Y
   LDY   #$CE
   STA   (FP),Y
   LDY   #$C7
   LDA   (FP),Y
   LDY   #$CB
   ADC   (FP),Y
   LDY   #$CF
   STA   (FP),Y
   LDY   #$C8
   LDA   (FP),Y
   LDY   #$CC
   ADC   (FP),Y
   LDY   #$D0
   STA   (FP),Y
   LDY   #$CD
   LDA   (FP),Y
   LDY   #$D1
   STA   (FP),Y
   LDY   #$CE
   LDA   (FP),Y
   LDY   #$D2
   STA   (FP),Y
   LDY   #$CF
   LDA   (FP),Y
   LDY   #$D3
   STA   (FP),Y
   LDY   #$D0
   LDA   (FP),Y
   LDY   #$D4
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   CLC
   LDY   #$D1
   ADC   (FP),Y
   LDY   #$D5
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$D2
   ADC   (FP),Y
   LDY   #$D6
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$D3
   ADC   (FP),Y
   LDY   #$D7
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$D4
   ADC   (FP),Y
   LDY   #$D8
   STA   (FP),Y
   LDY   #$D5
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$D6
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$D7
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$D8
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   LDY   #$D9
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   LDY   #$DA
   STA   (FP),Y
   LDY   #$82
   LDA   (FP),Y
   CLC
   ADC   #$01
   LDY   #$DB
   STA   (FP),Y
   LDY   #$83
   LDA   (FP),Y
   ADC   #$00
   LDY   #$DC
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$82
   STA   (FP),Y
   LDY   #$DC
   LDA   (FP),Y
   LDY   #$83
   STA   (FP),Y
   JMP   .loop@0_start
.loop@0_break:
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$DD
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$DE
   STA   (FP),Y
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$03
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDY   #$DD
   LDA   (FP),Y
   LDY   #$03
   STA   (SSP),Y
   LDY   #$DE
   LDA   (FP),Y
   LDY   #$04
   STA   (SSP),Y
   JSR   rec
   LDY   #$DF
   STA   (FP),Y
   TXA
   INY
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$E1
   STA   (FP),Y
   DEY
   LDA   (FP),Y
   LDY   #$E2
   STA   (FP),Y
   ORA   #$00
   BMI   .sx_neg@127
   LDA   #$00
   JMP   .sx_done@128
.sx_neg@127:
   LDA   #$FF
.sx_done@128:
   LDY   #$E3
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$35
   LDA   (FP),Y
   CLC
   LDY   #$E1
   ADC   (FP),Y
   LDY   #$E5
   STA   (FP),Y
   LDY   #$36
   LDA   (FP),Y
   LDY   #$E2
   ADC   (FP),Y
   LDY   #$E6
   STA   (FP),Y
   LDY   #$37
   LDA   (FP),Y
   LDY   #$E3
   ADC   (FP),Y
   LDY   #$E7
   STA   (FP),Y
   LDY   #$38
   LDA   (FP),Y
   LDY   #$E4
   ADC   (FP),Y
   LDY   #$E8
   STA   (FP),Y
   LDY   #$E5
   LDA   (FP),Y
   LDY   #$35
   STA   (FP),Y
   LDY   #$E6
   LDA   (FP),Y
   LDY   #$36
   STA   (FP),Y
   LDY   #$E7
   LDA   (FP),Y
   LDY   #$37
   STA   (FP),Y
   LDY   #$E8
   LDA   (FP),Y
   LDY   #$38
   STA   (FP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$E9
   STA   (FP),Y
   LDY   #$1E
   LDA   (FP),Y
   LDY   #$EA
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
   ADC   #$ED
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$EB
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

   ; prologue: 0 arg bytes, 37 local bytes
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

   LDA   #$17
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
   ORA   #$00
   BMI   .sx_neg@129
   LDA   #$00
   JMP   .sx_done@130
.sx_neg@129:
   LDA   #$FF
.sx_done@130:
   LDY   #$06
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$04
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$05
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$06
   LDA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g0
   INY
   STA   (FP),Y
   LDA   g0+1
   INY
   STA   (FP),Y
   LDA   g0+1
   BMI   .sx_neg@131
   LDA   #$00
   JMP   .sx_done@132
.sx_neg@131:
   LDA   #$FF
.sx_done@132:
   LDY   #$0E
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDA   g1
   INY
   STA   (FP),Y
   LDA   g1+1
   INY
   STA   (FP),Y
   LDA   #$00
   INY
   STA   (FP),Y
   INY
   STA   (FP),Y
   LDY   #$0C
   LDA   (FP),Y
   LDY   #$10
   EOR   (FP),Y
   LDY   #$14
   STA   (FP),Y
   LDY   #$0D
   LDA   (FP),Y
   LDY   #$11
   EOR   (FP),Y
   LDY   #$15
   STA   (FP),Y
   LDY   #$0E
   LDA   (FP),Y
   LDY   #$12
   EOR   (FP),Y
   LDY   #$16
   STA   (FP),Y
   LDY   #$0F
   LDA   (FP),Y
   LDY   #$13
   EOR   (FP),Y
   LDY   #$17
   STA   (FP),Y
   LDY   #$08
   LDA   (FP),Y
   LDY   #$14
   EOR   (FP),Y
   LDY   #$18
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$15
   EOR   (FP),Y
   LDY   #$19
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$16
   EOR   (FP),Y
   LDY   #$1A
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$17
   EOR   (FP),Y
   LDY   #$1B
   STA   (FP),Y
   LDY   #$18
   LDA   (FP),Y
   LDY   #$08
   STA   (FP),Y
   LDY   #$19
   LDA   (FP),Y
   LDY   #$09
   STA   (FP),Y
   LDY   #$1A
   LDA   (FP),Y
   LDY   #$0A
   STA   (FP),Y
   LDY   #$1B
   LDA   (FP),Y
   LDY   #$0B
   STA   (FP),Y
   LDY   #$08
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
   LDY   #$1C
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
   LDY   #$08
   LDA   (FP),Y
   LDY   #$1C
   EOR   (FP),Y
   LDY   #$20
   STA   (FP),Y
   LDY   #$09
   LDA   (FP),Y
   LDY   #$1D
   EOR   (FP),Y
   LDY   #$21
   STA   (FP),Y
   LDY   #$0A
   LDA   (FP),Y
   LDY   #$1E
   EOR   (FP),Y
   LDY   #$22
   STA   (FP),Y
   LDY   #$0B
   LDA   (FP),Y
   LDY   #$1F
   EOR   (FP),Y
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
   TAX
   DEY
   LDA   (FP),Y

   ; epilogue
   PHA
   TXA
   PHA
   CLC
   LDA   FP
   ADC   #$27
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
   PLA
   TAX
   PLA
   RTS

g0:
   DC.W  $00A6

g1:
   DC.W  $00AA
