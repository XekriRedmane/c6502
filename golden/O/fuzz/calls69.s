SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24
gv	EQU	$26
g0	EQU	$28
tcount	EQU	$29
__zpabi_f0__0_0	EQU	$80
__zpabi_f0__0_1	EQU	$81
__zpabi_f0__p1_0	EQU	$82
__zpabi_f0__p1_1	EQU	$83
__zpabi_f0__p2_0	EQU	$84
__zpabi_f0__p2_1	EQU	$85
__zpabi_f0__p2_2	EQU	$86
__zpabi_f0__p2_3	EQU	$87
__zpabi_f0__py	EQU	$88
__local_f0__r_2	EQU	$89
__local_f0__r_1	EQU	$8A
__local_f0__p0_1	EQU	$8B
__local_f0__p0_0	EQU	$8C
__local_f0__0	EQU	$8D
__local_f0__1	EQU	$8E

; @zp-link-meta-begin
; def bump_v params= locals= indirect=false in_cycle=false
; def f0 params=__zpabi_f0__0_0,__zpabi_f0__0_1,__zpabi_f0__ps_0,__zpabi_f0__ps_1,__zpabi_f0__p0_0,__zpabi_f0__p0_1,__zpabi_f0__p1_0,__zpabi_f0__p1_1,__zpabi_f0__p2_0,__zpabi_f0__p2_1,__zpabi_f0__p2_2,__zpabi_f0__p2_3,__zpabi_f0__py locals=__local_f0__r_2,__local_f0__r_1,__local_f0__p0_1,__local_f0__p0_0,__local_f0__0,__local_f0__1 indirect=false in_cycle=false param_regs=,,S,S,A,X,,,,,,,
; def f1 params= locals= indirect=true in_cycle=false
; def f2 params= locals=__local_f2__0 indirect=false in_cycle=false
; def main params= locals= indirect=false in_cycle=false
; def tail_g params= locals= indirect=true in_cycle=false
; def tail_p params= locals= indirect=true in_cycle=false
; def tail_v params= locals= indirect=true in_cycle=false
; call main -> f0
; call main -> tail_g
; call main -> tail_p
; call main -> tail_v
; item f2 section=.text local=true zero=false
; item tail_g section=.text local=false zero=false
; item tail_p section=.text local=false zero=false
; item bump_v section=.text local=false zero=false
; item tail_v section=.text local=false zero=false
; item f1 section=.text local=false zero=false
; item f0 section=.text local=false zero=false
; item main section=.text local=false zero=false
; item tbox section=.data local=false zero=false
; item gp section=.bss local=false zero=true
; item __zp_init section=.text local=false zero=false
; zp gv size=2 at=auto def=true init=$00,$00
; zp g0 size=1 at=auto def=true init=$11 weight=7
; zp tcount size=1 at=auto def=true init=$00 weight=3
; runtime hargs_size=32 hargs_need=22
; soft_stack
; @zp-link-meta-end

f2:
   SUBROUTINE

   ; prologue: 5 arg bytes, 0 local bytes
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

   INY
   LDA   (FP),Y
   ORA   #$01
   STA   HARGS+2
   INY
   LDA   (FP),Y
   STA   HARGS+3
   LDA   g0
   STA   HARGS
   LDA   #$00
   STA   HARGS+1
   JSR   udivmod16
   LDA   HARGS+4

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$07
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
   RTS

tail_g:
   SUBROUTINE

   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$3B
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$19
   INY
   STA   (SSP),Y
   LDA   #$98
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   gp
   STA   DPTR
   LDA   gp+1
   STA   DPTR+1
   JMP   (DPTR)

tail_p:
   SUBROUTINE

   ; prologue: 2 arg bytes, 0 local bytes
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

   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$3B
   DEY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$19
   INY
   STA   (SSP),Y
   LDA   #$98
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDY   #$03
   LDA   (FP),Y
   STA   DPTR
   INY
   LDA   (FP),Y
   STA   DPTR+1
   JSR   icall

   ; epilogue
   PHA
   CLC
   LDA   FP
   ADC   #$04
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
   RTS

bump_v:
   SUBROUTINE

   LDA   tcount
   CLC
   ADC   #$07
   STA   tcount
   RTS

tail_v:
   SUBROUTINE

   JMP   (gv)

f1:
   SUBROUTINE

   ; prologue: 8 arg bytes, 4 local bytes, 4 callee-saved bytes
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

   LDY   #$07
   LDA   (FP),Y
   CMP   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   INY
   LDA   (FP),Y
   SBC   (FP),Y
   BVC   .cmp_novf@0
   EOR   #$80
