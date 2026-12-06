SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g0	EQU	$26
g1	EQU	$28
__local_f4__r_6	EQU	$80
__zpabi_f3__0_0	EQU	$80
__local_f4__r_5	EQU	$81
__zpabi_f3__0_1	EQU	$81
__local_f4__r_4	EQU	$82
__zpabi_f3__p0_0	EQU	$82
__local_f4__r_3	EQU	$83
__zpabi_f3__p0_1	EQU	$83
__local_f4__r_2	EQU	$84
__zpabi_f3__p0_2	EQU	$84
__local_f4__r_1	EQU	$85
__zpabi_f3__p0_3	EQU	$85
__local_f4__r_0	EQU	$86
__zpabi_f3__p0_4	EQU	$86
__zpabi_f3__p0_5	EQU	$87
__zpabi_f3__p2_0	EQU	$88
__zpabi_f3__p2_1	EQU	$89
__zpabi_f3__p2_2	EQU	$8A
__zpabi_f3__p2_3	EQU	$8B
__local_f3__r_6	EQU	$8C
__local_f3__r_5	EQU	$8D
__local_f3__r_4	EQU	$8E
__local_f3__r_3	EQU	$8F
__local_f3__r_2	EQU	$90
__local_f3__r_1	EQU	$91
__local_f3__r_0	EQU	$92
__local_f3__0	EQU	$93
__local_f3__1	EQU	$94
__local_f3__2	EQU	$95
__local_f3__3	EQU	$96
__local_f3__p1_1	EQU	$97
__local_f3__p1_0	EQU	$98
__local_rec__0	EQU	$9D
__local_rec__1	EQU	$9E
__local_rec__2	EQU	$9F
__local_rec__3	EQU	$A0
__local_rec__4	EQU	$A1

; @zp-link-meta-begin
; def f0 params= locals= indirect=true in_cycle=false
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params= locals= indirect=true in_cycle=false
; def f3 params=__zpabi_f3__0_0,__zpabi_f3__0_1,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p0_4,__zpabi_f3__p0_5,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__p2_0,__zpabi_f3__p2_1,__zpabi_f3__p2_2,__zpabi_f3__p2_3 locals=__local_f3__r_6,__local_f3__r_5,__local_f3__r_4,__local_f3__r_3,__local_f3__r_2,__local_f3__r_1,__local_f3__r_0,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__3,__local_f3__p1_1,__local_f3__p1_0,__local_f3__4,__local_f3__5,__local_f3__6,__local_f3__7 indirect=false in_cycle=false param_regs=,,,,,,,,A,X,,,,
; def f4 params= locals=__local_f4__r_6,__local_f4__r_5,__local_f4__r_4,__local_f4__r_3,__local_f4__r_2,__local_f4__r_1,__local_f4__r_0,__local_f4__0,__local_f4__1,__local_f4__2 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals=__local_rec__0,__local_rec__1,__local_rec__2,__local_rec__3,__local_rec__4 indirect=false in_cycle=true
; call f0 -> f3
; call f0 -> rec
; call f2 -> f3
; call f2 -> rec
; call f3 -> rec
; call main -> f0
; call rec -> rec saved
; item rec section=.text local=false zero=false
; item f4 section=.text local=false zero=false
; item f3 section=.text local=false zero=false
; item f2 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g0 size=2 at=auto def=true init=$A6,$00 weight=19
; zp g1 size=2 at=auto def=true init=$AA,$00 weight=16
; runtime hargs_size=32 hargs_need=30
; @zp-link-meta-end

rec:
   SUBROUTINE

   ; prologue: 4 arg bytes, 0 local bytes
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$01
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDY   #$05
   LDA   (FP),Y
   ASL
   ASL
   ASL
   STA   __local_rec__0
   SEC
   SBC   (FP),Y
   STA   __local_rec__4
   DEY
   LDA   (FP),Y
   BMI   .jcmp_neg@0
   DEY
   ORA   (FP),Y
   BNE   .if_end@0
.jcmp_neg@0:
   LDY   #$05
   LDA   (FP),Y
   STA   __local_rec__0
   INY
   LDA   (FP),Y
   LDX   #$00
   LDA   __local_rec__0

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
   LDY   #$01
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
   LDY   #$05
   LDA   (FP),Y
   ASL
   STA   __local_rec__2
   INY
   LDA   (FP),Y
   ROL
   STA   __local_rec__3
   LDA   __local_rec__2
   CLC
   DEY
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__3
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   LDA   __local_rec__1
   PHA
   LDA   __local_rec__0
   PHA
   LDA   __local_rec__1
   CLC
   LDY   #$03
   ADC   (FP),Y
   STA   __local_rec__1
   LDA   __local_rec__0
   INY
   ADC   (FP),Y
   STA   __local_rec__0
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   __local_rec__3
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   __local_rec__2
   LDA   __local_rec__0
   AND   #$03
   STA   __local_rec__0
   LDA   __local_rec__4
   PHA
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   __local_rec__3
   LDY   #$01
   STA   (SSP),Y
   LDA   __local_rec__2
   INY
   STA   (SSP),Y
   LDA   __local_rec__1
   INY
   STA   (SSP),Y
   LDA   __local_rec__0
   INY
   STA   (SSP),Y
   JSR   rec
   STA   __local_rec__4
   STX   __local_rec__3
   PLA
   STA   __local_rec__2
   PLA
   PLA
   STA   __local_rec__0
   LDA   __local_rec__4
   CLC
   ADC   __local_rec__2
   STA   __local_rec__2
   BCC   .carry_inc@0
   INC   __local_rec__3
