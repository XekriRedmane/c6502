SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
g1	EQU	$26
g0	EQU	$27
__zpabi_f3__p0_0	EQU	$80
__zpabi_f3__p0_1	EQU	$81
__zpabi_f3__p0_2	EQU	$82
__zpabi_f3__p0_3	EQU	$83
__zpabi_f3__pp_0	EQU	$84
__zpabi_f3__pp_1	EQU	$85
__local_f3__p1_1	EQU	$86
__local_f3__p1_0	EQU	$87
__local_f3__1	EQU	$89
__local_f3__2	EQU	$8A
__local_f3__pc	EQU	$8B
__local_f3__box4	EQU	$8C
__local_f4__r_1	EQU	$8E
__local_f4__r_0	EQU	$8F
__local_f4__pp	EQU	$90
__local_f4__0	EQU	$91

; @zp-link-meta-begin
; def f0 params= locals= indirect=false in_cycle=false
; def f1 params= locals= indirect=false in_cycle=false
; def f3 params=__zpabi_f3__pc,__zpabi_f3__p0_0,__zpabi_f3__p0_1,__zpabi_f3__p0_2,__zpabi_f3__p0_3,__zpabi_f3__p1_0,__zpabi_f3__p1_1,__zpabi_f3__pp_0,__zpabi_f3__pp_1 locals=__local_f3__p1_1,__local_f3__p1_0,__local_f3__0,__local_f3__1,__local_f3__2,__local_f3__pc,__local_f3__box4,__local_f3__4 indirect=false in_cycle=false param_regs=C,,,,,A,X,,
; def f4 params=__zpabi_f4__pp_0,__zpabi_f4__pp_1,__zpabi_f4__ps_0,__zpabi_f4__ps_1 locals=__local_f4__r_1,__local_f4__r_0,__local_f4__pp,__local_f4__0,__local_f4__1,__local_f4__2 indirect=false in_cycle=false param_regs=A,X,S,S
; def main params= locals= indirect=false in_cycle=false
; def rec params= locals= indirect=false in_cycle=true
; call f0 -> f1
; call f0 -> f4
; call f0 -> rec
; call f1 -> rec
; call f3 -> f4
; call main -> f0
; call rec -> rec
; item rec section=.text local=false zero=false
; item f4 section=.text local=true zero=false
; item f3 section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=true zero=false
; item main section=.text local=false zero=false
; item __zp_init section=.text local=false zero=false
; zp g1 size=1 at=auto def=true init=$1D weight=8
; zp g0 size=1 at=auto def=true init=$3D weight=4
; runtime hargs_size=32 hargs_need=12
; soft_stack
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

   LDY   #$04
   LDA   (FP),Y
   BMI   .jcmp_neg@0
   DEY
   ORA   (FP),Y
   BNE   .if_end@0
.jcmp_neg@0:
   LDY   #$05
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
   LDX   #$00
   LDA   $80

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
   STA   $82
   INY
   LDA   (FP),Y
   ROL
   STA   $83
   LDA   $82
   CLC
   DEY
   ADC   (FP),Y
   STA   $81
   LDA   $83
   INY
   ADC   (FP),Y
   STA   $80
   LDA   $81
   CLC
   LDY   #$03
   ADC   (FP),Y
   STA   $81
   LDA   $80
   INY
   ADC   (FP),Y
   STA   $80
   DEY
   LDA   (FP),Y
   SEC
   SBC   #$01
   STA   $83
   INY
   LDA   (FP),Y
   SBC   #$00
   STA   $82
   LDA   $80
   AND   #$03
   STA   $80
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   LDY   #$01
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   STA   $80
   INC   $80
   BNE   .inc_done@0
   INX
.inc_done@0:
   LDA   $80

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

   STA   __local_f4__pp
   STX   __local_f4__0
   LDY   #$00
   LDA   (__local_f4__pp),Y
   STA   __local_f4__r_1
   INY
   LDA   (__local_f4__pp),Y
   STA   __local_f4__r_0
   INC   __local_f4__r_1
   BNE   .inc_done@1
   INC   __local_f4__r_0