.cmp_novf@0:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $82
   LDA   #$00
   BPL   .sx_done@2
   LDA   #$FF
.sx_done@2:
   STA   $81
   STA   $80
   LDA   $82
   INY
   CMP   (FP),Y
   LDA   #$00
   INY
   SBC   (FP),Y
   LDA   $81
   INY
   SBC   (FP),Y
   LDA   $80
   INY
   SBC   (FP),Y
   BVC   .cmp_novf@3
   EOR   #$80
.cmp_novf@3:
   ASL
   LDA   #$00
   ROL
   EOR   #$01
   STA   $C3
   LDA   #$00
   BPL   .sx_done@5
   LDA   #$FF
.sx_done@5:
   STA   $81
   STA   $80
   LDY   #$07
   LDA   (FP),Y
   CMP   $C3
   INY
   LDA   (FP),Y
   SBC   #$00
   INY
   LDA   (FP),Y
   SBC   $81
   INY
   LDA   (FP),Y
   SBC   $80
   LDA   #$00
   ROL
   STA   $86
   LDY   #$07
   LDA   (FP),Y
   ORA   #$01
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
   LDA   #$FF
   STA   HARGS
   LDA   #$7F
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   sdivmod32
   LDA   HARGS+8
   STA   $83
   LDA   HARGS+9
   STA   $82
   LDA   HARGS+10
   STA   $81
   LDA   HARGS+11
   STA   $80
   BNE   .thread@0
   LDA   $81
   BNE   .thread@0
   LDA   $82
   BNE   .thread@0
   LDA   $83
   CMP   $86
   BEQ   .cmp_true@6
.thread@0:
   LDA   #$00
   BEQ   .cmp_end@7
.cmp_true@6:
   LDA   #$01
.cmp_end@7:
   STA   $C2
   LDA   #$00
   BPL   .sx_done@10
   LDA   #$FF
.sx_done@10:
   STA   $C1
   STA   $C0
   LDA   #<f2
   STA   $84
   LDA   #>f2
   STA   $85
   LDA   $86
   CMP   $C2
   LDA   #$00
   SBC   #$00
   LDA   #$00
   SBC   $C1
   LDA   #$00
   SBC   $C0
   BVC   .cmp_novf@11
   EOR   #$80
.cmp_novf@11:
   ASL
   LDA   #$00
   ROL
   STA   $83
   LDA   g0
   STA   $82
   LDY   #$07
   LDA   (FP),Y
   AND   #$07
   STA   HARGS+4
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   INY
   LDA   (FP),Y
   LDY   #$07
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
   JSR   asr32
   LDA   HARGS+5
   STA   $81
   LDA   HARGS+6
   STA   $80
   SEC
   LDA   SSP
   SBC   #$05
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   $83
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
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
   LDA   $84
   STA   DPTR
   LDA   $85
   STA   DPTR+1
   JSR   icall
   STA   $80
   LDA   $C3
   EOR   $80
   CLC
   ADC   g0
   STA   g0
   LDA   $C2
   STA   HARGS+8
   LDA   #$00
   STA   HARGS+9
   LDA   $C1
   STA   HARGS+10
   LDA   $C0
   STA   HARGS+11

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

   STA   __local_f0__p0_0
   CLC
   ADC   __zpabi_f0__py
   STA   __local_f0__r_1
   LDA   #$00
   ADC   #$00
   STA   __local_f0__r_2
   LDA   __zpabi_f0__p2_0
   CLC
   ADC   __local_f0__r_1
   STA   __local_f0__1
   LDA   __zpabi_f0__p2_1
   ADC   __local_f0__r_2
   STA   __local_f0__0
   LDA   g0
   BEQ   .and_false@2
   TXA
   ORA   __local_f0__p0_0
   BEQ   .and_false@2
   LDA   #$01
   BNE   .and_end@3
.and_false@2:
   LDA   #$00
.and_end@3:
   STA   __local_f0__p0_0
   LDA   __zpabi_f0__p1_0
   ORA   __zpabi_f0__p2_0
   STA   __local_f0__r_1
   LDA   #$00
   CMP   __zpabi_f0__p1_1
   BNE   .cmp_end@13
   LDA   __local_f0__p0_0
   CMP   __local_f0__r_1
   BEQ   .cmp_true@12
   LDA   #$00
   BEQ   .cmp_end@13
.cmp_true@12:
   LDA   #$01
.cmp_end@13:
   STA   __local_f0__p0_0
   LDA   __zpabi_f0__p2_3
   BNE   .thread@2
   LDA   __zpabi_f0__p2_2
   BNE   .thread@2
   LDA   __zpabi_f0__p2_1
   CMP   __local_f0__0
   BNE   .thread@2
   LDA   __zpabi_f0__p2_0
   CMP   __local_f0__1
   BEQ   .cmp_true@15