.carry_inc@0:
   LDA   __local_rec__0
   AND   #$0F
   CLC
   ADC   __local_rec__2
   STA   __local_rec__0
   LDA   __local_rec__3
   ADC   #$00
   AND   #$03
   TAX
   LDA   __local_rec__0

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
   LDY   #$01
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

   ; prologue: 18 arg bytes, 0 local bytes
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$01
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1

   LDA   g0
   STA   __local_f4__r_3
   LDA   g0+1
   STA   __local_f4__r_4
   BMI   .sx_neg@1
   LDA   #$00
   BEQ   .sx_done@2
.sx_neg@1:
   LDA   #$FF
.sx_done@2:
   STA   __local_f4__r_5
   STA   __local_f4__r_6
   LDA   __local_f4__r_3
   SEC
   LDY   #$0B
   SBC   (FP),Y
   LDA   __local_f4__r_4
   INY
   SBC   (FP),Y
   LDA   __local_f4__r_5
   INY
   SBC   (FP),Y
   LDA   __local_f4__r_6
   INY
   SBC   (FP),Y
   LDA   #$00
   ROL
   STA   __local_f4__r_6
   LDA   #$00
   BPL   .sx_done@4
   LDA   #$FF
.sx_done@4:
   STA   __local_f4__r_1
   STA   __local_f4__r_2
   STA   __local_f4__r_3
   STA   __local_f4__r_4
   LDA   __local_f4__r_6
   LDY   #$05
   EOR   (FP),Y
   STA   __local_f4__r_5
   LDA   #$00
   INY
   EOR   (FP),Y
   STA   __local_f4__r_6
   LDA   __local_f4__r_1
   INY
   EOR   (FP),Y
   LDA   __local_f4__r_2
   INY
   EOR   (FP),Y
   LDA   __local_f4__r_3
   INY
   EOR   (FP),Y
   LDA   __local_f4__r_4
   INY
   EOR   (FP),Y
   LDA   __local_f4__r_5
   ORA   #$64
   STA   __local_f4__r_3
   LDA   __local_f4__r_6
   STA   __local_f4__r_4
   LDA   __local_f4__r_5
   EOR   __local_f4__r_5
   STA   __local_f4__r_5
   LDA   __local_f4__r_6
   EOR   __local_f4__r_6
   STA   __local_f4__r_6
   LDA   __local_f4__r_4
   CMP   __local_f4__r_6
   BNE   .cmp_true@5
   LDA   __local_f4__r_3
   CMP   __local_f4__r_5
   BNE   .cmp_true@5
   LDA   #$00
   BEQ   .cmp_end@6
.cmp_true@5:
   LDA   #$01
.cmp_end@6:
   STA   __local_f4__r_6
   LDA   #$01
   STA   __local_f4__r_0
   LDA   #$00
   STA   __local_f4__r_1
   LDY   #$00
   STY   __local_f4__r_2
   STY   __local_f4__r_3
   BPL   .sx_done@9
   LDA   #$FF
.sx_done@9:
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   LDA   __local_f4__r_6
   STA   HARGS
   TYA
   STA   HARGS+1
   STA   HARGS+6
   STA   HARGS+7
   LDY   #$05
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
   STA   __local_f4__r_4
   LDA   g1
   ORA   g1+1
   BEQ   .lnot_true@10
   LDA   #$00
   BEQ   .lnot_end@11
.lnot_true@10:
   LDA   #$01
.lnot_end@11:
   STA   __local_f4__r_5
   LDA   #$00
   STA   __local_f4__r_6
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   __local_f4__r_0
   LDY   #$00
   STA   (DPTR),Y
   LDA   __local_f4__r_1
   INY
   STA   (DPTR),Y
   LDA   __local_f4__r_2
   INY
   STA   (DPTR),Y
   LDA   __local_f4__r_3
   INY
   STA   (DPTR),Y
   LDA   __local_f4__r_4
   INY
   STA   (DPTR),Y
   LDA   __local_f4__r_5
   INY
   STA   (DPTR),Y
   LDA   #$00
   INY
   STA   (DPTR),Y

   ; epilogue
   CLC
   LDA   FP
   ADC   #$14
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$01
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

   STA   __local_f3__p1_0
   STX   __local_f3__p1_1
   LDA   #$FF
   CLC
   ADC   __zpabi_f3__p0_0
   STA   __local_f3__3
   LDA   #$7F
   ADC   __zpabi_f3__p0_1
   STA   __local_f3__2
   LDA   #$00
   ADC   __zpabi_f3__p0_2
   STA   __local_f3__1
   LDA   #$00
   ADC   __zpabi_f3__p0_3
   STA   __local_f3__0
   LDA   #$00
   ADC   __zpabi_f3__p0_4
   STA   __local_f3__r_0
   LDA   #$00
   ADC   __zpabi_f3__p0_5
   STA   __local_f3__r_1
   LDA   g1
   ORA   g1+1
   BEQ   .lnot_true@12
   LDA   #$00
   BEQ   .lnot_end@13