.inc_done@1:
   LDA   __local_f4__r_1
   DEY
   STA   (__local_f4__pp),Y
   LDA   __local_f4__r_0
   INY
   STA   (__local_f4__pp),Y
   LDA   #$E8
   STA   __local_f4__r_0
   LDA   #$03
   STA   __local_f4__r_1
   JSR   inline_str_ret
   LDX   __local_f4__r_1
   LDA   __local_f4__r_0
   RTS

f3:
   SUBROUTINE

   STA   __local_f3__p1_0
   STX   __local_f3__p1_1
   LDA   #$00
   ROL
   STA   __local_f3__pc
   LDA   g0
   BEQ   .lnot_true@1
   LDA   #$00
   BEQ   .lnot_end@2
.lnot_true@1:
   LDA   #$01
.lnot_end@2:
   STA   __local_f3__2
   LDY   #$01
   LDA   (__zpabi_f3__pp_0),Y
   STA   __local_f3__1
   DEY
   LDA   (__zpabi_f3__pp_0),Y
   CLC
   ADC   #$03
   BCC   .carry_inc@0
   INC   __local_f3__1
.carry_inc@0:
   STA   (__zpabi_f3__pp_0),Y
   LDA   __local_f3__1
   INY
   STA   (__zpabi_f3__pp_0),Y
   LDA   __local_f3__pc
   BNE   .cond_end@2
   LDA   #$04
   STA   __local_f3__p1_0
   LDA   #$00
   STA   __local_f3__p1_1
.cond_end@2:
   LDA   __local_f3__2
   CLC
   ADC   __local_f3__p1_0
   STA   __local_f3__box4
   LDA   #$00
   ADC   __local_f3__p1_1
   STA   __local_f3__box4+1
   LDX   #>__local_f3__box4
   LDA   #<__local_f3__box4
   JSR   f4
   DC.B  $7F, $05, $78, $00
   LDA   #$01
   CLC
   ADC   g1
   STA   HARGS+8
   LDA   #$00
   ADC   #$00
   STA   HARGS+9
   LDA   #$00
   STA   HARGS+10
   STA   HARGS+11
   RTS

f1:
   SUBROUTINE

   ; prologue: 11 arg bytes, 1 local bytes, 1 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$03
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$02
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

   LDY   #$08
   LDA   (FP),Y
   BMI   .sx_neg@3
   LDA   #$00
   BEQ   .sx_done@4
.sx_neg@3:
   LDA   #$FF
.sx_done@4:
   STA   $83
   STA   $80
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $82
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $81
   LDY   #$07
   LDA   (FP),Y
   CMP   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   LDA   $83
   SBC   $83
   LDA   $80
   SBC   $80
   LDA   $82
   ADC   #$00
   STA   $80
   BCC   .carry_inc@1
   INC   $81
.carry_inc@1:
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $80
   LDY   #$00
   STA   (DPTR),Y
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $81
   LDY   #$01
   STA   (DPTR),Y
   LDY   #$0E
   LDA   (FP),Y
   CLC
   LDY   #$0A
   ADC   (FP),Y
   STA   $81
   LDA   #$00
   INY
   ADC   (FP),Y
   STA   $80
   LDA   #$FF
   CLC
   ADC   $81
   STA   HARGS
   LDA   #$00
   ADC   $80
   STA   HARGS+1
   LDA   #$00
   ADC   #$00
   STA   HARGS+2
   LDA   #$00
   ADC   #$00
   STA   HARGS+3
   DEY
   LDA   (FP),Y
   AND   #$07
   STA   $C0
   INY
   LDA   (FP),Y
   LDA   $C0
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $81
   LDA   HARGS+6
   STA   $80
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   STA   $80
   LDA   g1
   STA   $85
   LDA   #$00
   STA   $86
   LDX   $C0
   BEQ   .shift_done@6
.shift_loop@5:
   ASL   $85
   ROL   $86
   DEX
   BNE   .shift_loop@5
.shift_done@6:
   LDA   $86
   BMI   .sx_neg@7
   LDA   #$00
   BEQ   .sx_done@8
.sx_neg@7:
   LDA   #$FF
.sx_done@8:
   STA   $84
   LDY   #$07
   LDA   (FP),Y
   CLC
   ADC   $80
   AND   #$07
   TAX
   LDY   #$09
   LDA   (FP),Y
   CPX   #$00
   BEQ   .shift_done@10