.thread@2:
   LDA   #$00
   BEQ   .cmp_end@16
.cmp_true@15:
   LDA   #$01
.cmp_end@16:
   STA   __local_f0__p0_1
   LDA   __zpabi_f0__p2_0
   STA   HARGS
   LDA   __zpabi_f0__p2_1
   STA   HARGS+1
   LDA   #$00
   STA   HARGS+2
   STA   HARGS+3
   JSR   mul16
   LDA   HARGS+4
   ORA   __local_f0__p0_1
   STA   __local_f0__r_1
   LDA   HARGS+5
   STA   __local_f0__r_2
   LDA   __local_f0__p0_0
   LDY   #$00
   STA   (__zpabi_f0__0_0),Y
   LDA   __local_f0__r_1
   INY
   STA   (__zpabi_f0__0_0),Y
   LDA   __local_f0__r_2
   INY
   STA   (__zpabi_f0__0_0),Y
   JSR   inline_str_ret
   RTS

main:
   SUBROUTINE

   ; prologue: 0 arg bytes, 8 local bytes, 5 callee-saved bytes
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

   LDA   #<f2
   STA   gp
   LDA   #>f2
   STA   gp+1
   LDA   #<bump_v
   STA   gv
   LDA   #>bump_v
   STA   gv+1
   JSR   tail_v
   JSR   tail_v
   CLC
   LDA   FP
   ADC   #$06
   STA   $89
   LDA   FP+1
   ADC   #$00
   STA   $8A
   LDA   $89
   STA   __zpabi_f0__0_0
   LDA   $8A
   STA   __zpabi_f0__0_1
   LDA   #$C6
   STA   __zpabi_f0__p1_0
   LDA   #$00
   STA   __zpabi_f0__p1_1
   STA   __zpabi_f0__p2_1
   STA   __zpabi_f0__p2_2
   STA   __zpabi_f0__p2_3
   LDA   #$A7
   STA   __zpabi_f0__p2_0
   LDA   #$07
   STA   __zpabi_f0__py
   LDX   #$00
   LDA   #$B2
   JSR   f0
   DC.B  $C1, $FF, $00
   LDY   #$06
   LDA   (FP),Y
   STA   $8D
   INY
   LDA   (FP),Y
   STA   $8C
   INY
   LDA   (FP),Y
   STA   $8B
   BMI   .sx_neg@18
   LDA   #$00
   BEQ   .sx_done@19
.sx_neg@18:
   LDA   #$FF
.sx_done@19:
   STA   $8A
   STA   $89
   LDA   $8D
   CLC
   ADC   $8C
   STA   $8D
   LDA   #$00
   ADC   $8B
   STA   $8C
   LDA   #$00
   ADC   $8A
   STA   $8B
   LDA   #$00
   ADC   $89
   STA   $8A
   LDA   g0
   STA   $89
   LDA   $8D
   EOR   $89
   STA   $C4
   LDA   $8C
   STA   $C3
   LDA   $8B
   STA   $C2
   LDA   $8A
   STA   $C1
   JSR   tail_g
   STA   $C0
   SEC
   LDA   SSP
   SBC   #$02
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #<f2
   LDY   #$01
   STA   (SSP),Y
   LDA   #>f2
   INY
   STA   (SSP),Y
   JSR   tail_p
   STA   $89
   LDA   $C0
   EOR   $89
   EOR   tcount
   STA   $8C
   LDA   #$00
   LDY   #$00
   STY   $8A
   STA   $89
   LDA   $C4
   EOR   $8C
   STA   $8C
   LDA   $C3
   STA   $8B
   LDA   $C2
   STA   HARGS+2
   LDA   $C1
   STA   HARGS+3
   LDA   $8C
   STA   HARGS
   LDA   $8B
   STA   HARGS+1
   LDA   #$10
   STA   HARGS+4
   JSR   asr32
   LDA   HARGS+5
   STA   $89
   LDA   HARGS+6
   STA   $8A
   LDA   $8C
   EOR   $89
   STA   $89
   LDA   $8B
   EOR   $8A
   TAX
   LDA   $89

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
   CLC
   LDA   FP
   ADC   #$0A
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$09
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

tbox:
   DC.W  $0009

gp:
   DS.B  2

__zp_init:
   SUBROUTINE

   LDA   #$00
   STA   tcount
   STA   gv
   STA   gv+1
   LDA   #$11
   STA   g0
   RTS