.lnot_true@12:
   LDA   #$01
.lnot_end@13:
   STA   __local_f3__r_2
   LDA   #$00
   BPL   .sx_done@15
   LDA   #$FF
.sx_done@15:
   STA   __local_f3__r_3
   STA   __local_f3__r_4
   STA   __local_f3__r_5
   STA   __local_f3__r_6
   LDA   __local_f3__r_1
   CMP   __local_f3__r_6
   BNE   .cmp_true@16
   LDA   __local_f3__r_0
   CMP   __local_f3__r_5
   BNE   .cmp_true@16
   LDA   __local_f3__0
   CMP   __local_f3__r_4
   BNE   .cmp_true@16
   LDA   __local_f3__1
   CMP   __local_f3__r_3
   BNE   .cmp_true@16
   LDA   __local_f3__2
   BNE   .cmp_true@16
   LDA   __local_f3__3
   CMP   __local_f3__r_2
   BNE   .cmp_true@16
   LDA   #$00
   BEQ   .cmp_end@17
.cmp_true@16:
   LDA   #$01
.cmp_end@17:
   STA   __local_f3__r_4
   LDA   __zpabi_f3__p2_3
   BMI   .sx_neg@19
   LDA   #$00
   BEQ   .sx_done@20
.sx_neg@19:
   LDA   #$FF
.sx_done@20:
   STA   HARGS+4
   STA   HARGS+5
   LDA   __zpabi_f3__p0_0
   ORA   #$01
   STA   HARGS+8
   LDA   __zpabi_f3__p0_1
   STA   HARGS+9
   LDA   __zpabi_f3__p0_2
   STA   HARGS+10
   LDA   __zpabi_f3__p0_3
   STA   HARGS+11
   LDA   __zpabi_f3__p0_4
   STA   HARGS+12
   LDA   __zpabi_f3__p0_5
   STA   HARGS+13
   LDA   __zpabi_f3__p2_0
   STA   HARGS
   LDA   __zpabi_f3__p2_1
   STA   HARGS+1
   LDA   __zpabi_f3__p2_2
   STA   HARGS+2
   LDA   __zpabi_f3__p2_3
   STA   HARGS+3
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+16
   STA   __local_f3__r_5
   LDA   HARGS+17
   STA   __local_f3__r_6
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
   LDA   __local_f3__r_5
   INY
   STA   (SSP),Y
   LDA   __local_f3__r_6
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   __local_f3__r_4
   CMP   __local_f3__r_4
   BNE   .cmp_true@21
   LDA   #$00
   BEQ   .cmp_end@22
.cmp_true@21:
   LDA   #$01
.cmp_end@22:
   EOR   #$FF
   STA   __local_f3__r_0
   LDA   #$00
   EOR   #$FF
   STA   __local_f3__r_1
   BMI   .sx_neg@23
   LDA   #$00
   BEQ   .sx_done@24
.sx_neg@23:
   LDA   #$FF
.sx_done@24:
   STA   __local_f3__r_2
   STA   __local_f3__r_3
   LDA   __local_f3__p1_0
   STA   HARGS
   LDA   __local_f3__p1_1
   STA   HARGS+1
   LDA   #$E9
   STA   HARGS+2
   LDA   #$03
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   SEC
   SBC   #$01
   LDA   HARGS+5
   SBC   #$00
   BVC   .cmp_novf@25
   EOR   #$80
.cmp_novf@25:
   ASL
   LDA   #$00
   ROL
   STA   __local_f3__r_4
   LDA   __local_f3__r_0
   LDY   #$00
   STA   (__zpabi_f3__0_0),Y
   LDA   __local_f3__r_1
   INY
   STA   (__zpabi_f3__0_0),Y
   LDA   __local_f3__r_2
   INY
   STA   (__zpabi_f3__0_0),Y
   LDA   __local_f3__r_3
   INY
   STA   (__zpabi_f3__0_0),Y
   LDA   __local_f3__r_4
   INY
   STA   (__zpabi_f3__0_0),Y
   LDA   #$00
   INY
   STA   (__zpabi_f3__0_0),Y
   INY
   STA   (__zpabi_f3__0_0),Y
   RTS

f2:
   SUBROUTINE

   ; prologue: 3 arg bytes, 21 local bytes, 7 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$17
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$16
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   $C4
   INY
   STA   (FP),Y
   LDA   $C5
   INY
   STA   (FP),Y
   LDA   $C6
   INY
   STA   (FP),Y

   LDY   #$1A
   LDA   (FP),Y
   BMI   .sx_neg@26
   LDA   #$00
   BEQ   .sx_done@27