.shift_loop@9:
   ASL
   DEX
   BNE   .shift_loop@9
.shift_done@10:
   STA   $82
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$00
   LDA   (DPTR),Y
   STA   $81
   LDY   #$0C
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDY   #$01
   LDA   (DPTR),Y
   STA   $80
   LDY   #$04
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   LDA   $85
   LDY   #$00
   STA   (DPTR),Y
   LDA   $86
   INY
   STA   (DPTR),Y
   LDA   $84
   INY
   STA   (DPTR),Y
   INY
   STA   (DPTR),Y
   LDA   $82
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
   CLC
   LDA   FP
   ADC   #$0E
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

   ; prologue: 1 arg bytes, 13 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$0F
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$0E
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

   LDA   g1
   BNE   .or_true@7
   LDA   #$00
   STA   $C1
   BEQ   .or_end@8
.or_true@7:
   LDA   #$01
   STA   $C1
   LDA   #$00
.or_end@8:
   STA   $C0
   LDA   #$E8
   INY
   STA   (FP),Y
   LDA   #$03
   INY
   STA   (FP),Y
   LDA   g0
   STA   $80
   SEC
   LDA   #$00
   SBC   $80
   STA   $86
   LDA   #$00
   SBC   #$00
   STA   $85
   LDA   g1
   STA   $84
   CLC
   LDA   FP
   ADC   #$03
   STA   $82
   LDA   FP+1
   ADC   #$00
   STA   $83
   CLC
   LDA   FP
   ADC   #$05
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   SEC
   LDA   SSP
   SBC   #$0B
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
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $86
   INY
   STA   (SSP),Y
   LDA   $85
   INY
   STA   (SSP),Y
   LDA   $84
   INY
   STA   (SSP),Y
   LDA   #$07
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   $82
   INY
   STA   (SSP),Y
   LDA   $83
   INY
   STA   (SSP),Y
   LDA   #$FF
   INY
   STA   (SSP),Y
   JSR   f1
   LDY   #$05
   LDA   (FP),Y
   STA   $84
   INY
   LDA   (FP),Y
   STA   $83
   LDY   #$09
   LDA   (FP),Y
   STA   $80
   INY
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $82
   LDA   $84
   CLC
   ADC   $80
   BCC   .carry_inc@2
   INC   $83
   CLC
.carry_inc@2:
   ADC   $81
   STA   $81
   LDA   $83
   ADC   $82
   STA   $80
   LDA   #$E8
   EOR   $81
   STA   $83
   LDA   #$03
   EOR   $80
   STA   $82
   LDY   #$03
   LDA   (FP),Y
   STA   $81
   INY
   LDA   (FP),Y
   STA   $80
   LDA   $83
   CLC
   ADC   $81
   LDY   #$0C
   STA   (FP),Y
   LDA   $82
   ADC   $80
   INY
   STA   (FP),Y
   CLC
   LDA   FP
   ADC   #$0C
   STA   $80
   LDA   FP+1
   ADC   #$00
   STA   $81
   LDX   $81
   LDA   $80
   JSR   f4
   DC.B  $00
   STA   $80
   STX   $82
   CLC
   ADC   $80
   STA   $80
   BCC   .carry_inc@3
   INC   $82
.carry_inc@3:
   LDA   $C1
   EOR   $80
   STA   $81
   LDA   $C0
   EOR   $82
   STA   $80
   LDA   $81
   CLC
   LDY   #$0C
   ADC   (FP),Y
   STA   $81
   LDA   $80
   INY
   ADC   (FP),Y
   STA   $80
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
   LDA   $81
   INY
   STA   (SSP),Y
   LDA   $80
   INY
   STA   (SSP),Y
   JSR   rec
   LDA   #$01

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$10
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$0E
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

   SEC
   LDA   SSP
   SBC   #$01
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$36
   LDY   #$01
   STA   (SSP),Y
   JSR   f0
   STA   $81
   LDA   g0
   EOR   g1
   STA   $80
   LDA   $81
   EOR   $80
   LDX   #$00
   RTS

__zp_init:
   SUBROUTINE

   LDA   #$3D
   STA   g0
   LDA   #$1D
   STA   g1
   RTS