.sx_neg@26:
   LDA   #$FF
.sx_done@27:
   STA   $C0
   LDY   #$18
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
   STA   $8D
   LDA   HARGS+5
   STA   $8C
   LDA   $8D
   SEC
   LDY   #$1A
   SBC   (FP),Y
   LDA   $8C
   SBC   $C0
   BVC   .cmp_novf@28
   EOR   #$80
.cmp_novf@28:
   ASL
   LDA   #$00
   ROL
   STA   $C6
   LDA   #$FF
   ORA   g1
   STA   $8F
   LDA   #$7F
   ORA   g1+1
   STA   $8E
   LDY   #$1A
   LDA   (FP),Y
   BNE   .or_true@3
   LDA   #$00
   STA   $8D
   JMP   .or_end@4
.or_true@3:
   LDA   #$01
   STA   $8D
.or_end@4:
   LDA   $8F
   CLC
   SBC   $8D
   LDA   $8E
   SBC   #$00
   LDA   #$00
   ROL
   STA   $C5
   LDA   #$00
   BPL   .sx_done@30
   LDA   #$FF
.sx_done@30:
   STA   $C4
   STA   $C3
   LDY   #$19
   LDA   (FP),Y
   BMI   .sx_neg@31
   LDA   #$00
   BEQ   .sx_done@32
.sx_neg@31:
   LDA   #$FF
.sx_done@32:
   STA   $C2
   STA   $C1
   LDA   $C6
   BMI   .sx_neg@33
   LDA   #$00
   BEQ   .sx_done@34
.sx_neg@33:
   LDA   #$FF
.sx_done@34:
   STA   $93
   STA   $92
   STA   $91
   STA   $90
   STA   $8F
   LDA   $C6
   BMI   .sx_neg@35
   LDA   #$00
   BEQ   .sx_done@36
.sx_neg@35:
   LDA   #$FF
.sx_done@36:
   STA   $C0
   LDA   #$FF
   SEC
   SBC   $C6
   STA   $8E
   LDA   #$00
   SBC   $C0
   TAX
   CLC
   LDA   FP
   ADC   #$08
   STA   $8C
   LDA   FP+1
   ADC   #$00
   STA   $8D
   LDA   $8C
   STA   __zpabi_f3__0_0
   LDA   $8D
   STA   __zpabi_f3__0_1
   LDA   $C6
   STA   __zpabi_f3__p0_0
   LDA   $93
   STA   __zpabi_f3__p0_1
   LDA   $92
   STA   __zpabi_f3__p0_2
   LDA   $91
   STA   __zpabi_f3__p0_3
   LDA   $90
   STA   __zpabi_f3__p0_4
   LDA   $8F
   STA   __zpabi_f3__p0_5
   LDA   #$07
   STA   __zpabi_f3__p2_0
   LDA   #$00
   STA   __zpabi_f3__p2_1
   STA   __zpabi_f3__p2_2
   STA   __zpabi_f3__p2_3
   LDA   $8E
   JSR   f3
   LDY   #$0C
   LDA   (FP),Y
   STA   $8C
   LDY   #$18
   LDA   (FP),Y
   EOR   $8C
   STA   $9D
   INY
   LDA   (FP),Y
   STA   $9C
   LDA   $C2
   STA   $9B
   LDA   $C1
   STA   $9A
   LDA   g0
   CLC
   ADC   $9D
   STA   g0
   LDA   g0+1
   ADC   $9C
   STA   g0+1
   LDA   #<f4
   STA   $98
   LDA   #>f4
   STA   $99
   LDA   $C6
   BMI   .sx_neg@37
   LDA   #$00
   BEQ   .sx_done@38
.sx_neg@37:
   LDA   #$FF
.sx_done@38:
   STA   $97
   STA   $96
   STA   $95
   BMI   .sx_neg@39
   LDA   #$00
   BEQ   .sx_done@40
.sx_neg@39:
   LDA   #$FF
.sx_done@40:
   STA   $94
   STA   $93
   LDA   $C5
   SEC
   SBC   $9D
   LDA   #$00
   SBC   $9C
   LDA   $C4
   SBC   $9B
   LDA   $C3
   SBC   $9A
   BVC   .cmp_novf@41
   EOR   #$80
.cmp_novf@41:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $92
   LDA   #$00
   BPL   .sx_done@43
   LDA   #$FF
.sx_done@43:
   STA   $91
   STA   $90
   LDA   $9A
   BMI   .sx_neg@44
   LDA   #$00
   BEQ   .sx_done@45
.sx_neg@44:
   LDA   #$FF
.sx_done@45:
   STA   $8F
   STA   $8E
   CLC
   LDA   FP
   ADC   #$0F
   STA   $8C
   LDA   FP+1
   ADC   #$00
   STA   $8D
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8C
   LDY   #$01
   STA   (SSP),Y
   LDA   $8D
   INY
   STA   (SSP),Y
   LDA   $C6
   INY
   STA   (SSP),Y
   LDA   $97
   INY
   STA   (SSP),Y
   LDA   $96
   INY
   STA   (SSP),Y
   LDA   $95
   INY
   STA   (SSP),Y
   LDA   $94
   INY
   STA   (SSP),Y
   LDA   $93
   INY
   STA   (SSP),Y
   LDA   $92
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $91
   INY
   STA   (SSP),Y
   LDA   $90
   INY
   STA   (SSP),Y
   LDA   $9D
   INY
   STA   (SSP),Y
   LDA   $9C
   INY
   STA   (SSP),Y
   LDA   $9B
   INY
   STA   (SSP),Y
   LDA   $9A
   INY
   STA   (SSP),Y
   LDA   $8F
   INY
   STA   (SSP),Y
   LDA   $8E
   INY
   STA   (SSP),Y
   LDA   $98
   STA   DPTR
   LDA   $99
   STA   DPTR+1
   JSR   icall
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
   LDA   $C6
   SEC
   SBC   #$FF
   STA   $8D
   LDA   $C0
   SBC   #$7F
   ORA   $8D
   BEQ   .cmp_end@46
   LDA   #$01
.cmp_end@46:

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
   INY
   LDA   (FP),Y
   STA   $C5
   INY
   LDA   (FP),Y
   STA   $C6
   CLC
   LDA   FP
   ADC   #$1A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$16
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

   ; prologue: 11 arg bytes, 12 local bytes, 5 callee-saved bytes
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
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   $C4
   INY
   STA   (FP),Y

   SEC
   LDA   #$00
   SBC   g0
   STA   $C3
   LDA   #$00
   SBC   g0+1
   STA   $C2
   BMI   .sx_neg@47
   LDA   #$00
   BEQ   .sx_done@48
.sx_neg@47:
   LDA   #$FF
.sx_done@48:
   STA   $C1
   STA   $C0
   LDY   #$18
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $82
   LDY   #$18
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $81
   LDY   #$17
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
   BEQ   .cmp_true@49
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@50
.cmp_true@49:
   LDA   #$01
.cmp_end@50:
   CLC
   ADC   $82
   STA   $80
   BCC   .carry_inc@1
   INC   $81
.carry_inc@1:
   LDY   #$18
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$18
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$01
   STA   (DPTR),Y
   LDA   #<f4
   STA   $8A
   LDA   #>f4
   STA   $8B
   LDA   $C0
   BMI   .sx_neg@52
   LDA   #$00
   BEQ   .sx_done@53
.sx_neg@52:
   LDA   #$FF
.sx_done@53:
   STA   $81
   STA   $80
   LDY   #$12
   LDA   (FP),Y
   SEC
   SBC   $C3
   INY
   LDA   (FP),Y
   SBC   $C2
   INY
   LDA   (FP),Y
   SBC   $C1
   INY
   LDA   (FP),Y
   SBC   $C0
   INY
   LDA   (FP),Y
   SBC   $81
   INY
   LDA   (FP),Y
   SBC   $80
   LDA   #$00
   ROL
   STA   $89
   LDA   #$00
   BPL   .sx_done@55
   LDA   #$FF
.sx_done@55:
   STA   $88
   STA   $87
   STA   $86
   STA   $85
   LDY   #$11
   LDA   (FP),Y
   BMI   .sx_neg@56
   LDA   #$00
   BEQ   .sx_done@57
.sx_neg@56:
   LDA   #$FF
.sx_done@57:
   STA   $84
   STA   $83
   STA   $82
   CLC
   LDA   FP
   ADC   #$06
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $80
   LDY   #$01
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $89
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $88
   INY
   STA   (SSP),Y
   LDA   $87
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDY   #$11
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   $82
   INY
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
   LDA   $8A
   STA   DPTR
   LDA   $8B
   STA   DPTR+1
   JSR   icall
   LDY   #$06
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $87
   INY
   LDA   (FP),Y
   STA   $86
   INY
   LDA   (FP),Y
   STA   $85
   INY
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
   STA   $83
   INY
   LDA   (FP),Y
   STA   $84
   LDA   $81
   CLC
   ADC   $80
   STA   $82
   BCC   .carry_inc@2
   INC   $87
   BNE   .carry_inc@2
   INC   $86
   BNE   .carry_inc@2
   INC   $85
.carry_inc@2:
   LDA   $84
   BMI   .sx_neg@58
   LDA   #$00
   BEQ   .sx_done@59
.sx_neg@58:
   LDA   #$FF
.sx_done@59:
   STA   $81
   STA   $80
   LDA   $82
   CLC
   ADC   $83
   STA   $83
   LDA   $87
   ADC   $84
   STA   $82
   LDA   $86
   ADC   $81
   STA   $81
   LDA   $85
   ADC   $80
   STA   $80
   LDA   $C3
   EOR   $83
   STA   $86
   LDA   $C2
   EOR   $82
   STA   $85
   LDA   $C1
   EOR   $81
   STA   $84
   LDA   $C0
   EOR   $80
   STA   $83
   LDY   #$11
   LDA   (FP),Y
   BMI   .sx_neg@60
   LDA   #$00
   BEQ   .sx_done@61
.sx_neg@60:
   LDA   #$FF
.sx_done@61:
   STA   $88
   LDY   #$11
   LDA   (FP),Y
   BMI   .sx_neg@62
   LDA   #$00
   BEQ   .sx_done@63
.sx_neg@62:
   LDA   #$FF
.sx_done@63:
   STA   $82
   STA   $81
   STA   $80
   LDA   $86
   SEC
   LDY   #$11
   SBC   (FP),Y
   STA   $87
   LDA   $85
   SBC   $82
   STA   $86
   LDA   $84
   SBC   $81
   STA   $85
   LDA   $83
   SBC   $80
   STA   $84
   LDA   (FP),Y
   EOR   #$FF
   STA   $83
   LDA   $88
   EOR   #$FF
   STA   $82
   BMI   .sx_neg@64
   LDA   #$00
   BEQ   .sx_done@65
.sx_neg@64:
   LDA   #$FF
.sx_done@65:
   STA   $81
   STA   $80
   LDA   $83
   SEC
   SBC   $87
   LDA   $82
   SBC   $86
   LDA   $81
   SBC   $85
   LDA   $80
   SBC   $84
   BVC   .cmp_novf@66
   EOR   #$80
.cmp_novf@66:
   ASL
   LDA   #$00
   ROL
   STA   $C4
   LDA   #$00
   BPL   .sx_done@68
   LDA   #$FF
.sx_done@68:
   STA   $C3
   STA   $C2
   LDA   #$00
   STA   $C1
   LDA   #$64
   STA   $C0
   LDY   #$11
   LDA   (FP),Y
   STA   HARGS
   LDA   $88
   STA   HARGS+1
   LDA   (FP),Y
   STA   HARGS+2
   LDA   $88
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   HARGS
   LDA   HARGS+5
   STA   HARGS+1
   LDA   #$07
   STA   HARGS+2
   LDA   #$00
   STA   HARGS+3
   JSR   sdivmod16
   LDA   HARGS+4
   STA   $81
   LDA   HARGS+5
   STA   $80
   LDY   #$0F
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $C4
   LDY   #$00
   STA   (DPTR),Y
   LDA   $C1
   INY
   STA   (DPTR),Y
   LDA   $C3
   INY
   STA   (DPTR),Y
   LDA   $C2
   INY
   STA   (DPTR),Y
   LDA   $C0
   INY
   STA   (DPTR),Y
   LDA   $81
   INY
   STA   (DPTR),Y
   LDA   $80
   INY
   STA   (DPTR),Y

   ; epilogue
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
   CLC
   LDA   FP
   ADC   #$19
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0D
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

   ; prologue: 1 arg bytes, 26 local bytes, 12 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$1C
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$1B
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y
   LDA   $C2
   INY
   STA   (FP),Y
   LDA   $C3
   INY
   STA   (FP),Y
   LDA   $C4
   INY
   STA   (FP),Y
   LDA   $C5
   INY
   STA   (FP),Y
   LDA   $C6
   INY
   STA   (FP),Y
   LDA   $C7
   INY
   STA   (FP),Y
   LDA   $C8
   INY
   STA   (FP),Y
   LDA   $C9
   INY
   STA   (FP),Y
   LDA   $CA
   INY
   STA   (FP),Y
   LDA   $CB
   INY
   STA   (FP),Y

   LDY   #$1D
   LDA   (FP),Y
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   LDA   g0
   STA   HARGS+2
   LDA   g0+1
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   STA   $8D
   LDA   #$7F
   CMP   HARGS+5
   BNE   .cmp_true@69
   LDA   #$FF
   CMP   $8D
   BNE   .cmp_true@69
   LDA   #$00
   BEQ   .cmp_end@70
.cmp_true@69:
   LDA   #$01
.cmp_end@70:
   STA   $8D
   LDY   #$00
   STY   $8C
   ORA   #$00
   BNE   .or_true@5
   LDY   #$1D
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+1
   LDA   (FP),Y
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+3
   STA   $8C
   BNE   .or_true@5
   LDA   #$00
   STA   $CB
   STA   $CA
   JMP   .or_end@6
.or_true@5:
   LDA   #$01
   STA   $CB
   LDA   #$00
   STA   $CA
.or_end@6:
   ORA   #$00
   BPL   .sx_done@73
   LDA   #$FF
.sx_done@73:
   STA   $C7
   STA   $C6
   STA   $C5
   STA   $C4
   LDY   #$1D
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+1
   LDA   (FP),Y
   STA   HARGS
   JSR   udivmod8
   LDA   HARGS+2
   STA   $8D
   LDA   g0
   LDY   #$1D
   AND   (FP),Y
   STA   $8C
   AND   $8D
   STA   $C3
   LDA   g0
   STA   $C9
   LDA   #<f4
   STA   $C1
   LDA   #>f4
   STA   $C2
   LDA   $C9
   BMI   .sx_neg@74
   LDA   #$00
   BEQ   .sx_done@75
.sx_neg@74:
   LDA   #$FF
.sx_done@75:
   STA   $C0
   BMI   .sx_neg@76
   LDA   #$00
   BEQ   .sx_done@77
.sx_neg@76:
   LDA   #$FF
.sx_done@77:
   STA   HARGS+2
   STA   HARGS+3
   STA   HARGS+4
   STA   HARGS+5
   LDA   $CB
   ORA   #$01
   STA   HARGS+8
   LDA   $CA
   STA   HARGS+9
   LDA   $C7
   STA   HARGS+10
   LDA   $C6
   STA   HARGS+11
   LDA   $C5
   STA   HARGS+12
   LDA   $C4
   STA   HARGS+13
   LDA   $C9
   STA   HARGS
   LDA   $C0
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+6
   STA   HARGS+7
   STA   HARGS+14
   STA   HARGS+15
   JSR   udivmod64
   LDA   HARGS+24
   STA   $98
   LDA   HARGS+25
   STA   $97
   LDA   HARGS+26
   STA   $96
   LDA   HARGS+27
   STA   $95
   LDA   HARGS+28
   STA   $94
   LDA   HARGS+29
   STA   $93
   LDA   g0
   SEC
   SBC   $C9
   LDA   g0+1
   SBC   $C0
   BVC   .cmp_novf@78
   EOR   #$80
.cmp_novf@78:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $92
   LDA   #$00
   BPL   .sx_done@80
   LDA   #$FF
.sx_done@80:
   STA   $91
   STA   $90
   STA   $8F
   STA   $8E
   CLC
   LDA   FP
   ADC   #$0D
   STA   $8C
   LDA   FP+1
   ADC   #$00
   STA   $8D
   SEC
   LDA   SSP
   SBC   #$12
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $8C
   LDY   #$01
   STA   (SSP),Y
   LDA   $8D
   INY
   STA   (SSP),Y
   LDA   $98
   INY
   STA   (SSP),Y
   LDA   $97
   INY
   STA   (SSP),Y
   LDA   $96
   INY
   STA   (SSP),Y
   LDA   $95
   INY
   STA   (SSP),Y
   LDA   $94
   INY
   STA   (SSP),Y
   LDA   $93
   INY
   STA   (SSP),Y
   LDY   #$1D
   LDA   (FP),Y
   LDY   #$09
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   INY
   STA   (SSP),Y
   LDA   $92
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $91
   INY
   STA   (SSP),Y
   LDA   $90
   INY
   STA   (SSP),Y
   LDA   $8F
   INY
   STA   (SSP),Y
   LDA   $8E
   INY
   STA   (SSP),Y
   LDA   $C1
   STA   DPTR
   LDA   $C2
   STA   DPTR+1
   JSR   icall
   LDY   #$0D
   LDA   (FP),Y
   STA   $8F
   INY
   LDA   (FP),Y
   STA   $8E
   INY
   LDA   (FP),Y
   STA   $8D
   INY
   LDA   (FP),Y
   STA   $8C
   LDA   $C3
   EOR   $8F
   STA   $C5
   LDA   #$00
   EOR   $8E
   STA   $C4
   LDA   #$00
   EOR   $8D
   STA   $C3
   LDA   #$00
   EOR   $8C
   STA   $C2
   LDA   g1
   CLC
   ADC   $C5
   STA   g1
   LDA   g1+1
   ADC   $C4
   STA   g1+1
   LDA   $C9
   BMI   .sx_neg@81
   LDA   #$00
   BEQ   .sx_done@82
.sx_neg@81:
   LDA   #$FF
.sx_done@82:
   STA   $C8
   STA   $C7
   STA   $C6
   LDA   #$00
   STA   $C1
   LDY   #$00
   STY   $C0
.loop@0_start:
   LDA   $C1
   SEC
   SBC   #$03
   LDA   $C0
   SBC   #$00
   BVC   .jcmp_novf@83
   EOR   #$80
.jcmp_novf@83:
   BMI   .lb_skip@1
   JMP   .loop@0_break
.lb_skip@1:
   LDA   g1
   STA   $8D
   LDA   g1+1
   STA   $8C
   LDA   $8D
   ORA   $C5
   STA   __zpabi_f3__p0_0
   LDA   $8C
   ORA   $C4
   STA   __zpabi_f3__p0_1
   LDA   $C3
   STA   __zpabi_f3__p0_2
   LDA   $C2
   STA   __zpabi_f3__p0_3
   CLC
   LDA   FP
   ADC   #$14
   STA   $8C
   LDA   FP+1
   ADC   #$00
   STA   $8D
   LDA   $8C
   STA   __zpabi_f3__0_0
   LDA   $8D
   STA   __zpabi_f3__0_1
   LDA   #$00
   STA   __zpabi_f3__p0_4
   STA   __zpabi_f3__p0_5
   LDA   $C9
   STA   __zpabi_f3__p2_0
   LDA   $C8
   STA   __zpabi_f3__p2_1
   LDA   $C7
   STA   __zpabi_f3__p2_2
   LDA   $C6
   STA   __zpabi_f3__p2_3
   LDX   g0+1
   LDA   g0
   JSR   f3
   LDY   #$14
   LDA   (FP),Y
   STA   $8D
   INY
   LDA   (FP),Y
   STA   $93
   INY
   LDA   (FP),Y
   STA   $91
   INY
   LDA   (FP),Y
   STA   $92
   INY
   LDA   (FP),Y
   STA   $8C
   INY
   LDA   (FP),Y
   STA   $8F
   INY
   LDA   (FP),Y
   STA   $90
   LDA   $8D
   CLC
   ADC   $8C
   STA   $8E
   BCC   .carry_inc@3
   INC   $93
   BNE   .carry_inc@3
   INC   $91
   BNE   .carry_inc@3
   INC   $92
.carry_inc@3:
   LDA   $90
   BMI   .sx_neg@84
   LDA   #$00
   BEQ   .sx_done@85
.sx_neg@84:
   LDA   #$FF
.sx_done@85:
   STA   $8D
   STA   $8C
   LDA   $8E
   CLC
   ADC   $8F
   STA   $8F
   LDA   $93
   ADC   $90
   STA   $8E
   LDA   $91
   ADC   $8D
   STA   $91
   LDA   $92
   ADC   $8C
   STA   $90
   LDA   $C0
   BMI   .sx_neg@86
   LDA   #$00
   BEQ   .sx_done@87
.sx_neg@86:
   LDA   #$FF
.sx_done@87:
   STA   $8D
   STA   $8C
   LDA   $8F
   CLC
   ADC   $C1
   STA   $8F
   LDA   $8E
   ADC   $C0
   STA   $8E
   LDA   $91
   ADC   $8D
   STA   $8D
   LDA   $90
   ADC   $8C
   STA   $8C
   LDA   $C5
   CLC
   ADC   $8F
   STA   $C5
   LDA   $C4
   ADC   $8E
   STA   $C4
   LDA   $C3
   ADC   $8D
   STA   $C3
   LDA   $C2
   ADC   $8C
   STA   $C2
   INC   $C1
   BEQ   .lb_skip@0
   JMP   .loop@0_start
.lb_skip@0:
   INC   $C0
   JMP   .loop@0_start
.loop@0_break:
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
   LDA   $CB
   INY
   STA   (SSP),Y
   LDA   $CA
   INY
   STA   (SSP),Y
   JSR   rec
   LDX   $CA
   LDA   $CB

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   INY
   LDA   (FP),Y
   STA   $C2
   INY
   LDA   (FP),Y
   STA   $C3
   INY
   LDA   (FP),Y
   STA   $C4
   INY
   LDA   (FP),Y
   STA   $C5
   INY
   LDA   (FP),Y
   STA   $C6
   INY
   LDA   (FP),Y
   STA   $C7
   INY
   LDA   (FP),Y
   STA   $C8
   INY
   LDA   (FP),Y
   STA   $C9
   INY
   LDA   (FP),Y
   STA   $CA
   INY
   LDA   (FP),Y
   STA   $CB
   CLC
   LDA   FP
   ADC   #$1D
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$1B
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

   ; prologue: 0 arg bytes, 2 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$03
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y

   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$17
   DEY
   STA   (SSP),Y
   JSR   f0
   STA   $89
   STX   $88
   TXA
   BMI   .sx_neg@88
   LDA   #$00
   BEQ   .sx_done@89
.sx_neg@88:
   LDA   #$FF
.sx_done@89:
   STA   $87
   STA   $86
   LDA   g0
   STA   $83
   LDA   g0+1
   STA   $82
   BMI   .sx_neg@90
   LDA   #$00
   BEQ   .sx_done@91
.sx_neg@90:
   LDA   #$FF
.sx_done@91:
   STA   $85
   STA   $84
   LDA   g1
   STA   $81
   LDA   g1+1
   STA   $80
   LDA   $83
   EOR   $81
   STA   $83
   LDA   $82
   EOR   $80
   STA   $82
   LDA   $85
   STA   $81
   STA   $80
   LDA   $89
   EOR   $83
   STA   $C1
   TXA
   EOR   $82
   STA   $C0
   LDA   $87
   EOR   $81
   STA   HARGS+2
   LDA   $86
   EOR   $80
   STA   HARGS+3
   LDA   $C1
   STA   HARGS
   LDA   $C0
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $80
   LDA   HARGS+6
   STA   $81
   LDA   $C1
   EOR   $80
   STA   $80
   LDA   $C0
   EOR   $81
   TAX
   LDA   $80

   ; epilogue
   PHA
   TXA
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$04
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

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   g0+1
   STA   g1+1
   LDA   #$A6
   STA   g0
   LDA   #$AA
   STA   g1
   RTS
